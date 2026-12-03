#!/usr/bin/env bash
set -euo pipefail

REPO_URL="https://github.com/aaryansh-gupta67/TheLostCity-CrossPlatform.git"
INSTALL_DIR="${HOME}/TheLostCity-CrossPlatform"
BUILD_DIR="${INSTALL_DIR}/out/build/linux-x64"

echo "THE LOST CITY - Ubuntu 24.04 setup"
echo "This currently builds the shared C++ core and tests, not the playable 3D game."

sudo apt-get update
sudo apt-get install -y git build-essential cmake ninja-build

if [ -d "${INSTALL_DIR}/.git" ]; then
  echo "Updating existing checkout..."
  git -C "${INSTALL_DIR}" pull --ff-only
else
  echo "Cloning THE LOST CITY source..."
  git clone "${REPO_URL}" "${INSTALL_DIR}"
fi

cd "${INSTALL_DIR}"
cmake --preset linux-x64
cmake --build --preset linux-x64-release --parallel
ctest --preset linux-x64-release

echo
echo "Build and core tests completed successfully."
echo "Note: this repository does not yet contain the complete playable 3D game."
