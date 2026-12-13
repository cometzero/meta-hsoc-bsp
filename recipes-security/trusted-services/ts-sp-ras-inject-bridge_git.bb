# SPDX-License-Identifier: MIT

DESCRIPTION = "Trusted Services service provider for RAS services"

require recipes-security/trusted-services/ts-sp-common.inc
require recipes-security/trusted-services/apollo-ras-uuid.inc

SP_UUID = "${RAS_BRIDGE_UUID}"
TS_SP_RAS_BRIDGE_CONFIG ?= "default"
DEPENDS += "python3-protobuf-native"
OECMAKE_SOURCEPATH = "${S}/deployments/ras_inject/config/${TS_SP_RAS_BRIDGE_CONFIG}-${TS_ENV}"
