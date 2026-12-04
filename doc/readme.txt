SnapWin 2.9 - Window snapping for Windows 3.1x, 95, 98 and Me
=============================================================

WHAT IT DOES
Drag a window and drop it:
- On the left or right edge of the screen: it fills that half.
- In a corner: it fills that quarter of the screen.
- On the top edge (away from the corners): it is maximized.
  Dropping on the left/right edge near the top or bottom, or on the
  top/bottom edge near a side, counts as a corner (the corner zone is
  1/8 of the screen).

From the keyboard (active window; configurable):
- Ctrl+Alt+Left Arrow ......... left half
- Ctrl+Alt+Right Arrow ........ right half
- Ctrl+Alt+Home ............... top-left quarter
- Ctrl+Alt+Page Up ............ top-right quarter
- Ctrl+Alt+End ................ bottom-left quarter
- Ctrl+Alt+Page Down .......... bottom-right quarter
- Ctrl+Alt+F .................. maximize
- Ctrl+Alt+R .................. restore a maximized or minimized window
- Ctrl+Alt+Down Arrow ......... minimize
  (Home, Page Up, End and Page Down form a square laid out like the
  quarters. With Num Lock off, keys 7, 9, 1 and 3 on the numeric keypad
  work too.)

Fixed-size windows (Calculator, dialog boxes) are not resized: they are
only moved to the matching side or corner.
Only windows with a maximize button can be maximized, and only windows
with a minimize button can be minimized (the Calculator, for example,
can be minimized but not maximized).
MDI windows (documents inside an application) are not touched.

REQUIREMENTS
Works on all of these, with the same files:
  Windows 3.1 (tested), Windows 3.11 and Windows for Workgroups,
  Windows 95 (tested), Windows 98 (tested) and Windows Me (tested).
On Windows 95/98/Me it works with 16-bit and 32-bit programs, and snapped
windows stay clear of the taskbar.
Not supported: Windows 3.0, Windows NT, 2000 and XP.

INSTALLING AND UPGRADING
1. Close Control Panel if it is open.
2. Run SETUP.EXE:
   - Windows 3.x: in Program Manager, File > Run > SETUP.EXE
   - Windows 95/98/Me: Start > Run > SETUP.EXE, or double-click it
3. If an earlier version is installed, choose "Yes" (Reinstall / upgrade).
   Your settings are kept, including those of the Spanish 1.x/2.x releases.

SETUP.EXE copies SNAPHOOK.DLL, SNAPWIN.EXE and SNAPCFG.CPL to the Windows
SYSTEM directory and adds SNAPWIN.EXE to the "load=" line of WIN.INI.
Any other programs on that line are kept.
SnapWin has no window and no icon, and does not appear in the Task List
(Windows 3.x) or on the taskbar (Windows 95/98/Me).

SETTINGS
Control Panel > "SnapWin" icon:
- Turn snapping by dragging on or off (halves, quarters and maximize,
  all together).
- Choose the key and modifiers (Ctrl, Alt, Shift) of each of the nine
  shortcuts, or "(none)" to disable one.
  Every shortcut must include Ctrl or Alt, and no two may be the same.
  Ctrl+Alt+key is recommended: Alt-only shortcuts can activate the
  application's menu bar.
- Choose the language: Automatic (follows the Windows language, set in
  Control Panel > International on Windows 3.x, or Regional Settings on
  Windows 95/98/Me), English or Español.
Changes take effect immediately (the language, the next time the applet
is opened). They are stored in WINDOWS\SNAPWIN.INI.

LANGUAGE
SnapWin speaks English and Spanish. It uses Spanish when Windows is set
to Spanish, and English otherwise. LEEME.TXT is this file in Spanish.

UNINSTALLING
Run SETUP.EXE again and choose "No" (Uninstall). SNAPWIN.INI is kept.
To stop SnapWin temporarily, run SNAPWIN.EXE /QUIT (File > Run on
Windows 3.x, Start > Run on Windows 95/98/Me).

FILES
SNAPHOOK.DLL  System hooks (keyboard and window messages)
SNAPWIN.EXE   Invisible resident program that moves the windows
SNAPCFG.CPL   Control Panel applet
SETUP.EXE     Installer / uninstaller
README.TXT    This file
LEEME.TXT     This file in Spanish
LICENSE.TXT   License (MIT)

Source code, history and updates:
https://github.com/siciliajuan/snapwin

AUTHOR AND LICENSE
Copyright (c) 2026 Juan Sicilia

SnapWin is free software, released under the MIT License: you may use,
copy, modify and share it freely, including modified versions, as long
as this copyright notice and the license are kept.

THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND.
The full license text is in LICENSE.TXT.
