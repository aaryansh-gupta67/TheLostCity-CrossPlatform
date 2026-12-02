# THE LOST CITY — macOS build

This repository is configured to build a macOS app bundle and package it as a DMG with GitHub Actions.

## Important

The workflow expects the real game source and its top-level `CMakeLists.txt` to be present in the repository. The repository was empty when this setup was added, so this commit adds the packaging workflow and app metadata only; it does not contain the game source or produce a DMG by itself.

## Build

1. Upload the actual cross-platform game source, including the top-level `CMakeLists.txt`, `SwiftBridge/` (if used by the project), and required assets.
2. Confirm that CMake defines an executable target named `TheLostCity`.
3. Open **Actions → macOS DMG → Run workflow**, or push a commit to `main`.
4. When the workflow succeeds, open its run and download the artifact named `TheLostCity-95.5.6-macOS-DMG`.

The app is currently unsigned and not notarized. It is intended for local testing, not direct public distribution.
