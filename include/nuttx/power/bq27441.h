/****************************************************************************
 * include/nuttx/power/bq27441.h
 *
 * SPDX-License-Identifier: Apache-2.0
 ****************************************************************************/

#ifndef __INCLUDE_NUTTX_POWER_BQ27441_H
#define __INCLUDE_NUTTX_POWER_BQ27441_H

/****************************************************************************
 * Pre-processor Definitions
 ****************************************************************************/

#define BQ27441_I2C_ADDRESS 0x55
#define BQ27441_DEVICE_TYPE 0x0421
#define BQ27441_COMMAND_CONTROL 0x00
#define BQ27441_COMMAND_TEMP 0x02
#define BQ27441_COMMAND_VOLTAGE 0x04
#define BQ27441_COMMAND_FLAGS 0x06
#define BQ27441_COMMAND_NOM_CAPACITY 0x08
#define BQ27441_COMMAND_AVAIL_CAPACITY 0x0a
#define BQ27441_COMMAND_REM_CAPACITY 0x0c
#define BQ27441_COMMAND_FULL_CAPACITY 0x0e
#define BQ27441_COMMAND_AVG_CURRENT 0x10
#define BQ27441_COMMAND_STDBY_CURRENT 0x12
#define BQ27441_COMMAND_MAXLOAD_CURRENT 0x14
#define BQ27441_COMMAND_AVG_POWER 0x18
#define BQ27441_COMMAND_SOC 0x1c
#define BQ27441_COMMAND_INT_TEMP 0x1e
#define BQ27441_COMMAND_SOH 0x20
#define BQ27441_CONTROL_DEVICE_TYPE 0x0001
#define BQ27441_FLAG_FC (1 << 9)
#define BQ27441_FLAG_CHG (1 << 8)
#define BQ27441_FLAG_ITPOR (1 << 5)
#define BQ27441_FLAG_CFGUPMODE (1 << 4)
#define BQ27441_FLAG_BAT_DET (1 << 3)
#define BQ27441_FLAG_SOC1 (1 << 2)
#define BQ27441_FLAG_SOCF (1 << 1)
#define BQ27441_FLAG_DSG (1 << 0)

#endif
