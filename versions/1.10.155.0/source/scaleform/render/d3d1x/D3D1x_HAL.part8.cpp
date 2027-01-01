#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <d3d11.h>

// @f4 0x14214f0b0
// Scaleform::Render::RenderBuffer::Release   render_buffer.h:83
namespace f4m_14214f0c0 {
// src: PC_PDB_2019 0x14214f0c0

namespace Scaleform
{
namespace Render
{

class RenderBuffer
{
public:
    virtual ~RenderBuffer();
    virtual void Release();

    volatile long m_refCount;   // +0x08
};

void RenderBuffer::Release()
{
    if (_InterlockedDecrement(&m_refCount) == 0)
        delete this;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14214f0c0

// @f4 0x14214f0d0
// Scaleform::Render::D3D1x::RenderSync::ReleaseFence   d3d1x_sync.h:267
namespace f4m_14214f0e0 {
extern "C" void Scaleform_RefCountImpl_Release(void* pFence);

struct FenceWrapper
{
    uint8_t pad0[0x8];
    volatile int refCount;
    uint8_t padc[0x4];
    void* pNext;
    void* pPrev;
};

struct RenderSync
{
    uint8_t pad0[0xb8];
    void* pDeviceContext;
    uint8_t padc0[0x8];
    FenceWrapper* pNextEndFrameFence;

    void D3D1x_RenderSync_ReleaseFence(uint64_t handle);
};

void RenderSync::D3D1x_RenderSync_ReleaseFence(uint64_t handle)
{
    if (handle != 0)
    {
        Scaleform_RefCountImpl_Release((FenceWrapper*)handle);
        if (((FenceWrapper*)handle)->refCount == 1)
        {
            ((FenceWrapper*)handle)->pNext = pNextEndFrameFence;
            ((FenceWrapper*)handle)->pPrev = &pDeviceContext;
            pNextEndFrameFence->pPrev = (FenceWrapper*)handle;
            pNextEndFrameFence = (FenceWrapper*)handle;
        }
    }
}
}   // namespace f4m_14214f0e0

// @f4 0x14214f130
// Scaleform::Render::RenderSync::ReleaseFence   render_sync.h:211
namespace f4m_14214f140 {
// Empty stub: returns immediately without touching any state.
void Render_RenderSync_ReleaseFence() {
}
}   // namespace f4m_14214f140

// @f4 0x14214f140
// Scaleform::ListNode<Scaleform::Render::FenceWrapper>::RemoveNode   sf_list.h:49
namespace f4m_14214f150 {
void Scaleform_ListNode_RemoveNode(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 0x18) = argument1[1];
  *(int64_t *)(argument1[1] + 0x10) = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_14214f150

// @f4 0x14214f170
// Scaleform::ListNode<Scaleform::Render::MeshCacheItem>::RemoveNode   sf_list.h:49
namespace f4m_14214f180 {
void Scaleform_ListNode_RemoveNode_2(int64_t *argument1)
{
  *(int64_t *)(*argument1 + 8) = argument1[1];
  *(int64_t *)argument1[1] = *argument1;
  *argument1 = -1;
  argument1[1] = -1;
  return;
}
}   // namespace f4m_14214f180

// @f4 0x14214f1a0
// Scaleform::Render::MeshCacheListSet::RemoveNode   render_meshcache.h:259
namespace f4m_14214f1b0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

struct MeshCacheItem
{
    MeshCacheItem* previous;
    MeshCacheItem* next;
    uint8_t unknown010[0x08];
    int32_t slotIndex;
    uint8_t unknown01c[0x04];
    uint8_t unknown020[0x20];
    int64_t size;
};

struct MeshCacheListSet
{
    uint8_t unknown000[0x08];
    struct ListSlot
    {
        uint8_t unknown000[0x10];
        int64_t unknown010;
    } Slots[6];
};

}

}

void Render_MeshCacheListSet_RemoveNode(Scaleform::Render::MeshCacheListSet* object, Scaleform::Render::MeshCacheItem* item)
{
    item->previous->next = item->next;
    item->next->previous = item->previous;
    int32_t slot = item->slotIndex;
    item->previous = (Scaleform::Render::MeshCacheItem*)(intptr_t)-1;
    item->next = (Scaleform::Render::MeshCacheItem*)(intptr_t)-1;
    object->Slots[slot].unknown010 -= item->size;
}
}   // namespace f4m_14214f1b0

// @f4 0x14214f1e0
// Scaleform::Render::Cxform::RequiresBlend   render_cxform.h:76
namespace f4m_14214f1f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

namespace Scaleform {
namespace Render {

class Cxform
{
public:
    float M[2][4];
    bool RequiresBlend() const;
};

}

}

extern float DAT_142c48d60;

bool Render_Cxform_RequiresBlend(const Scaleform::Render::Cxform* object)
{
    return DAT_142c48d60 > object->M[0][3];
}
}   // namespace f4m_14214f1f0

// @f4 0x14214f1f0
// Scaleform::Render::PrimitiveFill::RequiresBlend   render_primitive.h:685
namespace f4m_14214f200 {
struct Object;

struct Object
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

void Render_PrimitiveFillData_RequiresBlend(void*);

void Render_PrimitiveFill_RequiresBlend(Object* apArg1)
{
    Render_PrimitiveFillData_RequiresBlend(&apArg1->m10);
}
}   // namespace f4m_14214f200

// @f4 0x14214f200
// Scaleform::Render::PrimitiveFillData::RequiresBlend   render_primitive.h:579
namespace f4m_14214f210 {
struct Image_14214f210 {
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual int GetFormat();
};

struct PrimitiveFillData_14214f210 {
    int type;
    unsigned char unk04[3];
    unsigned char unk07;
    char unk08[8];
    Image_14214f210* textures[2];

    bool RequiresBlend() const;
};

// src: PC_PDB_2019 0x14214f210
bool PrimitiveFillData_14214f210::RequiresBlend() const {
    switch (type) {
    case 0:
    case 1:
        return false;
    case 2:
        return unk07 != 0xff;
    case 5:
    case 9:
    case 11:
        for (int i = 0; i < 2; ++i) {
            if (textures[i]) {
                switch (textures[i]->GetFormat()) {
                case 3:
                case 4:
                case 54:
                case 56:
                case 63:
                case 200:
                    break;
                default:
                    return true;
                }
            }
        }
        return false;
    default:
        return true;
    }
}
}   // namespace f4m_14214f210

// @f4 0x14214f3c0
// Scaleform::ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::Reserve   sf_array.h:114
namespace f4m_14214f3d0 {
namespace Scaleform {
typedef unsigned __int64 UPInt;

struct AllocInfo
{
    AllocInfo(unsigned statId) : StatId(statId) {}
    unsigned StatId;
};

// Only the slots this function calls are named.
class MemoryHeap
{
public:
    virtual void Virtual00();
    virtual void Virtual01();
    virtual void Virtual02();
    virtual void Virtual03();
    virtual void Virtual04();
    virtual void Virtual05();
    virtual void Virtual06();
    virtual void Virtual07();
    virtual void Virtual08();
    virtual void Virtual09();
    virtual void* Alloc(UPInt size, const AllocInfo* info);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void Virtual13();
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
};

}

// Scaleform::Memory::pGlobalHeap (no symbol in the shared map)
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template <int MinCapacity, int Granularity, bool NeverShrink>
struct ArrayConstPolicy
{
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    bool NeverShrinking() const { return NeverShrink; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};
}

namespace Scaleform {
template <class C>
class Ptr
{
    C* pObject;
};

namespace Render {
class BlendPrimitive;

class RenderTarget;

class HAL
{
public:
    struct BlendStackEntry
    {
        Scaleform::Ptr<Scaleform::Render::BlendPrimitive> pPrimitive;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pRenderTarget;
        Scaleform::Ptr<Scaleform::Render::RenderTarget> pLayerAlpha;
        bool LayerAlphaCleared;
        bool NoLayerParent;
    };
};
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x14214f3d0
template <>
void ArrayDataBase<Scaleform::Render::HAL::BlendStackEntry, AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2>, ArrayConstPolicy<0, 8, true>>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::Render::HAL::BlendStackEntry, 2> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
    if (newCapacity < Policy.GetMinCapacity())
        newCapacity = Policy.GetMinCapacity();
    if (newCapacity == 0) {
        if (Data) {
            Allocator::Free(Data);
            Data = 0;
        }
        Policy.SetCapacity(0);
    } else {
        UPInt gran = Policy.GetGranularity();
        newCapacity = (newCapacity + gran - 1) / gran * gran;
        if (Data) {
            Data = (Scaleform::Render::HAL::BlendStackEntry*)Allocator::Realloc(Data, sizeof(Scaleform::Render::HAL::BlendStackEntry) * newCapacity);
        } else {
            Data = (Scaleform::Render::HAL::BlendStackEntry*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::Render::HAL::BlendStackEntry) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_14214f3d0

// @f4 0x14214f470
// Scaleform::ArrayDataBase<Scaleform::Render::HAL::RenderTargetEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::Reserve   sf_array.h:114
namespace f4m_14214f480 {
// src: PC_PDB_2019 0x14214f480 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct, the allocation request's statistics id)
    struct AllocInfo
    {
        explicit AllocInfo(unsigned statId) : StatId(statId) {}

        unsigned StatId;
    };

    // src: PDB 1.10.155 (class and its virtual slots; the slots before Realloc are named by their position only)
    class MemoryHeap
    {
    public:
        virtual void slot0() = 0;
        virtual void slot1() = 0;
        virtual void slot2() = 0;
        virtual void slot3() = 0;
        virtual void slot4() = 0;
        virtual void slot5() = 0;
        virtual void slot6() = 0;
        virtual void slot7() = 0;
        virtual void slot8() = 0;
        virtual void slot9() = 0;
        virtual void slot10() = 0;
        virtual void* Realloc(void* oldPtr, size_t newSize) = 0;
        virtual void Free(void* ptr) = 0;
        // the compiler lays overloaded virtuals out in reverse declaration order: the three-argument form comes first so that it takes the later slot
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo* info) = 0;
        virtual void* AllocAutoHeap(const void* thisPtr, size_t size, size_t align, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (class, the static allocation entry points)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* thisPtr, size_t size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(oldPtr, newSize); }
        static void Free(void* ptr) { Scaleform_Memory_pGlobalHeap->Free(ptr); }
    };

    // src: PDB 1.10.155 (struct template, allocation through the local heap)
    template <class T, int StatTag>
    struct AllocatorLH
    {
        static void* Alloc(const void* heapAddr, size_t size) { return Memory::AllocAutoHeap(heapAddr, size, AllocInfo(StatTag)); }
        static void* Realloc(void* oldPtr, size_t newSize) { return Memory::Realloc(oldPtr, newSize); }
        static void Free(void* ptr) { Memory::Free(ptr); }
        static bool IsMovable() { return true; }
    };

    // src: PDB 1.10.155 (struct template, member Capacity)
    template <int MinCap, int Gran, bool NoShrink>
    struct ArrayConstPolicy
    {
        size_t GetMinCapacity() const { return MinCap; }
        size_t GetGranularity() const { return Gran; }
        bool NeverShrinking() const { return NoShrink; }
        size_t GetCapacity() const { return Capacity; }
        void SetCapacity(size_t capacity) { Capacity = capacity; }

        size_t Capacity;
    };

    // src: PDB 1.10.155 (struct template, members Data, Size, Policy)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, size_t newCapacity);

        T* Data;
        size_t Size;
        PolicyT Policy;
    };

    namespace Render
    {
        class HAL
        {
        public:
            // src: PDB 1.10.155 (struct, size 0x310; the members are not used here)
            struct RenderTargetEntry
            {
                unsigned char unknown000[0x310];
            };
        };
    }

    template <>
    void ArrayDataBase<Render::HAL::RenderTargetEntry, AllocatorLH<Render::HAL::RenderTargetEntry, 2>, ArrayConstPolicy<0, 8, true> >::Reserve(const void* pheapAddr, size_t newCapacity)
    {
        typedef AllocatorLH<Render::HAL::RenderTargetEntry, 2> Allocator;

        if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
            return;
        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        if (newCapacity == 0)
        {
            if (Data)
            {
                Allocator::Free(Data);
                Data = 0;
            }
            Policy.SetCapacity(0);
        }
        else
        {
            size_t gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
                Data = (Render::HAL::RenderTargetEntry*)Allocator::Realloc(Data, sizeof(Render::HAL::RenderTargetEntry) * newCapacity);
            else
                Data = (Render::HAL::RenderTargetEntry*)Allocator::Alloc(pheapAddr, sizeof(Render::HAL::RenderTargetEntry) * newCapacity);
            Policy.SetCapacity(newCapacity);
        }
    }
}
}   // namespace f4m_14214f480

// @f4 0x14214f520
// Scaleform::ArrayData<Scaleform::Render::HAL::BlendStackEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::BlendStackEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::Resize   sf_array.h:234
namespace f4m_14214f530 {
void Scaleform_ArrayDataBase_ResizeNoConstruct(void* array, void* self, uint64_t newSize);

struct Element32_14214f530 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct ArrayOwner_14214f530 {
    Element32_14214f530* data;
    uint64_t size;
};

void Scaleform_ArrayData_Resize(ArrayOwner_14214f530* array, uint64_t newSize)
{
    uint64_t oldSize = array->size;
    Scaleform_ArrayDataBase_ResizeNoConstruct(array, array, newSize);

    if (newSize > oldSize) {
        Element32_14214f530* element = &array->data[oldSize];
        uint64_t remaining = newSize - oldSize;
        if (remaining != 0) {
            do {
                if (element != 0) {
                    element->unk00 = 0;
                    element->unk08 = 0;
                    element->unk10 = 0;
                }
                ++element;
            } while (--remaining != 0);
        }
    }
}
}   // namespace f4m_14214f530

// @f4 0x14214f590
// Scaleform::ArrayData<Scaleform::Render::HAL::RenderTargetEntry,Scaleform::AllocatorLH<Scaleform::Render::HAL::RenderTargetEntry,2>,Scaleform::ArrayConstPolicy<0,8,1> >::Resize   sf_array.h:234
namespace f4m_14214f5a0 {
struct Container_14214f5a0 {
    uint8_t* data;       
    uint64_t count;      
};

void Scaleform_ArrayDataBase_ResizeNoConstruct_2(Container_14214f5a0* container, Container_14214f5a0* unused, uint64_t newCount);
void Scaleform_ConstructorMov_ConstructArray(void* element, uint64_t count);

void Scaleform_ArrayData_Resize_2(Container_14214f5a0* container, uint64_t newCount)
{
    uint64_t oldCount = container->count;
    Scaleform_ArrayDataBase_ResizeNoConstruct_2(container, container, newCount);
    if (newCount > oldCount)
        Scaleform_ConstructorMov_ConstructArray(container->data + oldCount * 0x310, newCount - oldCount);
}
}   // namespace f4m_14214f5a0
