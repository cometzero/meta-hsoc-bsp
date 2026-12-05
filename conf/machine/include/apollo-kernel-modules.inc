# SPDX-License-Identifier: MIT

# Apollo's kernel owns these module packages. arm-ffa-user also ships a
# userspace header, which the BSP installs from the matching kernel source.
BBMASK += "/meta-arm-auto-solutions/recipes-kernel/[^/]+/(arm-si-rproc-mod|rpmsg-net-mod|pfdi-misc-mod)\.bb$"
BBMASK += "/meta-arm/recipes-kernel/arm-ffa-user/arm-ffa-user_[^/]+\.bb$"
