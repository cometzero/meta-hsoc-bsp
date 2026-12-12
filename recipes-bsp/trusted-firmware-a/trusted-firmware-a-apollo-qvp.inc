#
# SPDX-License-Identifier: MIT
#

TFA_PLATFORM:pn-trusted-firmware-a:apollo-qvp = "apollo_qvp"
APOLLO_TFA_VARIANT_MAKE_VARIABLE = "APOLLO_QVP_VARIANT"

require trusted-firmware-a-apollo-common.inc

# externalsrc skips do_patch. Use the recipe's pinned Mbed TLS checkout
# so the AESCE optimization only modifies the private QVP build inputs.
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
APOLLO_TFA_MBEDTLS_DIR = "${UNPACKDIR}/${BB_GIT_DEFAULT_DESTSUFFIX}/mbedtls"
APOLLO_TFA_MBEDTLS_DIR:apollo-xen = "${S}/mbedtls"
APOLLO_TFA_AESCE_PATCH = "0001-aesce-load-round-keys-as-words.patch"
APOLLO_TFA_AESCE_PATCH:apollo-xen = ""
SRC_URI:append = " ${@'file://' + d.getVar('APOLLO_TFA_AESCE_PATCH') + ';apply=no' if d.getVar('APOLLO_TFA_AESCE_PATCH') else ''}"

do_unpack[postfuncs] += "apollo_patch_mbedtls_aesce"
apollo_patch_mbedtls_aesce() {
    if [ -n "${APOLLO_TFA_AESCE_PATCH}" ]; then
        patch -d "${APOLLO_TFA_MBEDTLS_DIR}" -p1 --fuzz=0 --batch \
            < "${UNPACKDIR}/${APOLLO_TFA_AESCE_PATCH}"
    fi
}

# The deferred Xen profile uses its previous RSE measurement service.
EXTRA_OEMAKE:remove:apollo-xen = "DICE_PROTECTION_ENVIRONMENT=1"
EXTRA_OEMAKE:append:apollo-xen = " DICE_PROTECTION_ENVIRONMENT=0 APOLLO_QVP_LEGACY_FATAL_WDOG=1"
