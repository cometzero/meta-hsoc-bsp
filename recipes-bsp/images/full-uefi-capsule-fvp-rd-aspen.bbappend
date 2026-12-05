#
# SPDX-License-Identifier: MIT
#

PROVIDES:append:apollo-fvp = " full-uefi-capsule-apollo-fvp uefi-capsule-apollo-fvp"
PROVIDES:append:apollo-qvp = " full-uefi-capsule-apollo-qvp uefi-capsule-apollo-qvp"

# The full capsule consumes the deployed RSE BL2 and runtime payloads.
do_image_uefi_capsule[depends] += "rse-fw:do_deploy"
