# SPDX-License-Identifier: MIT

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"
SRC_URI:append:apollo-qvp:class-target = " file://0001-boot-align-the-Apollo-arm64-kernel-to-2-MiB.patch"
