import pathlib

import aiocapi

# Implemented as a workaround that drops needing aiocapi as a build dependency.
# Run this script when the internet C-API Capsule's version number changes.

LIBRARY_PATH = pathlib.Path(__file__).parent.parent / "aiofastnet"

if __name__ == "__main__":
    aiocapi.copy_headers(LIBRARY_PATH, "_aiocapi.pxd")
