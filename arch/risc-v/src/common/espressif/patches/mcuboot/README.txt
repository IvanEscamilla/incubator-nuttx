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

0002-esp32c6-hardware-ecdsa-p256-verify.patch
  - New boot/espressif/port/esp_ecdsa_hw.c and a hook in
    bootutil/crypto/ecdsa.h: with MCUBOOT_ESP_HW_ECDSA
    (CONFIG_ESPRESSIF_MCUBOOT_HW_ECDSA, default y with the EC256 signature on
    the ESP32-C6) bootutil_ecdsa_verify() computes the two P-256 point
    multiplications of the ECDSA verify on the ECC accelerator (the C6 ROM has
    no ECDSA verify, and the accelerator has no point addition).  The rest
    (s^-1, u1, u2, the affine addition of the two points, the comparison of
    x mod n with r) uses the TinyCrypt vli code that is already linked.  The
    range checks of r and s are kept and the hardware checks that the public
    key is on the curve.  Cost: about 2.1 M CPU cycles instead of 22 M for the
    software uECC_verify.  u1 = 0 and u1*G = +-u2*Q are rejected instead of
    handled (they cannot occur for a signature over a real SHA-256 hash).
    With the option off the unchanged TinyCrypt verify is used.
