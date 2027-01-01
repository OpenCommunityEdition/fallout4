#pragma once
#include <dxgiformat.h>
#include <windows.h>

struct WICTranslate {
    _GUID wic;  // 0x0
    DXGI_FORMAT format;  // 0x10
};
