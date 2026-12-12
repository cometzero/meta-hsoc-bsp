# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
APOLLO_RSE_PATCHES = "\
    file://0001-rse-wait-for-scp-readiness-on-apollo-qvp.patch \
    file://0002-rse-poll-ap-power-domain-responses-on-qvp.patch \
    file://0003-rse-map-the-apollo-qvp-smd-gpio-for-the-ap.patch \
    file://0004-rse-enable-bl2-boot-dma-on-apollo-qvp.patch \
    file://0005-mcuboot-batch-in-place-ctr-updates.patch;patchdir=${MCUBOOT_PATCHDIR} \
    file://0006-rse-use-cfi-sector-erase-and-word-transfers-on-qvp.patch \
    file://0007-rse-buffer-cfi-writes-on-qvp.patch \
"
APOLLO_RSE_PATCHES:apollo-xen = ""
SRC_URI:append:apollo-qvp = " ${APOLLO_RSE_PATCHES}"

# Transfer boot images through the RSE DMA-350 instead of byte-wise CFI reads.
APOLLO_RSE_BOOT_DMA = "-DPLATFORM_HAS_BOOT_DMA=ON"
APOLLO_RSE_BOOT_DMA:apollo-xen = ""
EXTRA_OECMAKE:append:apollo-qvp = " ${APOLLO_RSE_BOOT_DMA}"
