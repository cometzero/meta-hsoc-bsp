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

require recipes-security/trusted-services/apollo-ras-uuid.inc

DEPENDS:append = "${@bb.utils.contains('MACHINE_FEATURES', 'ts-ras-inject-bridge', ' ts-sp-ras-inject-bridge', '', d)}"

# Preserve the v2.3 SP load order, with the RAS bridge before SMM Gateway.
python () {
    if 'ts-ras-inject-bridge' not in d.getVar('MACHINE_FEATURES').split():
        return

    paths = (d.getVar('SP_PATHS') or '').split()
    gateway = d.expand('${TS_BIN}/${SMM_GATEWAY_UUID}${SP_EXT}')
    bridge = d.expand('${TS_BIN}/${RAS_BRIDGE_UUID}${SP_EXT}')
    paths.insert(paths.index(gateway) if gateway in paths else len(paths), bridge)
    d.setVar('SP_PATHS', ' '.join(paths))
}
