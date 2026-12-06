#
# SPDX-License-Identifier: MIT
#

TFA_PLATFORM:pn-trusted-firmware-a:apollo-qvp = "apollo_qvp"
APOLLO_TFA_VARIANT_MAKE_VARIABLE = "APOLLO_QVP_VARIANT"

require trusted-firmware-a-apollo-common.inc

# The deferred Xen profile uses its previous RSE measurement service.
EXTRA_OEMAKE:remove:apollo-xen = "DICE_PROTECTION_ENVIRONMENT=1"
EXTRA_OEMAKE:append:apollo-xen = " DICE_PROTECTION_ENVIRONMENT=0 APOLLO_QVP_LEGACY_FATAL_WDOG=1"
