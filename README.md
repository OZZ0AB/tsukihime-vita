# Tsukihime Vita

A native PS Vita homebrew port for the original Tsukihime English release. It runs ONScripter game data directly, using a VitaSDK build of ONScripter-JH.

![Tsukihime LiveArea artwork](assets/livearea/bg.png)

## Download

Download [TsukihimeVita-01.06.vpk](https://github.com/OZZ0AB/tsukihime-vita/releases/download/v1.06/TsukihimeVita-01.06.vpk) from the [latest release](https://github.com/OZZ0AB/tsukihime-vita/releases/latest). Version 1.06 adds an L-trigger text-size cycle while retaining English word wrapping, the working save fix, and custom bubble and LiveArea artwork.

The game script, archives, font, translation, and music are not included. Supply the data from your own compatible copy of the game.

## Requirements

- A PS Vita capable of running homebrew, with VitaShell available.
- The original Tsukihime game data prepared for the mirror moon English patch, version 1.2.
- Sufficient free storage for the game files and saves.

This port was tested on the project owner's Vita. Gameplay, saving, and the English word-wrap update were confirmed working; every route and scene has not been exhaustively tested. The remake and unrelated NScripter games are outside this release's tested scope.

## Installation

1. Transfer `TsukihimeVita-01.06.vpk` to the Vita and install it with VitaShell.
2. Create `ux0:data/tsukihime/game/`.
3. Copy the contents of your game's `Game` folder into that directory, using the layout below.
4. Launch the **Tsukihime** bubble.

```text
ux0:data/tsukihime/game/
  nscript.dat
  arc.nsa
  arc.sar
  arc1.nsa
  default.ttf
  CD/
    track01.ogg
    ...
    track10.ogg
```

The music tracks are optional for launching the game, but are required for its background music. Copy the files directly into `game/`; avoid an extra nested `Game/` folder. The Windows executable and DLL are unnecessary.

To upgrade, install the new VPK over the existing bubble. The title ID remains `TSUKI0001`; save files reside in the data directory.

## Controls

| Control | Action |
| --- | --- |
| Circle | Advance text or confirm a selection |
| Cross, held | Fast-forward |
| Triangle | Open the in-game menu or leave backlog |
| Square | Turn auto mode on or off |
| L | Cycle original text size and three larger sizes (v1.06) |
| R | Enable skip |
| Select | Cycle text speed |
| Start | Change the display mode: 4:3, original size, stretched |
| D-pad or left stick | Navigate selections and backlog |
| Front touchscreen | Select or advance |

These are the engine's default Vita mappings. To save, open the in-game menu, select **Create a save game (Save)**, select a slot, then choose **Yes**.

### The opening

On the first launch, the game plays an opening that takes about two to three minutes. The game script advances its text on a timer. During this scene, Triangle does not open the menu, so you cannot save. Press Circle to advance faster, or hold Cross to fast-forward. Normal controls start after the opening.

## Saves and settings

The display mode and text size are stored in `ux0:data/tsukihime/save/vita.cfg`. When the port replaces a save, it keeps the previous one as `saveN.dat.bak`.

Save slots are stored at `ux0:data/tsukihime/save/save1.dat` through `save20.dat`. Back up the whole `ux0:data/tsukihime/` directory before moving installations between memory cards.

The save and load menus use English text and ASCII digits compatible with the supplied English font. If a save timestamp and the system clock are both invalid, the slot displays January 1, 2000 at 00:00. This affects the displayed timestamp only; the system clock is not changed.

## English text formatting

Version 1.05 wraps ordinary single-byte English dialogue at spaces so words that fit on a line move intact to the next line. Scripted line breaks and page changes remain in effect. Words longer than an entire line still wrap by character. Automatic word breaks are retained in backlog and saved-page text.

Version 1.06 adds an L-trigger cycle: original, larger, large, largest, then original. The three larger dialogue sizes are approximately 12%, 24%, and 35% above the original. The bottom-margin notice confirms the selection; it takes effect on the next text page. Enlarged text uses fewer columns and rows and adds page pauses when needed. Menus, choice buttons, and backlog remain at their original size. The port keeps the selection between launches. The native build and host layout checks passed; the new size-control behavior still needs confirmation on a Vita.

## Troubleshooting

The port checks the required game files at startup. When reporting a problem, include the release version, Vita model, steps to reproduce, and the relevant log:

```text
ux0:data/tsukihime/startup.log
```

If that path cannot be opened, the fallback is `ux0:data/tsukihime-startup.log`. Logging is optional and does not prevent the game from launching.

- **A required file is missing:** check the exact directory layout and include `default.ttf` and all three archives.
- **No background music:** check the `CD/track01.ogg` through `track10.ogg` filenames.
- **Saving fails:** check free storage and read the save error in the log. A failed write displays an error instead of silently succeeding.
- **The bubble closes:** include the last log lines and any on-screen error code when opening an issue.

Do not attach game archives, scripts, translation files, or music to issues.

## Building from source

See [the build guide](docs/BUILDING.md) for the VitaSDK dependencies and build commands. The repository includes the modified runtime source needed for this port. A matching source archive is included with the binary release.

## Credits and licensing

- TYPE-MOON: the original Tsukihime game.
- mirror moon: the English translation.
- Ogapee, jh10001, wetor, and YuriSizuku: the ONScripter runtime and Vita port lineage.
- [VitaSDK](https://vitasdk.org/) and the SDL contributors: the native toolchain and multimedia libraries.

The runtime base is [YuriSizuku/psv-OnscripterJH](https://github.com/YuriSizuku/psv-OnscripterJH), pinned to commit `01955d7c1a4ecdff4245aa6e3fc08fd64625e4a9`.

Engine source files retain their original license notices. See [LICENSE](LICENSE) and [third-party notices](THIRD_PARTY.md). Game data, the English translation, music, and LiveArea artwork are not relicensed under the engine's license. This is an unofficial fan port and is not endorsed by TYPE-MOON or mirror moon.
