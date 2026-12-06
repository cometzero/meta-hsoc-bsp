#
# SPDX-License-Identifier: MIT
#

APOLLO_FIRMWARE_MACHINE = "apollo-qvp"

require firmware-apollo-common.inc

# The reference genimage config emits a blank OTP for firmware provisioning.
APOLLO_QVP_RSE_PROVISIONING_DEPENDS = "rse-fw:do_deploy"
APOLLO_QVP_RSE_PROVISIONING_DEPENDS:apollo-xen = ""
do_deploy[depends] += "${APOLLO_QVP_RSE_PROVISIONING_DEPENDS}"

# The Xen profile consumes an OTP provisioned for its bl1_main and keys.
APOLLO_QVP_RSE_OTP_IMAGE = "${RSE_FIRMWARE_DIR}/rse-otp-image.img"
APOLLO_QVP_RSE_OTP_IMAGE_SIZE ?= "0x10000"

do_genimage:append:apollo-xen() {
    otp="${APOLLO_QVP_RSE_OTP_IMAGE}"
    if [ ! -f "$otp" ]; then
        bbfatal "rse-fw must stage a provisioned Apollo QVP OTP matching bl1_main at $otp"
    fi
    expected="${@str(int(d.getVar('APOLLO_QVP_RSE_OTP_IMAGE_SIZE'), 0))}"
    actual=$(stat -c '%s' "$otp")
    if [ "$actual" -ne "$expected" ]; then
        bbfatal "QVP OTP is $actual bytes, expected $expected: $otp"
    fi
    install -m 0644 "$otp" "${B}/rse-otp-image.img"
}
