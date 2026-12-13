# SPDX-License-Identifier: MIT

# Keep meta-arm's other fetches (including dtc on main) unchanged.
SRCBRANCH ?= "main"
TS_MAIN_URI = "git://git.trustedfirmware.org/TS/trusted-services.git;protocol=https;branch=main;name=trusted-services;destsuffix=ts;"
TS_BRANCH_URI = "${@d.getVar('TS_MAIN_URI').replace('branch=main;', 'branch=${SRCBRANCH};')}"
SRC_URI:remove = "${@oe.utils.conditional('SRCBRANCH', 'main', '', '${TS_MAIN_URI}', d)}"
SRC_URI:prepend = "${@oe.utils.conditional('SRCBRANCH', 'main', '', '${TS_BRANCH_URI} ', d)}"
