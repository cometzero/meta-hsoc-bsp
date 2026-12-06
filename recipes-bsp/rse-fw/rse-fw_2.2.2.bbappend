# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
APOLLO_RSE_PATCHES = "\
    file://0001-rse-wait-for-scp-readiness-on-apollo-qvp.patch \
    file://0002-rse-poll-ap-power-domain-responses-on-qvp.patch \
    file://0003-rse-map-the-apollo-qvp-smd-gpio-for-the-ap.patch \
"
APOLLO_RSE_PATCHES:apollo-xen = ""
SRC_URI:append:apollo-qvp = " ${APOLLO_RSE_PATCHES}"
