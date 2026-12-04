# Changelog

## 2.9

- Fixed: on Windows 95/98/Me, windows snapped to a half or a quarter went
  under the taskbar. They now fit the work area, wherever the taskbar is.
  On Windows 3.1 nothing changes.
- Windows 95 and Me are now listed as supported (tested), alongside
  3.1, 3.11/WfW and 98. A compatibility table opens the README, and the
  readmes give the Windows 95/98/Me equivalents of every instruction.
- The installer prompt and the version information now name every
  supported Windows, not only 3.1x.
- Corrected the 2.8 documentation, which wrongly said snapped windows
  stayed clear of the taskbar on Windows 98.

## 2.8

- Windows 98 is now listed as supported: tested with 16-bit and 32-bit
  programs, the taskbar and the Control Panel applet.
- Applet: the copyright line now reads "Copyright (c) 2026 Juan Sicilia -
  MIT" in both languages; the longer text was cut off on Windows 98.
- The documentation screenshot of the applet now comes from Windows 98.

## 2.7

- Applet fixed for 640x480: on real Windows 3.1 its lower part, including
  the OK and Cancel buttons, was off screen. It is now 200 dialog units
  tall (was 260).
- A single "snap when dragging" checkbox replaces the three separate ones
  (halves, quarters, maximize). It shows checked if any of the three was
  on, and OK applies its state to all three.
- The status line ("SnapWin is running") was removed from the applet.

## 2.6

- The project URL (https://github.com/siciliajuan/snapwin) replaces a
  placeholder in the readmes, the `README.md` links and the version
  information of every binary.
- Documentation corrections: windows can be maximized or minimized only if
  they have that button (the Calculator can be minimized), the build is
  documented as tested with Open Watcom 2.0 on Linux, and other details.
- Repository: `.gitattributes` and `.gitignore` added; the Windows-1252
  files are stored as UTF-8 so they display correctly on GitHub.
- Fixed: the version information embedded in the binaries was corrupt
  since 2.2 (an Open Watcom resource compiler bug), so Windows' `VER.DLL`
  could read only the first field. All fields now read correctly; the new
  `tests/vercheck.py` checks them.
- No changes in how SnapWin works.

## 2.5

- Ctrl+Alt+F now only maximizes (in 2.4 it also restored a maximized
  window).
- New shortcuts: Ctrl+Alt+R restores a maximized or minimized window, and
  Ctrl+Alt+Down Arrow minimizes. Restore does nothing on a window that is
  already restored.
- Applet: nine shortcut rows, in a more compact layout that still fits
  a 640x480 screen.

## 2.4

- Maximize: drop a window on the top edge of the screen (away from the
  corners, which still give the top quarters), or press Ctrl+Alt+F. The
  shortcut restores a window that is already maximized.
- The applet has a new option to turn top-edge maximizing on or off, and
  a seventh shortcut row.
- Only windows with a maximize button are maximized.

## 2.3

- Internationalisation: the user interface is available in English
  (default) and Spanish. The language follows the Windows setting
  (Control Panel > International) and can be chosen in the applet.
- Spanish readme (`LEEME.TXT`) alongside `README.TXT`.
- All user-visible text moved to one resource file per language
  (`src/lang/`); adding a language needs no C code changes beyond
  registering it in `lang.h`.
- New `langtest.exe` checks every translation for missing and truncated
  strings.
- The project URL replaces the author's email address.

## 2.2

- Everything translated to English: user interface, installer, end-user
  readme, source comments and identifiers.
- Installer renamed from `INSTALAR.EXE` to `SETUP.EXE`.
- `SNAPWIN.EXE /QUIT` replaces `/SALIR`.
- `SNAPWIN.INI` uses English key names. Settings from earlier releases are
  read automatically and converted when next saved.
- Hidden window class renamed to `SnapWinHidden`. Setup also stops
  instances of earlier releases.
- Setup now waits until the running instance has really exited (and
  `SNAPHOOK.DLL` is unloaded) before overwriting or deleting files.
- New `makefile` for Open Watcom `wmake`, written to be portable across
  the hosts Open Watcom runs on (tested on Linux), replaces the Linux-only
  build script.
- Developer documentation (`README.md`) and test programs.
- Released as free software under the MIT License. Every binary carries
  version, author and license information (`VERSIONINFO`); the applet and
  Setup show the copyright notice.

## 2.1

- Applet: removed the line separating the half-screen shortcuts from the
  quarter-screen ones.

## 2.0

- Quarters: drop a window in a corner, or use four new shortcuts
  (Ctrl+Alt+Home / Page Up / End / Page Down by default).
- Applet shows six shortcuts, and snapping to halves and to quarters can be
  turned on or off separately.
- More robust end-of-drag detection with full-window drag.

## 1.1

- The applet is now `SNAPCFG.CPL`. In 1.0 it was `SNAPWIN.CPL` and, with
  SnapWin running, Windows mistook it for `SNAPWIN.EXE` (same module name),
  so its icon did not appear in Control Panel. Setup deletes the old file.

## 1.0

- First release: snap to the left or right half by dragging to an edge or
  with Ctrl+Alt+Left / Right Arrow; Control Panel applet; installer.
