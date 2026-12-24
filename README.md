# AI Decorator — Geode starter (v0.1.0)

This is the first source-code scaffold for the Geometry Dash AI Decorator.

## Confirmed product scope
- PC + Android target through Geode.
- Visual decoration only: never create or alter gameplay.
- Gemini is the default provider; provider selection will be user-controlled.
- Detail presets: Basic, Medium, High, Ultra, Custom; adaptive generation mode.
- JSON is the boundary between the AI and the mod.
- Preview/accept workflow and full-level or selected-area decoration are planned.

## Current implementation
- Geode C++ project structure.
- Startup logging.
- A small, dependency-free first-pass validator for decoration plans.
- Example JSON plan.

## Not implemented yet
The AI network client, settings screen, level reader/export importer, editor UI,
preview renderer, and safe object insertion adapter are not implemented in this
starter. Those pieces depend on the exact Geometry Dash and Geode SDK versions
and need testing against a real game installation. This ZIP is source code, not
a compiled `.geode` mod.

## Build prerequisites
Target game version: **Geometry Dash 2.2091**. Use **Geode v6.0.0 or newer**; Geode v6.0.0 is the first stable release that explicitly supports 2.2091. On Android, use the Geode Android launcher **v1.9.1 or newer** (v1.9.1 corresponds to Geode v6.0.0). Check the official release pages before building/installing:
- Geode: https://github.com/geode-sdk/geode/releases
- Android launcher: https://github.com/geode-sdk/android-launcher/releases

Install the Geode SDK/CLI and the C++ toolchain required by the official docs:
https://docs.geode-sdk.org/

Then, from this project directory, run:
```sh
geode build
```

Android builds require the Android SDK/NDK and matching Geode v6 Android
binaries. The launcher version and mod loader must match the 2.2091-compatible
Geode release.

## Security
Do not hard-code a Gemini API key in the distributed mod. The production
network layer should use a user-supplied key stored using platform-secure
storage, or a backend proxy. Never ship a shared private key in the binary.

## Next milestone
Implement the editor entry point and settings UI, then connect the JSON plan
to a preview-only scene. Object insertion must remain disabled until the
preview is accepted and all object IDs/triggers are validated.


## Android-first checkpoint (v0.1.2)
The project now records the initial decorator configuration model:
- Gemini default provider (provider is intended to be user-switchable).
- Glow default style.
- Adaptive generation mode.
- Basic / Medium / High / Ultra / Custom detail levels.
- Preview-before-apply enabled by default.
- Whole-level vs selected-area scope setting.

This checkpoint still does not contain the in-game settings popup, Gemini API
transport, level parser, preview scene, or object insertion. These must be
implemented and tested against the exact Geode SDK and Android build toolchain;
do not treat this source archive as an installable `.geode` package.


## Android prototype v0.1.3
- Adds a main-menu `AI Decorator` button and a prototype information popup.
- Adds a GitHub Actions workflow at `.github/workflows/android.yml` that builds
  the Android64 `.geode` artifact on GitHub-hosted runners.
- This is an entry-point smoke-test, not the finished editor interface.
  Gemini requests, prompt input, style/detail selectors, level analysis,
  preview rendering and object insertion are not implemented yet.

### Build from an Android phone
You do not need to compile C++ locally on the phone. Upload this project to a
GitHub repository, then open its **Actions** tab in your mobile browser and run
`Build AI Decorator (Android)`. Download the `AI-Decorator-Android64` artifact
from the completed workflow. The workflow uses Geode's official build action:
https://github.com/geode-sdk/build-geode-mod


## Build fix v0.1.4
The previous CMake file did not add the Geode SDK as a CMake subdirectory
before calling `setup_geode_mod`. The corrected file now loads the SDK's
CMake functions first, following the official Geode example-mod template.
