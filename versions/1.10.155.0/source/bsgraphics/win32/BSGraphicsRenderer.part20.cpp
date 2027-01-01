#include "f4_common.h"
#include "MemoryManager.h"
#include <stdlib.h>
#include <comdef.h>
#include <string.h>

// @f4 0x141d19320
// BSGraphics::`anonymous namespace'::CopyBitmapToClipboard   bsgraphicsrenderer.cpp:5752
namespace f4m_141d19330 {
// BSGraphics_CopyBitmapToClipboard: copies a .bmp file image to the clipboard as CF_DIB (skipping the 14-byte
// file header). Returns whether the clipboard took the data.

extern "C" __declspec(dllimport) int __stdcall OpenClipboard(void* a_window);
extern "C" __declspec(dllimport) int __stdcall EmptyClipboard();
extern "C" __declspec(dllimport) int __stdcall CloseClipboard();
extern "C" __declspec(dllimport) void* __stdcall SetClipboardData(unsigned int a_format, void* a_memory);
extern "C" __declspec(dllimport) void* __stdcall GlobalAlloc(unsigned int a_flags, unsigned long long a_bytes);
extern "C" __declspec(dllimport) void* __stdcall GlobalLock(void* a_memory);
extern "C" __declspec(dllimport) int __stdcall GlobalUnlock(void* a_memory);
extern "C" __declspec(dllimport) void* __stdcall GlobalFree(void* a_memory);

struct WindowState
{
    unsigned char pad00[0x58];
    void* window;
};

extern WindowState* BSGraphics_pData;

bool BSGraphics_CopyBitmapToClipboard(const unsigned char* a_bitmapFile, unsigned int a_size)
{
    if (!OpenClipboard(BSGraphics_pData->window)) {
        return false;
    }
    if (!EmptyClipboard()) {
        return false;
    }
    a_size -= 14;
    void* memory = GlobalAlloc(2, a_size);
    if (!memory) {
        return false;
    }
    void* locked = GlobalLock(memory);
    memcpy(locked, a_bitmapFile + 14, a_size);
    GlobalUnlock(memory);
    if (!SetClipboardData(8, memory)) {
        CloseClipboard();
        return false;
    }
    CloseClipboard();
    GlobalFree(memory);
    return true;
}
}   // namespace f4m_141d19330
