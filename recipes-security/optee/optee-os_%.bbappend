#
# SPDX-License-Identifier: MIT
#

OPTEE_OS_HSOC_APOLLO_REQUIRE ?= ""
# Apollo FVP uses the v2.3 fvp-rd-aspen SRCREV and board patches.
# QVP still needs its original DRAM and GIC layout.
OPTEE_OS_HSOC_APOLLO_REQUIRE:apollo-qvp = "optee-os-apollo-common.inc"

require ${OPTEE_OS_HSOC_APOLLO_REQUIRE}
