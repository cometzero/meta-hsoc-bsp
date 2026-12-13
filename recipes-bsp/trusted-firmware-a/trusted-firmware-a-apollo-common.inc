#
# SPDX-License-Identifier: MIT
#

inherit externalsrc

# Match the Mbed TLS gitlink in TF-A v2.15 (3.6.6).
SRCREV_mbedtls = "0bebf8b8c7f07abe3571ded48a11aa907a1ffb20"
TOOLCHAIN_VARIANT:pn-trusted-firmware-a = "gcc"

APOLLO_TFA_VARIANT = "${@oe.utils.conditional('RD_ASPEN_VARIANT', 'cfg1', 'cfg1', \
                                              bb.utils.contains('RD_ASPEN_VARIANT', 'rtl', \
                                              bb.utils.contains('RD_ASPEN_RTL_VARIANT', 'emu', 'emu', 'fpga', d), \
                                              'cfg2', d), d)}"

APOLLO_TFA_MBEDTLS_DIR = "${UNPACKDIR}/${BB_GIT_DEFAULT_DESTSUFFIX}/mbedtls"

EXTRA_OEMAKE:append:pn-trusted-firmware-a = " \
    ${APOLLO_TFA_PREFIX}_ENABLE_VC=${RDASPEN_ENABLE_VC} \
    MBEDTLS_DIR=${APOLLO_TFA_MBEDTLS_DIR} \
    ${APOLLO_TFA_PREFIX}_VARIANT=${APOLLO_TFA_VARIANT} \
"

EXTERNALSRC:pn-trusted-firmware-a = "${HSOC_APOLLO_TFA_SRC}"
EXTERNALSRC_BUILD:pn-trusted-firmware-a = "${WORKDIR}/build"
EXTERNALSRC_SYMLINKS:pn-trusted-firmware-a = ""

# Keep dependencies in the private work directory for externalsrc builds.
SRC_URI:remove:pn-trusted-firmware-a = "${SRC_URI_MBEDTLS}"
SRC_URI:append:pn-trusted-firmware-a = " ${SRC_URI_MBEDTLS};type=git-dependency"
# The release makefile also consumes QCBOR from the recipe unpack directory.
SRC_URI_TRUSTED_FIRMWARE_A_QCBOR:append = ";type=git-dependency"

# externalsrc skips do_patch. Apply the Arm v2.3 fix before QVP AESCE.
do_unpack[postfuncs] += "apollo_patch_mbedtls_zeroize"
apollo_patch_mbedtls_zeroize() {
    patch -d "${APOLLO_TFA_MBEDTLS_DIR}" -p1 --fuzz=0 --batch \
        < "${UNPACKDIR}/mbedtls/0001-mbedtls-library-Avoid-memset-builtin-assignment-to-f.patch"
}
