#pragma once
#include <windows.h>

struct NiEventRecord {
    HWND__ * hWnd;  // 0x0
    unsigned int uiMsg;  // 0x8
    unsigned __int64 wParam;  // 0x10
    __int64 lParam;  // 0x18
};
