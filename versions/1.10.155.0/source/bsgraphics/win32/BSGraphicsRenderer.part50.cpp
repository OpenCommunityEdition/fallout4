#include "f4_common.h"
#include <intrin.h>
#include <new>
#include <d3d11.h>

// @f4 0x141d15cd0
// BSGraphics::Renderer::CopyRenderTargetToClipboard   bsgraphicsrenderer.cpp:5782
namespace f4m_141d15ce0 {
struct Object;

struct Object
{
    uint8_t pad0[0x2590];
    unsigned char m2590; // +0x2590
};

extern "C" __declspec(dllimport) void* __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) void* __stdcall CreateFileA(const char*, unsigned int, int, int, int, int, __int64);
extern "C" __declspec(dllimport) void* __stdcall DeleteFileA(const char*);
extern "C" __declspec(dllimport) void* __stdcall EnterCriticalSection(void*);
void* BSGraphics_SaveD3D11TextureToFile(void*, const char*, int, unsigned char, unsigned char);
void* BSGraphics_DebugPrintLastComError();
unsigned char BSGraphics_CopyBitmapToClipboard(void*, int);
extern "C" __declspec(dllimport) int __stdcall GetFileSize(void*, int);
extern "C" __declspec(dllimport) void* __stdcall GetProcessHeap();
extern "C" __declspec(dllimport) void* __stdcall HeapAlloc(void*, int, int);
extern "C" __declspec(dllimport) void* __stdcall HeapFree(void*, int, void*);
extern "C" __declspec(dllimport) void* __stdcall LeaveCriticalSection(void*);
extern "C" __declspec(dllimport) int __stdcall ReadFile(void*, void*, int, void*, __int64);

void BSGraphics_Renderer_CopyRenderTargetToClipboard(Object* apArg1, int apArg2)
{
    int tmp;
    void* value = ((void**)apArg1)[(((unsigned __int64)(unsigned int)apArg2) * 3) + (((unsigned __int64)(unsigned int)apArg2) * 3) + 333];
    EnterCriticalSection(&apArg1->m2590);
    BSGraphics_SaveD3D11TextureToFile(value, "clip.bmp", 0, 1, 0);
    LeaveCriticalSection(&apArg1->m2590);
    void* result4 = CreateFileA("clip.bmp", 0x80000000, 0, 0, 3, 0x80, 0);
    int result5 = GetFileSize(result4, 0);
    void* result6 = GetProcessHeap();
    void* result7 = HeapAlloc(result6, 0, result5);
    int result8 = ReadFile(result4, result7, result5, &tmp, 0);
    if (result8 != 0)
    {
        CloseHandle(result4);
    }
    unsigned char result10 = BSGraphics_CopyBitmapToClipboard(result7, result5);
    if (result10 == 0)
    {
        BSGraphics_DebugPrintLastComError();
    }
    void* result12 = GetProcessHeap();
    HeapFree(result12, 0, result7);
    DeleteFileA("clip.bmp");
}
}   // namespace f4m_141d15ce0
