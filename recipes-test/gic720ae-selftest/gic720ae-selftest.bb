# SPDX-License-Identifier: MIT

SUMMARY = "Opt-in GIC-720AE Linux interrupt selftest"
LICENSE = "GPL-2.0-only"
LIC_FILES_CHKSUM = "file://run.sh;beginline=2;endline=2;md5=daad6f7f7a0a286391cd7773ccf79340"

FILESEXTRAPATHS:prepend := "${HSOC_APOLLO_LINUX_SRC}/tools/testing/selftests/irq/gic720ae:"

SRC_URI = "file://run.sh"

S = "${UNPACKDIR}"
PACKAGE_ARCH = "${MACHINE_ARCH}"
EXCLUDE_FROM_WORLD = "1"

do_compile[noexec] = "1"
do_install() {
    install -Dm 0755 ${S}/run.sh ${D}${libexecdir}/gic720ae-selftest/run.sh
}

FILES:${PN} += "${libexecdir}/gic720ae-selftest/run.sh"
RDEPENDS:${PN} += "kernel-module-gic720ae-test"
