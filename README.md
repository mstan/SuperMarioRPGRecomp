# Super Mario RPG

Static recompilation of *Super Mario RPG: Legend of the Seven Stars* for SNES,
using the shared snesrecomp engine and recomp-ui launcher. This remains an early
preview; a complete playthrough has not been established. The main CPU keeps
the counted interpreter for code without a compiled body; SA-1 guest execution
also remains interpreted. Runtime reports identify the paths actually used.

## Play

Open `SuperMarioRPGSNESRecomp.exe`, choose the original USA ROM, and select Play.
The ROM must have SHA-256
`740646f3535bfb365ca44e70d46ab433467b142bd84010393070bd0b141af853`.
A 512-byte copier header is accepted and removed in memory. The original file
stays unchanged. The ROM and extracted assets are not included.

Controls, audio, saves, rewind and display settings use the engine launcher.
Player settings are retained in `config.ini` and `keybinds.ini` beside the build.

## Mods

Widescreen is enabled by default, with Fit to screen, 16:9, 21:9 and 32:9.
Turning it off restores the original view. Existing saved choices are respected.
The title renderer reveals map content and existing battle backdrop borders;
some actor effects remain incomplete. Menus and title presentation keep the
native view.

Coverage proof capture is an optional visible Diagnostics mod. It uses the
engine's normal-play coverage bundle service, including observed coverage,
a summary and copies of existing save files. Observed coverage alone does not
establish native execution or a completed route. Contributor coverage importers
and SMRPG renderer capture decoders remain title tools.

## Build and package

Clone recursively, then use the engine entry with Python 3, CMake, Ninja and
MinGW-w64 on Windows (or the documented Linux toolchain):

```sh
python snesrecomp/tools/build_game.py --title . --rom /path/to/smrpg.sfc --build-dir /work/build/game --cache /work/cache/snesrecomp
```

Quick is the default development profile. Generated C and `funcs.h` stay in the
build tree. The engine's `tools/package_game.py` builds the named release profile
and stages the runtime archive from clean source. See
`snesrecomp/docs/TITLE_BUILD.md` for cache, toolchain and packaging arguments.
The game repository supplies identity, cfg/symbol data, mod declarations, actor
observations and renderer hooks; it has no separate desktop host or packager.

## License

For this project's code covered by the [PolyForm Noncommercial License](LICENSE),
[PERMISSIONS.md](PERMISSIONS.md) grants standing permission for voluntary
donations, sponsorships, and advertising revenue, including support for broader
development initiatives. Payment must not buy access to the software, games
built with it, or their updates, features, or game content, including early access.

Matthew Stanley has authority from the relevant copyright holders to grant
these permissions for the project's PolyForm-covered code. Third-party
components and code explicitly licensed under other terms retain those terms.

PolyForm Noncommercial 1.0.0. See `LICENSE`. Code in this repo is original.

The *Super Mario RPG* ROM and any data extracted from it are **not** in
this repo and are not licensed for redistribution.
