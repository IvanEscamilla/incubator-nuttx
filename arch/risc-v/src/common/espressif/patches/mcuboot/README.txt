Patches applied to MCUboot after it is cloned at CONFIG_ESPRESSIF_MCUBOOT_VERSION
(see the $(MCUBOOT_SRCDIR) rule in Bootloader.mk), in file name order.  They
only take effect on a fresh clone: run "make clean_bootloader" (or distclean)
to rebuild the bootloader from them.

0001-bootutil-esp-hw-sha-and-configurable-read-size.patch
  - bootutil/crypto/sha.h: with MCUBOOT_ESP_HW_SHA (CONFIG_ESPRESSIF_MCUBOOT_HW_SHA)
    bootutil_sha_* use the ROM driver of the SHA peripheral through the
    ESP-IDF bootloader_sha API, instead of the software TinyCrypt SHA-256.
    The hash is the same; the image is still validated on every boot.
  - bootutil_priv.h: BOOT_TMPBUF_SZ (the read size used while hashing an image)
    can be overridden (CONFIG_ESPRESSIF_MCUBOOT_READ_CHUNK); upstream fixes it
    at 256 bytes.
