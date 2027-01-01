#include "f4_common.h"
#include <Windows.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include <d3d11.h>
#include <string.h>

// @f4 0x141d1e9b0
// BSGraphics::Renderer::AlphaBlendStateSetMode   bsgraphicsrenderer.inl:315
namespace f4m_141d1e9c0 {
// Sub-block of the per-thread state: a flags word at its start and a cached value 0xc8 bytes further in.
struct DirtyCachedBlock {
    uint32_t flags;
    char pad[0xc4];
    int cachedValue;
};

// Owner of the sub-block, which sits at offset 0x1b70.
struct StateHolder {
    char pad[0x1b70];
    DirtyCachedBlock block;
};

// Thread-local state pointer and the process-wide fallback used when the thread has none.
extern __declspec(thread) StateHolder* BSGraphics_pCurContext;
extern StateHolder* BSGraphics_pDefaultContext;

// Stores value in the cached slot and sets the dirty bit when the value changes.
void BSGraphics_Renderer_AlphaBlendStateSetMode(void* unused, int value) {
    DirtyCachedBlock* block;
    if (BSGraphics_pCurContext != nullptr) {
        block = &BSGraphics_pCurContext->block;
    } else {
        block = &BSGraphics_pDefaultContext->block;
    }
    if (block->cachedValue != value) {
        block->flags |= 0x10;
        block->cachedValue = value;
    }
}
}   // namespace f4m_141d1e9c0

// @f4 0x141d1ea00
// BSGraphics::Renderer::ApplyConstantGroupVS   bsgraphicsrenderer.inl:1719
namespace f4m_141d1ea10 {
namespace BSGraphics {
enum ConstantGroupLevel { Technique, Material, Geometry, CachedGroupCount };

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

struct RendererShadowState {
    char precedingState[0x620];
    ID3D11Buffer* vertexConstantBuffers[CachedGroupCount];
};

struct RendererData {
    char precedingData[0x1b70];
    RendererShadowState shadowState;
};

extern __declspec(thread) RendererData* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;
extern RendererData* BSGraphics_pDefaultContext;

class Renderer {
public:
    void ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel);
};

// src: PC_PDB_2019 0x141d1ea10
void Renderer::ApplyConstantGroupVS(ConstantGroup* apConstantGroup, ConstantGroupLevel aeLevel)
{
    // Q14: Select the shadow-state reference rather than the enclosing data pointer.
    RendererShadowState& state = BSGraphics_pCurContext ? BSGraphics_pCurContext->shadowState : BSGraphics_pDefaultContext->shadowState;
    if (aeLevel >= CachedGroupCount || apConstantGroup->pBuffer != state.vertexConstantBuffers[aeLevel]) {
        BSGraphics_pContext->VSSetConstantBuffers(aeLevel, 1, &apConstantGroup->pBuffer);
        if (aeLevel < CachedGroupCount)
            state.vertexConstantBuffers[aeLevel] = apConstantGroup->pBuffer;
    }
}
}
}   // namespace f4m_141d1ea10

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

// @f4 0x141d1ebb0
// BSGraphics::RendererShadowState::Clean   bsgraphicsrenderer_win32.h:906
namespace f4m_141d1ebc0 {
// src: reasoned; keeps only bit 5 of the flags when the argument is true, else clears them. Name unknown.
void BSGraphics_RendererShadowState_Clean(unsigned int* flags, bool keep)
{
    if (keep) {
        *flags &= 0x20;
        return;
    }
    *flags = 0;
}
}   // namespace f4m_141d1ebc0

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
