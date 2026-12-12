# SPDX-License-Identifier: MIT

RSE_FW_HSOC_APOLLO_REQUIRE ?= ""
RSE_FW_HSOC_APOLLO_REQUIRE:apollo-qvp = "rse-fw-apollo-qvp.inc"
RSE_FW_HSOC_APOLLO_REQUIRE:apollo-qvp:apollo-xen = ""

require ${RSE_FW_HSOC_APOLLO_REQUIRE}
