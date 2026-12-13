#
# SPDX-License-Identifier: MIT
#

inherit externalsrc

EXTERNALSRC:pn-optee-os = "${HSOC_APOLLO_OPTEE_OS_SRC}"
EXTERNALSRC_BUILD:pn-optee-os = "${WORKDIR}/build"
EXTERNALSRC_SYMLINKS:pn-optee-os = ""

OPTEEMACHINE:apollo-fvp = "automotive_rd-apollo_fvp"
OPTEEMACHINE:apollo-qvp = "automotive_rd-apollo_qvp"
EXTRA_OEMAKE:append:apollo-qvp = " CFG_TEE_CORE_NB_CORE=${PC_CPUS_COUNT}"
