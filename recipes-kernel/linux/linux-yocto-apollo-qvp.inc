#
# SPDX-License-Identifier: MIT
#

KMACHINE:pn-linux-yocto:apollo-qvp = "apollo-qvp"
KMACHINE:pn-linux-yocto-rt:apollo-qvp = "apollo-qvp"
KBUILD_DEFCONFIG:pn-linux-yocto:apollo-qvp = "${APOLLO_QVP_KERNEL_DEFCONFIG}"
KBUILD_DEFCONFIG:pn-linux-yocto-rt:apollo-qvp = "${APOLLO_QVP_KERNEL_DEFCONFIG}"
# apollo_qvp_defconfig is maintained by savedefconfig, so unspecified
# symbols must resolve to their Kconfig defaults instead of being forced off.
KCONFIG_MODE:pn-linux-yocto:apollo-qvp = "alldefconfig"
KCONFIG_MODE:pn-linux-yocto-rt:apollo-qvp = "alldefconfig"
KERNEL_DEVICETREE:apollo-qvp = "hsoc/${APOLLO_QVP_DTB}"

# BTF enables AutoSD systemd's BPF LSM programs. linux-yocto.inc stages
# pahole-native before configuration and permits pahole only in this mode.
KERNEL_DEBUG:apollo-qvp = "True"

APOLLO_QVP_KERNEL_FEATURES_REMOVE = "${APOLLO_KERNEL_FEATURES_REMOVE}"
APOLLO_QVP_KERNEL_DEFCONFIG ?= "apollo_qvp_defconfig"
APOLLO_QVP_KERNEL_DEFCONFIG_PATH ?= "${S}/arch/${ARCH}/configs/${APOLLO_QVP_KERNEL_DEFCONFIG}"

APOLLO_KERNEL_DEFCONFIG = "${APOLLO_QVP_KERNEL_DEFCONFIG}"
APOLLO_KERNEL_DEFCONFIG_PATH = "${APOLLO_QVP_KERNEL_DEFCONFIG_PATH}"

# CL1 clears 384 KiB of shared SRAM over the simulated SI bridge before ACK.
# Allow for the bridge transfer and CL1 scheduling at the 125 MHz AP rate.
KERNEL_MODULE_PROBECONF:append:apollo-qvp = " arm_si_rproc"
module_conf_arm_si_rproc:apollo-qvp = "options arm_si_rproc timeout=30000"
# Allow a full QVP polling interval for the per-CPU SMC worker to run.
KERNEL_MODULE_PROBECONF:append:apollo-qvp = " pfdi_misc"
module_conf_pfdi_misc:apollo-qvp = "options pfdi_misc pfdi_wait_timeout_ms=3000"

require linux-yocto-apollo-common.inc
