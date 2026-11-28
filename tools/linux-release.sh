# Title metadata and payload requirements for the engine release driver.
APP_NAME="SuperMarioRPG"
RELEASE_SLUG="SuperMarioRPGSNESRecomp"        # matches the windows zip prefix
CMAKE_TARGET="SuperMarioRPGSNESRecomp"
ROM_EXTS="sfc smc"
EXTRA_ARGS=""
REGEN_CMD="bash tools/regen.sh --no-tests"
PREBUILD_CMD=""
POSTBUILD_CMD=""
BOXART="recomp/launcher/boxart.tga"          # AppImage icon source (optional)
EXTRA_PAYLOAD=(LICENSE README.md)            # repo-relative files -> usr/bin/
# Release-owned mod catalog: these manifests must be staged beside the ELF so
# the AppImage can seed/refresh them beside the user's AppImage at launch.
REQUIRED_MOD_MANIFESTS=(
  "preloaded/packages/super-mario-rpg.diagnostics.coverage-proof/1.0.0/manifest.toml"
  "preloaded/packages/super-mario-rpg.enhancement.widescreen/1.0.0/manifest.toml"
)
PROD_CMAKE_FLAGS=( -DSNESRECOMP_ENABLE_TRACE=OFF )
DEBUG_CMAKE_FLAGS=( -DSNESRECOMP_ENABLE_TRACE=ON )

MOD_CATALOG_DIRS=(.)
MOD_CATALOG_DIRS=(preloaded/packages)
