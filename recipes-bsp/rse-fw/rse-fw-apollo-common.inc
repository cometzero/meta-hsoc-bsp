# SPDX-License-Identifier: MIT

inherit externalsrc

EXTERNALSRC:pn-rse-fw = "${HSOC_APOLLO_RSE_FW_SRC}"
EXTERNALSRC_BUILD:pn-rse-fw = "${WORKDIR}/build"
EXTERNALSRC_SYMLINKS:pn-rse-fw = ""
MCUBOOT_PATH = "${HSOC_APOLLO_MCUBOOT_SRC}"
TFM_PLATFORM:apollo-qvp = "arm/rse/automotive_rd/apollo-qvp"
TFM_PLATFORM:apollo-fvp = "arm/rse/automotive_rd/apollo-fvp"
EXTRA_OECMAKE:append:apollo-qvp = " -DPLATFORM_HAS_BOOT_DMA=ON"

# Keep the release pins for the other seven repositories. The two
# local trees already contain their respective firmware patches.
RSE_FW_EXTERNAL_COMPONENT_SOURCE_URI := "${@' '.join( \
    uri + ';type=git-dependency' for uri in d.getVar('RSE_FW_EXTERNAL_COMPONENT_SOURCE_URI').split() \
    if bb.fetch2.URI(uri).params.get('name') != 'mcuboot')}"
MCUBOOT_PATCHES = ""

# Only patch the unpacked dependencies. No patch may target the checkout.
SRCTREECOVEREDTASKS:remove = "do_patch"
RSE_FW_EXTERNAL_SRC_BASE = "${UNPACKDIR}"
TF_PSA_CRYPTO_DRIVERS_PATCHDIR = "${UNPACKDIR}/${TF_PSA_CRYPTO_DRIVERS_SUBDIR}"
TF_PSA_CRYPTO_PATCHDIR = "${UNPACKDIR}/${TF_PSA_CRYPTO_SUBDIR}"
MLDSA_NATIVE_PATCHDIR = "${UNPACKDIR}/${MLDSA_NATIVE_SUBDIR}"
QCBOR_PATCHDIR = "${UNPACKDIR}/${QCBOR_SUBDIR}"
T_COSE_PATCHDIR = "${UNPACKDIR}/${T_COSE_SUBDIR}"

python do_patch:prepend() {
    root = os.path.realpath(d.getVar("UNPACKDIR"))
    for patch in src_patches(d):
        target = bb.fetch.decodeurl(patch)[5].get("patchdir", "")
        if not os.path.isabs(target) or not os.path.realpath(target).startswith(root + os.sep):
            bb.fatal("RSE patches must target unpacked dependencies: %s" % patch)
}

CONFIGURE_FILES = "CMakeLists.txt *.cmake Kconfig* ${MCUBOOT_PATH}/boot/bootutil/CMakeLists.txt"
python () {
    # Resolve WORKDIR only after the final recipe name is known.
    licenses = d.getVar("LIC_FILES_CHKSUM")
    licenses = licenses.replace("file://../mcuboot/", "file://" + d.getVar("MCUBOOT_PATH") + "/")
    d.setVar("LIC_FILES_CHKSUM", licenses.replace("file://../", "file://" + d.getVar("UNPACKDIR") + "/"))

    # externalsrc sets the checksum for S. MCUboot is built in the same task.
    d.appendVarFlag('do_compile', 'file-checksums', ' ${@srctree_hash_files(d, d.getVar("MCUBOOT_PATH"))}')
}
