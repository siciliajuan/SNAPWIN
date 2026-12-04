/*
 * SNAPWIN.C - SnapWin's resident program (no user interface).
 *
 * Started automatically from the "load=" line of WIN.INI. It creates a
 * hidden window, installs the hooks in SNAPHOOK.DLL and moves windows when
 * the DLL asks it to.
 *
 *   SNAPWIN.EXE          start (does nothing if it is already running)
 *   SNAPWIN.EXE /QUIT    stop the running instance
 *
 * Copyright (c) 2026 Juan Sicilia
 * SPDX-License-Identifier: MIT
 */
#include <string.h>
#include "snapwin.h"

LRESULT __export FAR PASCAL SnapWndProc(HWND, UINT, WPARAM, LPARAM);

/*
 * Moves the window to the requested position (SNAP_*).
 * Resizable window -> half or quarter of the snap area (see GetSnapArea).
 * Fixed-size window (dialogs, Calculator...) -> only pushed to that side/corner.
 * SNAP_MAXIMIZE / SNAP_MINIMIZE -> only windows with a maximize / minimize
 * button. SNAP_RESTORE -> only maximized or minimized windows.
 */
/* Windows 95 and later: SystemParametersInfo action that returns the work
   area (the screen minus the taskbar). Not in the Win16 headers. */
#ifndef SPI_GETWORKAREA
#define SPI_GETWORKAREA 48
#endif

/*
 * The area windows are snapped into: the work area on Windows 95/98/Me, so
 * snapped windows do not go under the taskbar (wherever it is), or the
 * whole screen on Windows 3.1, which has no taskbar and does not know
 * SPI_GETWORKAREA. The answer is only trusted if it is a sensible
 * rectangle inside the screen.
 */
static void GetSnapArea(RECT FAR *ra)
{
    int  cx = GetSystemMetrics(SM_CXSCREEN);
    int  cy = GetSystemMetrics(SM_CYSCREEN);
    RECT wa;

    SetRect(ra, 0, 0, cx, cy);
    SetRect(&wa, 0, 0, 0, 0);
    if (SystemParametersInfo(SPI_GETWORKAREA, 0, (VOID FAR *)&wa, 0)
        && wa.left >= 0 && wa.top >= 0 && wa.right <= cx && wa.bottom <= cy
        && wa.right - wa.left >= cx / 2 && wa.bottom - wa.top >= cy / 2)
        *ra = wa;
}

static void SnapWindow(HWND hwnd, int pos)
{
    LONG style;
    RECT rc, area;
    int  ax, ay, aw, ah, x, y, w, h;
    BOOL right, bottom, quadrant;
    UINT flags = SWP_NOZORDER | SWP_NOACTIVATE;

    if (pos < 1 || pos > SNAP_COUNT)
        return;
    if (!hwnd || !IsWindow(hwnd) || !IsWindowVisible(hwnd))
        return;
    style = GetWindowLong(hwnd, GWL_STYLE);
    if (style & WS_CHILD)            /* MDI children and controls are left alone */
        return;

    switch (pos) {
    case SNAP_MAXIMIZE:
        if ((style & WS_MAXIMIZEBOX) && !IsZoomed(hwnd))
            ShowWindow(hwnd, SW_SHOWMAXIMIZED);
        return;
    case SNAP_RESTORE:
        if (IsZoomed(hwnd) || IsIconic(hwnd))   /* already restored: nothing */
            ShowWindow(hwnd, SW_RESTORE);
        return;
    case SNAP_MINIMIZE:
        if ((style & WS_MINIMIZEBOX) && !IsIconic(hwnd))
            ShowWindow(hwnd, SW_MINIMIZE);
        return;
    }

    if (IsIconic(hwnd) || IsZoomed(hwnd))
        ShowWindow(hwnd, SW_RESTORE);

    GetSnapArea(&area);
    ax       = area.left;
    ay       = area.top;
    aw       = area.right - area.left;
    ah       = area.bottom - area.top;
    quadrant = pos >= SNAP_TOPLEFT;
    right    = (pos == SNAP_RIGHT || pos == SNAP_TOPRIGHT || pos == SNAP_BOTRIGHT);
    bottom   = (pos == SNAP_BOTLEFT || pos == SNAP_BOTRIGHT);

    if (style & WS_THICKFRAME) {
        /* The right/bottom part gets the extra pixel when the size is odd */
        w = right  ? aw - aw / 2 : aw / 2;
        h = !quadrant ? ah : (bottom ? ah - ah / 2 : ah / 2);
        x = ax + (right  ? aw / 2 : 0);
        y = ay + (bottom ? ah / 2 : 0);
    } else {
        GetWindowRect(hwnd, &rc);
        w = rc.right - rc.left;
        h = rc.bottom - rc.top;
        x = right ? ax + aw - w : ax;
        if (quadrant)
            y = bottom ? ay + ah - h : ay;
        else {
            y = rc.top;                       /* half: keep the vertical position */
            if (y + h > ay + ah) y = ay + ah - h;
        }
        if (y < ay) y = ay;
        flags |= SWP_NOSIZE;
    }
    SetWindowPos(hwnd, NULL, x, y, w, h, flags);
}

LRESULT __export FAR PASCAL SnapWndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg) {
    case WM_SNAP_DO: {
        HWND target = (HWND)LOWORD(lParam);
        if (!target)
            target = GetActiveWindow();
        if (target && target != hwnd)
            SnapWindow(target, (int)wParam);
        return 0;
    }
    case WM_SNAP_RELOAD:
        SnapReload();
        return 0;
    case WM_ENDSESSION:
        if (wParam)
            SnapRemove();
        return 0;
    case WM_DESTROY:
        SnapRemove();
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

static BOOL HasArg(LPSTR cmd, LPCSTR arg)
{
    char buf[64];
    lstrcpyn(buf, cmd, sizeof(buf));
    AnsiUpper(buf);
    return _fstrstr(buf, arg) != NULL;
}

int PASCAL WinMain(HINSTANCE hInst, HINSTANCE hPrev, LPSTR lpCmd, int nShow)
{
    WNDCLASS wc;
    HWND     hwnd;
    MSG      msg;
    (void)nShow;

    if (HasArg(lpCmd, "QUIT")) {
        hwnd = FindWindow(SNAPWIN_CLASS, NULL);
        if (hwnd)
            SendMessage(hwnd, WM_CLOSE, 0, 0L);
        return 0;
    }

    if (hPrev || FindWindow(SNAPWIN_CLASS, NULL))
        return 0;   /* already running */

    wc.style         = 0;
    wc.lpfnWndProc   = SnapWndProc;
    wc.cbClsExtra    = 0;
    wc.cbWndExtra    = 0;
    wc.hInstance     = hInst;
    wc.hIcon         = LoadIcon(hInst, MAKEINTRESOURCE(1));
    wc.hCursor       = NULL;
    wc.hbrBackground = NULL;
    wc.lpszMenuName  = NULL;
    wc.lpszClassName = SNAPWIN_CLASS;
    if (!RegisterClass(&wc))
        return 1;

    /* Never shown, so it gets no icon and does not appear in the Task List.
       (Programs started from "load=" are normally shown minimized.) */
    hwnd = CreateWindow(SNAPWIN_CLASS, "SnapWin", WS_OVERLAPPED,
                        0, 0, 0, 0, NULL, NULL, hInst, NULL);
    if (!hwnd)
        return 1;

    if (!SnapInstall(hwnd)) {
        char msg[200];
        SnapLoadString(hInst, IDS_SNAP_NOHOOKS, msg, sizeof(msg));
        MessageBox(NULL, msg, "SnapWin", MB_OK | MB_ICONSTOP);
        DestroyWindow(hwnd);
        return 1;
    }

    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
    return (int)msg.wParam;
}
