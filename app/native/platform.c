/* The few facts about the running program that Blood's standard library has no call for. */
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#ifdef _WIN32
#include <windows.h>
#else
#include <mach-o/dyld.h>
#include <stdlib.h>
#endif

/* Gives the window the app's icon, which Blood's window class leaves empty. On a Mac the app
   bundle does this. The .ico is installed next to the program. */
#ifdef _WIN32
static BOOL CALLBACK icon_one(HWND w, LPARAM path)
{
    for (int big = 0; big <= 1; big++) {
        int px = GetSystemMetrics(big ? SM_CXICON : SM_CXSMICON);
        HANDLE icon = LoadImageW(NULL, (const wchar_t *)path, IMAGE_ICON, px, px, LR_LOADFROMFILE);
        if (icon) SendMessageW(w, WM_SETICON, big ? ICON_BIG : ICON_SMALL, (LPARAM)icon);
    }
    return TRUE;
}
#endif

void scanapp_set_icon(void)
{
#ifdef _WIN32
    static wchar_t path[32768];
    DWORD n = GetModuleFileNameW(NULL, path, 32768);
    if (n == 0 || n >= 32700) return;
    while (n > 0 && path[n - 1] != L'\\') n--;
    wcscpy(path + n, L"platen.ico");
    EnumThreadWindows(GetCurrentThreadId(), icon_one, (LPARAM)path);
#endif
}

/* Writes the full path of this executable as UTF-8 and returns its length, or 0. */
uint64_t scanapp_exe_path(uint8_t *out, size_t cap)
{
#ifdef _WIN32
    wchar_t wide[32768];
    DWORD n = GetModuleFileNameW(NULL, wide, 32768);
    if (n == 0 || n >= 32768) return 0;
    int len = WideCharToMultiByte(CP_UTF8, 0, wide, (int)n, (char *)out, (int)cap, NULL, NULL);
    return len > 0 ? (uint64_t)len : 0;
#else
    char path[4096], real[4096];
    uint32_t size = sizeof path;
    if (_NSGetExecutablePath(path, &size) != 0 || !realpath(path, real)) return 0;
    size_t len = strlen(real);
    if (len > cap) return 0;
    memcpy(out, real, len);
    return len;
#endif
}
