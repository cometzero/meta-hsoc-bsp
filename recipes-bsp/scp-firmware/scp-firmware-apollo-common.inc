#
# SPDX-License-Identifier: MIT
#

inherit externalsrc

TOOLCHAIN_VARIANT:pn-scp-firmware = "gcc"

# Reconfigure when a product toolchain changes CMAKE_<LANG>_FLAGS_INIT.
CONFIGURE_FILES:pn-scp-firmware = "CMakeLists.txt *.cmake"

EXTERNALSRC:pn-scp-firmware = "${HSOC_APOLLO_SCP_FIRMWARE_SRC}"
EXTERNALSRC_BUILD:pn-scp-firmware = "${WORKDIR}/build"
EXTERNALSRC_SYMLINKS:pn-scp-firmware = ""
