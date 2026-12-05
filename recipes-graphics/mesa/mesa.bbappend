# The QBox host renderer needs EGL, GBM and a software Gallium driver.
DISTRO_FEATURES:append:class-native = " opengl"
PACKAGECONFIG:class-native = "opengl egl gbm gallium"
PACKAGECONFIG:remove:class-native = "amd gallium-llvm intel libclc nouveau svga"
