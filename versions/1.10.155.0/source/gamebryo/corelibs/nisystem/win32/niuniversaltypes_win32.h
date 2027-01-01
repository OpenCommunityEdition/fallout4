#pragma once
#include <windows.h>

struct NiEventRecord {
    HWND__ *hWnd;
    unsigned int uiMsg;
    unsigned __int64 wParam;
    __int64 lParam;
};
