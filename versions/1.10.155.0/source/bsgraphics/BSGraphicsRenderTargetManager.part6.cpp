#include "f4_common.h"
#include <string.h>
#include "NiObject.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "Setting.h"
#include <stdlib.h>

// @f4 0x141d327e0
// BSGraphics::RenderTargetManager::SetCSUnorderedAccessTarget   bsgraphicsrendertargetmanager.cpp:982
namespace f4m_141d327f0 {
// One render target's views, 48 bytes; the unordered access view comes first.
struct TargetData_141d327f0 {
    void* uav;
    void* views[5];
};

// The renderer's pending state: dirty bits and the bound compute UAVs.
struct State_141d327f0 {
    uint8_t unk00[0x24];
    uint32_t csUAVDirtyBits;
    uint8_t unk28[0x5e0 - 0x28];
    void* csUAV[8];
};

// A thread's renderer context, holding the pending state.
struct Context_141d327f0 {
    uint8_t unk0000[0x1b70];
    State_141d327f0 state;
};

extern TargetData_141d327f0 DAT_1461e1390[];
extern Context_141d327f0* BSGraphics_pDefaultContext;
extern __declspec(thread) Context_141d327f0* BSGraphics_pCurContext;

namespace BSGraphics {

void CheckCurrentThread();

// src: PC_PDB_2019 BSGraphics::RenderTargetManager
class RenderTargetManager {
public:
    void SetCSUnorderedAccessTarget(unsigned int aIndex, int aTarget);

    uint8_t unk000[0xdc4];
    unsigned int RenderTargetIdA[100];
};

// src: PC_PDB_2019 0x141d327f0
void RenderTargetManager::SetCSUnorderedAccessTarget(unsigned int aIndex, int aTarget)
{
    int id = aTarget;
    if (aTarget >= 0) {
        id = RenderTargetIdA[aTarget];
    }
    CheckCurrentThread();
    void* uav = 0;
    if (id != -1) {
        uav = DAT_1461e1390[id].uav;
    }
    Context_141d327f0* context = BSGraphics_pCurContext;
    State_141d327f0* state = context ? &context->state : &BSGraphics_pDefaultContext->state;
    if (state->csUAV[aIndex] != uav) {
        state->csUAV[aIndex] = uav;
        state->csUAVDirtyBits |= 1 << aIndex;
    }
}

}
}   // namespace f4m_141d327f0

// @f4 0x141d32a30
// BSGraphics::RenderTargetManager::ReleaseRenderTarget   bsgraphicsrendertargetmanager.cpp:793
#pragma push_macro("persistencyArray")
#pragma push_macro("reservationArray")
namespace f4m_141d32a40 {
extern "C" char __ImageBase;
extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" void BSGraphics_Renderer_DestroyRenderTarget(unsigned char* renderer, int targetIndex);
extern "C" long _InterlockedDecrement(volatile long* addend);
extern "C" long _InterlockedCompareExchange(volatile long* destination, long exchange, long comparand);

enum TargetPersistency {
    TARGET_PERSISTENCY_FRAME = 0,
    TARGET_PERSISTENCY_ALWAYS = 1,
    TARGET_PERSISTENCY_NEVER = 2,
};

struct Persistency {
    unsigned char m_Persistency;  // src: PDB 1.10.155
    unsigned char m_KeepTarget;   // src: PDB 1.10.155
};

struct TargetHandle {
    unsigned int reserved0;
    unsigned int AcquireCount;   // src: PDB 1.10.155
    unsigned int ReservedValue;  // src: PDB 1.10.155
};

#define reservationArray ((TargetHandle**)((char*)&__ImageBase + 0x6542660))
#define persistencyArray ((Persistency*)((char*)&__ImageBase + 0x65429e0))

// BSGraphics::RenderTargetManager::ReleaseCubemap  // src: PDB 1.10.155
void BSGraphics_RenderTargetManager_ReleaseRenderTarget(void* manager, int aCubemapTarget)
{
    TargetHandle* handle = reservationArray[aCubemapTarget];
    unsigned int* targetSlots = (unsigned int*)manager + aCubemapTarget;
    Persistency persistency = persistencyArray[aCubemapTarget];
    int acquireCount = 0;

    if (handle != (TargetHandle*)-1)
    {
        if (persistency.m_Persistency != TARGET_PERSISTENCY_NEVER)
            acquireCount = _InterlockedDecrement((long*)&handle->AcquireCount);

        if (persistency.m_Persistency != TARGET_PERSISTENCY_ALWAYS && !persistency.m_KeepTarget && acquireCount == 0)
        {
            if (persistency.m_Persistency == TARGET_PERSISTENCY_NEVER)
                BSGraphics_Renderer_DestroyRenderTarget(BSGraphics_gRenderer, targetSlots[881]);
            else
                _InterlockedCompareExchange((long*)&handle->ReservedValue, -1, aCubemapTarget);

            targetSlots[881] = 0xffffffff;
        }
    }
}
}   // namespace f4m_141d32a40
#pragma pop_macro("persistencyArray")
#pragma pop_macro("reservationArray")

// @f4 0x141d32b40
// BSGraphics::RenderTargetManager::ReleaseDepthStencil   bsgraphicsrendertargetmanager.cpp:813
namespace f4m_141d32b50 {
struct SharedResource
{
	uint32_t unk00;     // 00
	long     refCount;  // 04
	long     owner;     // 08
};

struct ResourceInfo
{
	uint8_t type;    // 00 (1 = static, 2 = pooled)
	uint8_t locked;  // 01
};

struct ResourcePool
{
	void BSGraphics_Renderer_DestroyDepthStencilTarget(uint32_t a_slot);  // free a pooled slot
};

extern SharedResource* DAT_146542980[37];  // per index: shared resource, -1 = none
extern ResourceInfo DAT_146542aa8[37];     // per index: kind and lock
extern ResourcePool BSGraphics_gRenderer;

// src: reasoned - drops this owner's use of resource a_index and frees its slot when it was the last one.
struct ResourceUser
{
	void BSGraphics_RenderTargetManager_ReleaseDepthStencil(int32_t a_index);

	uint8_t  unk000[0xF54];
	uint32_t slots[1];  // F54
};

void ResourceUser::BSGraphics_RenderTargetManager_ReleaseDepthStencil(int32_t a_index)
{
	SharedResource* resource = DAT_146542980[a_index];
	uint32_t* slot = &slots[a_index];
	ResourceInfo info = DAT_146542aa8[a_index];
	int32_t remaining = 0;
	if (resource == reinterpret_cast<SharedResource*>(-1))
		return;
	if (info.type != 2)
		remaining = _InterlockedDecrement(&resource->refCount);
	if (info.type == 1 || info.locked || remaining)
		return;
	if (info.type == 2) {
		BSGraphics_gRenderer.BSGraphics_Renderer_DestroyDepthStencilTarget(*slot);
		*slot = 0xFFFFFFFF;
	} else {
		_InterlockedCompareExchange(&resource->owner, -1, a_index);
		*slot = 0xFFFFFFFF;
	}
}
}   // namespace f4m_141d32b50

// @f4 0x141d32c50
// BSGraphics::RenderTargetManager::ReleaseCubemap   bsgraphicsrendertargetmanager.cpp:833
#pragma push_macro("persistencyArray")
#pragma push_macro("reservationArray")
namespace f4m_141d32c60 {
extern "C" char __ImageBase;
extern "C" unsigned char BSGraphics_gRenderer[];
extern "C" void BSGraphics_Renderer_DestroyCubeMapRenderTarget(unsigned char* renderer, int targetIndex);
extern "C" long _InterlockedDecrement(volatile long* addend);
extern "C" long _InterlockedCompareExchange(volatile long* destination, long exchange, long comparand);

enum TargetPersistency {
    TARGET_PERSISTENCY_FRAME = 0,
    TARGET_PERSISTENCY_ALWAYS = 1,
    TARGET_PERSISTENCY_NEVER = 2,
};

struct Persistency {
    unsigned char m_Persistency;  // src: PDB 1.10.155
    unsigned char m_KeepTarget;   // src: PDB 1.10.155
};

struct TargetHandle {
    unsigned int reserved0;
    unsigned int AcquireCount;   // src: PDB 1.10.155
    unsigned int ReservedValue;  // src: PDB 1.10.155
};

#define reservationArray ((TargetHandle**)((char*)&__ImageBase + 0x6542658))
#define persistencyArray ((Persistency*)((char*)&__ImageBase + 0x6542ac0))

// BSGraphics::RenderTargetManager::ReleaseCubemap  // src: PDB 1.10.155
void BSGraphics_RenderTargetManager_ReleaseCubemap(void* manager, int aCubemapTarget)
{
    TargetHandle* handle = reservationArray[aCubemapTarget];
    unsigned int* targetSlots = (unsigned int*)manager + aCubemapTarget;
    Persistency persistency = persistencyArray[aCubemapTarget];
    int acquireCount = 0;

    if (handle != (TargetHandle*)-1)
    {
        if (persistency.m_Persistency != TARGET_PERSISTENCY_NEVER)
            acquireCount = _InterlockedDecrement((long*)&handle->AcquireCount);

        if (persistency.m_Persistency != TARGET_PERSISTENCY_ALWAYS && !persistency.m_KeepTarget && acquireCount == 0)
        {
            if (persistency.m_Persistency == TARGET_PERSISTENCY_NEVER)
                BSGraphics_Renderer_DestroyCubeMapRenderTarget(BSGraphics_gRenderer, targetSlots[993]);
            else
                _InterlockedCompareExchange((long*)&handle->ReservedValue, -1, aCubemapTarget);

            targetSlots[993] = 0xffffffff;
        }
    }
}
}   // namespace f4m_141d32c60
#pragma pop_macro("persistencyArray")
#pragma pop_macro("reservationArray")

// @f4 0x141d33e50
// BSGraphics::RenderTargetManager::ReleaseTarget<BSGraphics::CubeMapRenderTargetProperties>   bsgraphicsrendertargetmanager.cpp:1219
namespace f4m_141d33e60 {
extern int BSGraphics_gRenderer;
int BSGraphics_Renderer_DestroyCubeMapRenderTarget(int*, uint32_t);

struct Mode {
    uint8_t state;
    uint8_t flag;
};

struct Block {
    long first;
    long count;
    long owner;
};

void BSGraphics_RenderTargetManager_ReleaseTarget(void* unused, long expected, Mode mode, uint32_t* slot, Block* blk)
{
    long remaining = 0;
    if ((uintptr_t)blk != (uintptr_t)-1)
    {
        if (mode.state != 2)
        {
            remaining = _InterlockedExchangeAdd(&blk->count, -1) - 1;
        }
        if (mode.state != 1 && mode.flag == 0 && remaining == 0)
        {
            if (mode.state == 2)
            {
                BSGraphics_Renderer_DestroyCubeMapRenderTarget(&BSGraphics_gRenderer, *slot);
                *slot = 0xffffffffu;
                return;
            }
            _InterlockedCompareExchange(&blk->owner, -1, expected);
            *slot = 0xffffffffu;
        }
    }
}
}   // namespace f4m_141d33e60

// @f4 0x141d33ed0
// BSGraphics::RenderTargetManager::ReleaseTarget<BSGraphics::DepthStencilTargetProperties>   bsgraphicsrendertargetmanager.cpp:1219
namespace f4m_141d33ee0 {
struct Obj {
    uint32_t pad0;
    volatile long refs;
    volatile long slot;
};

struct Mode {
    uint8_t kind;
    uint8_t extra;
};

extern uint8_t BSGraphics_gRenderer;
void BSGraphics_Renderer_DestroyDepthStencilTarget(void*, int);

void BSGraphics_RenderTargetManager_ReleaseTarget_2(void* a, int b, Mode m, uint32_t* handle, Obj* obj)
{
    long count = 0;
    if (obj != (Obj*)(intptr_t)-1)
    {
        if (m.kind != 2)
        {
            count = _InterlockedExchangeAdd(&obj->refs, -1) - 1;
        }
        if (m.kind != 1 && m.extra == 0 && count == 0)
        {
            if (m.kind == 2)
            {
                BSGraphics_Renderer_DestroyDepthStencilTarget(&BSGraphics_gRenderer, (int)*handle);
            }
            else
            {
                _InterlockedCompareExchange(&obj->slot, -1, b);
            }
            *handle = 0xFFFFFFFFu;
        }
    }
}
}   // namespace f4m_141d33ee0

// @f4 0x141d33f50
// BSGraphics::RenderTargetManager::ReleaseTarget<BSGraphics::RenderTargetProperties>   bsgraphicsrendertargetmanager.cpp:1219
namespace f4m_141d33f60 {
struct Block {
    uint32_t id;
    long refCount;
    long state;
};

struct Flags {
    uint8_t mode;
    uint8_t extra;
};

extern uint8_t BSGraphics_gRenderer;
void BSGraphics_Renderer_DestroyRenderTarget(void*, uint32_t);

void BSGraphics_RenderTargetManager_ReleaseTarget_3(void* unused, long expected, Flags flags, uint32_t* handle, Block* block)
{
    long count = 0;
    if (block != (Block*)-1)
    {
        if (flags.mode != 2)
        {
            count = _InterlockedExchangeAdd(&block->refCount, -1) - 1;
        }
        if (flags.mode != 1 && flags.extra == 0 && count == 0)
        {
            if (flags.mode == 2)
            {
                BSGraphics_Renderer_DestroyRenderTarget(&BSGraphics_gRenderer, *handle);
                *handle = 0xffffffff;
                return;
            }
            _InterlockedCompareExchange(&block->state, -1, expected);
            *handle = 0xffffffff;
        }
    }
}
}   // namespace f4m_141d33f60

// @f4 0x141d34650
// BSTList<BSGraphics::RenderTargetManager::TargetHandle *,BSTListHeapAllocator>::AddBack   bstlist.inl:311
namespace f4m_141d34660 {
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern "C" void* MemoryManager_Allocate(void* manager, uint64_t size, uint32_t alignment, bool aligned);

namespace BSGraphics {
namespace RenderTargetManager {
    struct TargetHandle;
}
}

struct BSTListHeapAllocator {
    static void* Allocate(uint64_t size) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
    }
};

template <typename T, typename Allocator>
class BSTList {
public:
    struct Node {
        Node* pNext;
        Node* pPrev;
        T kItem;
    };
    Node* AllocNode() { return static_cast<Node*>(Allocator::Allocate(sizeof(Node))); }
    bool AddBack(T const& aValue);
    Node* pHead;
};

// src: PC_PDB_2019 0x141d34660
bool BSTList<BSGraphics::RenderTargetManager::TargetHandle*, BSTListHeapAllocator>::AddBack(BSGraphics::RenderTargetManager::TargetHandle* const& aValue) {
    bool bResult = false;
    if (!pHead) {
        pHead = AllocNode();
        if (pHead) {
            pHead->pNext = pHead;
            pHead->pPrev = pHead;
        }
    }
    if (pHead) {
        Node* pNode = AllocNode();
        if (pNode) {
            new (&pNode->kItem) BSGraphics::RenderTargetManager::TargetHandle*(aValue);
            pNode->pNext = pHead;
            pNode->pPrev = pHead->pPrev;
            pHead->pPrev->pNext = pNode;
            pHead->pPrev = pNode;
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_141d34660

// @f4 0x141d34e40
// BSGraphics::Renderer::SetRenderTarget   bsgraphicsrenderer.inl:186
namespace f4m_141d34e50 {
typedef void (*Callback3V)(uint64_t, uint64_t, uint64_t);
extern uint32_t DAT_146541f8c;
extern __declspec(thread) uint32_t BSGraphics_pContext;
extern void BSGraphics_CheckCurrentThread(void);

void BSGraphics_Renderer_SetRenderTarget(int64_t argument1,uint32_t *argument2,uint32_t argument3,uint32_t argument4,uint32_t argument5)
{
  int64_t *value1;

  BSGraphics_CheckCurrentThread();
  if (argument5 == 4) {
    argument5 = 3;
    value1 = *(int64_t **)
              &BSGraphics_pContext;
    ((Callback3V)(*(uint64_t *)(*value1 + 0x178)))((uint64_t)(value1), (uint64_t)(*(uint64_t *)(argument1 + 0xa70 + (int64_t)(int)argument4 * 0x30)), (uint64_t)(*(uint64_t *)(argument1 + 0xa68 + (int64_t)(int)argument4 * 0x30)));
  }
  if (((argument2[(uint64_t)argument3 + 0xb] != argument4) ||
      (argument2[(uint64_t)argument3 + 0x17] != argument5)) || (argument5 != 3)) {
    argument2[(uint64_t)argument3 + 0xb] = argument4;
    argument2[0x15] = 0xffffffff;
    argument2[(uint64_t)argument3 + 0x17] = argument5;
    *argument2 = *argument2 | 1;
  }
  if (argument3 == 0) {
    DAT_146541f8c = DAT_146541f8c + 1;
  }
  return;
}
}   // namespace f4m_141d34e50
