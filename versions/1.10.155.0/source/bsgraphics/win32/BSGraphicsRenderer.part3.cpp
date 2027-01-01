#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d1ea90
// BSCreateWindow   bscoreutils_win32.inl:619
namespace f4m_141d1eaa0 {
extern "C" __declspec(dllimport) void* __stdcall CreateWindowExA(
    uint32_t dwExStyle,
    const char* lpClassName,
    const char* lpWindowName,
    uint32_t dwStyle,
    int X,
    int Y,
    int nWidth,
    int nHeight,
    void* hWndParent,
    void* hMenu,
    void* hInstance,
    void* lpParam);

extern "C" void* BSCreateWindow_f(
    const char* lpClassName,
    const char* lpWindowName,
    uint32_t dwStyle,
    int X,
    int Y,
    int nWidth,
    int nHeight,
    void* hWndParent,
    void* hMenu,
    void* hInstance,
    void* lpParam)
{
    return CreateWindowExA(0, lpClassName, lpWindowName, dwStyle, X, Y, nWidth, nHeight,
                           hWndParent, hMenu, hInstance, lpParam);
}
}   // namespace f4m_141d1eaa0

// @f4 0x141d1eba0
// BSGraphics::CheckCurrentThread   bsgraphicsrenderer.cpp:348
namespace f4m_141d1ebb0 {
// Does nothing (an empty override or callback).
void BSGraphics_CheckCurrentThread()
{
}
}   // namespace f4m_141d1ebb0

// @f4 0x141d1ee20
// BSTObjectArena<BSGraphics::StructuredBuffer *,BSTObjectArenaHeapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_141d1ee30 {
extern "C" void BSTObjectArenaHeapAlloc_Deallocate(void* q, void* page);

struct Page_141d1ee30 {
    uint64_t items[128];
    Page_141d1ee30* next;
};

struct ChunkQueue_141d1ee30 {
    Page_141d1ee30* head;
    Page_141d1ee30** tailNext;
    Page_141d1ee30* tail;
    Page_141d1ee30* freeList;
    uint64_t* headPtr;
    uint64_t* curItem;
    uint32_t count;
};

// src: reasoned name
void PopFrontPage_141d1ee30(ChunkQueue_141d1ee30* q, bool freePages)
{
    unsigned char take = freePages;
    q->curItem += 1;
    Page_141d1ee30* cur = q->head;
    uint64_t* pageEnd = cur->items + 128;
    if (q->curItem < pageEnd) {
        q->count -= 1;
        return;
    }
    Page_141d1ee30* next = cur->next;
    if (cur == q->tail) {
        q->tailNext = &q->head;
        q->headPtr = 0;
        q->curItem = 0;
        q->tail = 0;
    } else {
        q->curItem = next->items;
    }
    if (take) {
        BSTObjectArenaHeapAlloc_Deallocate(q, cur);
        q->head = next;
    } else {
        cur->next = q->freeList;
        Page_141d1ee30* oldHead = q->head;
        q->head = next;
        q->freeList = oldHead;
    }
    q->count -= 1;
}
}   // namespace f4m_141d1ee30
