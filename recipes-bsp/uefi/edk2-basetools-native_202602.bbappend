# SPDX-License-Identifier: MIT

DEPENDS += "util-linux-libuuid-native"

EXTRA_OEMAKE += "\
    CC='${BUILD_CC}' \
    CXX='${BUILD_CXX}' \
    AR='${BUILD_AR}' \
    LINKER='${BUILD_CC}' \
    EXTRA_OPTFLAGS='${BUILD_CFLAGS}' \
    EXTRA_LDFLAGS='${BUILD_LDFLAGS}' \
"
