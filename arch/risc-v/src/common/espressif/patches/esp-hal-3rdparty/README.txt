Patches applied to esp-hal-3rdparty after it is cloned at ESP_HAL_3RDPARTY_VERSION
(see the chip/$(ESP_HAL_3RDPARTY_REPO) rule in Make.defs), in file name order.

0001-bt-vhci-copy-host-acl-outside-assert.patch
  hci_driver_vhci_host_tx() copied each host ACL packet into the controller's
  mbuf inside assert().  NuttX builds without assertions define NDEBUG, so the
  copy was compiled out and the controller received empty ACL packets: no
  GATT/ATT answer from an ESP32-C6 or ESP32-H2 ever went over the air.

0002-esp32c6-no-console-uart.patch
  C6's NuttX sdkconfig bridge left the console UART number undefined when
  no console was selected, and unconditionally enabled the boot console for
  Simple Boot/MCUboot. Define -1 and CONSOLE_NONE for that case and only
  select CONSOLE_UART when a console exists. This builds sleep_uart and
  esp_lowputc with UART0 available as a driver but no console. UART console
  configurations keep their existing definitions.
