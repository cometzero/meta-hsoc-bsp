#
# SPDX-License-Identifier: MIT
#

FILESEXTRAPATHS:prepend := "${THISDIR}/files:"

SRC_URI:append:apollo-qvp = " file://pfdi-tx-irq file://0001-veth-restore-resource-table-on-reattach.patch;apply=no"

# Keep the release-pinned modules and application when externalsrc supplies Zephyr.
SRC_URI_ZEPHYR_CMSIS:append = ";type=git-dependency"
SRC_URI_ZEPHYR_CMSIS_6:append = ";type=git-dependency"
SRC_URI_ZEPHYR_FATFS:append = ";type=git-dependency"
SRC_URI_ZEPHYR_LIBMETAL:append = ";type=git-dependency"
SRC_URI_ZEPHYR_OPEN_AMP:append = ";type=git-dependency"
SRC_URI_CAM:append = ";type=git-dependency"

ZEPHYR_DEMOS_CL1_APOLLO_MODULE_SUFFIXES = "\
    modules/hal/cmsis \
    modules/hal/cmsis_6 \
    modules/fs/fatfs \
    modules/hal/libmetal \
    modules/lib/open-amp \
"

inherit externalsrc

# The local Zephyr tree already contains the release kernel patches.
EXTERNALSRC:pn-zephyr-demos-cl1 = "${HSOC_APOLLO_ZEPHYRPROJECT_SRC}"
EXTERNALSRC_BUILD:pn-zephyr-demos-cl1 = "${WORKDIR}/build"
EXTERNALSRC_SYMLINKS:pn-zephyr-demos-cl1 = ""

APOLLO_SAFETY_ISLAND_MODULE = "${ZEPHYR_SAFETY_ISLAND_MODULE}"
APOLLO_SAFETY_ISLAND_MODULE:apollo-qvp = "${WORKDIR}/apollo-safety-island"
# Apollo launchers consume the unversioned firmware and ELF links.
ZEPHYR_IMAGE_LINK_NAME = "${PN}"
ZEPHYR_SRC_DIR:pn-zephyr-demos-cl1 = "${UNPACKDIR}/${BP}/modules/lib/critical-app-monitoring"
OVERLAY_CAM = "${HSOC_APOLLO_ZEPHYR_HSOC_MODULE}/overlays/cam/${ZEPHYR_BOARD}"
OVERLAY_GPTP = "${HSOC_APOLLO_ZEPHYR_HSOC_MODULE}/overlays/gptp/${ZEPHYR_BOARD}"
HSOC_APOLLO_ZEPHYR_HSOC_MODULE = "${HSOC_APOLLO_ZEPHYR_HSOC_SRC}"
PFDI_TX_IRQ_MODULE = "${UNPACKDIR}/pfdi-tx-irq"

ZEPHYR_MODULES:append = "${HSOC_APOLLO_ZEPHYR_HSOC_MODULE}\;"
ZEPHYR_MODULES:append:apollo-qvp = "${PFDI_TX_IRQ_MODULE}\;"

python () {
    import os

    source_root = d.getVar("S")
    unpack_root = os.path.join(d.getVar("UNPACKDIR"), d.getVar("P"))
    safety_island = d.getVar("APOLLO_SAFETY_ISLAND_MODULE")
    hsoc_module = d.getVar("HSOC_APOLLO_ZEPHYR_HSOC_MODULE")
    pfdi_tx_irq_module = d.getVar("PFDI_TX_IRQ_MODULE")
    module_separator = r"\;"
    required_suffixes = tuple(
        os.path.join(unpack_root, suffix)
        for suffix in (d.getVar("ZEPHYR_DEMOS_CL1_APOLLO_MODULE_SUFFIXES") or "").split()
    )
    required_modules = required_suffixes + (
        safety_island,
        hsoc_module,
        pfdi_tx_irq_module,
    )
    modules = d.getVar("ZEPHYR_MODULES") or ""
    modules = modules.replace(f"{source_root}/", f"{unpack_root}/")
    modules = modules.replace(os.path.join(unpack_root, "safety_island"), safety_island)
    modules = modules.replace(d.getVar("ZEPHYR_SAFETY_ISLAND_MODULE"), safety_island)
    if hsoc_module:
        modules = f"{modules}{module_separator}{hsoc_module}"

    filtered_modules = []
    seen_modules = set()
    for module in modules.split(module_separator):
        module = module.strip()
        if not module:
            continue
        if module in required_modules and module not in seen_modules:
            filtered_modules.append(module)
            seen_modules.add(module)

    d.setVar("ZEPHYR_MODULES", module_separator.join(filtered_modules) + module_separator)
}

# Apply the QVP HIPC change to a private copy of the release module.
python do_prepare_apollo_hipc() {
    import os
    import shutil
    import subprocess

    if "apollo-qvp" not in (d.getVar("MACHINEOVERRIDES") or "").split(":"):
        return
    destination = d.getVar("APOLLO_SAFETY_ISLAND_MODULE")
    expected = os.path.join(d.getVar("WORKDIR"), "apollo-safety-island")
    if destination != expected:
        bb.fatal("Unexpected generated safety-island module path")
    if os.path.exists(destination):
        shutil.rmtree(destination)
    shutil.copytree(d.getVar("ZEPHYR_SAFETY_ISLAND_MODULE"), destination,
                    ignore=shutil.ignore_patterns(".git"))
    subprocess.run(["patch", "--batch", "--forward", "-p1", "-i",
                    os.path.join(d.getVar("UNPACKDIR"),
                                 "0001-veth-restore-resource-table-on-reattach.patch")],
                   cwd=destination, check=True)
}
addtask prepare_apollo_hipc after do_unpack before do_configure

python () {
    checksums = " ${ZEPHYR_SAFETY_ISLAND_MODULE}:True ${HSOC_APOLLO_ZEPHYR_HSOC_SRC}:True"
    if d.getVar("EXTERNALSRC"):
        checksums += " ${HSOC_APOLLO_ZEPHYR_SRC}:True"
    d.appendVarFlag("do_configure", "file-checksums", checksums)
    d.appendVarFlag("do_compile", "file-checksums", checksums)
    d.appendVarFlag("do_prepare_apollo_hipc", "file-checksums", checksums)
}
