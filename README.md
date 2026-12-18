# Flipper Blocks

A native Flipper Zero app project. The first milestone is a small menu prototype; command editing, DuckyScript generation, project saving, and export are future milestones.

## Build from an iPhone

1. Create a GitHub account or sign in at https://github.com.
2. Create a new repository named `FlipperBlocks`.
3. Upload the contents of this folder, preserving the `.github/workflows/build.yml` path.
4. Open the repository's **Actions** tab.
5. Select **Build Flipper Blocks**, then **Run workflow** (or wait for the automatic build after uploading).
6. Open the completed workflow run and download the `Flipper-Blocks-FAP` artifact.
7. Extract the downloaded ZIP to get the `.fap` file.
8. Transfer the `.fap` to your Flipper SD card in the appropriate apps folder, or use qFlipper/Flipper Lab where supported.

## Notes

- This workflow uses the Momentum SDK index. SDK compatibility can vary with firmware versions.
- If the build fails because the Momentum SDK index is unavailable, edit `.github/workflows/build.yml` and remove the `sdk-index-url` line to build against the official release SDK instead.
- This starter is only the first menu milestone. It does not yet create or execute BadUSB payloads.
