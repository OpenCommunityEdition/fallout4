#include "f4_common.h"
#include <new>
#include <windows.h>
#include <intrin.h>
#include <string.h>

// @f4 0x1421f8660
// Scaleform::ConstructorMov<Scaleform::GFx::MovieDataDef::SceneInfo>::DestructArray   sf_allocator.h:365
namespace f4m_1421f8670 {
// src: PC_PDB_2019 0x1421f8670
// Scaleform ConstructorMov<GFx::MovieDataDef::SceneInfo>::DestructArray: destroys count scene records (their frame
// labels, the label block and the scene name), last first.

namespace Scaleform
{
class MemoryHeap
{
public:
    virtual void v00();
    virtual void v08();
    virtual void v10();
    virtual void v18();
    virtual void v20();
    virtual void v28();
    virtual void v30();
    virtual void v38();
    virtual void v40();
    virtual void v48();
    virtual void v50();
    virtual void v58();
    virtual void Free(void* ptr);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class String
{
public:
    struct DataDesc
    {
        void Release()
        {
            if (_InterlockedDecrement(&RefCount) == 0)
                Scaleform_Memory_pGlobalHeap->Free(this);
        }

        unsigned __int64 Size;
        volatile long RefCount;
    };

    ~String() { GetData()->Release(); }

    DataDesc* GetData() const { return (DataDesc*)(pData & ~(unsigned __int64)3); }

    unsigned __int64 pData;
};

template <class T>
struct ConstructorMov
{
    static void DestructArray(T* p, unsigned __int64 count);
};

template <class T, int SID>
struct AllocatorLH
{
    static void DestructArray(T* p, unsigned __int64 count)
    {
        p += count - 1;
        for (unsigned __int64 i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

struct ArrayDefaultPolicy
{
    unsigned __int64 Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData
{
    ~ArrayData()
    {
        Allocator::DestructArray(Data, Size);
        Allocator::Free(Data);
    }

    T* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

namespace GFx
{
class MovieDataDef
{
public:
    struct FrameLabelInfo
    {
        String Name;
        unsigned int Number;
        unsigned __int64 Pad;
    };

    struct SceneInfo
    {
        String Name;
        unsigned int Offset;
        unsigned int NumFrames;
        unsigned __int64 Pad10;
        ArrayData<FrameLabelInfo, AllocatorLH<FrameLabelInfo, 2>, ArrayDefaultPolicy> Labels;
        unsigned __int64 Pad30;
    };
};
}

template <>
void ConstructorMov<GFx::MovieDataDef::SceneInfo>::DestructArray(GFx::MovieDataDef::SceneInfo* p, unsigned __int64 count)
{
    p += count - 1;
    for (unsigned __int64 i = 0; i < count; ++i, --p)
        p->~SceneInfo();
}
}
}   // namespace f4m_1421f8670
