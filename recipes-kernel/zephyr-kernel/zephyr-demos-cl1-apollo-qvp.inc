#
# SPDX-License-Identifier: MIT
#

ZEPHYR_BOARD = "apollo_qvp_safety_island_c1"

# Keep the QBox timing override after the board configuration.
EXTRA_OECMAKE:append = " -DCONFIG_PFDI_MGMT_PERIOD_MS=${PFDI_SI_CL1_PERIOD_MS}"

require zephyr-demos-cl1-apollo-common.inc

APOLLO_CAM_PATCHES = "0001-cam-use-Zephyr-logger-for-deferred-console-output.patch \
                      0002-cam-run-stream-timeouts-in-thread-context.patch"
APOLLO_CAM_PATCHES:apollo-xen = ""
SRC_URI += "${@' '.join('file://' + p + ';apply=no' for p in d.getVar('APOLLO_CAM_PATCHES').split())}"

# externalsrc skips do_patch. CAM is unpacked privately for this recipe.
do_unpack[postfuncs] += "apollo_patch_cam"
apollo_patch_cam() {
    for cam_patch in ${APOLLO_CAM_PATCHES}; do
        patch -d "${ZEPHYR_SRC_DIR}" --batch --fuzz=0 -p1 < "${UNPACKDIR}/$cam_patch"
    done
}

# The base zephyr-demos-cl1.bb appends feature overlays; QVP uses board defaults plus gPTP and CAM.
EXTRA_OECMAKE:remove = "\
    -DDTC_OVERLAY_FILE='${OVERLAY_HIPC}.overlay${PFDI_AGENT_DTC_OVERLAY};${OVERLAY_CAM}.overlay' \
    -DOVERLAY_CONFIG='${OVERLAY_HIPC}.conf;${OVERLAY_ZPERF}.conf;${OVERLAY_GPTP}.conf;${OVERLAY_PFDI}.conf${PFDI_AGENT_CONF_OVERLAY};${OVERLAY_CAM}.conf' \
"
EXTRA_OECMAKE:append = " \
    -DDTC_OVERLAY_FILE='${OVERLAY_CAM}.overlay' \
    -DOVERLAY_CONFIG='${OVERLAY_GPTP}.conf;${OVERLAY_CAM}.conf' \
"
