#!/usr/bin/env python

Import("env")

# Platform specific configurations
def after_build(source, target, env):
    print("Build complete!")
    print("To upload, use: pio run -t upload -e lilygo-t-dongle-s3")

env.AddPostAction("$BUILD_DIR/firmware.bin", after_build)
