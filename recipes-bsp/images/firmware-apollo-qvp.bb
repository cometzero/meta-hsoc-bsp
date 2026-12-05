#
# SPDX-License-Identifier: MIT
#

APOLLO_FIRMWARE_MACHINE = "apollo-qvp"

require firmware-apollo-common.inc

# The QVP OTP must come from the same RSE build as bl1_main and its keys.
APOLLO_QVP_RSE_OTP_IMAGE = "${RSE_FIRMWARE_DIR}/rse-otp-image.img"
APOLLO_QVP_RSE_OTP_IMAGE_SIZE ?= "0x10000"

do_genimage:append() {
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
