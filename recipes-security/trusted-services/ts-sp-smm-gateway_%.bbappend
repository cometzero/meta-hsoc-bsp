# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
APOLLO_SMM_INDEX_PATCH = "file://0017-smm-gateway-replace-inactive-variable-index.patch"
APOLLO_SMM_INDEX_PATCH:apollo-xen = ""
SRC_URI:append:apollo-qvp = " ${APOLLO_SMM_INDEX_PATCH}"
