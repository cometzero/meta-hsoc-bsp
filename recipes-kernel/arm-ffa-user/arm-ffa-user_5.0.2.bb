# SPDX-License-Identifier: MIT

SUMMARY = "Arm FF-A debugfs userspace interface"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://arm_ffa_user.h;beginline=1;endline=1;md5=a9f1449b768f69dcffc44cb5e556b102"

COMPATIBLE_MACHINE = "^(apollo-qvp|apollo-fvp)$"
PACKAGE_ARCH = "${MACHINE_ARCH}"

FILESEXTRAPATHS:prepend := "${HSOC_APOLLO_LINUX_SRC}/drivers/firmware/arm_ffa:"
SRC_URI = "file://arm_ffa_user.h"
S = "${UNPACKDIR}"

do_compile[noexec] = "1"
do_install() {
    install -Dm 0644 ${S}/arm_ffa_user.h ${D}${includedir}/arm_ffa_user.h
}

ALLOW_EMPTY:${PN} = "1"
RDEPENDS:${PN} = "kernel-module-arm-ffa-user"
