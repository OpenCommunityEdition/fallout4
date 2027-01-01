#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <new>
#include <stdint.h>

// @f4 0x141d1f480
// BSSmallBlockAllocatorUtil::ExternalAllocHelper<BSGraphics::ResourceCacheAllocator>::ExternalDealloc   bssmallblockallocator.h:165
namespace f4m_141d1f490 {
// A block of the arena's circular block list.  src: reasoned name
struct ArenaBlock {
    char pad00[0x08];
    ArenaBlock* next;   // +0x08
};

// The arena owning the block list.  src: reasoned name
struct Arena {
    ArenaBlock* head;   // +0x00
};

extern "C" int DAT_1438cce00;
extern "C" MemoryManager DAT_1438cc980;

void MemoryManager_UpdateInitState(void* memory, void* state);
uint64_t BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(ArenaBlock* block);
void BSSmallBlockAllocatorUtil_Pool_RemovePage(Arena* arena, ArenaBlock* block);
bool BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(Arena* arena, ArenaBlock* block, uint64_t address);

// Releases the arena block holding the address.  src: reasoned name
bool BSSmallBlockAllocatorUtil_ExternalAllocHelper_ExternalDealloc(void* unused, uint64_t address, Arena* arena)
{
    ArenaBlock* head = arena->head;
    if (head != NULL) {
        ArenaBlock* block = head;
        do {
            uint64_t base = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(block);
            if (address >= base && address < base + 0x2000) {
                if (BSSmallBlockAllocatorUtil_Pool_DeallocateToPage(arena, block, address)) {
                    BSSmallBlockAllocatorUtil_Pool_RemovePage(arena, block);

                    uint64_t start = BSSmallBlockAllocatorUtil_BlockPage_QBlockStartAddressExternal(block);
                    if (DAT_1438cce00 != 2)
                        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

                    DAT_1438cc980.Deallocate((void*)start, false);
                }
                return true;
            }

            block = block->next;
        } while (block != head);
        return false;
    }
    return false;
}
}   // namespace f4m_141d1f490

// @f4 0x141d1f620
// BSGraphics::ResourceCache<BSGraphics::DynamicLineShape>::Get   bsgraphicsresourcecache.h:78
namespace f4m_141d1f630 {
extern "C" {
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(void* param_rcx);
}

struct FUN_141d1f630_Param {
    uint8_t unk00[0x40];
    void* ptr_40;
};

struct FUN_141d1f630_Result {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint32_t unk18;
    uint64_t unk20;
    uint32_t unk28;
};

extern "C" FUN_141d1f630_Result* BSGraphics_ResourceCache_Get(FUN_141d1f630_Param* param_rcx)
{
    void* ptr = param_rcx->ptr_40;
    FUN_141d1f630_Result* result = static_cast<FUN_141d1f630_Result*>(BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate(ptr));

    if (result != nullptr)
    {
        uint64_t zero = 0;
        result->unk00 = zero;
        result->unk08 = zero;
        result->unk10 = zero;
        result->unk18 = static_cast<uint32_t>(zero);
        result->unk20 = zero;
        result->unk28 = 0xFFFFFFFFU;
    }
    else
    {
        result = nullptr;
    }

    return result;
}
}   // namespace f4m_141d1f630

// @f4 0x141d1f6e0
// BSGraphics::ResourceCache<BSGraphics::Texture>::Get   bsgraphicsresourcecache.h:78
namespace f4m_141d1f6f0 {
extern uint32_t DAT_146541f88;

class ID3D11ShaderResourceView;
class ID3D11Texture2D;
class ID3D11UnorderedAccessView;
class BSEventFlag;
class BSNonReentrantSpinLock;

namespace BSSmallBlockAllocatorUtil
{
template <uint32_t Size, class Allocator, class Lock>
class TLockingUserPool
{
public:
    void* Allocate();
};
}

namespace BSGraphics
{
struct ResourceCacheAllocator
{
};

struct TextureStreamData;

struct TextureHeader
{
    TextureHeader() : uiBits(0) {}
    uint64_t uiBits;
};

template <class T>
struct BSTAtomicValue
{
    BSTAtomicValue() : value(0) {}
    T value;
};

class Texture
{
public:
    Texture()
        : pSRView(nullptr)
        , pTexture2D(nullptr)
        , pUAView(nullptr)
        , pStreamData(nullptr)
        , pRequestEventToWait(nullptr)
        , uiRefCount(0)
    {
        uiCreationFrame = DAT_146541f88;
        uiMinLOD = 0;
        uiDegradeLevel = 0;
        usDesiredDegradeLevel = 0;
        usFlags = 0;
    }

    ID3D11ShaderResourceView* pSRView;
    ID3D11Texture2D* pTexture2D;
    ID3D11UnorderedAccessView* pUAView;
    TextureStreamData* pStreamData;
    BSEventFlag* pRequestEventToWait;
    TextureHeader Header;
    BSTAtomicValue<uint32_t> PendingRequests;
    uint32_t uiRefCount;
    uint32_t uiCreationFrame;
    uint8_t uiMinLOD;
    uint8_t uiDegradeLevel;
    uint8_t usDesiredDegradeLevel;
    uint8_t usFlags;
};

template <class T>
class ResourceCache
{
public:
    T* Get() const;

    char cAllocInstanceBuffer[64];
    BSSmallBlockAllocatorUtil::TLockingUserPool<64, ResourceCacheAllocator, BSNonReentrantSpinLock>* pAlloc;
};

// src: PC_PDB_2019 0x141d1f6f0
template <>
Texture* ResourceCache<Texture>::Get() const
{
    return new (pAlloc->Allocate()) Texture();
}
}
}   // namespace f4m_141d1f6f0

// @f4 0x141d1ffc0
// BSGraphics::RendererShadowState::Invalidate   bsgraphicsrenderer_win32.h:791
namespace f4m_141d1ffd0 {
void BSGraphics_RendererShadowState_Invalidate(uint64_t arg1)
{
    *reinterpret_cast<uint32_t*>(arg1) = 0xffffffffu;
    *reinterpret_cast<uint32_t*>(arg1 + 0x4) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x8) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0xc) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x10) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x14) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x1c) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x20) = 0xffff;
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = 0xff;
    uint64_t loopValue1 = arg1 + 0x2a0;
    uint64_t loopValue2 = static_cast<uint64_t>(16);
    for (;;) {
        *reinterpret_cast<uint64_t*>(loopValue1 - 0x140) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1 + 0x140) = static_cast<uint64_t>(0);
        *reinterpret_cast<uint64_t*>(loopValue1 + 0x280) = static_cast<uint64_t>(0);
        loopValue1 = loopValue1 + 0x8;
        loopValue2 = (loopValue2 - 1);
        if (loopValue2 != 0) {
            continue;
        } else {
            *reinterpret_cast<uint64_t*>(arg1 + 0x5e0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x5e8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x5f0) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x5f8) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x600) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x608) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x610) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x618) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x620) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x638) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x650) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x668) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x628) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x640) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x658) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x670) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x630) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x648) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x660) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x678) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x688) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x690) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x698) = static_cast<uint64_t>(0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x6a0) = static_cast<uint64_t>(0);
            return;
        }
    }
}
}   // namespace f4m_141d1ffd0
