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

// @f4 0x141d1f660
// BSGraphics::ResourceCache<BSGraphics::DynamicTriShape>::Get   bsgraphicsresourcecache.h:78
namespace f4m_141d1f670 {
// src: reasoned (a zeroed record)
struct Record_141d1f670
{
    Record_141d1f670() : unk00(NULL), unk08(NULL), unk10(NULL), unk18(0), unk20(0) {}

    void*    unk00; // 0x00
    void*    unk08; // 0x08
    void*    unk10; // 0x10
    uint32_t unk18; // 0x18
    uint32_t unk1C;
    uint32_t unk20; // 0x20
    uint32_t unk24;
};

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_2(void* pool); // allocates a record from the pool

// src: reasoned
struct Owner_141d1f670
{
    Record_141d1f670* BSGraphics_ResourceCache_Get_2();

    uint8_t unk00[0x40];
    void*   pool; // 0x40
};

// Allocates a new empty record from the owner's pool.
Record_141d1f670* Owner_141d1f670::BSGraphics_ResourceCache_Get_2()
{
    void* block = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_2(pool);
    return block ? new (block) Record_141d1f670() : NULL;
}
}   // namespace f4m_141d1f670

// @f4 0x141d1f6a0
// BSGraphics::ResourceCache<BSGraphics::LineShape>::Get   bsgraphicsresourcecache.h:78
namespace f4m_141d1f6b0 {
namespace BSGraphics {
// A line shape.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct LineShape {
    LineShape() : vertexBuffer(0), indexBuffer(0), vertexDesc(0), indexCount(0) {}

    void* vertexBuffer;
    void* indexBuffer;
    uint64_t vertexDesc;
    uint32_t indexCount;
};

// The pool new cache entries come from.  src: modding community (Buffout 4 PDB)
struct ResourcePool {
    // TLockingUserPool<32,...>::Allocate  // src: modding community (Buffout 4 PDB)
    void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_3();
};

// A cache of graphics resources.  src: modding community (Buffout 4 PDB)
template <class T>
class ResourceCache {
public:
    T* Get();

    uint8_t pad00[0x40];
    ResourcePool* pool;  // src: reasoned
};

// A new, empty entry.  src: modding community (Buffout 4 PDB, name); body src: reasoned
template <>
LineShape* ResourceCache<LineShape>::Get()
{
    void* memory = pool->BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_3();
    return memory ? new (memory) LineShape : 0;
}
}
}   // namespace f4m_141d1f6b0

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

// @f4 0x141d1f730
// BSGraphics::ResourceCache<BSGraphics::TriShape>::Get   bsgraphicsresourcecache.h:78
namespace f4m_141d1f740 {
struct Node_141d1f740
{
    Node_141d1f740() throw() : a(0), b(0), c(0), d(0) {}

    void* a;            // 0x00
    void* b;            // 0x08
    void* c;            // 0x10
    uint32_t d;         // 0x18
};

void* BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_3(void* pool);

class Owner_141d1f740
{
public:
    Node_141d1f740* BSGraphics_ResourceCache_Get_3();

    char pad00[0x40];
    void* pool;         // 0x40
};

Node_141d1f740* Owner_141d1f740::BSGraphics_ResourceCache_Get_3()
{
    void* memory = BSSmallBlockAllocatorUtil_TLockingUserPool_Allocate_3(pool);
    return memory ? new (memory) Node_141d1f740() : 0;
}
}   // namespace f4m_141d1f740

// @f4 0x141d1f990
// BSGraphics::Renderer::GetCustomShaderConstantGroup   bsgraphicsrenderer.inl:1524
namespace f4m_141d1f9a0 {
struct ID3D11Resource;
struct ID3D11Buffer;

struct D3D11_MAPPED_SUBRESOURCE {
    void* pData;
    uint32_t RowPitch;
    uint32_t DepthPitch;
};

enum D3D11_MAP {
    D3D11_MAP_READ = 1,
    D3D11_MAP_WRITE = 2,
    D3D11_MAP_READ_WRITE = 3,
    D3D11_MAP_WRITE_DISCARD = 4,
    D3D11_MAP_WRITE_NO_OVERWRITE = 5
};

struct ID3D11DeviceContext {
    virtual long __stdcall QueryInterface(const void* riid, void** object);
    virtual unsigned long __stdcall AddRef();
    virtual unsigned long __stdcall Release();
    virtual void __stdcall GetDevice(void** device);
    virtual long __stdcall GetPrivateData(const void* guid, uint32_t* size, void* data);
    virtual long __stdcall SetPrivateData(const void* guid, uint32_t size, const void* data);
    virtual long __stdcall SetPrivateDataInterface(const void* guid, const void* data);
    virtual void __stdcall VSSetConstantBuffers(uint32_t startSlot, uint32_t count, ID3D11Buffer* const* buffers);
    virtual void __stdcall PSSetShaderResources(uint32_t startSlot, uint32_t count, void* const* views);
    virtual void __stdcall PSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void __stdcall PSSetSamplers(uint32_t startSlot, uint32_t count, void* const* samplers);
    virtual void __stdcall VSSetShader(void* shader, void* const* instances, uint32_t count);
    virtual void __stdcall DrawIndexed(uint32_t indexCount, uint32_t startIndex, int32_t baseVertex);
    virtual void __stdcall Draw(uint32_t vertexCount, uint32_t startVertex);
    virtual long __stdcall Map(ID3D11Buffer* resource, uint32_t subresource, D3D11_MAP mapType, uint32_t mapFlags, D3D11_MAPPED_SUBRESOURCE* mapped);
};

namespace BSGraphics {

class ConstantGroup {
public:
    ID3D11Buffer* pBuffer;
    float* pData;
    bool DataIsCpuWorkBuffer;
};

// Per-thread renderer state.
struct ThreadState {
    uint64_t unk00;
    ID3D11Buffer* CustomConstantBuffers[64];    // 0x08, indexed by register count
    uint8_t unk208[0x1b50 - 0x208];
    ConstantGroup CustomConstantGroup;          // 0x1b50
};

}

extern __declspec(thread) BSGraphics::ThreadState* BSGraphics_pCurContext;
extern __declspec(thread) ID3D11DeviceContext* BSGraphics_pContext;

namespace BSGraphics {

class Renderer {
public:
    ConstantGroup* GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float** apfData);

    bool bSkipNextPresent;
};

// src: PC_PDB_2019 0x141d1f9a0
ConstantGroup* Renderer::GetCustomShaderConstantGroup(unsigned int auiNumRegisters, float** apfData)
{
    ThreadState* state = BSGraphics_pCurContext;
    ConstantGroup* group = &state->CustomConstantGroup;
    group->pBuffer = state->CustomConstantBuffers[auiNumRegisters];
    D3D11_MAPPED_SUBRESOURCE mappedData;
    BSGraphics_pContext->Map(group->pBuffer, 0, D3D11_MAP_WRITE_DISCARD, 0, &mappedData);
    *apfData = static_cast<float*>(mappedData.pData);
    return group;
}

}
}   // namespace f4m_141d1f9a0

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
