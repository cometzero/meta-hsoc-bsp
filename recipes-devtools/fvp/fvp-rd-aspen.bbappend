# SPDX-License-Identifier: MIT

# Native recipes clear MACHINEOVERRIDES. Only Apollo FVP Cfg2 uses this installer.
APOLLO_FVP_DOWNLOAD = "0"
APOLLO_FVP_DOWNLOAD:class-native:native-cfg2:x86-64 = "${@'1' if d.getVar('MACHINE') == 'apollo-fvp' else '0'}"
APOLLO_FVP_PACKAGE = "${MODEL_CODE}_${@d.getVar('PV').replace('+', '_')}_Linux_x86"
APOLLO_FVP_URL = "https://developer.arm.com/-/cdn-downloads/permalink/FVPs-Automotive/Arm-Zena-CSS-FVP/${APOLLO_FVP_PACKAGE}.tar.gz"
LICENSE_FLAGS = "${@'Arm-FVP-EULA' if d.getVar('APOLLO_FVP_DOWNLOAD') == '1' else ''}"

python () {
    if d.getVar("APOLLO_FVP_DOWNLOAD") != "1":
        return

    d.setVar("SRC_URI", "${APOLLO_FVP_URL}")
    d.setVarFlag("SRC_URI", "sha256sum", "2c588c5572240869ee9b2e5748e942aceb00d9ac83864e19374de497462347c2")
    d.setVar("FVP_UNPACK_DIR", "model")
    d.setVar("FVP_BINARY:native-cfg2", "${FVP_INSTALL_DIR}/bin/${MODEL_CODE}")

    # Validate the extracted model with Arm's original checks before patching.
    bb.build.deltask("do_check_fvp", d)
    d.prependVarFlag("do_unpack", "postfuncs", "apollo_install_fvp_model ")
    bb.build.addtask("do_check_fvp", "do_patch", "do_unpack", d)
    d.delVarFlag("do_check_fvp", "nostamp")
}

apollo_install_fvp_model() {
    sh "${UNPACKDIR}/${APOLLO_FVP_PACKAGE}.sh" \
        --no-interactive --i-agree-to-the-contained-eula \
        --destination "${FVP_INSTALL_DIR}"
}
