#
# SPDX-License-Identifier: MIT
#

TFA_PLATFORM:pn-trusted-firmware-a:apollo-qvp = "apollo_qvp"
APOLLO_TFA_PREFIX = "APOLLO_QVP"

require trusted-firmware-a-apollo-common.inc

# externalsrc skips do_patch. Use the recipe's pinned Mbed TLS checkout
# so the AESCE optimization only modifies the private QVP build inputs.
FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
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
EXTRA_OEMAKE:append:apollo-xen = " DICE_PROTECTION_ENVIRONMENT=0"

# Secure Boot uses the authenticated firmware DT, including the Saturn-V
# mailbox addresses and CPU population. Xen supplies its own host DT.
APOLLO_HW_CONFIG_DEPENDS = "virtual/kernel:do_deploy"
APOLLO_HW_CONFIG_DEPENDS:apollo-xen = ""
APOLLO_HW_CONFIG = "HW_CONFIG=${DEPLOY_DIR_IMAGE}/${APOLLO_QVP_DTB}"
APOLLO_HW_CONFIG:apollo-xen = ""
do_compile[depends] += "${APOLLO_HW_CONFIG_DEPENDS}"
EXTRA_OEMAKE:append = " ${APOLLO_HW_CONFIG}"
