#include "f4_common.h"
#include <stdint.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <cstdint>
#include <stddef.h>
#include <intrin.h>
#include <type_traits>
#include <string.h>

// @f4 0x1423296c0
// Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Pr   sf_hash.h:392
namespace f4m_1423296d0 {
struct FUN_1423296d0_Key {
    uint32_t first;
    uint32_t second;
    uint8_t lowByte;
    uint8_t highByte;
    char unknown0A[6];
    uint64_t third;
    uint64_t fourth;
    uint32_t* fifth;

    uint64_t Hash() const
    {
        uint32_t bytes = (uint32_t)((highByte << 2) ^ lowByte) << 2;
        return (uint64_t)bytes ^ *fifth ^ (third >> 2) ^ second ^ fourth ^ first;
    }
};

struct FUN_1423296d0_Entry {
    char unknown0[0x10];
    void* value;
};

struct FUN_1423296d0_TableData {
    char unknown0[8];
    uint64_t sizeMask;
    FUN_1423296d0_Entry entries[1];
};

struct FUN_1423296d0_Set {
    FUN_1423296d0_TableData* table;

    int64_t Scaleform_HashSetBase_findIndexCore_2(const FUN_1423296d0_Key& key, uint64_t hash);
    bool Scaleform_HashSetBase_GetAlt_2(const FUN_1423296d0_Key& key, void** out);
};

// Looks the key up in the hash table and stores the entry's value in the output when it is present.
bool FUN_1423296d0_Set::Scaleform_HashSetBase_GetAlt_2(const FUN_1423296d0_Key& key, void** out)
{
    if (table) {
        uint64_t hash = key.Hash();
        hash &= table->sizeMask;
        int64_t index = Scaleform_HashSetBase_findIndexCore_2(key, hash);
        if (index >= 0) {
            if (out) {
                *out = table->entries[index].value;
            }
            return true;
        }
    }
    return false;
}
}   // namespace f4m_1423296d0

// @f4 0x142329860
// Scaleform::HashSetBase<Scaleform::Render::PrimitiveFill *,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::Render::PrimitiveFill::PtrHashFunctor,Scaleform::AllocatorLH<Scaleform::Render::Pr   sf_hash.h:291
namespace f4m_142329870 {
// src: PC_PDB_2019 0x142329870 (function name, parameter names)
// src: PDB 1.10.155 (class, struct and member names, template arguments and layouts of the stand-in types; the gaps are named by offset)
namespace Scaleform
{
    // src: PDB 1.10.155 (struct template, the allocator argument)
    template <class T, int StatTag>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (class template, members NextInChain, HashValue, Value)
    template <class ValT, class HashT>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const HashsetCachedEntry& src) : NextInChain(src.NextInChain), HashValue(src.HashValue), Value(src.Value) {}

        bool IsEmpty() const { return NextInChain == -2; }
        bool IsEndOfChain() const { return NextInChain == -1; }
        size_t GetCachedHash(size_t) const { return HashValue; }
        void Clear() { NextInChain = -2; }

        ptrdiff_t NextInChain;
        size_t HashValue;
        ValT Value;
    };

    namespace Render
    {
        // src: PDB 1.10.155 (struct, the fill kind and the colour word)
        enum PrimitiveFillType
        {
            PrimFill_None
        };

        // src: PDB 1.10.155 (struct, member Raw)
        struct Color
        {
            unsigned long ToColor32() const { return Raw; }

            unsigned long Raw;
        };

        // src: PDB 1.10.155 (struct, member Fill)
        struct ImageFillMode
        {
            unsigned char Fill;
        };

        // src: PDB 1.10.155 (class, referred to through pointers only)
        class Texture;

        // src: PDB 1.10.155 (class template, member pObject)
        template <class ObjT>
        class Ptr
        {
        public:
            ObjT* GetPtr() const { return pObject; }

            ObjT* pObject;
        };

        // src: PDB 1.10.155 (class, member Size)
        class VertexFormat
        {
        public:
            unsigned Size;
        };

        // src: PDB 1.10.155 (struct, members Type, SolidColor, FillModes, Textures, pFormat and the comparison)
        struct PrimitiveFillData
        {
            size_t GetHashValue() const
            {
                return Type ^ SolidColor.ToColor32() ^
                       (FillModes[0].Fill << 2) ^ (FillModes[1].Fill << 4) ^
                       (((size_t)Textures[0].GetPtr()) >> 2) ^ ((size_t)Textures[1].GetPtr()) ^
                       pFormat->Size;
            }

            PrimitiveFillType Type;
            Color SolidColor;
            ImageFillMode FillModes[2];
            unsigned char unknown00a[6];
            Ptr<Texture> Textures[2];
            const VertexFormat* pFormat;
        };

        // src: PDB 1.10.155 (class, member Data after the reference-counting head, the hash functor)
        class PrimitiveFill
        {
        public:
            struct PtrHashFunctor
            {
                size_t operator()(const PrimitiveFill* fill) const { return fill->GetHashValue(); }
                size_t operator()(const PrimitiveFillData& data) const { return data.GetHashValue(); }
            };

            size_t GetHashValue() const { return Data.GetHashValue(); }
            const PrimitiveFillData& GetData() const { return Data; }

            unsigned char unknown000[0x10];
            PrimitiveFillData Data;
        };

    }

    // src: PDB 1.10.155 (class template, member pTable, the table header)
    template <class ValT, class HashT, class AltHashT, class AllocT, class EntryT>
    class HashSetBase
    {
    public:
        template <class KeyT>
        void RemoveAlt(const KeyT& key);

        struct TableType
        {
            size_t EntryCount;
            size_t SizeMask;
        };
        TableType* pTable;

    private:
        EntryT& E(size_t index) { return *(((EntryT*)(pTable + 1)) + index); }
    };

    template <>
    template <>
    void HashSetBase<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor, Render::PrimitiveFill::PtrHashFunctor,
        AllocatorLH<Render::PrimitiveFill*, 2>, HashsetCachedEntry<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> >::
        RemoveAlt<Render::PrimitiveFill*>(Render::PrimitiveFill* const& key)
    {
        typedef HashsetCachedEntry<Render::PrimitiveFill*, Render::PrimitiveFill::PtrHashFunctor> Entry;

        if (pTable == 0)
            return;

        size_t hashValue = Render::PrimitiveFill::PtrHashFunctor()(key);
        ptrdiff_t index = hashValue & pTable->SizeMask;

        Entry* entry = &E(index);
        if (entry->IsEmpty() || (entry->GetCachedHash(pTable->SizeMask) != (size_t)index))
            return;

        ptrdiff_t homeIndex = index;
        ptrdiff_t priorIndex = -1;

        while ((entry->GetCachedHash(pTable->SizeMask) != (size_t)homeIndex) || !(entry->Value == key))
        {
            priorIndex = index;
            index = entry->NextInChain;
            if (index == -1)
                return;
            entry = &E(index);
        }

        if (homeIndex == index)
        {
            if (!entry->IsEndOfChain())
            {
                Entry* follower = &E(entry->NextInChain);
                entry->Clear();
                new (entry) Entry(*follower);
                entry = follower;
            }
        }
        else
        {
            E(priorIndex).NextInChain = entry->NextInChain;
        }

        entry->Clear();
        pTable->EntryCount--;
    }
}
}   // namespace f4m_142329870

// @f4 0x14232a320
// Scaleform::Render::CacheablePrimitive::CacheablePrimitive   render_primitive.cpp:952
namespace f4m_14232a330 {
extern const unsigned char DAT_142d274a0[];
extern const unsigned char DAT_142eeb118[];
extern const unsigned char DAT_142eeb130[];

namespace Scaleform {

class RefCountImplCore {
public:
    void** vftable;
    volatile int RefCount;
};

namespace Render {

template <class T, int Stat>
class RefCountBaseStatImpl : public RefCountImplCore {};

template <class T, int Stat>
class RefCountBase : public RefCountBaseStatImpl<T, Stat> {};

class RenderTarget {
public:
    void** vftable;
};

template <class T>
struct Ptr_32a330 {
    T* pObject;
};

class RenderQueueItem {
public:
    class Interface {
    public:
        void** vftable;
    };
};

class CacheablePrimitive : public RefCountBase<CacheablePrimitive, 67>, public RenderQueueItem::Interface {
public:
    enum CacheState {
        Cache_Uncached = 0
    };

    CacheState Caching;
    Ptr_32a330<RenderTarget> CacheResults[2];
    void* PrimitiveAreaData;
    int64_t PrimitiveAreaSize;
    int64_t PrimitiveAreaCapacity;
    bool MaskPresent;

    CacheablePrimitive(bool masksPresent);
};

}
}

// src: PC_PDB_2019 0x14232a330
Scaleform::Render::CacheablePrimitive::CacheablePrimitive(bool masksPresent)
{
    RefCountImplCore* core = (RefCountImplCore*)this;
    core->vftable = (void**)DAT_142d274a0;
    core->RefCount = 1;
    core->vftable = (void**)DAT_142eeb118;
    ((RenderQueueItem::Interface*)this)->vftable = (void**)DAT_142eeb130;

    Ptr_32a330<RenderTarget>* pres = CacheResults;
    pres[0].pObject = nullptr;
    pres[1].pObject = nullptr;
    PrimitiveAreaData = nullptr;
    PrimitiveAreaSize = 0;
    PrimitiveAreaCapacity = 0;
    MaskPresent = masksPresent;
    Caching = Cache_Uncached;

    __int64 count = 2;
    while (count != 0) {
        if (pres->pObject != nullptr) {
            ((void(*)(RenderTarget*))pres->pObject->vftable[2])(pres->pObject);
        }
        pres->pObject = nullptr;
        ++pres;
        --count;
    }

    ((void(*)(CacheablePrimitive*, bool))core->vftable[1])(this, false);
}
}   // namespace f4m_14232a330

// @f4 0x14232a3c0
// Scaleform::Render::ComplexMesh::ComplexMesh   render_primitive.cpp:771
namespace f4m_14232a3d0 {
namespace Scaleform { namespace Render {
class Renderer2DImpl;
class MeshProvider;
class PrimitiveFillManager;
template<typename T> class Matrix2x4;

class MeshBase {
public:
    MeshBase(Renderer2DImpl* renderer, MeshProvider* meshProvider, Matrix2x4<float> const& viewMatrix, float morphRatio, unsigned int layer, unsigned int meshGenFlags);
};

class ComplexMesh_32a3d0 : public MeshBase {
public:
    ComplexMesh_32a3d0(Renderer2DImpl* renderer, MeshProvider* meshProvider, PrimitiveFillManager* fillManager, Matrix2x4<float> const& viewMatrix, float morphRatio, unsigned int layer, unsigned int meshGenFlags);
};
}}

extern const void* const DAT_142eeb0f0;
extern const void* const DAT_142eeb100;

struct Matrix2x4f {
    float M[2][4];
    void SetIdentity() {
        M[0][0] = 1.0f; M[0][1] = 0.0f; M[0][2] = 0.0f; M[0][3] = 0.0f;
        M[1][0] = 0.0f; M[1][1] = 1.0f; M[1][2] = 0.0f; M[1][3] = 0.0f;
    }
};

struct ComplexMeshLayout {
    const void* vtable;
    char pad08[0x08];
    const void* unk10;
    char pad18[0x88];
    void* unkA0;
    void* unkA8;
    void* unkB0;
    void* unkB8;
    uint8_t unkC0;
    char padC1[0x0f];
    Matrix2x4f VertexMatrix;
    void* unkF0;
    void* unkF8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
};

// src: PC_PDB_2019 0x14232a3d0
Scaleform::Render::ComplexMesh_32a3d0::ComplexMesh_32a3d0(
    Scaleform::Render::Renderer2DImpl* renderer,
    Scaleform::Render::MeshProvider* meshProvider,
    Scaleform::Render::PrimitiveFillManager* fillManager,
    Scaleform::Render::Matrix2x4<float> const& viewMatrix,
    float morphRatio,
    unsigned int layer,
    unsigned int meshGenFlags)
    : MeshBase(renderer, meshProvider, viewMatrix, morphRatio, layer, meshGenFlags)
{
    ComplexMeshLayout* self = (ComplexMeshLayout*)this;
    self->vtable = &DAT_142eeb0f0;
    self->unk10 = &DAT_142eeb100;
    (&self->unkA0)[0] = 0;
    self->unkA8 = 0;
    self->unkB0 = fillManager;
    self->unkB8 = 0;
    self->unkC0 = 0;
    self->VertexMatrix.SetIdentity();
    self->unkF0 = 0;
    self->unkF8 = 0;
    self->unk100 = 0;
    self->unk108 = 0;
    self->unk110 = 0;
    self->unk118 = 0;
    self->unk120 = 0;
    self->unk128 = 0;
    self->unk130 = 0;
}
}   // namespace f4m_14232a3d0

// @f4 0x14232a510
// Scaleform::Render::FillData::FillData   render_primitive.cpp:469
namespace f4m_14232a520 {
struct Object;
struct Arg2;

struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned __int64 u8;
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
	char* p18;
};

struct Arg2
{
	unsigned char u0;
};

extern char Render_VertexXY16iCF32_Format[];

Object* Render_FillData_ctor(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2)
{
	apThis->u0 = 4;
	apThis->u8 = auiArg1;
	apThis->u10 = 6;
	apThis->u14 = (unsigned char)apArg2->u0;
	apThis->p18 = Render_VertexXY16iCF32_Format;
	return apThis;
}
}   // namespace f4m_14232a520

// @f4 0x14232a630
// Scaleform::Render::Mesh::Mesh   render_primitive.cpp:36
namespace f4m_14232a640 {
// src: PC_PDB_2019 0x14232a640

extern const void* const DAT_142eeb080[];
extern const void* const DAT_142eeb090[];

namespace Scaleform {
namespace Render {

class Renderer2DImpl;
class MeshProvider;

class Matrix2x4Data {
public:
    float M[2][4];
};

template <class T>
class Matrix2x4 : public Matrix2x4Data {
public:
    void SetIdentity()
    {
        M[0][0] = 1.0f;
        M[0][1] = 0.0f;
        M[0][2] = 0.0f;
        M[0][3] = 0.0f;
        M[1][0] = 0.0f;
        M[1][1] = 1.0f;
        M[1][2] = 0.0f;
        M[1][3] = 0.0f;
    }
};

class ArrayReserveLH_Mov {
public:
    void* pData;
    uint64_t sizeAndCapacity[3];
};

class MeshBase {
public:
    const void* const* objectDispatch;
    uint32_t referenceCount;
    const void* const* renderDispatch;
    uint64_t baseState[17];

    MeshBase(Renderer2DImpl* prenderer, MeshProvider* provider,
             const Matrix2x4<float>& viewMatrix, float morphRatio,
             unsigned layer, unsigned meshGenFlags);
};

class Mesh : public MeshBase {
public:
    ArrayReserveLH_Mov cacheItems;
    Matrix2x4<float> vertexMatrix;
    bool largeMesh;

    Mesh(Renderer2DImpl* prenderer, MeshProvider* provider,
         const Matrix2x4<float>& viewMatrix, float morphRatio,
         unsigned layer, unsigned meshGenFlags);
};

Mesh::Mesh(Renderer2DImpl* prenderer, MeshProvider* provider,
           const Matrix2x4<float>& viewMatrix, float morphRatio,
           unsigned layer, unsigned meshGenFlags)
    : MeshBase(prenderer, provider, viewMatrix, morphRatio, layer, meshGenFlags)
{
    objectDispatch = DAT_142eeb080;
    renderDispatch = DAT_142eeb090;
    cacheItems.pData = 0;
    vertexMatrix.SetIdentity();
    largeMesh = false;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14232a640

// @f4 0x14232a850
// Scaleform::Render::Primitive::Primitive   render_primitive.cpp:490
namespace f4m_14232a860 {
extern unsigned char DAT_142d274a0[];
extern unsigned char DAT_142eeb0d0[];
extern unsigned char DAT_142eeb0d8[];
extern unsigned char Primitive_CreateCount[];
extern unsigned char Primitive_Total[];

struct PrimitiveHead_14232a860
{
    void* volatile vptr; // +0x0
    volatile int refCount; // +0x8
};

__int64 Render_Primitive_ctor(__int64 a0, __int64 a1, __int64 a2)
{
    __int64 v1001;
    __int64 v1002;
    __int64 v1003;
    __int64 v1004;
    unsigned int v1005;
    unsigned int v1006;
    unsigned int v1007;
    unsigned char v1008;
    unsigned char v1009;
    unsigned char v1010;
    __int64 v1011;
    __int64 v1012;
    v1001 = (__int64)((__int64)DAT_142d274a0);
    ((PrimitiveHead_14232a860*)a0)->vptr = (void*)DAT_142d274a0;
    *(__int64*)((char*)((__int64)(a0)) + 24) = (__int64)((__int64)(a1));
    v1002 = (__int64)((__int64)DAT_142eeb0d0);
    ((PrimitiveHead_14232a860*)a0)->refCount = 1;
    ((PrimitiveHead_14232a860*)a0)->vptr = (void*)DAT_142eeb0d0;
    v1003 = (__int64)((__int64)DAT_142eeb0d8);
    *(__int64*)((char*)((__int64)(a0)) + 16) = (__int64)(v1003);
    if ((__int64)(a2) != (__int64)0) {
        *(int*)((char*)((__int64)(a2)) + 8) += (int)1;
    }
    v1004 = (__int64)((__int64)(a0) + (__int64)40);
    *(__int64*)((char*)((__int64)(a0)) + 32) = (__int64)((__int64)(a2));
    *(__int64*)((char*)(v1004)) = (__int64)(v1004);
    *(__int64*)((char*)(v1004) + 8) = (__int64)(v1004);
    v1005 = (unsigned int)(*(int*)((char*)((__int64)(a2)) + 16));
    v1006 = (unsigned int)(v1005 + (unsigned int)(-5));
    if (v1006 <= (unsigned int)5) {
        v1007 = (unsigned int)(v1005 + (unsigned int)(-9));
        v1008 = (unsigned char)(v1007 <= (unsigned int)1);
        v1009 = (unsigned char)(v1008 + (unsigned char)1);
    } else {
        v1009 = (unsigned char)((unsigned char)0);
    }
    *(int*)Primitive_CreateCount = (int)((int)(*(int*)Primitive_CreateCount) + (int)1);
    *(int*)Primitive_Total = (int)((int)(*(int*)Primitive_Total) + (int)1);
    v1010 = (unsigned char)(v1009 + (unsigned char)1);
    *(unsigned char*)((char*)((__int64)(a0)) + 56) = (unsigned char)(v1010);
    v1011 = (unsigned int)((unsigned int)0);
    *(__int64*)((char*)((__int64)(a0)) + 64) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)(a0)) + 72) = (__int64)(v1011);
    *(__int64*)((char*)((__int64)(a0)) + 80) = (__int64)(v1011);
    *(int*)((char*)((__int64)(a0)) + 88) = (int)((unsigned int)(v1011));
    v1012 = (__int64)((__int64)(a0));
    return (__int64)(v1012);
}
}   // namespace f4m_14232a860

// @f4 0x14232ae80
// Scaleform::Render::CacheablePrimitive::~CacheablePrimitive   render_primitive.cpp:957
namespace f4m_14232ae90 {
struct StringData;
void MatrixPoolImpl_DataHeader_Release(StringData* data) throw();

struct StringHandle
{
    StringData* data;
};

extern StringHandle MatrixPoolImpl_HMatrix_NullHandle;

struct ScaleformHeap
{
    const void* const* dispatch;

    void Free(void* memory) throw()
    {
        typedef void (*FreeFunction)(ScaleformHeap*, void*);
        reinterpret_cast<FreeFunction>(dispatch[12])(this, memory);
    }
};

extern ScaleformHeap* Scaleform_Memory_pGlobalHeap;

struct Resource
{
    virtual ~Resource();
    virtual void AddRef();
    virtual void Release();
};

struct ResourceReference
{
    Resource* resource;

    void Reset()
    {
        if (resource)
            resource->Release();
        resource = 0;
    }

    void Release()
    {
        if (resource)
            resource->Release();
    }
};

struct StringArray
{
    StringHandle** entries;
    size_t count;

    __forceinline void Destroy()
    {
        size_t remaining = count;
        StringHandle** current = entries + remaining - 1;
        if (remaining)
        {
            do
            {
                StringHandle* handle = *current;
                if (handle != &MatrixPoolImpl_HMatrix_NullHandle)
                    MatrixPoolImpl_DataHeader_Release(handle->data);
                --current;
            } while (--remaining);
        }
        Scaleform_Memory_pGlobalHeap->Free(entries);
    }
};

struct ResourceOwner
{
    const void* vtable;
    uintptr_t referenceCount;
    const void* providerVtable;
    void* provider;
    ResourceReference resources[2];
    StringArray names;
};

extern const void* DAT_142eeb118;
extern const void* DAT_142eeb130;
extern const void* DAT_142eeb0a8;
void Scaleform_RefCountImplCore_dtor(ResourceOwner* owner);

void Render_CacheablePrimitive_dtor(ResourceOwner* owner)
{
    owner->vtable = &DAT_142eeb118;
    owner->providerVtable = &DAT_142eeb130;

    ResourceReference* resource = owner->resources;
    size_t remaining = 2;
    do
    {
        resource->Reset();
        ++resource;
    } while (--remaining);

    owner->names.Destroy();

    resource = owner->resources + 2;
    int32_t last = 1;
    do
    {
        (--resource)->Release();
    } while (--last >= 0);

    owner->providerVtable = &DAT_142eeb0a8;
    return Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace f4m_14232ae90

// @f4 0x14232af70
// Scaleform::Render::ComplexMesh::~ComplexMesh   render_primitive.cpp:774
namespace f4m_14232af80 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct ComplexMesh;
struct Object2_14232af80;
struct Object3_14232af80;
struct Object4_14232af80;
struct Object5_14232af80;
struct Object6_14232af80;
struct Object7_14232af80;

struct ComplexMesh
{
    ~ComplexMesh();
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x40];
    Object7_14232af80* m58; // +0x58
    void* m60; // +0x60
    uint8_t pad68[0x38];
    Object2_14232af80* ma0; // +0xa0
    Object3_14232af80* ma8; // +0xa8
    uint8_t padb0[0x8];
    void* mb8; // +0xb8
    uint8_t padc0[0x30];
    unsigned char mf0; // +0xf0
    uint8_t padf1[0x17];
    void* m108; // +0x108
    uint8_t pad110[0x10];
    void* m120; // +0x120
    unsigned __int64 m128; // +0x128
};

struct Object2_14232af80
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object3_14232af80
{
    void* m0; // +0x0
};

struct Object4_14232af80
{
    Object5_14232af80* m0; // +0x0
};

struct Object5_14232af80
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

struct Object6_14232af80
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void* vf12(void*);
};

struct Object7_14232af80
{
    virtual void vf0();
    virtual void vf1();
    virtual void* vf2();
};

extern Object6_14232af80* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142eeb040[];
extern unsigned char DAT_142eeb0f0[];
extern unsigned char DAT_142eeb100[];
void Scaleform_RefCountImplCore_dtor(void*);
void* Scaleform_RefCountImpl_Release(void*);
void* Scaleform_ArrayDataBase_dtor_4(void*);
void* Render_MeshCacheItem_NotifyMeshRelease(void*, void*);

// src: PC_PDB_2019 0x14232af80
ComplexMesh::~ComplexMesh()
{
    this->m0 = DAT_142eeb0f0;
    this->m10 = DAT_142eeb100;
    if (this->ma0 != 0)
    {
        this->ma0->m8 = this->ma8;
        this->ma8->m0 = this->ma0;
        (*(__int64*)&this->ma0) = -1;
        (*(__int64*)&this->ma8) = -1;
    }
    if (this->mb8 != 0)
    {
        Render_MeshCacheItem_NotifyMeshRelease(this->mb8, this);
    }
    unsigned __int64 value4 = this->m128;
    void* value6 = (uint8_t*)this->m120 + (this->m128 - 1) * 8;
    Object4_14232af80* cur = (Object4_14232af80*)value6;
    unsigned __int64 cur2 = value4;
    while ((cur2) != 0)
    {
        if (cur->m0 != 0)
        {
            cur->m0->vf2();
        }
        cur = (Object4_14232af80*)((uint8_t*)cur - 0x8);
        cur2 = cur2 - 1;
    }
    Scaleform_Memory_pGlobalHeap->vf12(this->m120);
    Scaleform_Memory_pGlobalHeap->vf12(this->m108);
    Scaleform_ArrayDataBase_dtor_4(&this->mf0);
    if (this->m60 != 0)
    {
        Scaleform_RefCountImpl_Release(this->m60);
    }
    if (this->m58 != 0)
    {
        this->m58->vf2();
    }
    this->m10 = DAT_142eeb040;
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace f4m_14232af80

// @f4 0x14232b0d0
// Scaleform::Render::Mesh::~Mesh   render_primitive.cpp:40
namespace f4m_14232b0e0 {
struct MeshCacheItem14232b0e0;
struct Mesh14232b0e0;

struct NodeLink14232b0e0
{
    void* unk00;
    void* unk08;
    void* unk10;
};

struct RefCountVImpl14232b0e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void Release();
};

struct Deallocator14232b0e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void Deallocate(void* data);
};

struct Mesh14232b0e0
{
    void* unk00;
    uint8_t unk08[8];
    void* unk10;
    NodeLink14232b0e0* prev;
    NodeLink14232b0e0* next;
    uint64_t unk28;
    uint8_t unk30[0x28];
    RefCountVImpl14232b0e0* unk58;
    void* unk60;
    uint8_t unk68[0x38];
    uint64_t count;
    void** first;
    void* second;
};

extern unsigned char DAT_142eeb040[];
extern unsigned char DAT_142eeb080[];
extern unsigned char DAT_142eeb090[];
extern Deallocator14232b0e0* Scaleform_Memory_pGlobalHeap;

extern "C" void Render_MeshCacheItem_NotifyMeshRelease(MeshCacheItem14232b0e0* item, Mesh14232b0e0* mesh);
extern "C" void Scaleform_RefCountImpl_Release(void* arg);
extern "C" void Scaleform_RefCountImplCore_dtor(Mesh14232b0e0* mesh);

// src: PC_PDB_2019 0x14232b0e0
void Render_Mesh_dtor(Mesh14232b0e0* obj)
{
    void** items;
    uint64_t count = obj->count;
    Mesh14232b0e0* self = obj;

    obj->unk00 = DAT_142eeb080;
    obj->unk10 = DAT_142eeb090;

    if (count > 2)
        items = obj->first;
    else
        items = (void **)(&obj->first);

    while (count != 0) {
        MeshCacheItem14232b0e0* item = (MeshCacheItem14232b0e0*)*items;
        --count;
        if (item != 0)
            Render_MeshCacheItem_NotifyMeshRelease(item, self);
        ++items;
    }

    if (self->unk28 != 0) {
        self->prev->unk10 = self->next;
        self->next->unk08 = self->prev;
        self->prev = (NodeLink14232b0e0*)(uintptr_t)-1;
        self->next = (NodeLink14232b0e0*)(uintptr_t)-1;
    }

    if (self->count > 2)
        Scaleform_Memory_pGlobalHeap->Deallocate(self->first);

    if (self->unk60 != 0)
        Scaleform_RefCountImpl_Release(self->unk60);

    if (self->unk58 != 0)
        self->unk58->Release();

    self->unk10 = DAT_142eeb040;
    Scaleform_RefCountImplCore_dtor(self);
}
}   // namespace f4m_14232b0e0

// @f4 0x14232b260
// Scaleform::Render::Primitive::~Primitive   render_primitive.cpp:497
namespace f4m_14232b270 {
struct EntryLinks
{
    EntryLinks* previous;
    EntryLinks* next;
};

struct LinkedEntry
{
    EntryLinks ownerLinks;
    EntryLinks registrationLinks;
    void* registration;
};

class EntryAllocator
{
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Free(LinkedEntry* entry);
};

struct EntryOwner
{
    const void* primaryVtable;
    uintptr_t referenceState;
    const void* secondaryVtable;
    void* ownerContext;
    void* retainedObject;
    EntryLinks entries;
    uintptr_t entryState;
    void* memberStorage;
};

extern int Primitive_Total;
extern const void* const DAT_142eeb0d0[];
extern const void* const DAT_142eeb0d8[];
extern const void* const DAT_142eeb0a8[];
extern EntryAllocator* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayDataBase_dtor(void* storage);
void Scaleform_RefCountNTSImpl_Release(void* object);
void Scaleform_RefCountImplCore_dtor(EntryOwner* owner);

// src: reasoned name from the owner and registration lists cleared during teardown
void DestroyLinkedEntryOwner(EntryOwner* owner)
{
    --Primitive_Total;
    owner->primaryVtable = DAT_142eeb0d0;
    EntryLinks* root = &owner->entries;
    owner->secondaryVtable = DAT_142eeb0d8;

    while (root->next != root)
    {
        LinkedEntry* entry = reinterpret_cast<LinkedEntry*>(owner->entries.next);
        EntryLinks* const unlinked = reinterpret_cast<EntryLinks*>(-1);
        entry->ownerLinks.previous->next = entry->ownerLinks.next;
        entry->ownerLinks.next->previous = entry->ownerLinks.previous;
        entry->ownerLinks.previous = unlinked;
        entry->ownerLinks.next = unlinked;

        if (entry->registration)
        {
            entry->registrationLinks.previous->next = entry->registrationLinks.next;
            entry->registrationLinks.next->previous = entry->registrationLinks.previous;
            entry->registrationLinks.previous = unlinked;
            entry->registrationLinks.next = unlinked;
            entry->registration = nullptr;
        }

        Scaleform_Memory_pGlobalHeap->Free(entry);
    }

    Scaleform_ArrayDataBase_dtor(&owner->memberStorage);
    if (owner->retainedObject)
        Scaleform_RefCountNTSImpl_Release(owner->retainedObject);

    owner->secondaryVtable = DAT_142eeb0a8;
    return Scaleform_RefCountImplCore_dtor(owner);
}
}   // namespace f4m_14232b270

// @f4 0x14232b350
// Scaleform::Render::PrimitiveFill::~PrimitiveFill   render_primitive.cpp:149
namespace f4m_14232b360 {
extern uint8_t DAT_142eeb0a0;

void Scaleform_HashSetBase_RemoveAlt_2(void* target, void** context);
void Scaleform_RefCountImpl_Release(void* item);
void Scaleform_RefCountNTSImplCore_dtor(void* obj);

struct Object_14232b360
{
    void* vtable;                  
    uint64_t unk08;                
    uint64_t unk10;                
    uint64_t unk18;                
    void* items[2];                
    void* unk30;                   
    void* owner;                   
};

void Render_PrimitiveFill_dtor(Object_14232b360* object)
{
    object->vtable = &DAT_142eeb0a0;

    void* owner = object->owner;
    if (owner != 0)
    {
        void* self = object;
        Scaleform_HashSetBase_RemoveAlt_2((char*)owner + 0x18, &self);
    }

    void** item = &object->unk30;
    for (int i = 1; i >= 0; --i)
    {
        void* current = *--item;
        if (current != 0)
            Scaleform_RefCountImpl_Release(current);
    }

    return Scaleform_RefCountNTSImplCore_dtor(object);
}
}   // namespace f4m_14232b360

// @f4 0x14232b7d0
// Scaleform::Render::PrimitiveFill::PtrHashFunctor::operator()   render_primitive.h:702
namespace f4m_14232b7e0 {
// Layout of the data hashed by PrimitiveFill_PtrHashFunctor_op_call.
struct HashInput {
    uint32_t field0;   // +0x00
    uint32_t field4;   // +0x04
    uint8_t  field8;   // +0x08
    uint8_t  field9;   // +0x09
    uint64_t field10;  // +0x10
    uint64_t field18;  // +0x18
    uint32_t* field20; // +0x20
};

// PrimitiveFill_PtrHashFunctor_op_call: combines several fields of the input into a 64-bit hash.
// The first argument is unused; the input lives in the second argument.
uint64_t PrimitiveFill_PtrHashFunctor_op_call(uint64_t /*unused*/, const HashInput* p)
{
    uint32_t t = ((uint32_t)p->field8 ^ ((uint32_t)p->field9 << 2)) << 2;
    uint64_t r = t;
    r ^= (uint64_t)(uint32_t)*p->field20;
    r ^= p->field10 >> 2;
    r ^= (uint64_t)p->field4;
    r ^= p->field18;
    r ^= (uint64_t)p->field0;
    return r;
}
}   // namespace f4m_14232b7e0

// @f4 0x14232b810
// Scaleform::Render::PrimitiveFill::PtrHashFunctor::operator()   render_primitive.h:700
namespace f4m_14232b820 {
struct HashState_14232b820
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint8_t unk18;
    uint8_t unk19;
    uint64_t unk20;
    uint64_t unk28;
    uint32_t* unk30;
};

uint64_t PrimitiveFill_PtrHashFunctor_op_call_2(void* unused, const HashState_14232b820* state)
{
    uint32_t mixed = (state->unk19 << 2) ^ state->unk18;
    uint64_t hash = (uint64_t)(mixed << 2);
    hash ^= *state->unk30;
    hash ^= state->unk20 >> 2;
    hash ^= state->unk14;
    uint32_t field10 = (&state->unk10)[0];
    hash ^= (&state->unk28)[0];
    return hash ^ (&field10)[0];
}
}   // namespace f4m_14232b820

// @f4 0x14232b890
// Scaleform::Render::FillData::`default constructor closure'
namespace f4m_14232b8a0 {
struct Object
{
	unsigned int u0;
	char pad04[0x4];
	unsigned int u8;
	char pad0c[0x4];
	unsigned int u10;
	unsigned char u14;
	char pad15[0x3];
	void** pVtable18;
};
extern void* Render_VertexXY16iCF32_Format[];

void Render_FillData_default_constructor_closure(Object* apThis)
{
	apThis->u0 = 3;
	apThis->u8 = 0;
	apThis->u10 = 4;
	apThis->u14 = 0;
	apThis->pVtable18 = Render_VertexXY16iCF32_Format;
}
}   // namespace f4m_14232b8a0

// @f4 0x14232bcb0
// Scaleform::Render::Primitive::`scalar deleting destructor'
namespace f4m_14232bcc0 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Render_Primitive_dtor(void* apThis);

void* Render_Primitive_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Render_Primitive_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_14232bcc0

// @f4 0x14232bd50
// Scaleform::Render::PrimitiveBatch::CalcMeshSizes   render_primitive.cpp:745
namespace f4m_14232bd60 {
struct PendingRange
{
    PendingRange* next;
    PendingRange* previous;
    uint8_t rangeState[0x38];
    uint32_t length;
    uint32_t remaining;
};

struct RangeMetrics
{
    uint8_t rangeState[0x44];
    uint32_t visible;
    uint32_t total;
};

struct RangeEntry
{
    void* range;
    RangeMetrics* metrics;
};

struct RangeCache
{
    uint8_t cacheState[0x28];
    PendingRange* next;
    PendingRange* previous;
    uintptr_t entryState;
    RangeEntry* entries;
    uint32_t total;
    uint32_t capacity;
    uintptr_t updateState;
    uint32_t applied;

    void UpdatePendingRanges()
    {
        uint32_t remaining = total;
        if (applied < remaining)
        {
            PendingRange* sentinel = reinterpret_cast<PendingRange*>(&next);
            for (PendingRange* range = next; range != sentinel; range = range->next)
            {
                remaining -= range->length;
                range->remaining = remaining;
                if (remaining < applied)
                {
                    break;
                }
            }
            applied = total;
        }
    }
};

struct RangeView
{
    uint8_t viewState[0x28];
    uint32_t mode;
    uint8_t displayState[0x14];
    RangeCache* cache;
    uint32_t count;
    uint32_t first;
};

void Render_PrimitiveBatch_CalcMeshSizes(RangeView* view, uint32_t* visibleCount, uint32_t* totalCount)
{
    view->cache->UpdatePendingRanges();
    uint32_t count;
    if (view->mode == 2)
    {
        count = 1;
    }
    else
    {
        count = view->count;
    }
    uint32_t visible = 0;
    uint32_t total = 0;
    if (count)
    {
        const RangeCache* cache = view->cache;
        uint32_t index = view->first;
        const RangeEntry* entries = cache->entries;
        size_t remaining = count;
        do
        {
            const RangeMetrics* metrics = entries[index++].metrics;
            visible += metrics->visible;
            total += metrics->total;
        } while (--remaining);
        *visibleCount = visible;
        *totalCount = total;
    }
    else
    {
        *visibleCount = 0;
        *totalCount = 0;
    }
}
}   // namespace f4m_14232bd60

// @f4 0x14232bed0
// Scaleform::Render::PrimitiveFillData::CheckVertexFormat   render_primitive.cpp:101
namespace f4m_14232bee0 {
// src: PC_PDB_2019 0x14232bee0
namespace Scaleform { namespace Render {
enum PrimitiveFillType { PFT_None = 0 };
enum VertexElementType { VET_C=0x200, VET_E=0x1211, VET_U=0x300, VET_W=0x2211 };
struct VertexElement { unsigned int a; unsigned int field; };
struct VertexFormat {
    unsigned int Size; unsigned int pad0; VertexElement* pElements; char pad1[0x10];
    const VertexElement* GetElement(unsigned int, unsigned int) const;
    bool HasUsage(VertexElementType) const;
};
struct PrimitiveFillData { static bool CheckVertexFormat(PrimitiveFillType, const VertexFormat*); };
extern const char* Scaleform_Render_PrimitiveFill_FormatCheck[];
bool PrimitiveFillData::CheckVertexFormat(PrimitiveFillType fill, const VertexFormat* format)
{
    const VertexElement* e = format->pElements;
    unsigned int field = e->field;
    for (; field; ++e, field = e->field) {
        if ((field & 0xf00) == 0x100) goto found;
    }
    return false;
found:
    const char* s = Scaleform_Render_PrimitiveFill_FormatCheck[(int)fill];
    for (; *s; ++s) {
        switch (*s) {
        case 'C': if (!format->HasUsage((VertexElementType)0x200)) return false; break;
        case 'E': if (!format->GetElement((unsigned int)0x1211, (unsigned int)0xffff)) return false; break;
        case 'U': if (!format->HasUsage((VertexElementType)0x300)) return false; break;
        case 'W': if (!format->GetElement((unsigned int)0x2211, (unsigned int)0xffff)) return false; break;
        default: break;
        }
    }
    return true;
}
} }
}   // namespace f4m_14232bee0

// @f4 0x14232c3c0
// Scaleform::Render::PrimitiveBatch::Create   render_primitive.cpp:729
namespace f4m_14232c3d0 {
// src: PC_PDB_2019 0x14232c3d0

struct AllocInterface {
    virtual void v00() = 0;
    virtual void v01() = 0;
    virtual void v02() = 0;
    virtual void v03() = 0;
    virtual void v04() = 0;
    virtual void v05() = 0;
    virtual void v06() = 0;
    virtual void v07() = 0;
    virtual void v08() = 0;
    virtual void v09() = 0;
    virtual void v10() = 0;
    virtual void v11() = 0;
    virtual void v12() = 0;
    virtual void v13() = 0;
    virtual void* AllocAutoHeap(const void* thisPtr, size_t size, void* info = 0) = 0;
};

extern "C" AllocInterface* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {
namespace Render {

class Primitive;
struct VertexFormat;

typedef struct {
    void* pPrev;
    void* pNext;
    void* pMeshItem;
} MeshCacheItemUseNode;

class PrimitiveBatch {
public:
    enum BatchType {
        Batch_None = 0
    };

    void* pPrev;
    void* pNext;
    MeshCacheItemUseNode MeshNode;
    BatchType Type;
    const VertexFormat* pFormat;
    bool LargeMesh;
    Primitive* pPrimitive;
    unsigned int MeshCount;
    unsigned int MeshIndex;

    static PrimitiveBatch* Create(Primitive* p, BatchType type, unsigned int meshIndex, unsigned int meshCount);
};

PrimitiveBatch* PrimitiveBatch::Create(Primitive* p, BatchType type, unsigned int meshIndex, unsigned int meshCount)
{
    PrimitiveBatch* batch = (PrimitiveBatch*)Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, sizeof(PrimitiveBatch), 0);
    batch->MeshNode.pMeshItem = 0;
    batch->Type = type;
    batch->pFormat = 0;
    batch->LargeMesh = false;
    batch->pPrimitive = p;
    batch->MeshCount = meshCount;
    batch->MeshIndex = meshIndex;
    return batch;
}

} // namespace Render
} // namespace Scaleform
}   // namespace f4m_14232c3d0

// @f4 0x14232c430
// Scaleform::Render::PrimitiveFillManager::CreateFill   render_primitive.cpp:203
namespace f4m_14232c440 {
// src: PC_PDB_2019 0x14232c440 (function name, class names)
// src: PDB 1.10.155 (member, parameter, local and helper names, layouts, base classes, template arguments, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 0)
    class RefCountImpl
    {
    public:
        virtual ~RefCountImpl();

        uint8_t unknown008[0x8];
    };

    // src: PDB 1.10.155 (slot 0, member)
    class RefCountNTSImplCore
    {
    public:
        virtual ~RefCountNTSImplCore();

        mutable int RefCount;
    };

    // src: PDB 1.10.155 (base, AddRef)
    class RefCountNTSImpl : public RefCountNTSImplCore
    {
    public:
        void AddRef() const { ++RefCount; }
    };

    template <class Parent, int Group>
    class RefCountBaseStatImpl : public Parent
    {
    };

    template <class T, int Group>
    class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Group>
    {
    };

    template <class T, int Group>
    class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Group>
    {
    };

    // src: PDB 1.10.155 (member, GetPtr)
    template <class T>
    class Ptr
    {
    public:
        T* GetPtr() const { return pObject; }

        T* pObject;
    };

    template <class T, int Id>
    struct AllocatorLH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Hasher>
    class HashsetCachedEntry
    {
    public:
        HashsetCachedEntry(const T& key, __int64 next) : NextInChain(next), Value(key) {}
        HashsetCachedEntry(const HashsetCachedEntry& other)
            : NextInChain(other.NextInChain), HashValue(other.HashValue), Value(other.Value)
        {
        }

        bool IsEmpty() const { return NextInChain == -2; }
        unsigned __int64 GetCachedHash(unsigned __int64) const { return HashValue; }
        void SetCachedHash(unsigned __int64 hashValue) { HashValue = hashValue; }

        __int64 NextInChain;
        unsigned __int64 HashValue;
        T Value;
    };

    // src: PDB 1.10.155 (member, TableType, E, GetAlt, Add, findIndexAlt, findIndexCore, add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSetBase
    {
    public:
        struct TableType
        {
            unsigned __int64 EntryCount;
            unsigned __int64 SizeMask;
        };

        // finds the entry for a key of another type; copies its value out when asked
        template <class Key>
        bool GetAlt(const Key& key, T* pvalue) const
        {
            __int64 index = findIndexAlt(key);
            if (index >= 0)
            {
                if (pvalue)
                {
                    *pvalue = E(index).Value;
                }
                return true;
            }
            return false;
        }

        template <class Ref>
        void Add(void* pmemAddr, const Ref& key)
        {
            const unsigned __int64 hashValue = Hasher()(key);
            add(pmemAddr, key, hashValue);
        }

        TableType* pTable;

    private:
        // the entries follow the table's header
        EntryType& E(unsigned __int64 index) { return reinterpret_cast<EntryType*>(pTable + 1)[index]; }
        const EntryType& E(unsigned __int64 index) const { return reinterpret_cast<const EntryType*>(pTable + 1)[index]; }

        template <class Key>
        __int64 findIndexAlt(const Key& key) const
        {
            if (pTable == 0)
            {
                return -1;
            }
            unsigned __int64 hashValue = AltHasher()(key) & pTable->SizeMask;
            return findIndexCore(key, hashValue);
        }

        template <class Key>
        __int64 findIndexCore(const Key& key, unsigned __int64 hashValue) const;

        void CheckExpand(void* pmemAddr);

        template <class Ref>
        void add(void* pmemAddr, const Ref& key, unsigned __int64 hashValue)
        {
            CheckExpand(pmemAddr);
            hashValue &= pTable->SizeMask;

            pTable->EntryCount++;

            const __int64 index = hashValue;
            EntryType* home = &E(index);

            if (home->IsEmpty())
            {
                ::new (home) EntryType(key, -1);
            }
            else
            {
                // the next free slot after the natural one
                __int64 freeIndex = index;
                do
                {
                    freeIndex = (freeIndex + 1) & pTable->SizeMask;
                } while (!E(freeIndex).IsEmpty());

                EntryType* freeEntry = &E(freeIndex);

                if (home->GetCachedHash(pTable->SizeMask) == (unsigned __int64)index)
                {
                    // the slot heads this key's own chain: its entry moves to the free slot and the new one goes first
                    ::new (freeEntry) EntryType(*home);
                    home->Value = key;
                    home->NextInChain = freeIndex;
                }
                else
                {
                    // the slot holds an entry of another chain: that entry moves to the free slot, its chain relinked
                    __int64 chainIndex = home->GetCachedHash(pTable->SizeMask);
                    for (;;)
                    {
                        EntryType* link = &E(chainIndex);
                        if (link->NextInChain == index)
                        {
                            ::new (freeEntry) EntryType(*home);
                            link->NextInChain = freeIndex;
                            break;
                        }
                        chainIndex = link->NextInChain;
                    }

                    home->Value = key;
                    home->NextInChain = -1;
                }
            }

            home->SetCachedHash(hashValue);
        }
    };

    // src: PDB 1.10.155 (base, Add)
    template <class T, class Hasher, class AltHasher, class Allocation, class EntryType>
    class HashSet : public HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>
    {
    public:
        template <class Ref>
        void Add(const Ref& key)
        {
            HashSetBase<T, Hasher, AltHasher, Allocation, EntryType>::Add(this, key);
        }
    };

    // src: PDB 1.10.155 (base)
    template <class T, class Hasher, class AltHasher, int Id, class EntryType>
    class HashSetLH : public HashSet<T, Hasher, AltHasher, AllocatorLH<T, Id>, EntryType>
    {
    };

    namespace Render
    {
        class Texture;
        class PrimitiveFillManager;

        // src: PDB 1.10.155 (enum type)
        enum PrimitiveFillType : int
        {
        };

        // src: PDB 1.10.155 (member, ToColor32); the PDB's two-member union as the used member plus a gap member
        class Color
        {
        public:
            unsigned long ToColor32() const { return Raw; }

            union
            {
                unsigned long Raw;
                uint8_t unknown000[0x4];
            };
        };

        // src: PDB 1.10.155 (member)
        struct ImageFillMode
        {
            unsigned char Fill;
        };

        // src: PDB 1.10.155 (member)
        struct VertexFormat
        {
            unsigned int Size;
            uint8_t unknown004[0x14];
        };

        // src: PDB 1.10.155 (members, GetHashValue)
        struct PrimitiveFillData
        {
            // the type, colour, fill modes, both textures and the vertex size mixed into one key
            unsigned __int64 GetHashValue() const
            {
                return Type ^ SolidColor.ToColor32() ^ (FillModes[0].Fill << 2) ^ (FillModes[1].Fill << 4) ^
                       (reinterpret_cast<unsigned __int64>(Textures[0].GetPtr()) >> 2) ^
                       reinterpret_cast<unsigned __int64>(Textures[1].GetPtr()) ^ pFormat->Size;
            }

            PrimitiveFillType Type;
            Color SolidColor;
            ImageFillMode FillModes[2];
            Ptr<Texture> Textures[2];
            const VertexFormat* pFormat;
        };

        // src: PDB 1.10.155 (base, members, GetHashValue, SetManager, PtrHashFunctor with its operator())
        class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, 71>
        {
        public:
            unsigned __int64 GetHashValue() const { return Data.GetHashValue(); }
            void SetManager(PrimitiveFillManager* manager) { pManager = manager; }

            struct PtrHashFunctor
            {
                unsigned __int64 operator()(const PrimitiveFill* fill) const { return fill->GetHashValue(); }
                unsigned __int64 operator()(const PrimitiveFillData& data) const { return data.GetHashValue(); }
            };

            const PrimitiveFillData Data;
            PrimitiveFillManager* pManager;
        };

        // src: PDB 1.10.155 (base, slot 0, slot 28)
        class HAL : public RefCountBase<HAL, 65>
        {
        public:
            virtual ~HAL();
            virtual void unknown008();
            virtual void unknown010();
            virtual void unknown018();
            virtual void unknown020();
            virtual void unknown028();
            virtual void unknown030();
            virtual void unknown038();
            virtual void unknown040();
            virtual void unknown048();
            virtual void unknown050();
            virtual void unknown058();
            virtual void unknown060();
            virtual void unknown068();
            virtual void unknown070();
            virtual void unknown078();
            virtual void unknown080();
            virtual void unknown088();
            virtual void unknown090();
            virtual void unknown098();
            virtual void unknown0a0();
            virtual void unknown0a8();
            virtual void unknown0b0();
            virtual void unknown0b8();
            virtual void unknown0c0();
            virtual void unknown0c8();
            virtual void unknown0d0();
            virtual void unknown0d8();
            virtual PrimitiveFill* CreatePrimitiveFill(const PrimitiveFillData& data);
        };

        // src: PDB 1.10.155 (base, members, CreateFill)
        class PrimitiveFillManager : public RefCountBase<PrimitiveFillManager, 71>
        {
        public:
            PrimitiveFill* CreateFill(const PrimitiveFillData& initdata);

            HAL* pHAL;
            HashSetLH<PrimitiveFill*, PrimitiveFill::PtrHashFunctor, PrimitiveFill::PtrHashFunctor, 2,
                      HashsetCachedEntry<PrimitiveFill*, PrimitiveFill::PtrHashFunctor> >
                FillSet;
            uint8_t unknown020[0x8];
        };

        // an existing fill with the same data is shared; otherwise the HAL makes one and the set keeps it
        PrimitiveFill* PrimitiveFillManager::CreateFill(const PrimitiveFillData& initdata)
        {
            PrimitiveFill* fill = 0;

            if (FillSet.GetAlt(initdata, &fill))
            {
                fill->AddRef();
            }
            else
            {
                fill = pHAL->CreatePrimitiveFill(initdata);
                if (!fill)
                {
                    return 0;
                }
                FillSet.Add(fill);
                fill->SetManager(this);
            }
            return fill;
        }
    }
}
}   // namespace f4m_14232c440

// @f4 0x14232cdb0
// Scaleform::Render::BlendPrimitive::EmitToHAL   render_primitive.cpp:1055
namespace f4m_14232cdc0 {
struct Object
{
    uint8_t unknown000[0x40];
    int32_t unknown040;
};

struct Prefix
{
    uint8_t unknown000[0x10];
};

struct Derived : Prefix, Object
{
};

struct Manager
{
    void* unknown000;
    uint8_t unknown008[0x100];
    void* unknown108;
    void* unknown110;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138(Derived* object);
    virtual void unknown140(Object* object);
};

void Render_BlendPrimitive_EmitToHAL(Object* object, Object* other, Manager* manager)
{
    if (other == manager->unknown108)
        return;
    manager->unknown108 = other;
    manager->unknown110 = nullptr;
    if (object->unknown040 < 0x14)
        ((Handler*)manager->unknown000)->unknown138(static_cast<Derived*>(object));
    else
        ((Handler*)manager->unknown000)->unknown140(object);
}
}   // namespace f4m_14232cdc0

// @f4 0x14232ce00
// Scaleform::Render::FilterPrimitive::EmitToHAL   render_primitive.cpp:1010
namespace f4m_14232ce10 {
struct EventPrefix
{
    uint8_t unknown000[0x10];
};

struct EventBody
{
    uint8_t unknown000[0x40];
    uint64_t unknown040;
};

struct Event : EventPrefix, EventBody
{
};

struct Listener
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090();
    virtual void unknown098();
    virtual void unknown0a0();
    virtual void unknown0a8();
    virtual void unknown0b0();
    virtual void unknown0b8();
    virtual void unknown0c0();
    virtual void unknown0c8();
    virtual void unknown0d0();
    virtual void unknown0d8();
    virtual void unknown0e0();
    virtual void unknown0e8();
    virtual void unknown0f0();
    virtual void unknown0f8();
    virtual void unknown100();
    virtual void unknown108();
    virtual void unknown110();
    virtual void unknown118();
    virtual void unknown120();
    virtual void unknown128();
    virtual void unknown130();
    virtual void unknown138();
    virtual void unknown140();
    virtual void unknown148();
    virtual void unknown150();
    virtual void unknown158();
    virtual void unknown160();
    virtual void unknown168();
    virtual void unknown170();
    virtual void unknown178(Event* event);
    virtual void unknown180(EventBody* event);
};

struct Manager
{
    Listener* unknown000;
    uint8_t unknown008[0x100];
    void* unknown108;
    uint64_t unknown110;
};

void Render_FilterPrimitive_EmitToHAL(EventBody* event, void* value, Manager* manager)
{
    if (value == manager->unknown108)
        return;
    manager->unknown108 = value;
    manager->unknown110 = 0;
    if (event->unknown040 != 0)
        manager->unknown000->unknown178(static_cast<Event*>(event));
    else
        manager->unknown000->unknown180(event);
}
}   // namespace f4m_14232ce10

// @f4 0x14232cf00
// Scaleform::Render::CacheablePrimitive::GetCacheResults   render_primitive.cpp:963
namespace f4m_14232cf10 {
struct Source
{
    uint8_t unknown000[0x20];
    uint64_t unknown020[1];
};

void Render_CacheablePrimitive_GetCacheResults(const Source* source, uint64_t* dest, uint32_t count)
{
    uint32_t index = 0;
    if (count == 0)
        return;

    do
    {
        if (index < count)
            dest[index] = source->unknown020[index];
        else
            dest[index] = 0;
        ++index;
    } while (index < count);
}
}   // namespace f4m_14232cf10

// @f4 0x14232d020
// Scaleform::Render::PrimitiveFill::GetHashValue   render_primitive.h:684
namespace f4m_14232d030 {
// Scaleform::Render::PrimitiveFill::GetHashValue
// v11: read the two adjacent 32-bit fields through a pointer

namespace Scaleform { namespace Render {

struct PrimitiveFill {
    uint64_t field00;        // +0x00
    uint64_t field08;        // +0x08
    uint32_t field10;        // +0x10
    uint32_t field14;        // +0x14
    uint8_t  field18;        // +0x18
    uint8_t  field19;        // +0x19
    uint64_t field20;        // +0x20
    uint64_t field28;        // +0x28
    const uint32_t* field30; // +0x30
    uint64_t GetHashValue() const;
};

uint64_t PrimitiveFill::GetHashValue() const {
    const uint32_t* words = &field10;
    uint64_t result = ((uint32_t)(field18 ^ (field19 << 2)) << 2);
    result ^= *field30;
    result ^= field20 >> 2;
    result ^= words[1];
    result ^= field28;
    result ^= words[0];
    return result;
}

} }
}   // namespace f4m_14232d030

// @f4 0x14232d060
// Scaleform::Render::PrimitiveFillData::GetHashValue   render_primitive.h:571
namespace f4m_14232d070 {
struct FUN_14232d070_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint8_t unk08;
    uint8_t unk09;
    uint16_t unk0a;
    uint32_t unk0c;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t* unk20;
};

extern "C" uint64_t Render_PrimitiveFillData_GetHashValue(FUN_14232d070_Struct* self)
{
    uint32_t a = self->unk08;
    uint32_t b = self->unk09;
    uint64_t* p20 = self->unk20;
    uint32_t v20 = *(uint32_t*)p20;
    uint64_t v10 = self->unk10;
    uint32_t v04 = self->unk04;
    uint64_t v = (uint64_t)((a ^ (b << 2)) << 2);
    v ^= (uint64_t)v20;
    v ^= v10 >> 2;
    v ^= v04;
    v ^= self->unk18;
    v ^= self->unk00;
    return v;
}
}   // namespace f4m_14232d070

// @f4 0x14232d0b0
// Scaleform::Render::GetMergedFillType   render_primitive.cpp:331
namespace f4m_14232d0c0 {
// One row of a byte lookup table; a zero key ends the table and holds the default result.
struct ByteLookupEntry {
    uint8_t key;
    uint8_t subKey;
    uint8_t flags;
    uint8_t result;
};

extern ByteLookupEntry FillTypeMergeTable[];

// src: reasoned name (finds the row matching key and flags, the subkey only counting when flag 2 is set)
uint8_t Scaleform_Render_GetMergedFillType(unsigned int key, unsigned int subKey, unsigned int flags)
{
    ByteLookupEntry* entry = FillTypeMergeTable;
    do {
        if (entry->key == key && flags == entry->flags && (entry->subKey == subKey || !(flags & 2)))
            break;
        ++entry;
    } while (entry->key);
    return entry->result;
}
}   // namespace f4m_14232d0c0

// @f4 0x14232d1a0
// Scaleform::Render::Mesh::GetUseStatus   render_primitive.cpp:63
namespace f4m_14232d1b0 {
struct ShaderPass;
int32_t Render_MeshCacheItem_GetUseStatus(ShaderPass* pass);

struct PassList {
    int32_t Render_Mesh_GetUseStatus();

    uint8_t unk00[0xa0];
    uint64_t count;
    ShaderPass* passes[2];
};

// The highest priority among the passes.
int32_t PassList::Render_Mesh_GetUseStatus() {
    int32_t best = 0;
    uint64_t total = count;
    ShaderPass** items = total > 2 ? *reinterpret_cast<ShaderPass***>(passes) : passes;
    for (uint64_t i = 0; i < total; ++i) {
        int32_t priority = Render_MeshCacheItem_GetUseStatus(items[i]);
        if (priority > best) {
            best = priority;
        }
    }
    return best;
}
}   // namespace f4m_14232d1b0

// @f4 0x14232d270
// Scaleform::Render::VertexFormat::HasUsage   render_vertex.h:215
namespace f4m_14232d280 {
// src: PC_PDB_2019 0x14232d280

namespace Scaleform { namespace Render {

enum VertexElementType : int;

struct VertexElement
{
    uint32_t unk00;
    uint32_t Data;
};

class VertexFormat
{
public:
    uint32_t Size;
    VertexElement* pElements;
    void* pSysFormat;

    bool HasUsage(VertexElementType usage) const;
};

bool VertexFormat::HasUsage(VertexElementType usage) const
{
    VertexElement* e = pElements;
    uint32_t data = e->Data;
    if (data != 0)
    {
loop:
        if ((data & 0xF00) == (uint32_t)usage)
            goto found;
        data = e[1].Data;
        ++e;
        if (data != 0)
            goto loop;
        e = 0;
    }
    else
    {
        e = 0;
    }
found:
    return e != 0;
}

} }
}   // namespace f4m_14232d280

// @f4 0x14232d760
// Scaleform::Render::Primitive::Insert   render_primitive.cpp:506
namespace f4m_14232d770 {
struct Batch {
    __int64 m0; // +0x0
    __int64 m8; // +0x8
    __int64 m10; // +0x10
    __int64 m18; // +0x18
    __int64 m20; // +0x20
    int m28; // +0x28
};
struct vc0 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual void s14();
    virtual void s15();
    virtual void s16();
    virtual void s17();
    virtual void s18();
    virtual void s19();
    virtual void s20();
    virtual void s21();
    virtual void s22();
    virtual void s23();
    virtual void s24();
    virtual void s25();
    virtual void s26();
    virtual void s27();
    virtual void s28();
    virtual void s29();
    virtual void s30();
    virtual void s31();
    virtual void s32();
    virtual void s33();
    virtual void s34();
    virtual void s35();
    virtual void s36();
    virtual void s37();
    virtual void s38();
    virtual void s39();
    virtual void s40();
    virtual void s41();
    virtual void s42();
    virtual void s43();
    virtual void s44();
    virtual void s45();
    virtual void s46();
    virtual void s47();
    virtual void s48();
    virtual void s49();
    virtual void s50();
    virtual void s51();
    virtual void s52();
    virtual void s53();
    virtual void s54();
    virtual void s55();
    virtual void s56();
    virtual void s57();
    virtual void s58();
    virtual void s59();
    virtual void s60();
    virtual void s61();
    virtual __int64 s62();
};
struct vc1 {
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void s5();
    virtual void s6();
    virtual void s7();
    virtual void s8();
    virtual void s9();
    virtual void s10();
    virtual void s11();
    virtual void s12();
    virtual void s13();
    virtual __int64 s14(__int64, int, int);
};

extern unsigned char MatrixPoolImpl_HMatrix_NullHandle[];
extern unsigned char Scaleform_Memory_pGlobalHeap[];
extern unsigned char Primitive_Insert[];
void Scaleform_RefCountImpl_AddRef(__int64);
unsigned char Scaleform_RefCountImpl_Release(__int64);
unsigned char Scaleform_ArrayBase_InsertAt_2(__int64, __int64, __int64);
unsigned char MatrixPoolImpl_DataHeader_Release(__int64);

unsigned char Render_Primitive_Insert(__int64 a0, int a1, __int64 a2, __int64 a3)
{
    struct { __int64 q[2]; } lframe;
    __int64 v1008;
    __int64 v1009;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    __int64 v1013;
    __int64 v1014;
    __int64 v1015;
    unsigned int v1016;
    __int64 v1021;
    __int64 v1030;
    __int64 v1031;
    __int64 v1036;
    __int64 v1045;
    __int64 v1046;
    __int64 v1047;
    unsigned int v1048;
    unsigned int v1049;
    unsigned int v1050;
    __int64 v1051;
    unsigned int v1052;
    __int64 v1053;
    __int64 v1054;
    unsigned int v1055;
    __int64 v1060;
    __int64 v1069;
    __int64 v1070;
    __int64 v1071;
    __int64 v1072;
    unsigned int v1073;
    __int64 v1074;
    __int64 v1075;
    __int64 v1076;
    __int64 v1077;
    __int64 v1078;
    __int64 v1079;
    __int64 v1080;
    __int64 v1081;
    __int64 v1082;
    __int64 v1083;
    __int64 v1084;
    __int64 v1098;
    __int64 v1099;
    __int64 v1100;
    unsigned char v1105;
    __int64 v1114;
    __int64 v1127;
    __int64 v1128;
    unsigned char v1145;
    v1008 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 48));
    v1009 = (__int64)((__int64)(a0));
    v1010 = (__int64)(*(__int64*)((char*)((__int64)(a0)) + 24));
    v1011 = (__int64)(*(__int64*)((char*)(v1010)));
    v1012 = (__int64)((__int64)(a3));
    v1013 = (__int64)((__int64)(a2));
    v1014 = (unsigned int)((unsigned int)(a1));
    v1015 = (unsigned int)((unsigned int)0);
    v1016 = (unsigned int)((unsigned int)0);
    v1021 = (__int64)((vc0*)(v1010))->s62();
    v1030 = (__int64)(v1021 + (__int64)8);
    v1031 = (__int64)(*(__int64*)((char*)(v1021) + 8));
    v1036 = (__int64)((__int64 (*)(__int64))(*(__int64*)((char*)(v1031) + 16)))((__int64)(v1030));
    v1045 = (__int64)(v1036);
    L14232d7c0:;
    if (v1016 == (unsigned int)(v1014)) {
        if (v1015 != (__int64)0) {
            if ((int)*(int*)((char*)(v1015) + 40) == (int)3) goto L14232d803;
        }
        v1046 = (__int64)(v1009 + (__int64)40);
        if (v1008 == v1046) goto L14232d80b;
        if ((int)*(int*)((char*)(v1008) + 40) != (int)3) goto L14232d80b;
    }
    v1047 = (__int64)(v1009 + (__int64)40);
    if (v1008 == v1047) goto L14232d8c7;
    v1048 = (unsigned int)(*(int*)((char*)(v1008) + 72));
    v1049 = (unsigned int)((unsigned int)(v1014));
    v1050 = (unsigned int)(v1049 - v1016);
    if (v1050 < v1048) goto L14232d868;
    v1015 = (__int64)(v1008);
    v1008 = (__int64)(*(__int64*)((char*)(v1008) + 8));
    v1016 = (unsigned int)(v1016 + v1048);
    goto L14232d7c0;
    L14232d803:;
    *(int*)((char*)(v1015) + 72) += (int)1;
    goto L14232d8c7;
    L14232d80b:;
    v1051 = (__int64)((__int64)(*(__int64*)Scaleform_Memory_pGlobalHeap));
    v1052 = (unsigned int)((unsigned int)0);
    v1053 = (__int64)(v1009);
    v1054 = (__int64)(*(__int64*)((char*)(v1051)));
    v1055 = (unsigned int)(v1052 + (unsigned int)80);
    v1060 = (__int64)((vc1*)(v1051))->s14((__int64)(v1053), (int)((int)(v1055)), (int)((int)(v1052)));
    *(__int64*)((char*)(v1060) + 32) = (__int64)((__int64)0);
    *(int*)((char*)(v1060) + 40) = (int)((int)3);
    *(__int64*)((char*)(v1060) + 48) = (__int64)((__int64)0);
    *(unsigned char*)((char*)(v1060) + 56) = (unsigned char)((unsigned char)0);
    *(__int64*)((char*)(v1060) + 64) = (__int64)(v1009);
    *(int*)((char*)(v1060) + 72) = (int)((int)1);
    *(int*)((char*)(v1060) + 76) = (int)(v1016);
    v1069 = (__int64)(*(__int64*)((char*)(v1008) + 8));
    v1070 = (__int64)(*(__int64*)((char*)(v1069)));
    *(__int64*)((char*)(v1060) + 8) = (__int64)(v1070);
    v1071 = (__int64)(*(__int64*)((char*)(v1008)));
    *(__int64*)((char*)(v1060)) = (__int64)(v1071);
    v1072 = (__int64)(*(__int64*)((char*)(v1008)));
    *(__int64*)((char*)(v1072) + 8) = (__int64)(v1060);
    *(__int64*)((char*)(v1008)) = (__int64)(v1060);
    goto L14232d8c7;
    L14232d868:;
    *(int*)((char*)(v1008) + 72) += (int)1;
    v1073 = (unsigned int)(*(int*)((char*)(v1008) + 72));
    if ((int)*(int*)((char*)(v1008) + 40) == (int)2) {
        v1074 = (__int64)(*(__int64*)((char*)(v1009) + 64));
        v1075 = (unsigned int)(v1016);
        v1076 = (__int64)(v1075 + v1075);
        if ((__int64)*(__int64*)((char*)(v1074) + (v1076)*8 + 8) == v1013) {
            if (v1073 <= (unsigned int)*(int*)((char*)(v1045) + 48)) goto L14232d8c7;
        }
    }
    Batch* batch = (Batch*)v1008;
    (&batch->m28)[0] = (int)((int)3);
    if ((&batch->m20)[0] != (__int64)0) {
        v1077 = (__int64)(*(__int64*)((char*)(v1008) + 16));
        v1078 = (__int64)(*(__int64*)((char*)(v1008) + 24));
        *(__int64*)((char*)(v1077) + 8) = (__int64)(v1078);
        v1079 = (__int64)(*(__int64*)((char*)(v1008) + 24));
        v1080 = (__int64)(*(__int64*)((char*)(v1008) + 16));
        *(__int64*)((char*)(v1079)) = (__int64)(v1080);
        *(__int64*)((char*)(v1008) + 16) = (__int64)((__int64)(-1));
        *(__int64*)((char*)(v1008) + 24) = (__int64)((__int64)(-1));
        *(__int64*)((char*)(v1008) + 32) = (__int64)((__int64)0);
    }
    L14232d8c7:;
    v1081 = (__int64)(*(__int64*)((char*)(v1012)));
    v1082 = (__int64)((__int64)MatrixPoolImpl_HMatrix_NullHandle);
    *(__int64*)((char*)((__int64)&lframe)) = (__int64)(v1081);
    if (v1081 != v1082) {
        v1083 = (__int64)(*(__int64*)((char*)(v1081)));
        *(int*)((char*)(v1083) + 8) += (int)1;
    }
    if (v1013 != (__int64)0) {
        v1084 = (__int64)(v1013);
        Scaleform_RefCountImpl_AddRef((__int64)(v1084));
    }
    v1098 = (__int64)(v1009 + (__int64)64);
    v1099 = (__int64)((__int64)&lframe);
    v1100 = (__int64)(v1014);
    *(__int64*)((char*)((__int64)&lframe) + 8) = (__int64)(v1013);
    v1105 = (unsigned char)Scaleform_ArrayBase_InsertAt_2((__int64)(v1098), (__int64)(v1100), (__int64)(v1099));
    if ((unsigned int)(v1014) < (unsigned int)*(int*)((char*)(v1009) + 88)) {
        *(int*)((char*)(v1009) + 88) = (int)((unsigned int)(v1014));
    }
    v1114 = (__int64)(*(__int64*)((char*)((__int64)&lframe) + 8));
    *(int*)Primitive_Insert = (int)((int)(*(int*)Primitive_Insert) + (int)1);
    if (v1114 != (__int64)0) {
        v1105 = (unsigned char)Scaleform_RefCountImpl_Release((__int64)(v1114));
    }
    v1127 = (__int64)(*(__int64*)((char*)((__int64)&lframe)));
    if (v1127 != v1082) {
        v1128 = (__int64)(*(__int64*)((char*)(v1127)));
        v1105 = (unsigned char)MatrixPoolImpl_DataHeader_Release((__int64)(v1128));
    }
    v1145 = (unsigned char)((unsigned char)1);
    return (unsigned char)(v1145);
}
}   // namespace f4m_14232d770

// @f4 0x14232de30
// Scaleform::Render::CacheablePrimitive::Remove   render_primitive.cpp:996
namespace f4m_14232de40 {
void* memmove_f(void* destination, const void* source, unsigned __int64 size);   // CRT memmove

namespace Scaleform {

template<class T, class A, class P> struct ArrayDataBase;
template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy {};

namespace Render {

namespace MatrixPoolImpl {
class DataHeader
{
public:
    void Release();
};

struct Handle
{
    DataHeader* pHeader;
};

extern Handle MatrixPoolImpl_HMatrix_NullHandle;

class HMatrix
{
public:
    ~HMatrix()
    {
        if (pHandle != &MatrixPoolImpl_HMatrix_NullHandle)
            pHandle->pHeader->Release();
    }
    Handle* pHandle;
};
}

}

template<class T, class A, class P>
struct ArrayDataBase
{
public:
    void ResizeNoConstruct(const void* heap, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    uint64_t Policy;
};

template<class D>
struct ArrayBase
{
public:
    typedef Render::MatrixPoolImpl::HMatrix T;
    void RemoveMultipleAt(uint64_t index, uint64_t num)
    {
        if (Data.Size == num)
        {
            Data.ResizeNoConstruct(&Data, 0);
        }
        else
        {
            T* p = Data.Data + (index + num) - 1;
            if (num)
            {
                uint64_t i = num;
                do
                {
                    p->~T();
                    p--;
                } while (--i);
            }
            memmove_f(Data.Data + index, Data.Data + index + num, (Data.Size - index - num) * sizeof(T));
            Data.Size -= num;
        }
    }
    D Data;
};

namespace Render {

class CacheablePrimitive
{
public:
    virtual void v0();
    virtual void RemoveItem(uint64_t index);
    void Remove(uint64_t index, uint64_t count);

    char pad[0x28];
    ArrayBase<ArrayDataBase<MatrixPoolImpl::HMatrix, AllocatorLH<MatrixPoolImpl::HMatrix, 2>, ArrayDefaultPolicy> > PrimitiveArea;
};

// src: PC_PDB_2019 0x14232de40
void CacheablePrimitive::Remove(uint64_t index, uint64_t count)
{
    for (uint64_t i = index; i < count; i++)
        RemoveItem(i);
    PrimitiveArea.RemoveMultipleAt(index, count);
}

}}
}   // namespace f4m_14232de40

// @f4 0x14232df20
// Scaleform::Render::Primitive::Remove   render_primitive.cpp:588
namespace f4m_14232df30 {
struct SFListNode_14232df30 {
    SFListNode_14232df30* pPrev;
    SFListNode_14232df30* pNext;
};

struct SFBatch_14232df30 {
    SFBatch_14232df30* pPrev;        // +0x00
    SFBatch_14232df30* pNext;        // +0x08
    SFListNode_14232df30 cacheNode;  // +0x10
    void* pCacheItem;                // +0x20
    uint32_t Type;                   // +0x28
    uint8_t pad2C[0x1C];
    uint32_t MeshCount;              // +0x48

    void ClearCacheItem() {
        if (pCacheItem) {
            cacheNode.pPrev->pNext = cacheNode.pNext;
            cacheNode.pNext->pPrev = cacheNode.pPrev;
            cacheNode.pPrev = (SFListNode_14232df30*)-1;
            cacheNode.pNext = (SFListNode_14232df30*)-1;
            pCacheItem = 0;
        }
    }
};

struct SFHeap_14232df30 {
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* p); // +0x60
};

extern SFHeap_14232df30* Scaleform_Memory_pGlobalHeap;

void Scaleform_ArrayBase_RemoveMultipleAt_2(void* meshes, uint64_t index, uint64_t count);

struct SFPrimitive_14232df30 {
    uint8_t pad00[0x28];
    SFBatch_14232df30* pPrev; // +0x28 (sentinel head)
    SFBatch_14232df30* pNext; // +0x30
    uint8_t pad38[0x08];
    uint8_t Meshes[0x18];     // +0x40
    uint32_t ModifyIndex;     // +0x58

    void Remove(uint32_t index, uint32_t count);
};

void SFPrimitive_14232df30::Remove(uint32_t index, uint32_t count)
{
    SFBatch_14232df30* b = pNext;
    uint32_t remaining = count;
    uint32_t pos = 0;

    do {
        uint32_t bCount = b->MeshCount;
        if (index - pos < bCount) {
            if (index == pos) {
                if (remaining < bCount) {
                    b->MeshCount -= remaining;
                    if (b->Type != 2) {
                        b->Type = 3;
                        b->ClearCacheItem();
                    }
                    break;
                }
                SFBatch_14232df30* del = b;
                remaining -= bCount;
                b = del->pNext;
                del->pPrev->pNext = del->pNext;
                del->pNext->pPrev = del->pPrev;
                del->pPrev = (SFBatch_14232df30*)-1;
                del->pNext = (SFBatch_14232df30*)-1;
                del->ClearCacheItem();
                Scaleform_Memory_pGlobalHeap->Free(del);
                continue;
            } else {
                uint32_t cut = (remaining > (b->MeshCount - (index - pos))) ? (b->MeshCount - (index - pos)) : remaining;
                b->MeshCount = bCount - cut;
                if (b->Type != 2) {
                    b->Type = 3;
                    b->ClearCacheItem();
                }
                remaining -= cut;
                pos += b->MeshCount;
                b = b->pNext;
            }
        } else {
            pos += bCount;
            b = b->pNext;
        }
    } while (remaining != 0 && b != (SFBatch_14232df30*)&pPrev);

    Scaleform_ArrayBase_RemoveMultipleAt_2(Meshes, index, count);
    if (index < ModifyIndex) {
        ModifyIndex = index;
    }
}
}   // namespace f4m_14232df30

// @f4 0x14232e0d0
// Scaleform::Render::PrimitiveBatch::RemoveAndFree   render_primitive.cpp:737
namespace f4m_14232e0e0 {
struct Allocator_142326900;

struct ListNode_14232e0e0
{
    ListNode_14232e0e0* prev;   
    ListNode_14232e0e0* next;   
};

struct ManagedObject_14232e0e0
{
    ListNode_14232e0e0* headA;  
    ListNode_14232e0e0* tailA;  
    ListNode_14232e0e0* headB;  
    ListNode_14232e0e0* tailB;  
    uint64_t countB;            
};

struct GlobalObject_14232e0e0
{
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60(ManagedObject_14232e0e0* object);
};

extern Allocator_142326900* Scaleform_Memory_pGlobalHeap;

static inline void unlinkList_14232e0e0(ListNode_14232e0e0** head, ListNode_14232e0e0** tail)
{
    (*head)->next = *tail;
    (*tail)->prev = *head;
    *head = (ListNode_14232e0e0*)-1;
    *tail = (ListNode_14232e0e0*)-1;
}

void Render_PrimitiveBatch_RemoveAndFree(ManagedObject_14232e0e0* object)
{
    unlinkList_14232e0e0(&object->headA, &object->tailA);

    if (object->countB != 0)
    {
        unlinkList_14232e0e0(&object->headB, &object->tailB);
        object->countB = 0;
    }

    (*reinterpret_cast<GlobalObject_14232e0e0**>(&Scaleform_Memory_pGlobalHeap))->unk60(object);
}
}   // namespace f4m_14232e0e0

// @f4 0x14232ec30
// Scaleform::Render::CacheablePrimitive::SetCacheResults   render_primitive.cpp:974
namespace f4m_14232ec40 {
struct Resource
{
    virtual ~Resource();
    virtual void Retain();
    virtual void Release();
};

struct ResourceSlot
{
    Resource* resource;

    void Replace(Resource* incoming)
    {
        if (incoming)
            incoming->Retain();
        if (resource)
            resource->Release();
        resource = incoming;
    }

    void Reset()
    {
        if (resource)
            resource->Release();
        resource = 0;
    }
};

struct ResourceOwner
{
    virtual ~ResourceOwner();
    virtual void ResetState(uint32_t flags);

    uint64_t ownerState[2];
    uint32_t mode;
    ResourceSlot slots[2];

    void Render_CacheablePrimitive_SetCacheResults(uint32_t newMode, const ResourceSlot* source, uint32_t count);
};

void ResourceOwner::Render_CacheablePrimitive_SetCacheResults(uint32_t newMode, const ResourceSlot* source, uint32_t count)
{
    mode = newMode;
    for (uint32_t index = 0; index < 2; ++index)
    {
        if (index < count && source)
            slots[index].Replace(source[index].resource);
        else
            slots[index].Reset();
    }

    if (newMode == 0)
        return ResetState(0);
}
}   // namespace f4m_14232ec40

// @f4 0x14232ed40
// Scaleform::Render::Primitive::SetMesh   render_primitive.cpp:662
namespace f4m_14232ed50 {
// src: Scaleform GFx 4.3.28, Src/Render/Render_Primitive.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x14232ed50
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef UInt8               UByte;
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
    union {
        T*    pPrev;
        void* pVoidPrev;
    };
    union {
        T*    pNext;
        void* pVoidNext;
    };
    void    RemoveNode()
    {
        pPrev->pNext = pNext;
        pNext->pPrev = pPrev;
        pPrev = reinterpret_cast<T*>(~UPInt(0));
        pNext = reinterpret_cast<T*>(~UPInt(0));
    }
};
template<class T, class B = T> class List
{
public:
    typedef T ValueType;
          ValueType* GetFirst()       { return (ValueType*)Root.pNext; }
private:
    ListNode<B> Root;
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
};
}
namespace Scaleform {
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Scaleform_RefCountImpl_AddRef();
     void    Scaleform_RefCountImpl_Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseV : public RefCountBaseStatImpl<RefCountVImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline const Ptr<C>& operator = (C *psrc)
    {
        if (psrc) psrc->Scaleform_RefCountImpl_AddRef();
        if (pObject) pObject->Scaleform_RefCountImpl_Release();
        pObject = psrc;
        return *this;
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    ValueType& operator [] (UPInt index)
    {
        return Data.Data[index];
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
namespace Scaleform { namespace Render {
template <typename T>
class Matrix2x4Data
{
};
template <typename T>
class Matrix2x4 : public Matrix2x4Data<T>
{
};
}}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
namespace MatrixPoolImpl {
    class HMatrix;
}
    using MatrixPoolImpl::HMatrix;
}}
namespace Scaleform { namespace Render { namespace MatrixPoolImpl {
class HMatrixConstants
{
};
class HMatrix : public HMatrixConstants
{
};
}}}
namespace Scaleform { namespace Render {
class HAL;
}}
namespace Scaleform { namespace Render {
class Image;
class ImageBase : public RefCountBaseV<Image, Stat_Image_Mem>
{
};
}}
namespace Scaleform { namespace Render {
struct AttributeType
{
};
struct VertexElement
{
};
struct VertexFormat
{
};
}}
namespace Scaleform { namespace Render {
class MeshCacheItem;
struct MeshStagingNode : public ListNode<MeshStagingNode>
{
};
class MeshBase : public RefCountBase<MeshBase, StatRender_MeshCacheMgmt_Mem>, public MeshStagingNode
{
};
class Mesh : public MeshBase
{
};
class PrimitiveFill : public RefCountBaseNTS<PrimitiveFill, StatRender_TreeCache_Mem>
{
};
class RenderQueueProcessor;
class RenderQueueItem
{
public:
    class Interface
    {
    public:
        virtual void             EmitToHAL(RenderQueueItem&, RenderQueueProcessor&) ;
    };
};
class Primitive : public RefCountBase<Primitive, StatRender_RenderPipeline_Mem>,
                  public RenderQueueItem::Interface
{
    friend class PrimitiveBatch;
public:
    HAL*                    pHAL;
    Ptr<PrimitiveFill>      pFill;
    List<PrimitiveBatch>    Batches;
    const UByte             MatricesPerMesh;
    struct MeshEntry
    {
        HMatrix   M;
        Ptr<Mesh> pMesh;
    };
    ArrayLH<MeshEntry> Meshes;
    void        SetMesh(unsigned index, Mesh* pmesh);
};
struct MeshCacheItemUseNode : public ListNode<MeshCacheItemUseNode>
{
    MeshCacheItem* pMeshItem;
    void        ClearMeshItem()
    {
        if (pMeshItem)
        {
            RemoveNode();
            pMeshItem = 0;
        }
    }
};
class PrimitiveBatch : public ListNode<PrimitiveBatch>
{
    friend class Primitive;
public:
    enum BatchType
    {
        DP_Single,
        DP_Batch,
        DP_Instanced,
        DP_Virtual,
        DP_Failed,
        DP_None,
        DP_DrawableCount = DP_Instanced+1,
    };
    MeshCacheItemUseNode MeshNode;
    BatchType            Type;
    const VertexFormat*  pFormat;
    bool                 LargeMesh;
protected:
    Primitive*  pPrimitive;
    unsigned    MeshCount;
public:
    void        ClearCacheItem()                { MeshNode.ClearMeshItem(); }
    PrimitiveBatch* GetNext()                { return pNext; }
};
}}
namespace Scaleform { namespace Render {
void Primitive::SetMesh(unsigned index, Mesh* pmesh)
{
    if (Meshes[index].pMesh == pmesh)
        return;
    Meshes[index].pMesh = pmesh;
    PrimitiveBatch *pbatch = Batches.GetFirst();
    unsigned        i = 0;
    while(index >= (i + pbatch->MeshCount))
    {
        i += pbatch->MeshCount;
        pbatch = pbatch->GetNext();
    }
    pbatch->Type = PrimitiveBatch::DP_Virtual;
    pbatch->ClearCacheItem();
}
}}
}   // namespace f4m_14232ed50

// @f4 0x14232ef90
// Scaleform::Render::PrimitiveFillManager::removeFill   render_primitive.cpp:176
namespace f4m_14232efa0 {
struct Member14232efa0 {
    uint64_t value;
};
struct Owner14232efa0 {
    uint8_t pad00[0x18];
    Member14232efa0 member;   // 0x18
};
void Scaleform_HashSetBase_RemoveAlt_2(Member14232efa0* member, void* const* item);

void Render_PrimitiveFillManager_removeFill(Owner14232efa0* owner, void* item)
{
    Scaleform_HashSetBase_RemoveAlt_2(&owner->member, &item);
}
}   // namespace f4m_14232efa0

// @f4 0x14232efb0
// Scaleform::Render::PrimitiveFillManager::removeGradient   render_primitive.cpp:181
namespace f4m_14232efc0 {
struct Member14232efc0 {
    uint64_t value;
};
struct Owner14232efc0 {
    uint8_t pad00[0x20];
    Member14232efc0 member;   // 0x20
};
void Scaleform_HashSetBase_RemoveAlt(Member14232efc0* member, void* const* item);

void Render_PrimitiveFillManager_removeGradient(Owner14232efc0* owner, void* item)
{
    Scaleform_HashSetBase_RemoveAlt(&owner->member, &item);
}
}   // namespace f4m_14232efc0

// @f4 0x14232f730
// Scaleform::Render::Primitive::updateMeshIndicies_Impl   render_primitive.cpp:701
namespace f4m_14232f740 {
void Render_Primitive_updateMeshIndicies_Impl(int64_t argument1)



{

  uint64_t *value1;

  uint32_t value2;

  

  value2 = *(uint32_t *)(argument1 + 0x48);

  if (*(uint32_t *)(argument1 + 0x58) < value2) {

    for (value1 = *(uint64_t **)(argument1 + 0x28); value1 != (uint64_t *)(argument1 + 0x28);

        value1 = (uint64_t *)*value1) {

      value2 = value2 - *(int *)(value1 + 9);

      *(uint32_t *)((int64_t)value1 + 0x4c) = value2;

      if (value2 < *(uint32_t *)(argument1 + 0x58)) break;

    }

    *(uint32_t *)(argument1 + 0x58) = *(uint32_t *)(argument1 + 0x48);

  }

  return;

}
}   // namespace f4m_14232f740

// @f4 0x142b24910
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_refcount.h:402
namespace f4m_142b24920 {
// A 3x3 rotation matrix stored as three padded rows.  src: modding community (NiMatrix3)
struct NiMatrix3 {
    float entry[3][4];
};

extern NiMatrix3 Render_Matrix3x4_Identity;

// Sets the global matrix to identity.
void init_Identity()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.entry[0][0] = 1.0f;
    Render_Matrix3x4_Identity.entry[1][1] = 1.0f;
    Render_Matrix3x4_Identity.entry[2][2] = 1.0f;
}
}   // namespace f4m_142b24920
