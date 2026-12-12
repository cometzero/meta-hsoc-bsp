#
# SPDX-License-Identifier: MIT
#

inherit externalsrc

TOOLCHAIN_VARIANT:pn-scp-firmware = "gcc"

EXTERNALSRC:pn-scp-firmware = "${HSOC_APOLLO_SCP_FIRMWARE_SRC}"
EXTERNALSRC_BUILD:pn-scp-firmware = "${WORKDIR}/build"
EXTERNALSRC_SYMLINKS:pn-scp-firmware = ""
