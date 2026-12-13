# SPDX-License-Identifier: MIT

RSE_FW_HSOC_APOLLO_REQUIRE ?= ""
RSE_FW_HSOC_APOLLO_REQUIRE:apollo-qvp = "rse-fw-apollo-common.inc"
RSE_FW_HSOC_APOLLO_REQUIRE:apollo-fvp = "rse-fw-apollo-common.inc"
RSE_FW_HSOC_APOLLO_REQUIRE:apollo-qvp:apollo-xen = ""
RSE_FW_HSOC_APOLLO_REQUIRE:apollo-fvp:apollo-xen = ""

require ${RSE_FW_HSOC_APOLLO_REQUIRE}
