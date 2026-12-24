# Changelog

## 1.08 - unreleased

- Add three display modes: 4:3 fit (default), original 640x480, and stretched. START changes the mode.
- Keep the display mode and the text size between launches, in `save/vita.cfg`.
- Let Circle and touch advance the opening, which the game script plays on a timer.
- Make Square turn auto mode on and off. Other buttons turn it off and also do their normal job.
- Fix touch input with SDL2 2.30.11 and later, where the front panel has a different ID.
- Write saves to a temporary file first, and keep the previous save as `.bak`.
- Ignore the L2, R2, L3 and R3 buttons of PS TV controllers.
- Build the VPK with GitHub Actions.

## 1.07 - 2026-12-08

- Initialize SDL_mixer's OGG, MP3, FLAC, and Opus loaders explicitly on Vita.
- Make CD-track playback use the command's loop flag and always use loose Vita track files.
- Fall back from streamed music to chunk playback when a Vita decoder cannot stream a track.
- Report missing or unsupported sound files in the startup log.

## 1.06 - 2026-10-27

- Repurposed the Vita L trigger to cycle original text size and three larger dialogue sizes (17, 19, 21, and 23 script pixels).
- Apply size changes at the next text page and show the selected size in the bottom margin.
- Adjust line width and page height for enlarged text, adding input pauses before a page would overflow.
- Keep choice buttons and mixed-size backlog pages at the original size.
- Keep the selected size for the current app session; launching the app starts at the original size.

## 1.05 - 2026-10-27

- Wrap single-byte English dialogue at spaces so words that fit on a line are not split at the right edge.
- Preserve scripted line breaks, click waits, page changes, and indentation; keep character wrapping for words longer than a full line.
- Record automatic word breaks for consistent backlog and saved-page redraw.
- English word wrapping was confirmed working on a Vita.

## 1.04 - 2026-10-26

- Added the selected bubble icon, LiveArea background, and launch-panel artwork at the required Vita dimensions.
- Included the working save-menu and timestamp fixes from 1.03.
- Prepared installation instructions, build documentation, and source release materials.

## 1.03 - 2026-10-26

- Replaced unsupported Japanese save-menu glyphs with ASCII labels and confirmation buttons.
- Added a valid display timestamp fallback when file and clock timestamps are unusable.
- Checked save writes, flushes, and closes, and displayed a message on failure.
- Saving and gameplay were confirmed working on a Vita.

## 1.02 - 2026-10-26

- Corrected the executable's filesystem identity for external game-data access.
- Made startup logging optional and added a fallback log location.

## 1.01 - 2026-10-26

- Enabled single-byte English string support.
- Fixed mixed SAR/NSA archive loading and added startup diagnostics.

## 1.00 - 2026-10-26

- Initial native Vita build based on ONScripter-JH.
