# The library NimBLE-Arduino does not build for a chip without Bluetooth. PlatformIO runs this
# script before the build and leaves the library out for these chips. The sketch still builds,
# and prints that the chip has no Bluetooth.
Import("env")

if env.BoardConfig().get("build.mcu") == "esp32s2":
    env.GetProjectConfig().set("env:" + env["PIOENV"], "lib_ignore", ["NimBLE-Arduino"])
