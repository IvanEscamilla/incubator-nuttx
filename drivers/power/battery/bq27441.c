/****************************************************************************
 * drivers/power/battery/bq27441.c
 *
 * SPDX-License-Identifier: Apache-2.0
 ****************************************************************************/

/****************************************************************************
 * Included Files
 ****************************************************************************/

#include <nuttx/config.h>

#include <errno.h>
#include <stdbool.h>
#include <stdint.h>

#include <nuttx/i2c/i2c_master.h>
#include <nuttx/kmalloc.h>
#include <nuttx/power/battery_gauge.h>
#include <nuttx/power/battery_ioctl.h>
#include <nuttx/power/bq27441.h>

#if defined(CONFIG_BATTERY_GAUGE) && defined(CONFIG_I2C) && defined(CONFIG_BQ27441)

/****************************************************************************
 * Private Types
 ****************************************************************************/

struct bq27441_dev_s
{
  struct battery_gauge_dev_s dev;
  FAR struct i2c_master_s *i2c;
  uint8_t addr;
  uint32_t frequency;
};

static int bq27441_getreg16(FAR struct bq27441_dev_s *priv, uint8_t reg,
                            FAR uint16_t *value)
{
  struct i2c_config_s config;
  uint8_t buffer[2];
  int ret;

  config.frequency = priv->frequency;
  config.address = priv->addr;
  config.addrlen = 7;
  ret = i2c_write(priv->i2c, &config, &reg, 1);
  if (ret < 0)
    {
      return ret;
    }

  ret = i2c_read(priv->i2c, &config, buffer, sizeof(buffer));
  if (ret < 0)
    {
      return ret;
    }

  *value = (uint16_t)buffer[0] | ((uint16_t)buffer[1] << 8);
  return OK;
}

static int bq27441_putreg16(FAR struct bq27441_dev_s *priv, uint8_t reg,
                            uint16_t value)
{
  struct i2c_config_s config;
  uint8_t buffer[3];

  buffer[0] = reg;
  buffer[1] = value & 0xff;
  buffer[2] = value >> 8;
  config.frequency = priv->frequency;
  config.address = priv->addr;
  config.addrlen = 7;
  return i2c_write(priv->i2c, &config, buffer, sizeof(buffer));
}

static int bq27441_word(FAR struct bq27441_dev_s *priv, uint8_t command,
                        FAR int *value)
{
  uint16_t word;
  int ret = bq27441_getreg16(priv, command, &word);

  if (ret >= 0)
    {
      *value = word;
    }

  return ret;
}

static int bq27441_state(FAR struct battery_gauge_dev_s *dev,
                         FAR int *status)
{
  int flags;
  int ret = bq27441_word((FAR struct bq27441_dev_s *)dev,
                         BQ27441_COMMAND_FLAGS, &flags);

  *status = BATTERY_UNKNOWN;
  if (ret >= 0)
    {
      if ((flags & BQ27441_FLAG_FC) != 0)
        {
          *status = BATTERY_FULL;
        }
      else if ((flags & BQ27441_FLAG_CHG) != 0)
        {
          *status = BATTERY_CHARGING;
        }
      else if ((flags & BQ27441_FLAG_DSG) != 0)
        {
          *status = BATTERY_DISCHARGING;
        }
    }

  return ret;
}

static int bq27441_online(FAR struct battery_gauge_dev_s *dev,
                          FAR bool *online)
{
  int flags;
  int ret = bq27441_word((FAR struct bq27441_dev_s *)dev,
                         BQ27441_COMMAND_FLAGS, &flags);

  *online = ret >= 0 && (flags & BQ27441_FLAG_BAT_DET) != 0;
  return ret;
}

static int bq27441_voltage(FAR struct battery_gauge_dev_s *dev,
                           FAR int *value)
{
  return bq27441_word((FAR struct bq27441_dev_s *)dev,
                      BQ27441_COMMAND_VOLTAGE, value);
}

static int bq27441_capacity(FAR struct battery_gauge_dev_s *dev,
                            FAR int *value)
{
  return bq27441_word((FAR struct bq27441_dev_s *)dev,
                      BQ27441_COMMAND_SOC, value);
}

static int bq27441_current(FAR struct battery_gauge_dev_s *dev,
                           FAR int *value)
{
  uint16_t word;
  int ret = bq27441_getreg16((FAR struct bq27441_dev_s *)dev,
                             BQ27441_COMMAND_AVG_CURRENT, &word);

  if (ret >= 0)
    {
      *value = (int16_t)word;
    }

  return ret;
}

static int bq27441_temp(FAR struct battery_gauge_dev_s *dev,
                        FAR int *value)
{
  return bq27441_word((FAR struct bq27441_dev_s *)dev, BQ27441_COMMAND_TEMP,
                      value);
}

static int bq27441_chipid(FAR struct battery_gauge_dev_s *dev,
                          FAR unsigned int *value)
{
  *value = BQ27441_DEVICE_TYPE;
  return OK;
}

static int bq27441_operate(FAR struct battery_gauge_dev_s *dev,
                           FAR int *value)
{
  return bq27441_word((FAR struct bq27441_dev_s *)dev, BQ27441_COMMAND_FLAGS,
                      value);
}

static const struct battery_gauge_operations_s g_bq27441ops =
{
  bq27441_state,
  bq27441_online,
  bq27441_voltage,
  bq27441_capacity,
  bq27441_current,
  bq27441_temp,
  bq27441_chipid,
  bq27441_operate,
};

/****************************************************************************
 * Public Functions
 ****************************************************************************/

int bq27441_initialize(FAR struct i2c_master_s *i2c, uint8_t addr,
                       uint32_t frequency,
                       FAR struct battery_gauge_dev_s **gauge)
{
  FAR struct bq27441_dev_s *priv;
  uint16_t device_type;
  int ret;

  if (i2c == NULL || gauge == NULL)
    {
      return -EINVAL;
    }

  *gauge = NULL;
  priv = kmm_zalloc(sizeof(*priv));
  if (priv == NULL)
    {
      return -ENOMEM;
    }

  priv->dev.ops = &g_bq27441ops;
  priv->i2c = i2c;
  priv->addr = addr;
  priv->frequency = frequency;
  ret = bq27441_putreg16(priv, BQ27441_COMMAND_CONTROL,
                         BQ27441_CONTROL_DEVICE_TYPE);
  if (ret >= 0)
    {
      ret = bq27441_getreg16(priv, BQ27441_COMMAND_CONTROL, &device_type);
    }

  if (ret < 0 || device_type != BQ27441_DEVICE_TYPE)
    {
      kmm_free(priv);
      return -ENODEV;
    }

  *gauge = &priv->dev;
  return OK;
}

#endif
