# SPDX-License-Identifier: Apache-2.0
# Shared by image signing and MCUboot public-key embedding.

SST_IMAGE_VERSION ?= $(patsubst "%",%,$(CONFIG_ESPRESSIF_MCUBOOT_SIGN_IMAGE_VERSION))
SST_SECURITY_COUNTER ?= $(patsubst "%",%,$(CONFIG_ESPRESSIF_MCUBOOT_SECURITY_COUNTER))
SST_SIGN_KEY = $(if $(SST_MCUBOOT_SIGN_KEY),$(SST_MCUBOOT_SIGN_KEY),$(patsubst "%",%,$(CONFIG_ESPRESSIF_MCUBOOT_SIGN_KEY)))
ifeq ($(SST_MCUBOOT_DEV_KEY),1)
SST_SIGN_KEY = ../../../tools/sst_node_update/keys/sst-node-dev-mcuboot-p256.pem
endif
SST_SIGN_KEY_ABS = $(if $(SST_SIGN_KEY),$(abspath $(if $(filter /%,$(SST_SIGN_KEY)),$(SST_SIGN_KEY),$(TOPDIR)/$(SST_SIGN_KEY))))

# Validate in recipes, so configure/olddefconfig/distclean need no private key.
# realpath also rejects symlinks back into the repository for release builds.
define SST_CHECK_SIGNING
	$(Q) if [ "$(CONFIG_ESPRESSIF_MCUBOOT_SIGN_EC256)" = y ]; then \
		if [ "$(SST_MCUBOOT_DEV_KEY)" = 1 ]; then \
			echo "WARNING: DEVELOPMENT IMAGE: committed MCUboot dev key selected" >&2; \
		elif [ "$(CONFIG_ESPRESSIF_MCUBOOT_RELEASE_SIGNING)" = y ]; then \
			case "$(SST_MCUBOOT_SIGN_KEY)" in \
				/*) ;; \
				*) echo "ERROR: product build requires SST_MCUBOOT_SIGN_KEY=/absolute/external/key.pem (or SST_MCUBOOT_DEV_KEY=1 for development)" >&2; exit 1 ;; \
			esac; \
			case "$$(realpath "$(SST_SIGN_KEY_ABS)")" in \
				$(abspath $(TOPDIR)/../../..)/*) echo "ERROR: release signing key must be outside the controller repository" >&2; exit 1 ;; \
			esac; \
		fi; \
		test -r "$(SST_SIGN_KEY_ABS)" || { echo "ERROR: MCUboot signing key is missing or unreadable" >&2; exit 1; }; \
	fi
endef
