#include "f4_common.h"
#include <new>
#include <atomic>
#include <intrin.h>

// @f4 0x1421b0ef0
// Scaleform::ArrayBase<Scaleform::ArrayData<int,Scaleform::AllocatorLH_POD<int,338>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b0f00 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421b0f00
template <>
void ArrayBase<ArrayData<int, AllocatorLH_POD<int, 338>, ArrayDefaultPolicy> >::PushBack(int const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b0f00

// @f4 0x1421b0f60
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,338>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b0f70 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421b0f70
template <>
void ArrayBase<ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 338>, ArrayDefaultPolicy> >::PushBack(unsigned int const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b0f70

// @f4 0x1421b0fd0
// Scaleform::ArrayBase<Scaleform::ArrayData<long,Scaleform::AllocatorLH_POD<long,338>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b0fe0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421b0fe0
template <>
void ArrayBase<ArrayData<long, AllocatorLH_POD<long, 338>, ArrayDefaultPolicy> >::PushBack(long const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b0fe0

// @f4 0x1421b1040
// Scaleform::ArrayBase<Scaleform::ArrayData<long,Scaleform::AllocatorLH_POD<long,339>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b1050 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421b1050
template <>
void ArrayBase<ArrayData<long, AllocatorLH_POD<long, 339>, ArrayDefaultPolicy> >::PushBack(long const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b1050

// @f4 0x1421b10b0
// Scaleform::ArrayBase<Scaleform::ArrayData<unsigned long,Scaleform::AllocatorLH_POD<unsigned long,339>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b10c0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421b10c0
template <>
void ArrayBase<ArrayData<unsigned long, AllocatorLH_POD<unsigned long, 339>, ArrayDefaultPolicy> >::PushBack(unsigned long const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b10c0

// @f4 0x1421b1120
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *,338>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b1130 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ClassInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1130
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::ClassInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b1130

// @f4 0x1421b1190
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *,338>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b11a0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MetadataInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b11a0
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::MetadataInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b11a0

// @f4 0x1421b1200
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *,338>,Scaleform::ArrayDefaultPolicy> >::PushBa   sf_array.h:503
namespace f4m_1421b1210 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MethodBodyInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1210
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::MethodBodyInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b1210

// @f4 0x1421b1270
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *,338>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b1280 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MethodInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1280
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::MethodInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b1280

// @f4 0x1421b12e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *,338>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b12f0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ScriptInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b12f0
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::ScriptInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b12f0

// @f4 0x1421b1350
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *,338>,Scaleform::ArrayDefaultPolicy> >::PushBack   sf_array.h:503
namespace f4m_1421b1360 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class TraitInfo;
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1360
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo*, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo*, 338>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::TraitInfo* const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b1360

// @f4 0x1421b13e0
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo,339>,Scaleform::ArrayDefaultPolicy> >::PushBa   sf_array.h:503
namespace f4m_1421b13f0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val);

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class NamespaceSetInfo
{
public:
    const unsigned char* Data;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b13f0
template <>
void ArrayBase<ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, ArrayDefaultPolicy> >::PushBack(Scaleform::GFx::AS3::Abc::NamespaceSetInfo const& val)
{
    Data.PushBack(val);
}
}
}   // namespace f4m_1421b13f0

// @f4 0x1421b1470
// Scaleform::ArrayData<int,Scaleform::AllocatorLH_POD<int,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1480 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1480
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<int, AllocatorLH_POD<int, 338>, ArrayDefaultPolicy>::PushBack(int const& val);
}
}   // namespace f4m_1421b1480

// @f4 0x1421b14e0
// Scaleform::ArrayData<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b14f0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b14f0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned int, AllocatorLH_POD<unsigned int, 338>, ArrayDefaultPolicy>::PushBack(unsigned int const& val);
}
}   // namespace f4m_1421b14f0

// @f4 0x1421b1550
// Scaleform::ArrayData<long,Scaleform::AllocatorLH_POD<long,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1560 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1560
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<long, AllocatorLH_POD<long, 338>, ArrayDefaultPolicy>::PushBack(long const& val);
}
}   // namespace f4m_1421b1560

// @f4 0x1421b15c0
// Scaleform::ArrayData<long,Scaleform::AllocatorLH_POD<long,339>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b15d0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b15d0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<long, AllocatorLH_POD<long, 339>, ArrayDefaultPolicy>::PushBack(long const& val);
}
}   // namespace f4m_1421b15d0

// @f4 0x1421b1630
// Scaleform::ArrayData<unsigned long,Scaleform::AllocatorLH_POD<unsigned long,339>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1640 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1640
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<unsigned long, AllocatorLH_POD<unsigned long, 339>, ArrayDefaultPolicy>::PushBack(unsigned long const& val);
}
}   // namespace f4m_1421b1640

// @f4 0x1421b16a0
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ClassInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ClassInfo *,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b16b0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class ClassInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b16b0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::ClassInfo*, AllocatorLH_POD<GFx::AS3::Abc::ClassInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::ClassInfo* const& val);
}
}   // namespace f4m_1421b16b0

// @f4 0x1421b1710
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MetadataInfo *,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1720 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class MetadataInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1720
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::MetadataInfo*, AllocatorLH_POD<GFx::AS3::Abc::MetadataInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::MetadataInfo* const& val);
}
}   // namespace f4m_1421b1720

// @f4 0x1421b1780
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodBodyInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodBodyInfo *,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1790 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class MethodBodyInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1790
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::MethodBodyInfo*, AllocatorLH_POD<GFx::AS3::Abc::MethodBodyInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::MethodBodyInfo* const& val);
}
}   // namespace f4m_1421b1790

// @f4 0x1421b17f0
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MethodInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::MethodInfo *,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1800 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class MethodInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1800
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::MethodInfo*, AllocatorLH_POD<GFx::AS3::Abc::MethodInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::MethodInfo* const& val);
}
}   // namespace f4m_1421b1800

// @f4 0x1421b1860
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ScriptInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::ScriptInfo *,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1870 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class ScriptInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b1870
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::ScriptInfo*, AllocatorLH_POD<GFx::AS3::Abc::ScriptInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::ScriptInfo* const& val);
}
}   // namespace f4m_1421b1870

// @f4 0x1421b18d0
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::TraitInfo *,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::TraitInfo *,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b18e0 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;

    namespace GFx { namespace AS3 { namespace Abc { class TraitInfo; } } }

    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b18e0
        void PushBack(const T& val)
        {
            BaseType::ResizeNoConstruct(this, this->Size + 1);
            Allocator::Construct(this->Data + this->Size - 1, val);
        }
    };

    template void ArrayData<GFx::AS3::Abc::TraitInfo*, AllocatorLH_POD<GFx::AS3::Abc::TraitInfo*, 338>, ArrayDefaultPolicy>::PushBack(GFx::AS3::Abc::TraitInfo* const& val);
}
}   // namespace f4m_1421b18e0

// @f4 0x1421b1940
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1950 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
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
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class MetadataInfo
{
public:
    class Item
    {
    public:
        long KeyInd;
        long ValueInd;
    };
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1950
template <>
void ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::MetadataInfo::Item const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_1421b1950

// @f4 0x1421b19c0
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::Multiname,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname,339>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b19d0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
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
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
enum MultinameKind : int;

class Multiname
{
public:
    long Ind;
    long NextIndex;
    long NameIndex;
    Scaleform::GFx::AS3::Abc::MultinameKind Kind;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b19d0
template <>
void ArrayData<Scaleform::GFx::AS3::Abc::Multiname, AllocatorLH<Scaleform::GFx::AS3::Abc::Multiname, 339>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::Multiname const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_1421b19d0

// @f4 0x1421b1a50
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceInfo,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::NamespaceInfo,339>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1a60 {
// Scaleform is built against the static C runtime: memmove is called directly, not through the import table, so this
// unit declares it itself instead of including the CRT headers (f4_common.h includes <string.h>, whose dllimport
// declaration gives the import-table call). Placement new is declared here for the same reason.
extern "C" void* __cdecl memmove(void* dst, const void* src, size_t count);

inline void* __cdecl operator new(size_t, void* where) { return where; }
inline void __cdecl operator delete(void*, void*) {}

// Scaleform array storage (SF_Array.h): appending one ABC namespace record.
namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char UByte;

struct AllocInfo
{
    AllocInfo(unsigned statId = 0) : StatId(statId) {}
    unsigned StatId;
};

class MemoryHeap
{
public:
    virtual void vf00();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0);
    virtual void* Realloc(void* oldPtr, UPInt newSize);
    virtual void Free(void* ptr);
    virtual void* AllocAligned(UPInt size, UPInt align, const AllocInfo* info = 0);
    virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info = 0);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap

class Memory
{
public:
    static void* AllocAutoHeap(const void* p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Alloc(UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->Alloc(size, &info); }
    static void* AllocInHeap(MemoryHeap* heap, UPInt size, const AllocInfo& info) { return heap->Alloc(size, &info); }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
};

class RefCountNTSImpl
{
public:
    virtual ~RefCountNTSImpl();
    void AddRef() const { ++RefCount; }
    void Release() const;

    mutable int RefCount;
};

template <class C>
class Ptr
{
public:
    Ptr() : pObject(0) {}
    Ptr(const Ptr& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }

    C* pObject;
};

template <class T>
struct ConstructorMov
{
    static void Construct(void* p) { ::new (p) T(); }
    static void Construct(void* p, const T& source) { ::new (p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        UByte* pdata = (UByte*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void Destruct(T* p) { p->~T(); }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorGH : ConstructorMov<T>
{
    static void* Alloc(const void*, UPInt size) { return Memory::Alloc(size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

template <class T, int SID = 2>
struct AllocatorDH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        return Memory::AllocInHeap((MemoryHeap*)pheapAddr, size, AllocInfo(SID));
    }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
    static void Construct(void* p) {}
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static void CopyArrayForward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T* dst, const T* src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
};

template <class T, int SID = 2>
struct AllocatorLH : ConstructorMov<T>
{
    static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID)); }
    static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
    static void Free(void* p) { Memory::Free(p); }
    static bool IsMovable() { return true; }
};

struct ArrayDefaultPolicy
{
    ArrayDefaultPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return 0; }

    UPInt Capacity;
};

template <int MinCapacity = 0, int Granularity = 4, int NeverShrink = 0>
struct ArrayConstPolicy
{
    ArrayConstPolicy() : Capacity(0) {}
    UPInt GetMinCapacity() const { return MinCapacity; }
    UPInt GetGranularity() const { return Granularity; }
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return NeverShrink != 0; }

    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;
    typedef Allocator AllocatorType;

    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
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
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity);
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity);
            }
            Policy.SetCapacity(newCapacity);
        }
    }

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataDH : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(pHeap, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }

    void PushBack(const T& val)
    {
        BaseType::ResizeNoConstruct(pHeap, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }

    const void* pHeap;
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::BaseType::ValueType ValueType;

    void Clear() { Data.ResizeNoConstruct(&Data, 0); }

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    void InsertAt(UPInt index, const ValueType& val)
    {
        Data.Resize(Data.Size + 1);
        if (index < Data.Size - 1)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + 1, Data.Data + index, Data.Size - 1 - index);
        }
        ArrayData::AllocatorType::Construct(Data.Data + index, val);
    }

    void InsertMultipleAt(UPInt index, UPInt num, const ValueType& val)
    {
        Data.Resize(Data.Size + num);
        if (index < Data.Size - num)
        {
            ArrayData::AllocatorType::CopyArrayBackward(Data.Data + index + num, Data.Data + index, Data.Size - num - index);
        }
        for (UPInt i = 0; i < num; ++i)
            ArrayData::AllocatorType::Construct(Data.Data + index + i, val);
    }

    void RemoveAt(UPInt index)
    {
        if (Data.Size == 1)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::Destruct(Data.Data + index);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + 1, Data.Size - 1 - index);
            --Data.Size;
        }
    }

    void RemoveMultipleAt(UPInt index, UPInt num)
    {
        if (Data.Size == num)
        {
            Clear();
        }
        else
        {
            ArrayData::AllocatorType::DestructArray(Data.Data + index, num);
            ArrayData::AllocatorType::CopyArrayForward(Data.Data + index, Data.Data + index + num, Data.Size - num - index);
            Data.Size -= num;
        }
    }

    ArrayData Data;
};

namespace GFx { namespace AS3 { namespace Abc {
class NamespaceInfo
{
public:
    NamespaceInfo(const NamespaceInfo& other) : Kind(other.Kind), pName(other.pName), pUri(other.pUri) {}

    int Kind;
    const char* pName;   // field names not known
    const char* pUri;
};
} } }

// src: PC_PDB_2019 0x1421b1a60
template void ArrayData<GFx::AS3::Abc::NamespaceInfo, AllocatorLH<GFx::AS3::Abc::NamespaceInfo, 339>, ArrayDefaultPolicy>::PushBack(const GFx::AS3::Abc::NamespaceInfo& val);

}
}   // namespace f4m_1421b1a60

// @f4 0x1421b1ae0
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo,Scaleform::AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo,339>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1af0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void Construct(void* p, const T& source) { *(T*)p = source; }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class NamespaceSetInfo
{
public:
    const unsigned char* Data;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1af0
template <>
void ArrayData<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, AllocatorLH_POD<Scaleform::GFx::AS3::Abc::NamespaceSetInfo, 339>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::NamespaceSetInfo const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_1421b1af0

// @f4 0x1421b1b50
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::StringView,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::StringView,339>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1b60 {
namespace Scaleform {

struct ArrayDefaultPolicy
{
    uint64_t Capacity;
    uint64_t GetCapacity() const { return Capacity; }
};

template <class T, int SID> struct AllocatorLH {};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    uint64_t Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, uint64_t newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize)
    {
        uint64_t oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void PushBack(const T& val);
};

namespace GFx { namespace AS3 { namespace Abc {

class StringView
{
public:
    const unsigned char* Data;
};

}}}

// src: PC_PDB_2019 0x1421b1b60
template <class T, class Allocator, class SizePolicy>
void ArrayData<T, Allocator, SizePolicy>::PushBack(const T& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    new (&this->Data[this->Size - 1]) T(val);
}

typedef GFx::AS3::Abc::StringView StringView_t;
template void ArrayData<StringView_t, AllocatorLH<StringView_t, 339>, ArrayDefaultPolicy>::PushBack(const StringView_t&);

}
}   // namespace f4m_1421b1b60

// @f4 0x1421b1bd0
// Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::ValueDetail,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail,338>,Scaleform::ArrayDefaultPolicy>::PushBack   sf_array.h:242
namespace f4m_1421b1be0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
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
    static void Construct(void* p) { ::new(p) T; }
    static void Construct(void* p, const T& source) { ::new(p) T(source); }
    static void ConstructArray(void* p, UPInt count)
    {
        unsigned char* pdata = (unsigned char*)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    typedef T ValueType;

    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize) {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        } else if (newSize > Policy.GetCapacity()) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    typedef Allocator AllocatorType;

    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const T& val);
};

template <class ArrayData>
class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;

    void PushBack(const ValueType& val) { Data.PushBack(val); }

    ArrayData Data;
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ValueDetail
{
public:
    unsigned char Kind;
    long ValueIndex;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b1be0
template <>
void ArrayData<Scaleform::GFx::AS3::Abc::ValueDetail, AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, ArrayDefaultPolicy>::PushBack(Scaleform::GFx::AS3::Abc::ValueDetail const& val)
{
    BaseType::ResizeNoConstruct(this, this->Size + 1);
    AllocatorType::Construct(this->Data + this->Size - 1, val);
}
}
}   // namespace f4m_1421b1be0

// @f4 0x1421b1c50
// Scaleform::ArrayBase<Scaleform::ArrayData<Scaleform::GFx::AS3::Abc::MetadataInfo::Item,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item,338>,Scaleform::ArrayDefaultPolicy> >::PushDe   sf_array.h:525
namespace f4m_1421b1c60 {
namespace Scaleform {

typedef unsigned __int64 UPInt;

template <class T, int Stat> struct AllocatorLH {};

struct ArrayDefaultPolicy
{
    UPInt Capacity;
    UPInt GetCapacity() const { return Capacity; }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    T* Data;
    UPInt Size;
    SizePolicy Policy;

    void Reserve(const void* pheapAddr, UPInt newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            if (newSize < (Policy.GetCapacity() >> 1))
                Reserve(pheapAddr, newSize);
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    void PushBack(const T& val)
    {
        UPInt oldSize = this->Size;
        this->ResizeNoConstruct(this, oldSize + 1);
        T* slot = this->Data + this->Size - 1;
        if (slot)
            *slot = val;
    }
};

template <class D>
struct ArrayBase
{
    D Data;

    typename D::ValueType& PushDefault();
};

namespace GFx { namespace AS3 { namespace Abc {

class MetadataInfo
{
public:
    class Item
    {
    public:
        Item() : a(0), b(0) {}
        int a;
        int b;
    };
};

} } }

}

namespace Scaleform {

template <class T, class Allocator, class SizePolicy>
struct ArrayDataV : ArrayData<T, Allocator, SizePolicy>
{
    typedef T ValueType;
};

typedef ArrayBase<ArrayDataV<GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy> > MetadataItemArray_1421b1c60;

// src: PC_PDB_2019 0x1421b1c60
template <>
GFx::AS3::Abc::MetadataInfo::Item& MetadataItemArray_1421b1c60::PushDefault()
{
    GFx::AS3::Abc::MetadataInfo::Item def;
    Data.PushBack(def);
    return Data.Data[Data.Size - 1];
}

}
}   // namespace f4m_1421b1c60

// @f4 0x1421b1cd0
// Scaleform::GFx::AS3::Abc::Reader::Read16   as3_abc.h:1867
namespace f4m_1421b1ce0 {
uint16_t AS3_Abc_Read16(void* self);

bool Abc_Reader_Read16(void* self, uint16_t* out)
{
    uint16_t result = AS3_Abc_Read16((char*)self + 8);
    *out = result;
    return true;
}
}   // namespace f4m_1421b1ce0

// @f4 0x1421b1d30
// Scaleform::GFx::AS3::Abc::Read   as3_abc_read.cpp:355
namespace f4m_1421b1d40 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Read.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1421b1d40
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef long                SInt32;
}
inline void*   operator new        (Scaleform::UPInt n, void *ptr)   { return ptr; (n); }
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
};
}
namespace Scaleform {
struct AllocInfo
{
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
template<int Stat>
class NewOverrideBase
{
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
public:
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void DestructArray(T*, UPInt) {}
};
template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
    UPInt GetCapacity()    const      { return Capacity; }
private:
    UPInt Capacity;
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy>     BaseType;
    void Reserve(UPInt newCapacity)
    {
        BaseType::Reserve(this, newCapacity);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};
template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType       ValueType;
    void    Reserve(UPInt newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    void    PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform { namespace GFx { namespace AS3
{
namespace Abc
{
    typedef SInt32 SInd;
}
}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
enum AbcKind {
    AbcKind_unused              = 0x00,
    AbcKind_Utf8                = 0x01,
    AbcKind_Int                 = 0x03,
    AbcKind_UInt                = 0x04,
    AbcKind_PrivateNs           = 0x05,
    AbcKind_Double              = 0x06,
    AbcKind_Qname               = 0x07,
    AbcKind_Namespace           = 0x08,
    AbcKind_Multiname           = 0x09,
    AbcKind_False               = 0x0A,
    AbcKind_True                = 0x0B,
    AbcKind_Null                = 0x0C,
    AbcKind_QnameA              = 0x0D,
    AbcKind_MultinameA          = 0x0E,
    AbcKind_RTQname             = 0x0F,
    AbcKind_RTQnameA            = 0x10,
    AbcKind_RTQnameL            = 0x11,
    AbcKind_RTQnameLA           = 0x12,
    AbcKind_NamespaceSet        = 0x15,
    AbcKind_PackageNamespace    = 0x16,
    AbcKind_PackageInternalNs   = 0x17,
    AbcKind_ProtectedNamespace  = 0x18,
    AbcKind_ExplicitNamespace   = 0x19,
    AbcKind_StaticProtectedNs   = 0x1A,
    AbcKind_MultinameL          = 0x1B,
    AbcKind_MultinameLA         = 0x1C,
    AbcKind_TypeName            = 0x1D
};
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
template <typename T>
inline
int Read8(const T*& cp)
{
    return static_cast<int>(*cp++);
}
template <typename T>
inline
int ReadU30(const T*& cp);
enum ValueKind
{
    CONSTANT_Undefined = AbcKind_unused,
    CONSTANT_Utf8 = AbcKind_Utf8,
    CONSTANT_Int = AbcKind_Int,
    CONSTANT_UInt = AbcKind_UInt,
    CONSTANT_Double = AbcKind_Double,
    CONSTANT_Namespace = AbcKind_Namespace,
    CONSTANT_True = AbcKind_True,
    CONSTANT_False = AbcKind_False,
    CONSTANT_Null = AbcKind_Null,
    CONSTANT_PackageNamespace = AbcKind_PackageNamespace,
    CONSTANT_PackageInternalNs = AbcKind_PackageInternalNs,
    CONSTANT_ProtectedNamespace = AbcKind_ProtectedNamespace,
    CONSTANT_ExplicitNamespace = AbcKind_ExplicitNamespace,
    CONSTANT_StaticProtectedNs = AbcKind_StaticProtectedNs,
    CONSTANT_PrivateNs = AbcKind_PrivateNs
};
class MethodInfo;
class ValueDetail
{
    friend bool Read(const UInt8*& ptr, MethodInfo& obj);
private:
    UInt8   Kind;
    SInd    ValueIndex;
};
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    enum Flag
    {
        fNEED_ARGUMENTS = 0x01,
        fNEED_ACTIVATION = 0x02,
        fNEED_REST = 0x04,
        fHAS_OPTIONAL = 0x08,
        fSET_DXNS = 0x40,
        fHAS_PARAM_NAMES = 0x80
    };
    static bool HasOptionalParams(UInt8 flags)
    {
        return (flags & fHAS_OPTIONAL) != 0;
    }
    static bool HasParamNames(UInt8 flags)
    {
        return (flags & fHAS_PARAM_NAMES) != 0;
    }
public:
    bool HasOptionalParams() const
    {
        return HasOptionalParams(Flags);
    }
    bool HasParamNames() const
    {
        return HasParamNames(Flags);
    }
public:
    UInt8                   Flags;
    SInd                    RetTypeInd;
    SInd                    MethodBodyInfoInd;
    ArrayLH_POD<unsigned, StatMV_VM_AbcFile_Mem>   ParamTypes;
    ArrayLH<ValueDetail, StatMV_VM_AbcFile_Mem>    OptionalParams;
    ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem>       ParamNames;
};
inline
bool Read8(const UInt8*& ptr, UInt8& v)
{
    v = static_cast<UInt8>(Abc::Read8(ptr));
    return true;
}
inline
bool Read(const UInt8*& ptr, SInt32& v)
{
    v = ReadU30(ptr);
    return true;
}
}}}}
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
bool Read(const UInt8*& ptr, MethodInfo& obj)
{
    bool result = true;
    SInt32 param_count = 0;
    result = result &&
        Read(ptr, param_count) &&
        Read(ptr, obj.RetTypeInd);
    result = result && (obj.RetTypeInd >= 0);
    if (!result)
        return result;
    obj.ParamTypes.Reserve(param_count);
    for (int i = 0; i < param_count; ++i)
        obj.ParamTypes.PushBack(ReadU30(ptr));
    SInt32 name_ind;
    result = result &&
        Read(ptr, name_ind) &&
        Read8(ptr, obj.Flags);
    if (!result)
        return result;
    if (obj.HasOptionalParams())
    {
        SInt32 count = 0;
        result = result && Read(ptr, count);
        obj.OptionalParams.Reserve(count);
        for (int i = 0; result && (i < count); ++i)
        {
            ValueDetail detail;
            // Q14: inlined body of Scaleform::GFx::AS3::Abc::Read(const UInt8*&, ValueDetail&) (AS3_Abc_Read.cpp:337)
            bool ok = true;
            UInt8 kind = 0;
            ok = ok &&
                Read(ptr, detail.ValueIndex) &&
                Read8(ptr, kind);
            ok = ok && (detail.ValueIndex >= 0);
            detail.Kind = static_cast<ValueKind>(kind);
            result = result && ok;
            if (!result)
                return result;
            obj.OptionalParams.PushBack(detail);
        }
    }
    if (obj.HasParamNames())
    {
        obj.ParamNames.Reserve(param_count);
        for (int i = 0; i < param_count; ++i)
        {
            SInd ind = 0;
            result = result && Read(ptr, ind);
            if (result)
                obj.ParamNames.PushBack(ind);
            else
                break;
        }
    }
    return result;
}
}}}}
}   // namespace f4m_1421b1d40

// @f4 0x1421b1f70
// Scaleform::GFx::AS3::Abc::Read   as3_abc_read.cpp:338
namespace f4m_1421b1f80 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x4];
    int m4;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    unsigned char m0;
};

int AS3_Abc_ReadU30(void*, void*);

bool AS3_Abc_Read_f(Object2* apArg1, Object* apArg2)
{
    apArg2->m4 = AS3_Abc_ReadU30(apArg1, apArg2);
    Object3* ptr = apArg1->m0;
    unsigned char value = ptr->m0;
    ptr++;
    apArg1->m0 = ptr;
    bool result = apArg2->m4 >= 0;
    apArg2->pad0[0] = value;
    return result;
}
}   // namespace f4m_1421b1f80

// @f4 0x1421b1fb0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc.h:1882
namespace f4m_1421b1fc0 {
struct State_1421b2c80;
uint32_t AS3_Abc_ReadU30(State_1421b2c80*);

bool Abc_Reader_Read(void* self, uint32_t* result)
{
    *result = AS3_Abc_ReadU30((State_1421b2c80*)((char*)self + 8));
    return true;
}
}   // namespace f4m_1421b1fc0

// @f4 0x1421b1fd0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc.h:1881
namespace f4m_1421b1fe0 {
struct State_1421b2c80;
uint32_t AS3_Abc_ReadU30(State_1421b2c80*);

bool Abc_Reader_Read_2(void* self, uint32_t* result)
{
    *result = AS3_Abc_ReadU30((State_1421b2c80*)((char*)self + 8));
    return true;
}
}   // namespace f4m_1421b1fe0

// @f4 0x1421b1ff0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:831
namespace f4m_1421b2000 {
namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc
{
    typedef uint8_t UInt8;

    template<typename T>
    int ReadU30(const T*& cp);

    class StringView
    {
    public:
        StringView(const UInt8* data) : Data(data) {}

        const UInt8* Data;
    };

    class Code
    {
    public:
        virtual ~Code();

        StringView code;
    };

    class Reader
    {
    public:
        Reader(const UInt8* data, size_t size) : Size(size), CP(data) {}

        bool Read(Code& obj);

        const size_t Size;
        const UInt8* CP;
    };

    // The method body is the U30 length followed by that many bytes of code.
    // src: PC_PDB_2019 0x1421b2000
    bool Reader::Read(Code& obj)
    {
        obj.code = StringView(CP);
        CP += ReadU30(CP);
        return true;
    }
} } } }
}   // namespace f4m_1421b2000

// @f4 0x1421b2020
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:227
namespace f4m_1421b2030 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Read.cpp:226 (Reader::Read(ConstPool&)),
//      with the declarations it needs from Kernel/SF_Memory.h, Kernel/SF_Allocator.h, Kernel/SF_Array.h,
//      Kernel/SF_String.h, GFx/AS3/Abc/AS3_Abc_Type.h, GFx/AS3/Abc/AS3_Abc_ConstPool.h, GFx/AS3/Abc/AS3_Abc_Read.h
// src: PC_PDB_2019 0x1421b2030
extern "C" size_t strlen(const char* text);

namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;
}

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (placement new)
inline void* operator new(Scaleform::UPInt, void *ptr)
{
    return ptr;
}
inline void operator delete(void *, void *)
{
}

namespace Scaleform {
// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (AllocInfo)
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_MemoryHeap.h (MemoryHeap virtual table, slots 0x60 Free and 0x70 AllocAutoHeap)
class MemoryHeap
{
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void    SetLimitHandler(void* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (Memory; pGlobalHeap is Scaleform_Memory_pGlobalHeap)
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void* Realloc(void *p, UPInt newSize)
    {
        return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize);
    }
    static void Free(void *p)
    {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

template<int Stat>
class NewOverrideBase
{
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Allocator.h:131 (AllocatorBaseLH), :313 (ConstructorMov), :466 (AllocatorLH)
template<int SID>
class AllocatorBaseLH
{
public:
    enum { StatId = SID };
    static void* Alloc(const void* pheapAddr, UPInt size, const char*, unsigned)
    {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(StatId, 0, 0));
    }
    static void* Realloc(void* p, UPInt newSize, const char*, unsigned)
    {
        return Memory::Realloc(p, newSize);
    }
    static void Free(void *p)
    {
        Memory::Free(p);
    }
};

template<class T>
class ConstructorPOD
{
public:
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void Destruct(T*) {}
    static void DestructArray(T*, UPInt) {}
    static bool IsMovable() { return true; }
};

template<class T>
class ConstructorMov
{
public:
    static void Construct(void* p, const T& source)
    {
        ::new(p) T(source);
    }
    static void Destruct(T* p)
    {
        p->~T();
    }
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i=0; i<count; ++i, --p)
            p->~T();
    }
    static bool IsMovable() { return true; }
};

template<class T, int SID> struct AllocatorLH_POD : AllocatorBaseLH<SID>, ConstructorPOD<T> {};
template<class T, int SID> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};

// src: Scaleform GFx 4.3.28 Kernel/SF_Array.h (ArrayDefaultPolicy, ArrayDataBase, ArrayData, ArrayBase, ArrayLH, ArrayLH_POD)
struct ArrayDefaultPolicy
{
    UPInt GetMinCapacity() const { return 0; }
    UPInt GetGranularity() const { return 4; }
    bool  NeverShrinking() const { return 0; }
    void  SetCapacity(UPInt capacity) { Capacity = capacity; }
    UPInt GetCapacity() const
    {
        return Capacity;
    }
private:
    UPInt Capacity;
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    // src: Scaleform GFx 4.3.28 Kernel/SF_Array.h:111
    void Reserve(const void* pheapAddr, UPInt newCapacity)
    {
        if (Policy.NeverShrinking() && newCapacity < GetCapacity())
            return;

        if (newCapacity < Policy.GetMinCapacity())
            newCapacity = Policy.GetMinCapacity();

        // Resize the buffer.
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
            UPInt gran = Policy.GetGranularity();
            newCapacity = (newCapacity + gran - 1) / gran * gran;
            if (Data)
            {
                if (Allocator::IsMovable())
                {
                    Data = (T*)Allocator::Realloc(Data, sizeof(T) * newCapacity, __FILE__, __LINE__);
                }
                else
                {
                    T* newData = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
                    UPInt i, s;
                    s = (Size < newCapacity) ? Size : newCapacity;
                    for (i = 0; i < s; ++i)
                    {
                        Allocator::Construct(&newData[i], Data[i]);
                        Allocator::Destruct(&Data[i]);
                    }
                    for (i = s; i < Size; ++i)
                    {
                        Allocator::Destruct(&Data[i]);
                    }
                    Allocator::Free(Data);
                    Data = newData;
                }
            }
            else
            {
                Data = (T*)Allocator::Alloc(pheapAddr, sizeof(T) * newCapacity, __FILE__, __LINE__);
            }
            Policy.SetCapacity(newCapacity);
        }
    }
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    void Reserve(UPInt newCapacity)
    {
        BaseType::Reserve(this, newCapacity);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    void Reserve(UPInt newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    ValueType& At(UPInt index)
    {
        return Data.Data[index];
    }
    void PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    ValueType& Back()
    {
        return At(Data.Size - 1);
    }
protected:
    ArrayData Data;
};

template<class T, int SID>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, ArrayDefaultPolicy> >
{
};

template<class T, int SID>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, ArrayDefaultPolicy> >
{
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Std.h (SFstrlen)
inline UPInt SFstrlen(const char* str)
{
    return strlen(str);
}

// src: Scaleform GFx 4.3.28 Kernel/SF_String.h (StringDataPtr)
class StringDataPtr
{
public:
    StringDataPtr(const StringDataPtr& p)
        : pStr(p.pStr), Size(p.Size) {}
    StringDataPtr(const char* pstr)
        : pStr(pstr), Size((pstr != 0) ? SFstrlen(pstr) : 0) {}
protected:
    const char* pStr;
    UPInt       Size;
};
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
// src: Scaleform GFx 4.3.28 Kernel/SF_Stats.h, GFx/GFx_Stats.h (StatMV_VM_AbcFile_Mem, StatMV_VM_AbcConstPool_Mem)
enum
{
    StatMV_VM_AbcFile_Mem      = 0x152,
    StatMV_VM_AbcConstPool_Mem = 0x153
};

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc_Type.h
enum NamespaceKind
{
    NS_Undefined = -1,
    NS_Public,
    NS_Protected,
    NS_StaticProtected,
    NS_Private,
    NS_Explicit,
    NS_PackageInternal
};
typedef SInt32 SInd;
typedef UInt32 UInd;

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc_ConstPool.h (NamespaceInfo, NamespaceSetInfo, Multiname, StringView, ConstPool)
class NamespaceInfo
{
public:
    NamespaceInfo(NamespaceKind k, const StringDataPtr& uri)
    : Kind(k)
    , NameURI(uri)
    {
    }
private:
    NamespaceKind   Kind;
    StringDataPtr   NameURI;
};

class NamespaceSetInfo
{
    friend class Reader;
private:
    const UInt8*    Data;
};

enum MultinameKind
{
    MN_QName        = 0x00
};

class Multiname
{
    friend class Reader;
public:
    static const Multiname& GetAnyType()
    {
        return Abc_Multiname_AnyType;
    }
private:
    // AnyType
    static const Multiname  Abc_Multiname_AnyType;
public:
    SInd            Ind;
    SInd            NextIndex;
    SInd            NameIndex;
    MultinameKind   Kind;
};

class StringView
{
public:
    StringView()
        : Data(&Abc_StringView_Empty)
    {
    }
    StringView(const UInt8* d)
        : Data(d)
    {
    }
private:
    // Empty
    static const UInt8  Abc_StringView_Empty;
    const UInt8*        Data;
};

class ConstPool : public NewOverrideBase<StatMV_VM_AbcConstPool_Mem>
{
    friend class Reader;
public:
    typedef ArrayLH_POD<SInt32, StatMV_VM_AbcConstPool_Mem> IntType;
    typedef ArrayLH_POD<UInt32, StatMV_VM_AbcConstPool_Mem> UIntType;
    typedef ArrayLH<Multiname, StatMV_VM_AbcConstPool_Mem> MultinamesType;
    typedef ArrayLH<StringView, StatMV_VM_AbcConstPool_Mem> StringsType;
    typedef ArrayLH<NamespaceInfo, StatMV_VM_AbcConstPool_Mem> NamespaceType;
    typedef ArrayLH_POD<NamespaceSetInfo, StatMV_VM_AbcConstPool_Mem> NamespaceSetType;
private:
    UInt32              DoubleCount;
    const UInt8*        Doubles;
    IntType             ConstInt;
    UIntType            ConstUInt;
    StringsType         ConstStr;
    NamespaceType       ConstNamespace;
    NamespaceSetType    const_ns_set;
    MultinamesType      const_multiname;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc_Read.h (ReadU30 and the readers built on it)
template <typename T>
inline int ReadU30(const T*& cp);

template <typename T>
inline UInt32 ReadU32(const T*& cp)
{
    return ReadU30(cp);
}

template <typename T>
inline SInt32 ReadS32(const T*& cp)
{
    return static_cast<SInt32>(ReadU30(cp));
}

inline bool Read(const UInt8*& ptr, UInt32& v)
{
    v = ReadU30(ptr);
    return true;
}

class Reader : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    bool Read(UInt32& v)
    {
        return Abc::Read(CP, v);
    }
    bool Read(const ConstPool& cp, NamespaceInfo& obj);
    // Q14: the library defines this reader in AS3_Abc_Read.cpp:107; the game inlines it here, so its body is
    //      written in the class.
    bool Read(NamespaceSetInfo& obj)
    {
        bool    result = true;
        UInd    entry = 0;
        UInt32  size = 0;

        obj.Data = CP;
        result = result && Read(size);
        for (UInt32 i = 0; result && (i < size); ++i)
        {
            result = result && Read(entry);
            if (!result || (entry <= 0))
                return false;
        }

        return result;
    }
    bool Read(const ConstPool& cp, Multiname& obj);
    bool Read(ConstPool& obj);
private:
    const UPInt     Size;
    const UInt8*    CP;
};

bool Reader::Read(ConstPool& obj)
{
    bool result = true;
    UInt32 number = 0;

    // Read int.
    result = result && Read(number);
    if (result)
    {
        obj.ConstInt.Reserve(number);
        obj.ConstInt.PushBack(0);
        for (UInt32 i = 1; i < number; ++i)
            obj.ConstInt.PushBack(ReadS32(CP));
    }

    // Read uint.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.ConstUInt.Reserve(number);
        obj.ConstUInt.PushBack(0);
        for (UInt32 i = 1; i < number; ++i)
            obj.ConstUInt.PushBack(ReadU32(CP));
    }

    // Read double.
    obj.DoubleCount = 0;
    obj.Doubles = 0;
    result = result && Read(obj.DoubleCount);
    if (result)
    {
        obj.Doubles = CP;
        if (obj.DoubleCount)
            CP += 8 * (obj.DoubleCount - 1);
    }

    // Read string.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.ConstStr.Reserve(number);
        obj.ConstStr.PushBack(StringView());
        for (UInt32 i = 0; number > 0 && i < number - 1; ++i)
        {
            obj.ConstStr.PushBack(StringView(CP));
            const int size = ReadU30(CP);
            CP += size;
        }
    }

    // Read namespace.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.ConstNamespace.Reserve(number);
        obj.ConstNamespace.PushBack(NamespaceInfo(NS_Public, ""));
        for (UInt32 i = 1; i < number; ++i)
        {
            NamespaceInfo info(NS_Public, "");
            result = result && Read(obj, info);
            obj.ConstNamespace.PushBack(info);
        }
    }

    // Read namespace set.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.const_ns_set.Reserve(number);
        obj.const_ns_set.PushBack(NamespaceSetInfo());
        obj.const_ns_set.Back().Data = 0;
        NamespaceSetInfo info;
        for (UInt32 i = 1; i < number; ++i)
        {
            result = result && Read(info);
            obj.const_ns_set.PushBack(info);
        }
    }

    // Read multiname.
    number = 0;
    result = result && Read(number);
    if (result)
    {
        obj.const_multiname.Reserve(number + 1);
        obj.const_multiname.PushBack(Multiname::GetAnyType());
        for (UInt32 i = 1; i < number; ++i)
        {
            Multiname info = {-1, -1, 0, MN_QName};
            result = result && Read(obj, info);
            obj.const_multiname.PushBack(info);
        }
    }

    return result;
}
}}}}
}   // namespace f4m_1421b2030

// @f4 0x1421b2930
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:878
namespace f4m_1421b2940 {
// src: PC_PDB_2019 0x1421b2940

extern "C" void* MethodBodyInfo_ExceptionInfo_ctor(void*);

namespace Scaleform {

struct ArrayDefaultPolicy {
    unsigned __int64 Capacity;
};

template <class T, int SID>
struct AllocatorLH_POD {
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase {
    typedef T ValueType;

    void Reserve(const void* pheapAddr, unsigned __int64 newCapacity);

    void ResizeNoConstruct(const void* pheapAddr, unsigned __int64 newSize) {
        unsigned __int64 oldSize = Size;
        if (newSize < oldSize) {
            if (newSize < (Policy.Capacity >> 1)) {
                Reserve(pheapAddr, newSize);
            }
        } else if (newSize > Policy.Capacity) {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }

    ValueType* Data;
    unsigned __int64 Size;
    SizePolicy Policy;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayData : public ArrayDataBase<T, Allocator, SizePolicy> {
    typedef T ValueType;
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

    void Reserve(unsigned __int64 newCapacity) {
        if (newCapacity > this->Policy.Capacity) {
            BaseType::Reserve(this, newCapacity);
        }
    }

    void PushBack(const ValueType& val) {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

template <class T, int SID = 2, class SizePolicy = ArrayDefaultPolicy>
class ArrayLH_POD {
public:
    ArrayData<T, AllocatorLH_POD<T, SID>, SizePolicy> Data;

    void Reserve(unsigned __int64 newCapacity) {
        Data.Reserve(newCapacity);
    }

    void PushBack(const T& val) {
        Data.PushBack(val);
    }
};

template <int MemType>
class NewOverrideBase {
};

namespace GFx {
namespace AS3 {
namespace Abc {

template <class T>
int ReadU30(const T*& data);

namespace MethodBodyInfo {

class ExceptionInfo {
public:
    ExceptionInfo() {
        MethodBodyInfo_ExceptionInfo_ctor(this);
    }
    unsigned long from;
    unsigned long to;
    unsigned long target;
    unsigned long exc_type_ind;
    unsigned long var_name_ind;
};

class Exception : public NewOverrideBase<338> {
public:
    ArrayLH_POD<ExceptionInfo, 338, ArrayDefaultPolicy> info;
};

} // namespace MethodBodyInfo

class Reader : public NewOverrideBase<338> {
public:
    const unsigned __int64 Size;
    const unsigned char* CP;

    bool Read(MethodBodyInfo::ExceptionInfo& obj) {
        obj.from = ReadU30<unsigned char>(CP);
        obj.to = ReadU30<unsigned char>(CP);
        obj.target = ReadU30<unsigned char>(CP);
        obj.exc_type_ind = ReadU30<unsigned char>(CP);
        obj.var_name_ind = ReadU30<unsigned char>(CP);
        return true;
    }

    bool Read(MethodBodyInfo::Exception& obj);
};

bool Reader::Read(MethodBodyInfo::Exception& obj)
{
    bool result = true;
    int size = ReadU30<unsigned char>(CP);
    obj.info.Reserve(size);
    for (int i = 0; result && i < size; ++i)
    {
        MethodBodyInfo::ExceptionInfo info;
        result = Read(info);
        if (result)
            obj.info.PushBack(info);
    }
    return result;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421b2940

// @f4 0x1421b2a50
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:864
namespace f4m_1421b2a60 {
struct State_1421b2c80;

struct Stream_1421b2a60 {
    uint64_t unk00;
};

struct Values_1421b2a60 {
    uint32_t values[5];
};
uint32_t AS3_Abc_ReadU30(State_1421b2c80*);

bool Abc_Reader_Read_3(Stream_1421b2a60* stream, Values_1421b2a60* out)
{
    Stream_1421b2a60* reader = (Stream_1421b2a60*)((char*)stream + 8);
    out->values[0] = AS3_Abc_ReadU30((State_1421b2c80*)reader);
    out->values[1] = AS3_Abc_ReadU30((State_1421b2c80*)reader);
    out->values[2] = AS3_Abc_ReadU30((State_1421b2c80*)reader);
    out->values[3] = AS3_Abc_ReadU30((State_1421b2c80*)reader);
    out->values[4] = AS3_Abc_ReadU30((State_1421b2c80*)reader);
    return true;
}
}   // namespace f4m_1421b2a60

// @f4 0x1421b2ab0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:23
namespace f4m_1421b2ac0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8;
};

struct Object2
{
    uint8_t pad0[0x20];
    unsigned short m20;
    unsigned short m22;
    uint8_t pad24[0x4];
    unsigned char m28;
    uint8_t pad29[0xb7];
    unsigned char me0;
    uint8_t pade1[0x17];
    unsigned char mf8;
    uint8_t padf9[0x17];
    unsigned char m110;
    uint8_t pad111[0x17];
    unsigned char m128;
    uint8_t pad129[0x17];
    unsigned char m140;
    uint8_t pad141[0x17];
    unsigned char m158;
};

extern "C" unsigned short AS3_Abc_Read16(void*);
extern "C" void Abc_File_Clear(void*, void*);
extern "C" unsigned char Abc_Reader_Read_4(void*, void*);
extern "C" unsigned char Abc_Reader_Read_5(void*, void*);
extern "C" unsigned char Abc_Reader_Read_6(void*, void*, void*);
extern "C" unsigned char Abc_Reader_Read_7(void*, void*, void*, void*);
extern "C" unsigned char Abc_Reader_Read_8(void*, void*, void*);
extern "C" unsigned char Abc_Reader_Read_9(void*, void*, void*);

bool Abc_Reader_Read_10(Object* apArg1, Object2* apArg2)
{
    Abc_File_Clear(apArg2, apArg2);
    (&apArg2->m20)[0] = AS3_Abc_Read16(&apArg1->m8);
    unsigned short minor = AS3_Abc_Read16(&apArg1->m8);
    (&apArg2->m22)[0] = minor;
    if (minor == 0x2e && apArg2->m20 == 0x10)
    {
        if (!Abc_Reader_Read_4(apArg1, &apArg2->m28))
            goto fail;
        if (!Abc_Reader_Read_5(apArg1, &apArg2->me0))
            goto fail;
        if (!Abc_Reader_Read_9(apArg1, &apArg2->m28, &apArg2->mf8))
            goto fail;
        if (!Abc_Reader_Read_6(apArg1, &apArg2->m110, &apArg2->m128))
            goto fail;
        if (!Abc_Reader_Read_8(apArg1, &apArg2->m110, &apArg2->m140))
            goto fail;
        if (!Abc_Reader_Read_7(apArg1, &apArg2->m110, &apArg2->me0, &apArg2->m158))
            goto fail;
        return true;
    }
fail:
    return false;
}
}   // namespace f4m_1421b2ac0

// @f4 0x1421b2bb0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:716
namespace f4m_1421b2bc0 {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int Stat, class Pol>
class ArrayLH_POD : public ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol>
{
public:
    typedef ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol> BaseType;

    void ResizeNoConstruct(uint64_t newSize)
    {
        if (newSize < this->Size)
        {
            if (newSize < (this->Policy.Capacity >> 1))
                this->Reserve(this, newSize);
        }
        else if (newSize > this->Policy.Capacity)
        {
            this->Reserve(this, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

namespace Instance {
class Interfaces : public NewOverrideBase<338>
{
public:
    ArrayLH_POD<int, 338, ArrayDefaultPolicy> info;
};
}

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(Instance::Interfaces& obj);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b2bc0
bool Reader::Read(Instance::Interfaces& obj)
{
    int count = ReadU30(CP);
    if ((uint64_t)(int64_t)count > obj.info.Policy.Capacity)
        obj.info.Reserve(&obj.info, count);
    for (int i = 0; i < count; ++i)
    {
        int val = ReadU30(CP);
        obj.info.PushBack(val);
    }
    return true;
}

} } } }
}   // namespace f4m_1421b2bc0

// @f4 0x1421b2c70
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:486
namespace f4m_1421b2c80 {
struct State_1421b2c80 {
    uint64_t unk00;
};

struct Object_1421b2c80 {
    uint32_t first;
    uint32_t second;
};

uint32_t AS3_Abc_ReadU30(State_1421b2c80* state);

bool Abc_Reader_Read_11(State_1421b2c80* state, Object_1421b2c80* output)
{
    State_1421b2c80* generator = &state[1];
    output->first = AS3_Abc_ReadU30(generator);
    output->second = AS3_Abc_ReadU30(generator);
    return true;
}
}   // namespace f4m_1421b2c80

// @f4 0x1421b2cb0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:627
namespace f4m_1421b2cc0 {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

template<class T, int Stat, class Pol>
class ArrayLH_POD : public ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol>
{
public:
    typedef ArrayDataBase<T, AllocatorLH_POD<T, Stat>, Pol> BaseType;

    void ResizeNoConstruct(uint64_t newSize)
    {
        if (newSize < this->Size)
        {
            if (newSize < (this->Policy.Capacity >> 1))
                this->Reserve(this, newSize);
        }
        else if (newSize > this->Policy.Capacity)
        {
            this->Reserve(this, newSize + (newSize >> 2));
        }
        this->Size = newSize;
    }

    void PushBack(const T& val)
    {
        ResizeNoConstruct(this->Size + 1);
        this->Data[this->Size - 1] = val;
    }
};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

namespace TraitInfo {
class MetaInfo : public NewOverrideBase<338>
{
public:
    ArrayLH_POD<long, 338, ArrayDefaultPolicy> info;
};
}

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(TraitInfo::MetaInfo& obj);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b2cc0
bool Reader::Read(TraitInfo::MetaInfo& obj)
{
    int count = ReadU30(CP);
    if ((uint64_t)(int64_t)count > obj.info.Policy.Capacity)
        obj.info.Reserve(&obj.info, count);
    for (int i = 0; i < count; ++i)
    {
        long val = ReadU30(CP);
        obj.info.PushBack(val);
    }
    return true;
}

} } } }
}   // namespace f4m_1421b2cc0

// @f4 0x1421b2f50
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:108
namespace f4m_1421b2f60 {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

class NamespaceSetInfo
{
public:
    const unsigned char* Data;
};

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(NamespaceSetInfo& obj);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b2f60
bool Reader::Read(NamespaceSetInfo& obj)
{
    obj.Data = CP;
    unsigned int count = ReadU30(CP);
    unsigned int i = 0;
    bool result = true;
    bool done = false;
    while (!done)
    {
        if (i >= count)
            done = true;
        else if (!ReadU30(CP))
        {
            result = false;
            done = true;
        }
        else
            ++i;
    }
    return result;
}

} } } }
}   // namespace f4m_1421b2f60

// @f4 0x1421b2fb0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:525
namespace f4m_1421b2fc0 {
// src: PC_PDB_2019 0x1421b2fc0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and helper names, layouts, base classes, enum values)
namespace Scaleform
{
    // src: PDB 1.10.155 (base)
    template <int Stat>
    class NewOverrideBase
    {
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                // src: PDB 1.10.155 (ReadU30, Read8)
                template <class T>
                int ReadU30(const T*& ptr);

                template <class T>
                inline int Read8(const T*& cp)
                {
                    return static_cast<int>(*cp++);
                }

                inline bool Read8(const unsigned char*& ptr, unsigned char& v)
                {
                    v = static_cast<unsigned char>(Read8(ptr));
                    return true;
                }

                bool AS3_Abc_IsValidValueKind(unsigned char kind);   // Abc::IsValidValueKind (src: PDB 1.10.155)

                enum ValueKind
                {
                };

                // src: PDB 1.10.155 (members, constructor)
                class ValueDetail
                {
                public:
                    ValueDetail(long ind, ValueKind kind) : Kind(static_cast<unsigned char>(kind)), ValueIndex(ind) {}

                    unsigned char Kind;
                    long ValueIndex;
                };

                // src: PDB 1.10.155 (base, members, Type, MetaInfo, GetType, GetKind, HasMetaData)
                class TraitInfo : public NewOverrideBase<338>
                {
                public:
                    enum Type
                    {
                        tSlot = 0,
                        tMethod = 1,
                        tGetter = 2,
                        tSetter = 3,
                        tClass = 4,
                        tFunction = 5,
                        tConst = 6
                    };

                    class MetaInfo
                    {
                        uint8_t unknown000[0x18];
                    };

                    // the low four bits of the kind byte are the trait's type
                    Type GetType() const { return static_cast<Type>(kind & 0x0f); }
                    unsigned char GetKind() const { return kind; }
                    // the metadata attribute bit
                    static bool HasMetaData(unsigned char kind) { return (kind & 0x40) != 0; }

                    unsigned char kind;
                    long name_ind;
                    long SlotId;
                    long Ind;
                    ValueDetail default_value;
                    MetaInfo meta_info;
                };

                // src: PDB 1.10.155 (base, members, Read overloads, Read8)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    bool Read(long& v)
                    {
                        v = ReadU30(CP);
                        return true;
                    }
                    bool Read8(unsigned char& v) { return Abc::Read8(CP, v); }

                    bool Read(TraitInfo& obj);
                    bool Read(TraitInfo::MetaInfo& obj);

                    const unsigned __int64 Size;
                    const unsigned char* CP;
                };

                bool Reader::Read(TraitInfo& obj)
                {
                    bool result = true;

                    result = result && Read(obj.name_ind) && Read8(obj.kind);

                    result = result && (obj.name_ind >= 0);
                    if (!result)
                    {
                        return result;
                    }

                    switch (obj.GetType())
                    {
                    case TraitInfo::tSlot:
                    case TraitInfo::tConst:
                        {
                            long valueIndex = 0;

                            result = result && Read(obj.SlotId) && Read(obj.Ind) && Read(valueIndex);

                            if (!result)
                            {
                                return result;
                            }

                            // a slot with a default value names it and its kind
                            if (valueIndex)
                            {
                                unsigned char kind = 0;
                                result = result && Read8(kind);

                                if (!AS3_Abc_IsValidValueKind(kind))
                                {
                                    result = false;
                                }

                                obj.default_value = ValueDetail(valueIndex, static_cast<ValueKind>(kind));
                            }
                        }
                        break;
                    case TraitInfo::tMethod:
                    case TraitInfo::tGetter:
                    case TraitInfo::tSetter:
                        result = result && Read(obj.SlotId) && Read(obj.Ind);
                        result = result && (obj.SlotId >= 0) && (obj.Ind >= 0);
                        break;
                    case TraitInfo::tClass:
                        result = result && Read(obj.SlotId) && Read(obj.Ind);
                        result = result && (obj.SlotId >= 0) && (obj.Ind >= 0);
                        break;
                    case TraitInfo::tFunction:
                        result = result && Read(obj.SlotId) && Read(obj.Ind);
                        result = result && (obj.SlotId >= 0) && (obj.Ind >= 0);
                        break;
                    default:
                        result = false;
                        break;
                    }

                    if (!result)
                    {
                        return result;
                    }

                    if (obj.HasMetaData(obj.GetKind()))
                    {
                        result = result && Read(obj.meta_info);
                    }

                    return result;
                }
            }
        }
    }
}
}   // namespace f4m_1421b2fc0

// @f4 0x1421b3330
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:679
namespace f4m_1421b3340 {
struct State_1421b2c80;

struct Result_1421b3340
{
    uint8_t unk00[0x18];
    int32_t index;              
};
uint32_t AS3_Abc_ReadU30(State_1421b2c80*);
bool Abc_Reader_ReadTraits(void *self, void *key, Result_1421b3340 *result);

bool Abc_Reader_Read_12(void *self, void *key, Result_1421b3340 *result)
{
    int index = AS3_Abc_ReadU30((State_1421b2c80*)((char *)self + 8));
    result->index = index;
    bool found = Abc_Reader_ReadTraits(self, key, result);
    int32_t resultIndex = result->index;
    return found && resultIndex >= 0;
}
}   // namespace f4m_1421b3340

// @f4 0x1421b33a0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:693
namespace f4m_1421b33b0 {
namespace Scaleform
{
    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitTable;

                struct HasCode
                {
                    uint64_t unk00;
                    uint64_t unk08;
                    uint64_t unk10;
                    uint64_t unk18;
                };

                struct InstanceInterfaces
                {
                    uint64_t unk00;
                    uint64_t unk08;
                };

                class Instance : public HasCode
                {
                public:
                    uint8_t flags;
                    int32_t name_ind;
                    int32_t super_name_ind;
                    int32_t protected_namespace_ind;
                    InstanceInterfaces implemented_interfaces;
                };

                class Reader
                {
                public:
                    uint64_t Size;
                    const uint8_t* CP;

                    bool Abc_Reader_Read_13(TraitTable& t, Instance& obj);
                };
            }
        }
    }
}

extern "C" int AS3_Abc_ReadU30(const uint8_t*& cp);
extern "C" bool Abc_Reader_Read_14(void* reader, void* interfaces);
extern "C" bool Abc_Reader_Read_12(void* reader, void* t, void* hasCode);

bool Scaleform::GFx::AS3::Abc::Reader::Abc_Reader_Read_13(Scaleform::GFx::AS3::Abc::TraitTable& t,
                                                     Scaleform::GFx::AS3::Abc::Instance& obj)
{
    obj.name_ind = AS3_Abc_ReadU30(CP);
    obj.super_name_ind = AS3_Abc_ReadU30(CP);

    uint8_t flags = *CP;
    ++CP;
    obj.flags = flags;

    bool valid = obj.name_ind >= 0 && obj.super_name_ind >= 0;

    if ((flags & 8) != 0)
    {
        if (valid)
            obj.protected_namespace_ind = AS3_Abc_ReadU30(CP);
        else
            valid = false;
    }
    else if (!valid)
    {
        valid = false;
    }

    if (valid && Abc_Reader_Read_14(this, &obj.implemented_interfaces) && Abc_Reader_Read_12(this, &t, &obj))
        return true;
    return false;
}
}   // namespace f4m_1421b33b0

// @f4 0x1421b3450
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:844
namespace f4m_1421b3460 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    void* m8; // +0x8
};

struct Object2
{
    uint8_t pad0[0x18];
    int m18; // +0x18
    int m1c; // +0x1c
    int m20; // +0x20
    int m24; // +0x24
    int m28; // +0x28
    uint8_t pad2c[0xc];
    void* m38; // +0x38
    unsigned char m40; // +0x40
};

int AS3_Abc_ReadU30(void*);
unsigned char Abc_Reader_Read_15(void*, void*);
unsigned char Abc_Reader_ReadTraits(void*, void*, void*);

unsigned char Abc_Reader_Read_16(Object* apArg1, void* apArg2, Object2* apArg3)
{
    apArg3->m18 = AS3_Abc_ReadU30(&apArg1->m8);
    apArg3->m1c = AS3_Abc_ReadU30(&apArg1->m8);
    apArg3->m20 = AS3_Abc_ReadU30(&apArg1->m8);
    apArg3->m24 = AS3_Abc_ReadU30(&apArg1->m8);
    apArg3->m28 = AS3_Abc_ReadU30(&apArg1->m8);
    apArg3->m38 = apArg1->m8;
    (*(__int64*)&apArg1->m8) += (__int64)AS3_Abc_ReadU30(&apArg1->m8);
    unsigned char value2;
    if (((Abc_Reader_Read_15(apArg1, &apArg3->m40)) != 0 && (Abc_Reader_ReadTraits(apArg1, apArg2, apArg3)) != 0) && apArg3->m18 >= 0)
    {
        value2 = 1;
    }
    else
    {
        value2 = 0;
    }
    return value2;
}
}   // namespace f4m_1421b3460

// @f4 0x1421b3510
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:900
namespace f4m_1421b3520 {
// src: Scaleform GFx 4.3.28, Src/GFx/AS3/Abc/AS3_Abc_Read.cpp:899 (Reader::Read(TraitTable&, MethodTable&, MethodBodyTable&)),
//      with the declarations it needs from Kernel/SF_Memory.h, Kernel/SF_ArrayBase.h, Kernel/SF_Array.h, GFx/AS3/Abc/AS3_Abc.h
// src: PC_PDB_2019 0x1421b3520
namespace Scaleform {
typedef size_t              UPInt;
typedef unsigned char       UInt8;
typedef long                SInt32;
typedef unsigned long       UInt32;

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (AllocInfo)
struct AllocInfo
{
    unsigned    StatId;
    AllocInfo(unsigned statId, const char*, unsigned) : StatId(statId)
    { }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_MemoryHeap.h (MemoryHeap virtual table, slots 0x60 Free and 0x70 AllocAutoHeap)
class MemoryHeap
{
protected:
    virtual ~MemoryHeap();
public:
    virtual void CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void    SetLimitHandler(void* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
    virtual void*   Realloc(void* oldPtr, UPInt newSize) = 0;
    virtual void    Free(void* ptr) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size,
                                  const AllocInfo* info = 0) = 0;
    virtual void*   AllocAutoHeap(const void *thisPtr, UPInt size, UPInt align,
                                  const AllocInfo* info = 0) = 0;
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (Memory; pGlobalHeap is Scaleform_Memory_pGlobalHeap)
class Memory
{
public:
    static MemoryHeap *Scaleform_Memory_pGlobalHeap;
    static void* AllocAutoHeap(const void *p, UPInt size, const AllocInfo& info)
    {
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
    }
    static void Free(void *p)
    {
        Scaleform_Memory_pGlobalHeap->Free(p);
    }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_Memory.h (NewOverrideBase, the delete operator it defines)
template<int Stat>
class NewOverrideBase
{
public:
    void operator delete(void *p)
    {
        Memory::Free(p);
    }
};

// src: Scaleform GFx 4.3.28 Kernel/SF_ArrayBase.h, Kernel/SF_Array.h (the members this function uses)
struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const
    {
        return Capacity;
    }
private:
    UPInt Capacity;
};

template<class T, int SID>
struct AllocatorLH_POD
{
    static void Construct(void *p, const T& source)
    {
        *(T*)p = source;
    }
    static void ConstructArray(void*, UPInt) {}
    static void DestructArray(T*, UPInt) {}
};

template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T ValueType;
    UPInt GetCapacity() const
    {
        return Policy.GetCapacity();
    }
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
    {
        UPInt oldSize = Size;
        if (newSize < oldSize)
        {
            Allocator::DestructArray(Data + newSize, oldSize - newSize);
            if (newSize < (Policy.GetCapacity() >> 1))
            {
                Reserve(pheapAddr, newSize);
            }
        }
        else if (newSize > Policy.GetCapacity())
        {
            Reserve(pheapAddr, newSize + (newSize >> 2));
        }
        Size = newSize;
    }
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};

template<class T, class Allocator, class SizePolicy> struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
{
    typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;
    void Reserve(UPInt newCapacity)
    {
        BaseType::Reserve(this, newCapacity);
    }
    void Resize(UPInt newSize)
    {
        UPInt oldSize = this->Size;
        BaseType::ResizeNoConstruct(this, newSize);
        if (newSize > oldSize)
            Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
    }
    void PushBack(const ValueType& val)
    {
        BaseType::ResizeNoConstruct(this, this->Size + 1);
        Allocator::Construct(this->Data + this->Size - 1, val);
    }
};

template<class ArrayData> class ArrayBase
{
public:
    typedef typename ArrayData::ValueType ValueType;
    void Reserve(UPInt newCapacity)
    {
        if (newCapacity > Data.GetCapacity())
            Data.Reserve(newCapacity);
    }
    ValueType& At(UPInt index)
    {
        return Data.Data[index];
    }
    const ValueType& operator [] (UPInt index) const
    {
        return Data.Data[index];
    }
    void PushBack(const ValueType& val)
    {
        Data.PushBack(val);
    }
    void PopBack(UPInt count = 1)
    {
        Data.Resize(Data.Size - count);
    }
    ValueType& Back()
    {
        return At(Data.Size - 1);
    }
protected:
    ArrayData Data;
};

template<class T, int SID>
class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, SID>, ArrayDefaultPolicy> >
{
};
}

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
// src: Scaleform GFx 4.3.28 Kernel/SF_Stats.h, GFx/GFx_Stats.h (StatMV_VM_AbcFile_Mem)
enum { StatMV_VM_AbcFile_Mem = 0x152 };

typedef SInt32 SInd;

// src: Scaleform GFx 4.3.28 GFx/AS3/AS3_AbcDataBuffer.h, GFx/AS3/Abc/AS3_Abc_Type.h (MiInd, MbiInd)
class MiInd
{
public:
    explicit MiInd(SInd ind = -1) : Ind(ind) {}
    SInd Get() const
    {
        return Ind;
    }
private:
    SInd Ind;
};

class MbiInd
{
public:
    explicit MbiInd(SInd ind = -1) : Ind(ind) {}
    SInd Get() const
    {
        return Ind;
    }
private:
    SInd Ind;
};

template <typename T>
inline int ReadU30(const T*& cp);

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc.h (MethodInfo, MethodTable, MethodBodyInfo, MethodBodyTable, TraitTable)
class MethodInfo : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
    friend class Reader;
private:
    void SetMethodBodyInfoInd(MbiInd ind)
    {
        MethodBodyInfoInd = ind.Get();
    }
public:
    UInt8 Flags;
    SInd  RetTypeInd;
    SInd  MethodBodyInfoInd;
};

class MethodTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
    friend class Reader;
private:
    ArrayLH_POD<MethodInfo*, StatMV_VM_AbcFile_Mem> Info;
};

class TraitTable;

class HasTraits : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
private:
    ArrayLH_POD<SInd, StatMV_VM_AbcFile_Mem> obj_traits;
};

// src: Scaleform GFx 4.3.28 GFx/AS3/Abc/AS3_Abc_ConstPool.h (StringView)
class StringView
{
private:
    const UInt8* Data;
};

class Code : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    virtual ~Code();
private:
    StringView code;
};

class MethodBodyInfo : public HasTraits
{
public:
    ~MethodBodyInfo();

    class ExceptionInfo
    {
    private:
        UInt32 from;
        UInt32 to;
        UInt32 target;
        UInt32 exc_type_ind;
        UInt32 var_name_ind;
    };
    class Exception : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
    {
    private:
        ArrayLH_POD<ExceptionInfo, StatMV_VM_AbcFile_Mem> info;
    };

    MiInd GetMethodInfoInd() const
    {
        return MiInd(method_info_ind);
    }
private:
    SInd      method_info_ind;
    SInt32    max_stack;
    SInt32    local_reg_count;
    SInt32    init_scope_depth;
    SInt32    max_scope_depth;
    Code      code;
    Exception exception;
};

class MethodBodyTable : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
    friend class Reader;
private:
    ArrayLH_POD<MethodBodyInfo*, StatMV_VM_AbcFile_Mem> Info;
};

// MethodBodyInfo::MethodBodyInfo() (the constructor the library defines in AS3_Abc.cpp); returns the object
MethodBodyInfo* Abc_MethodBodyInfo_ctor(void* memory);

inline bool Read(const UInt8*& ptr, SInt32& v)
{
    v = ReadU30(ptr);
    return true;
}

class Reader : public NewOverrideBase<StatMV_VM_AbcFile_Mem>
{
public:
    bool Read(SInt32& v)
    {
        return Abc::Read(CP, v);
    }
    bool Read(TraitTable& t, MethodBodyInfo& obj);
    bool Read(TraitTable& t, MethodTable& mt, MethodBodyTable& obj);
private:
    const UPInt  Size;
    const UInt8* CP;
};

bool Reader::Read(TraitTable& t, MethodTable& mt, MethodBodyTable& obj)
{
    bool result = true;

    SInd count = 0;
    result = result && Read(count);

    obj.Info.Reserve(count);
    for (SInd i = 0; i < count; ++i)
    {
        // obj.Info stores pointers.
        // Q14: the library writes SF_HEAP_AUTO_NEW(this) MethodBodyInfo(); the constructor is reached by its address here,
        //      so the allocation and the null-checked constructor call are spelled out.
        void* memory = Memory::AllocAutoHeap(this, sizeof(MethodBodyInfo), AllocInfo(StatMV_VM_AbcFile_Mem, __FILE__, __LINE__));
        obj.Info.PushBack(memory ? Abc_MethodBodyInfo_ctor(memory) : 0);
        MethodBodyInfo& mbi = *obj.Info.Back();

        result = result && Read(t, mbi);
        if (result)
        {
            // Establish connection between MethodBodyInfo and MethodInfo.
            mt.Info[mbi.GetMethodInfoInd().Get()]->SetMethodBodyInfoInd(MbiInd(i));
        }
        else
        {
            delete obj.Info.Back();
            obj.Info.PopBack();
            break;
        }
    }

    return result;
}
}}}}
}   // namespace f4m_1421b3520

// @f4 0x1421b36d0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:797
namespace f4m_1421b36e0 {
namespace Scaleform {

template <int N>
class NewOverrideBase {};

struct ArrayDefaultPolicy {};

template <class T, int Stat, class Policy>
class ArrayLH_POD
{
public:
    T* Data;
    uint64_t Size;
    uint64_t Policy_;
};

namespace GFx { namespace AS3 { namespace Abc {

template <class T> int ReadU30(const T*& pos);

class TraitTable : public NewOverrideBase<338>
{
public:
    char data[0x18];
};

class HasCode
{
public:
    ArrayLH_POD<long, 338, ArrayDefaultPolicy> Traits;     // 0x00
};

class ScriptInfo : public HasCode
{
public:
    int MethodInfoInd;                                    // 0x18
};

class Reader : public NewOverrideBase<338>
{
public:
    bool Read(TraitTable& t, ScriptInfo& obj);
    bool ReadTraits(TraitTable& t, ArrayLH_POD<long, 338, ArrayDefaultPolicy>& traits);

    const uint64_t Size;
    const unsigned char* CP;
};

// src: PC_PDB_2019 0x1421b36e0
bool Reader::Read(TraitTable& t, ScriptInfo& obj)
{
    obj.MethodInfoInd = ReadU30(CP);
    if (ReadTraits(t, obj.Traits) && obj.MethodInfoInd >= 0)
        return true;
    return false;
}

} } } }
}   // namespace f4m_1421b36e0

// @f4 0x1421b3730
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:806
namespace f4m_1421b3740 {
// src: PC_PDB_2019 0x1421b3740 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;

    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (struct: a heap address given by an address inside it)
    struct MemAddressPtr
    {
        MemAddressPtr(const void* p) : Ptr(p) {}

        const void* Ptr;
    };

    // src: PDB 1.10.155 (Free, AllocAutoHeap)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

        static void* AllocAutoHeap(const void* addr, UPInt size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size, &info);
        }
    };

    // src: PDB 1.10.155 (class template; the new operators that take a heap address, and the delete operators)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(UPInt sz, MemAddressPtr adr)
        {
            return Memory::AllocAutoHeap(adr.Ptr, sz, AllocInfo(Id, 0, 0));
        }

        static void operator delete(void* p) { Memory::Free(p); }
        static void operator delete(void* p, MemAddressPtr) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (struct, member Capacity, GetCapacity, SetCapacity)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template; the allocator of the global heap for plain data)
    template <class T, int Id>
    struct AllocatorLH_POD
    {
        static void Free(void* p) { Memory::Free(p); }

        // a plain value is stored by assignment
        static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
    };

    // src: PDB 1.10.155 (class template, members, Reserve, ResizeNoConstruct)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }

            Size = newSize;
        }

        void PushBack(const T& val)
        {
            ResizeNoConstruct(this, Size + 1);
            AllocT::Construct(Data + Size - 1, val);
        }

        T* Data;
        UPInt Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (class template, the array of plain data in the global heap: the constructor, the destructor, GetSize,
    // Reserve, PushBack, PopBack, Back, operator[])
    template <class T, int Id, class PolicyT>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD()
        {
            Data.Data = 0;
            Data.Size = 0;
            Data.Policy.Capacity = 0;
        }

        ~ArrayLH_POD() { AllocatorLH_POD<T, Id>::Free(Data.Data); }

        UPInt GetSize() const { return Data.Size; }

        void Reserve(UPInt newCapacity)
        {
            if (newCapacity > Data.Policy.GetCapacity())
                Data.Reserve(this, newCapacity);
        }

        void PushBack(const T& val) { Data.PushBack(val); }

        void PopBack(UPInt count = 1) { Data.ResizeNoConstruct(this, Data.Size - count); }

        T& Back() { return Data.Data[Data.Size - 1]; }

        ArrayDataBase<T, AllocatorLH_POD<T, Id>, PolicyT> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitTable;

                // src: PDB 1.10.155 (the 30-bit variable-length read of the byte stream)
                template <class T>
                int ReadU30(const T*& cp);

                // src: PDB 1.10.155 (the read of a signed value out of the byte stream)
                inline bool Read(const unsigned char*& ptr, long& v)
                {
                    v = ReadU30(ptr);
                    return true;
                }

                // src: PDB 1.10.155 (class, member obj_traits)
                class HasTraits : public NewOverrideBase<338>
                {
                public:
                    typedef ArrayLH_POD<long, 338, ArrayDefaultPolicy> ObjectTraits;

                    ObjectTraits& GetObjectTraits() { return obj_traits; }

                private:
                    friend class Reader;

                    ObjectTraits obj_traits;
                };

                // src: PDB 1.10.155 (class, member method_info_ind, the constructor)
                class HasCode : public HasTraits
                {
                public:
                    HasCode() : method_info_ind(-1) {}

                private:
                    friend class Reader;

                    long method_info_ind;
                };

                // src: PDB 1.10.155 (class, base)
                class ScriptInfo : public HasCode
                {
                };

                // src: PDB 1.10.155 (class, member Info)
                class ScriptTable : public NewOverrideBase<338>
                {
                private:
                    friend class Reader;

                    ArrayLH_POD<ScriptInfo*, 338, ArrayDefaultPolicy> Info;
                };

                // src: PDB 1.10.155 (class, member CP, the reads, ReadTraits)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    bool Read(TraitTable& t, ScriptTable& obj);

                    bool ReadTraits(TraitTable& t, HasTraits::ObjectTraits& traits);

                private:
                    unsigned char unknown008[0x8];
                    const unsigned char* CP;

                    bool Read(long& v) { return Abc::Read(CP, v); }

                    bool Read(TraitTable& t, HasTraits& obj) { return ReadTraits(t, obj.GetObjectTraits()); }

                    bool Read(TraitTable& t, HasCode& obj)
                    {
                        bool result = true;

                        result = result
                            && Read(obj.method_info_ind)
                            && Read(t, static_cast<HasTraits&>(obj));

                        result = result && (obj.method_info_ind >= 0);

                        return result;
                    }

                    bool Read(TraitTable& t, ScriptInfo& obj)
                    {
                        bool result = true;

                        result = Read(t, static_cast<HasCode&>(obj));

                        return result;
                    }
                };

                // src: PC_PDB_2019 0x1421b3740 (function name, parameter names)
                // written after the Scaleform GFx 4.3 source
                bool Reader::Read(TraitTable& t, ScriptTable& obj)
                {
                    bool result = true;

                    long count = 0;
                    result = result && Read(count);

                    obj.Info.Reserve(count);
                    for (int i = 0; i < count; ++i)
                    {
                        obj.Info.PushBack(new (MemAddressPtr(static_cast<void*>(this))) ScriptInfo());

                        result = result && Read(t, *obj.Info.Back());
                        if (!result)
                        {
                            delete obj.Info.Back();
                            obj.Info.PopBack();
                            break;
                        }
                    }

                    return result;
                }
            }
        }
    }
}
}   // namespace f4m_1421b3740

// @f4 0x1421b3900
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:730
namespace f4m_1421b3910 {
struct Result_1421b3340;
struct State_1421b2c80;

struct Result_1421b3910
{
    uint8_t unk00[0x18];
    int32_t index;              
};
uint32_t AS3_Abc_ReadU30(State_1421b2c80*);
bool Abc_Reader_ReadTraits(void*,void*,Result_1421b3340*);

bool Abc_Reader_Read_17(void *self, void *key, Result_1421b3910 *result)
{
    int index = AS3_Abc_ReadU30((State_1421b2c80*)((char *)self + 8));
    result->index = index;
    bool found = Abc_Reader_ReadTraits(self, key, (Result_1421b3340*)result);
    int32_t resultIndex = result->index;
    return found && resultIndex >= 0;
}
}   // namespace f4m_1421b3910

// @f4 0x1421b3960
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:451
namespace f4m_1421b3970 {
extern "C" int AS3_Abc_ReadU30(__int64);
extern "C" void Abc_StringView_ToStringDataPtr(__int64, __int64);
extern "C" __int64 Scaleform_ArrayBase_PushDefault(__int64);
extern "C" int Scaleform_ArrayDataBase_Reserve(__int64, __int64, __int64);

bool Abc_Reader_Read_18(__int64 a0, __int64 a1, __int64 a2)
{
    struct { __int64 q[2]; } lframe;

    __int64 v1008;
    __int64 v1010;
    __int64 v1011;
    __int64 v1012;
    unsigned int v1017;
    __int64 v1026;
    __int64 v1027;

    __int64 v1029;
    __int64 v1043;
    __int64 v1044;
    __int64 v1045;
    unsigned int v1050;
    __int64 v1059;
    bool v1060;
    __int64 v1061;
    __int64 v1062;
    __int64 v1063;
    __int64 v1064;
    __int64 v1065;

    __int64 v1093;
    __int64 v1094;
    unsigned int v1099;
    __int64 v1109;
    __int64 v1110;

    unsigned int v1116;
    __int64 t17;
    __int64 t3;
    v1008 = (__int64)((__int64)(a0) + (__int64)8);
    __int64 v1009;
    v1009 = (__int64)((__int64)(a2));
    v1010 = (__int64)((__int64)(a1));
    v1011 = (__int64)(v1008);
    v1012 = (unsigned int)((unsigned int)0);
    v1017 = (int)AS3_Abc_ReadU30((__int64)(v1011));
    __int64 v1028;
    if (v1017 == (unsigned int)0) {
        *(__int64*)((char*)(v1009)) = (__int64)(v1012);
        *(__int64*)((char*)(v1009) + 8) = (__int64)(v1012);
    } else {
        v1026 = (unsigned int)(v1017);
        v1027 = (__int64)(*(__int64*)((char*)(v1010) + 64));
        v1028 = (__int64)((__int64)&lframe);
        t3 = (__int64)(v1026 << (int)3);
        v1029 = (__int64)(v1027 + t3);
        Abc_StringView_ToStringDataPtr((__int64)(v1029), (__int64)(v1028));
        v1043 = lframe.q[0];
        v1044 = lframe.q[1];
        std::atomic_signal_fence(std::memory_order_seq_cst);
        *(__int64*)((char*)(v1009)) = (__int64)(v1043);
        *(__int64*)((char*)(v1009) + 8) = (__int64)(v1044);
    }
    v1045 = (__int64)(v1008);
    v1050 = (int)AS3_Abc_ReadU30((__int64)(v1045));
    v1059 = (__int64)(v1009 + (__int64)16);
    v1060 = true;
    v1062 = (unsigned int)(v1050);
    v1061 = (__int64)((int)(v1050));
    if ((unsigned __int64)(v1061) > (unsigned __int64)*(__int64*)((char*)(v1059) + 16)) {
        v1063 = (__int64)(v1061);
        v1064 = (__int64)(v1059);
        v1065 = (__int64)(v1059);
        Scaleform_ArrayDataBase_Reserve((__int64)(v1065), (__int64)(v1064), (__int64)(v1063));
    }
    __int64 v1084;
    if ((int)((unsigned int)(v1062)) > (int)0) {
        __int64 v1079;
        do {
            v1079 = (__int64)(v1059);
            v1084 = (__int64)Scaleform_ArrayBase_PushDefault((__int64)(v1079));
            v1093 = (__int64)(v1084);
            if (v1060) {
                v1094 = (__int64)(v1008);
                v1099 = (int)AS3_Abc_ReadU30((__int64)(v1094));
                *(int*)((char*)(v1093)) = (int)(v1099);
                v1060 = true;
            } else {
                v1060 = false;
            }
            v1062 = (__int64)(v1062 - (__int64)1);
        } while (v1062 != (__int64)0);
    }
    __int64 v1111;
    if (v1061 > (__int64)0) {
        do {
            v1109 = (__int64)(*(__int64*)((char*)(v1059)));
            t17 = (__int64)(v1012 << (int)3);
            v1110 = (__int64)(v1109 + t17);
            if (v1060) {
                v1111 = (__int64)(v1008);
                v1116 = (int)AS3_Abc_ReadU30((__int64)(v1111));
                *(int*)((char*)(v1110) + 4) = (int)(v1116);
                v1060 = true;
            } else {
                v1060 = false;
            }
            v1012 = (__int64)(v1012 + (__int64)1);
        } while (v1012 < v1061);
    }
    return v1060;
}
}   // namespace f4m_1421b3970

// @f4 0x1421b3a60
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:497
namespace f4m_1421b3a70 {
// src: PC_PDB_2019 0x1421b3a70 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, template arguments, virtual slots, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (slots 0-14)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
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
        virtual void Free(void* p) = 0;
        virtual void unknown068();
        virtual void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo* info) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (AllocAutoHeap, Free)
    class Memory
    {
    public:
        static void* AllocAutoHeap(const void* p, unsigned __int64 size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(p, size, &info);
        }

        static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    };

    struct MemAddressStub;

    // src: PDB 1.10.155 (operator new, operator delete)
    template <int Id>
    class NewOverrideBase
    {
    public:
        // the block goes to the heap that owns the given address
        static void* operator new(unsigned __int64 bytes, MemAddressStub* owner)
        {
            return Memory::AllocAutoHeap(owner, bytes, AllocInfo(Id));
        }

        static void operator delete(void* p, MemAddressStub*) { Memory::Free(p); }
        static void operator delete(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (member, GetCapacity)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 GetCapacity() const { return Capacity; }

        unsigned __int64 Capacity;
    };

    // src: PDB 1.10.155 (Free)
    template <class T, int Id>
    struct AllocatorLH_POD
    {
        static void Free(void* p) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (members, constructor, destructor, Reserve, ResizeNoConstruct)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        ArrayDataBase() : Data(0), Size(0) { Policy.Capacity = 0; }
        ~ArrayDataBase() { Allocation::Free(Data); }

        unsigned __int64 GetCapacity() const { return Policy.GetCapacity(); }

        void Reserve(const void* owner, unsigned __int64 capacity);

        // grows by a quarter, gives memory back once under half full
        void ResizeNoConstruct(const void* owner, unsigned __int64 newCount)
        {
            const unsigned __int64 current = Size;
            if (newCount < current)
            {
                if (newCount < (Policy.GetCapacity() >> 1))
                {
                    Reserve(owner, newCount);
                }
            }
            else if (newCount > Policy.GetCapacity())
            {
                Reserve(owner, newCount + (newCount >> 2));
            }
            Size = newCount;
        }

        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    // src: PDB 1.10.155 (base, ValueType, Reserve, Resize, PushBack)
    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
        typedef T ValueType;

        void Reserve(unsigned __int64 capacity) { ArrayDataBase<T, Allocation, Sizing>::Reserve(this, capacity); }

        void Resize(unsigned __int64 newCount) { this->ResizeNoConstruct(this, newCount); }

        void PushBack(const T& item)
        {
            this->ResizeNoConstruct(this, this->Size + 1);
            this->Data[this->Size - 1] = item;
        }
    };

    // src: PDB 1.10.155 (member, Reserve, PushBack, PopBack, At, Back)
    template <class Storage>
    class ArrayBase
    {
    public:
        typedef typename Storage::ValueType ValueType;

        void Reserve(unsigned __int64 capacity)
        {
            if (capacity > Data.GetCapacity())
            {
                Data.Reserve(capacity);
            }
        }

        void PushBack(const ValueType& item) { Data.PushBack(item); }
        void PopBack() { Data.Resize(Data.Size - 1); }

        ValueType& At(unsigned __int64 index) { return Data.Data[index]; }
        ValueType& Back() { return At(Data.Size - 1); }

        Storage Data;
    };

    // src: PDB 1.10.155 (base)
    template <class T, int Id, class Sizing = ArrayDefaultPolicy>
    class ArrayLH_POD : public ArrayBase<ArrayData<T, AllocatorLH_POD<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members)
    struct StringDataPtr
    {
        StringDataPtr() : pStr(0), Size(0) {}

        const char* pStr;
        unsigned __int64 Size;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                template <class Unit>
                int ReadU30(const Unit*& cursor);

                // src: PDB 1.10.155 (Read)
                inline bool Read(const unsigned char*& cursor, int& value)
                {
                    value = ReadU30(cursor);
                    return true;
                }

                class ConstPool;

                // src: PDB 1.10.155 (Item's members)
                class MetadataInfo : public NewOverrideBase<338>
                {
                public:
                    class Item
                    {
                    public:
                        long KeyInd;
                        long ValueInd;
                    };

                    MetadataInfo() {}

                    StringDataPtr Name;
                    ArrayBase<ArrayData<Item, AllocatorLH_POD<Item, 338>, ArrayDefaultPolicy> > Items;
                };

                // src: PDB 1.10.155 (base, member)
                class MetadataTable : public NewOverrideBase<338>
                {
                public:
                    ArrayLH_POD<MetadataInfo*, 338> Info;
                };

                // src: PDB 1.10.155 (base, members, Read)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    bool Read(int& value) { return Abc::Read(CP, value); }
                    bool Read(const ConstPool& cp, MetadataInfo& obj);
                    bool Read(const ConstPool& cp, MetadataTable& obj);

                    const unsigned __int64 Size;
                    const unsigned char* CP;
                };

                bool Reader::Read(const ConstPool& cp, MetadataTable& obj)
                {
                    bool ok = true;
                    int entries = 0;

                    ok = ok && Read(entries);
                    if (!ok)
                    {
                        return ok;
                    }

                    // one heap block per entry, from the heap that owns this reader
                    obj.Info.Reserve(entries);
                    for (int index = 0; index < entries; ++index)
                    {
                        obj.Info.PushBack(new (reinterpret_cast<MemAddressStub*>(this)) MetadataInfo());

                        ok = ok && Read(cp, *obj.Info.Back());
                        if (!ok)
                        {
                            // drop the entry that failed to read
                            delete obj.Info.Back();
                            obj.Info.PopBack();
                            break;
                        }
                    }

                    return ok;
                }
            }
        }
    }
}
}   // namespace f4m_1421b3a70

// @f4 0x1421b3c20
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:130
namespace f4m_1421b3c30 {
extern int AS3_Abc_ReadU30(const unsigned char *&cursor);

namespace Scaleform { namespace GFx { namespace AS3 { namespace Abc {
enum NameKind {
    QName, RTQName, MultinameKind, RTQNameL = 5, MultinameL,
    QNameA = 8, RTQNameA, MultinameA, RTQNameLA = 13, MultinameLA,
    TypeName = 16, InvalidName = 32
};
class Multiname {
public:
    int nameSpace, typeParameter, name;
    NameKind kind;
};
class ConstPool {
public:
    char precedingPools[0x88];
    Multiname *names;
};
class Reader {
public:
    const unsigned char *start, *cursor;
    bool Read(const ConstPool &pool, Multiname &out);
    bool readIndex(int &out) { out = AS3_Abc_ReadU30(cursor); return true; }
};

bool Reader::Read(const ConstPool &pool, Multiname &out) {
    bool ok = true;
    NameKind kind;
    const unsigned char byte = *cursor;
    ++cursor;
    switch (byte) {
    case 7: kind = QName; break;
    case 13: kind = QNameA; break;
    case 15: kind = RTQName; break;
    case 16: kind = RTQNameA; break;
    case 17: kind = RTQNameL; break;
    case 18: kind = RTQNameLA; break;
    case 9: kind = MultinameKind; break;
    case 27: kind = MultinameL; break;
    case 14: kind = MultinameA; break;
    case 28: kind = MultinameLA; break;
    case 29: kind = TypeName; break;
    default: kind = InvalidName; ok = false; break;
    }
    out.kind = kind;
    switch (kind) {
    case QName: case QNameA:
        ok = ok && readIndex(out.nameSpace) && readIndex(out.name);
        break;
    case RTQName: case RTQNameA:
        ok = ok && readIndex(out.name);
        break;
    case MultinameKind: case MultinameA:
        ok = ok && readIndex(out.name) && readIndex(out.nameSpace);
        break;
    case MultinameL: case MultinameLA:
        ok = ok && readIndex(out.nameSpace);
        break;
    case TypeName: {
        int index, count;
        ok = ok && readIndex(index);
        if (ok) out = pool.names[index];
        ok = ok && readIndex(count) && count == 1 && readIndex(out.typeParameter);
        break;
    }
    }
    if (!ok) out.kind = InvalidName;
    return ok;
}

} } } }
}   // namespace f4m_1421b3c30

// @f4 0x1421b3ea0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:64
namespace f4m_1421b3eb0 {
extern const char DAT_142c4bb83[];

namespace Scaleform
{
    typedef unsigned __int64 UPInt;
    typedef unsigned char UInt8;
    typedef unsigned long UInt32;

    class StringDataPtr
    {
    public:
        StringDataPtr(const char* pstr, UPInt sz) : pStr(pstr), Size(sz) {}

        const char* pStr;
        UPInt Size;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                template <typename T>
                int ReadU30(const T*& p);

                enum NamespaceKind
                {
                    NS_Public = 0,
                    NS_Protected = 1,
                    NS_StaticProtected = 2,
                    NS_Private = 3,
                    NS_Explicit = 4,
                    NS_PackageInternal = 5
                };

                enum
                {
                    CONSTANT_PrivateNs = 0x05,
                    CONSTANT_Namespace = 0x08,
                    CONSTANT_PackageNamespace = 0x16,
                    CONSTANT_PackageInternalNs = 0x17,
                    CONSTANT_ProtectedNamespace = 0x18,
                    CONSTANT_ExplicitNamespace = 0x19,
                    CONSTANT_StaticProtectedNs = 0x1A
                };

                class StringView
                {
                public:
                    StringDataPtr ToStringDataPtr() const;

                    const char* pStr;
                };

                class ConstPool
                {
                public:
                    const StringView& GetString(UPInt ind) const { return Strings[ind]; }

                    char pad00[0x40];
                    StringView* Strings;
                };

                class NamespaceInfo
                {
                public:
                    void SetKind(NamespaceKind k) { Kind = k; }

                    NamespaceKind Kind;
                    StringDataPtr NameURI;
                };

                class Reader
                {
                public:
                    UInt8 ReadU8() { return *CP++; }
                    bool Read(const ConstPool& cp, NamespaceInfo& obj);

                    const void* pFile;
                    const UInt8* CP;
                };

                // src: PC_PDB_2019 0x1421b3eb0
                bool Reader::Read(const ConstPool& cp, NamespaceInfo& obj)
                {
                    const UInt8 kind = ReadU8();
                    const StringDataPtr empty(DAT_142c4bb83, 0);
                    const UInt32 name_ind = ReadU30(CP);
                    if (name_ind == 0)
                        obj.NameURI = empty;
                    else
                    {
                        const StringDataPtr s = cp.GetString(name_ind).ToStringDataPtr();
                        obj.NameURI = StringDataPtr(s.pStr, s.Size);
                    }
                    bool ok = true;
                    switch (kind)
                    {
                    case CONSTANT_Namespace:
                    case CONSTANT_PackageNamespace:
                        obj.Kind = NS_Public;
                        break;
                    case CONSTANT_PackageInternalNs:
                        obj.Kind = NS_PackageInternal;
                        break;
                    case CONSTANT_ProtectedNamespace:
                        obj.Kind = NS_Protected;
                        break;
                    case CONSTANT_ExplicitNamespace:
                        obj.Kind = NS_Explicit;
                        break;
                    case CONSTANT_StaticProtectedNs:
                        obj.Kind = NS_StaticProtected;
                        break;
                    case CONSTANT_PrivateNs:
                        obj.Kind = NS_Private;
                        break;
                    default:
                        ok = false;
                        break;
                    }
                    return ok;
                }
            }
        }
    }
}
}   // namespace f4m_1421b3eb0

// @f4 0x1421b3fd0
// Scaleform::GFx::AS3::Abc::Reader::Read   as3_abc_read.cpp:48
namespace f4m_1421b3fe0 {
// src: PC_PDB_2019 0x1421b3fe0
// Scaleform::GFx::AS3::Abc::Reader::Read(ConstPool const&, StringDataPtr&, StringDataPtr const&)
namespace Scaleform {
class StringDataPtr { public: const char* pStr; unsigned __int64 Size; };
namespace GFx { namespace AS3 { namespace Abc {

class ConstPool;
template <class T> int ReadU30(const T*& data);

class Reader {
public:
    const unsigned __int64 Size;
    const unsigned char* CP;
    bool Read(ConstPool const& cp, Scaleform::StringDataPtr& obj, Scaleform::StringDataPtr const& zero_val);
};

class StringView { public: unsigned __int64 Data; Scaleform::StringDataPtr ToStringDataPtr() const; };

struct ArrayDefaultPolicy { unsigned __int64 Capacity; };
template <class T> struct ArrayLH_POD { T* Data; unsigned __int64 Size; ArrayDefaultPolicy Policy; };

class ConstPool {
public:
    unsigned long DoubleCount;
    const unsigned char* Doubles;
    ArrayLH_POD<long> ConstInt;
    ArrayLH_POD<unsigned long> ConstUInt;
    ArrayLH_POD<StringView> ConstStr;
};

inline StringDataPtr Make(const char* p, unsigned __int64 s)
{
    StringDataPtr r;
    r.pStr = p;
    r.Size = s;
    return r;
}

bool Reader::Read(ConstPool const& cp, Scaleform::StringDataPtr& obj, Scaleform::StringDataPtr const& zero_val)
{
    unsigned int i = ReadU30<unsigned char>(CP);
    if (i == 0) { obj = zero_val; return true; }
    Scaleform::StringDataPtr tmp = cp.ConstStr.Data[i].ToStringDataPtr();
    obj = Make(tmp.pStr, tmp.Size);
    return true;
}

} // namespace Abc
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1421b3fe0

// @f4 0x1421b4050
// Scaleform::GFx::AS3::Abc::Reader::ReadTraits   as3_abc_read.cpp:645
namespace f4m_1421b4060 {
// src: PC_PDB_2019 0x1421b4060 (function name, parameter names)
// src: PDB 1.10.155 (class, struct, union, enumeration, member, method and enumerator names, layouts and template arguments of the stand-in types)
namespace Scaleform
{
    typedef size_t UPInt;

    // src: PDB 1.10.155 (struct, member StatId, the constructor)
    struct AllocInfo
    {
        AllocInfo(unsigned int statId, const char*, unsigned int) : StatId(statId) {}

        unsigned int StatId;
    };

    // src: PDB 1.10.155 (class and its slots up to AllocAutoHeap)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void CreateArena(size_t, void*) = 0;
        virtual void DestroyArena(size_t) = 0;
        virtual bool ArenaIsEmpty(size_t) = 0;
        virtual MemoryHeap* CreateHeap(const char*, const void*) = 0;
        virtual void SetLimitHandler(void*) = 0;
        virtual void SetLimit(size_t) = 0;
        virtual void AddRef() = 0;
        virtual void Release() = 0;
        virtual void* Alloc(size_t, const AllocInfo*) = 0;
        virtual void* Alloc(size_t, size_t, const AllocInfo*) = 0;
        virtual void* Realloc(void*, size_t) = 0;
        virtual void Free(void*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*) = 0;
        virtual void* AllocAutoHeap(const void*, size_t, size_t, const AllocInfo*) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (struct: a heap address given by an address inside it)
    struct MemAddressPtr
    {
        MemAddressPtr(const void* p) : Ptr(p) {}

        const void* Ptr;
    };

    // src: PDB 1.10.155 (Free, AllocAutoHeap)
    class Memory
    {
    public:
        static void Free(void* memory) { Scaleform_Memory_pGlobalHeap->Free(memory); }

        static void* AllocAutoHeap(const void* addr, UPInt size, const AllocInfo& info)
        {
            return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(addr, size, &info);
        }
    };

    // src: PDB 1.10.155 (class template; the new operators that take a heap address, and the delete operators)
    template <int Id>
    class NewOverrideBase
    {
    public:
        static void* operator new(UPInt sz, MemAddressPtr adr)
        {
            return Memory::AllocAutoHeap(adr.Ptr, sz, AllocInfo(Id, 0, 0));
        }

        static void operator delete(void* p) { Memory::Free(p); }
        static void operator delete(void* p, MemAddressPtr) { Memory::Free(p); }
    };

    // src: PDB 1.10.155 (struct, member Capacity, GetCapacity, SetCapacity)
    struct ArrayDefaultPolicy
    {
        UPInt GetCapacity() const { return Capacity; }
        void SetCapacity(UPInt capacity) { Capacity = capacity; }

        UPInt Capacity;
    };

    // src: PDB 1.10.155 (class template; the allocator of the global heap for plain data)
    template <class T, int Id>
    struct AllocatorLH_POD
    {
        static void Free(void* p) { Memory::Free(p); }

        // a plain value is stored by assignment
        static void Construct(void* p, const T& source) { *static_cast<T*>(p) = source; }
    };

    // src: PDB 1.10.155 (class template, members, Reserve, ResizeNoConstruct)
    template <class T, class AllocT, class PolicyT>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;

            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                    Reserve(pheapAddr, newSize);
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }

            Size = newSize;
        }

        void PushBack(const T& val)
        {
            ResizeNoConstruct(this, Size + 1);
            AllocT::Construct(Data + Size - 1, val);
        }

        T* Data;
        UPInt Size;
        PolicyT Policy;
    };

    // src: PDB 1.10.155 (class template, the array of plain data in the global heap: the constructor, the destructor, GetSize,
    // Reserve, PushBack, PopBack, Back, operator[])
    template <class T, int Id, class PolicyT>
    class ArrayLH_POD
    {
    public:
        ArrayLH_POD()
        {
            Data.Data = 0;
            Data.Size = 0;
            Data.Policy.Capacity = 0;
        }

        ~ArrayLH_POD() { AllocatorLH_POD<T, Id>::Free(Data.Data); }

        UPInt GetSize() const { return Data.Size; }

        void Reserve(UPInt newCapacity)
        {
            if (newCapacity > Data.Policy.GetCapacity())
                Data.Reserve(this, newCapacity);
        }

        void PushBack(const T& val) { Data.PushBack(val); }

        void PopBack(UPInt count = 1) { Data.ResizeNoConstruct(this, Data.Size - count); }

        T& Back() { return Data.Data[Data.Size - 1]; }

        ArrayDataBase<T, AllocatorLH_POD<T, Id>, PolicyT> Data;
    };

    namespace GFx
    {
        namespace AS3
        {
            namespace Abc
            {
                class TraitTable;

                // src: PDB 1.10.155 (the 30-bit variable-length read of the byte stream)
                template <class T>
                int ReadU30(const T*& cp);

                // src: PDB 1.10.155 (the read of a signed value out of the byte stream)
                inline bool Read(const unsigned char*& ptr, long& v)
                {
                    v = ReadU30(ptr);
                    return true;
                }

                // src: PDB 1.10.155 (class, members Kind and ValueIndex, the constructor)
                class ValueDetail
                {
                public:
                    ValueDetail() : Kind(0), ValueIndex(-1) {}

                private:
                    unsigned char Kind;
                    long ValueIndex;
                };

                // src: PDB 1.10.155 (class, members kind, name_ind, SlotId, Ind, default_value and meta_info, the constructor,
                // the nested MetaInfo with its list of indices)
                class TraitInfo : public NewOverrideBase<338>
                {
                public:
                    TraitInfo() : name_ind(-1), SlotId(-1), Ind(-1) {}

                    class MetaInfo : public NewOverrideBase<338>
                    {
                    private:
                        ArrayLH_POD<long, 338, ArrayDefaultPolicy> info;
                    };

                private:
                    friend class Reader;

                    unsigned char kind;
                    long name_ind;
                    long SlotId;
                    long Ind;
                    ValueDetail default_value;
                    MetaInfo meta_info;
                };

                // src: PDB 1.10.155 (class, member TraitInfos)
                class TraitTable : public NewOverrideBase<338>
                {
                private:
                    friend class Reader;

                    ArrayLH_POD<TraitInfo*, 338, ArrayDefaultPolicy> TraitInfos;
                };

                // src: PDB 1.10.155 (class, member CP, the reads, the out-of-line read of a trait)
                class Reader : public NewOverrideBase<338>
                {
                public:
                    typedef ArrayLH_POD<long, 338, ArrayDefaultPolicy> ObjectTraits;

                    bool ReadTraits(TraitTable& t, ObjectTraits& obj_traits);

                    bool Read(TraitInfo& obj);

                private:
                    unsigned char unknown008[0x8];
                    const unsigned char* CP;

                    bool Read(long& v) { return Abc::Read(CP, v); }
                };

                // src: PC_PDB_2019 0x1421b4060 (function name, parameter names)
                // written after the Scaleform GFx 4.3 source
                bool Reader::ReadTraits(TraitTable& t, ObjectTraits& obj_traits)
                {
                    bool result = true;

                    long count = 0;
                    result = result && Read(count);

                    obj_traits.Reserve(count);
                    t.TraitInfos.Reserve(t.TraitInfos.GetSize() + count);
                    for (int i = 0; i < count; ++i)
                    {
                        obj_traits.PushBack(static_cast<long>(t.TraitInfos.GetSize()));
                        t.TraitInfos.PushBack(new (MemAddressPtr(static_cast<void*>(this))) TraitInfo());

                        result = result && Read(*t.TraitInfos.Back());
                        if (!result)
                        {
                            obj_traits.PopBack();
                            delete t.TraitInfos.Back();
                            t.TraitInfos.PopBack();
                            break;
                        }
                    }

                    return result;
                }
            }
        }
    }
}
}   // namespace f4m_1421b4060

// @f4 0x1421b4600
// Scaleform::ArrayDataBase<int,Scaleform::AllocatorLH_POD<int,338>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421b4610 {
namespace Scaleform {
	typedef unsigned __int64 UPInt;

	struct AllocInfo {
		unsigned StatId;
		AllocInfo(unsigned statId = 0) : StatId(statId) {}
	};

	class MemoryHeap {
	public:
		virtual void v0();
		virtual void v1();
		virtual void v2();
		virtual void v3();
		virtual void v4();
		virtual void v5();
		virtual void v6();
		virtual void v7();
		virtual void v8();
		virtual void v9();
		virtual void v10();
		virtual void* Realloc(void* oldPtr, UPInt newSize);
		virtual void Free(void* ptr);
		virtual void v13();
		virtual void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo* info);
	};
}

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // Scaleform::Memory::pGlobalHeap

namespace Scaleform {
	class Memory {
	public:
		static void* AllocAutoHeap(const void* thisPtr, UPInt size, const AllocInfo& info) { return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(thisPtr, size, &info); }
		static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
		static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
	};

	template <int Stat>
	class AllocatorBaseLH {
	public:
		static void* Alloc(const void* pheapAddr, UPInt size) { return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(Stat)); }
		static void* Realloc(void* p, UPInt newSize) { return Memory::Realloc(p, newSize); }
		static void Free(void* p) { Memory::Free(p); }
	};


	template <class T, int Stat>
	struct AllocatorLH_POD : AllocatorBaseLH<Stat> {
		static bool IsMovable() { return true; }
	};

	struct ArrayDefaultPolicy {
		UPInt Capacity;
		UPInt GetMinCapacity() const { return 0; }
		UPInt GetGranularity() const { return 4; }
		bool NeverShrinking() const { return false; }
		UPInt GetCapacity() const { return Capacity; }
		void SetCapacity(UPInt capacity) { Capacity = capacity; }
	};

	template <class T, class Allocator, class SizePolicy>
	struct ArrayDataBase {
		T* Data;
		UPInt Size;
		SizePolicy Policy;

		void Reserve(const void* pheapAddr, UPInt newCapacity);
	};

	// src: PC_PDB_2019 0x1421b4610
	template <>
	void ArrayDataBase<int, AllocatorLH_POD<int, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
	{
		typedef AllocatorLH_POD<int, 338> Alloc;
		if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
			return;
		if (newCapacity < Policy.GetMinCapacity())
			newCapacity = Policy.GetMinCapacity();
		if (newCapacity == 0) {
			if (Data) {
				Alloc::Free(Data);
				Data = 0;
			}
			Policy.SetCapacity(0);
		} else {
			UPInt gran = Policy.GetGranularity();
			UPInt capacity = (newCapacity + gran - 1) / gran * gran;
			if (Data)
				Data = (int*)Alloc::Realloc(Data, sizeof(int) * capacity);
			else
				Data = (int*)Alloc::Alloc(pheapAddr, sizeof(int) * capacity);
			Policy.SetCapacity(capacity);
		}
	}
}
}   // namespace f4m_1421b4610

// @f4 0x1421b46a0
// Scaleform::ArrayDataBase<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,338>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421b46b0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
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
struct AllocatorLH_POD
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
// src: PC_PDB_2019 0x1421b46b0
template <>
void ArrayDataBase<unsigned int, AllocatorLH_POD<unsigned int, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<unsigned int, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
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
            Data = (unsigned int*)Allocator::Realloc(Data, sizeof(unsigned int) * newCapacity);
        } else {
            Data = (unsigned int*)Allocator::Alloc(pheapAddr, sizeof(unsigned int) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421b46b0

// @f4 0x1421b4740
// Scaleform::ArrayDataBase<long,Scaleform::AllocatorLH_POD<long,338>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421b4750 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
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
struct AllocatorLH_POD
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
// src: PC_PDB_2019 0x1421b4750
template <>
void ArrayDataBase<long, AllocatorLH_POD<long, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH_POD<long, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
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
            Data = (long*)Allocator::Realloc(Data, sizeof(long) * newCapacity);
        } else {
            Data = (long*)Allocator::Alloc(pheapAddr, sizeof(long) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421b4750

// @f4 0x1421b47e0
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo::Item,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item,338>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421b47f0 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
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
namespace GFx {
namespace AS3 {
namespace Abc {
class MetadataInfo
{
public:
    class Item
    {
    public:
        long KeyInd;
        long ValueInd;
    };
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b47f0
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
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
            Data = (Scaleform::GFx::AS3::Abc::MetadataInfo::Item*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Abc::MetadataInfo::Item) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Abc::MetadataInfo::Item*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Abc::MetadataInfo::Item) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421b47f0

// @f4 0x1421b4880
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail,338>,Scaleform::ArrayDefaultPolicy>::Reserve   sf_array.h:114
namespace f4m_1421b4890 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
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
namespace GFx {
namespace AS3 {
namespace Abc {
class ValueDetail
{
public:
    unsigned char Kind;
    long ValueIndex;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b4890
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, ArrayDefaultPolicy>::Reserve(const void* pheapAddr, UPInt newCapacity)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338> Allocator;
    if (Policy.NeverShrinking() && newCapacity < Policy.GetCapacity())
        return;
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
            Data = (Scaleform::GFx::AS3::Abc::ValueDetail*)Allocator::Realloc(Data, sizeof(Scaleform::GFx::AS3::Abc::ValueDetail) * newCapacity);
        } else {
            Data = (Scaleform::GFx::AS3::Abc::ValueDetail*)Allocator::Alloc(pheapAddr, sizeof(Scaleform::GFx::AS3::Abc::ValueDetail) * newCapacity);
        }
        Policy.SetCapacity(newCapacity);
    }
}
}
}   // namespace f4m_1421b4890

// @f4 0x1421b4920
// Scaleform::ArrayData<long,Scaleform::AllocatorLH_POD<long,338>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1421b4930 {
namespace Scaleform
{
    typedef size_t UPInt;

    class MemoryHeap;


    template<class T, int SID>
    struct AllocatorLH_POD
    {
        static void Construct(void* p, const T& source)
        {
            *static_cast<T*>(p) = source;
        }

        static void ConstructArray(void*, UPInt)
        {
        }
    };

    struct ArrayDefaultPolicy
    {
        UPInt Capacity;

        UPInt GetCapacity() const { return Capacity; }
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayDataBase
    {
        void Reserve(const void* pheapAddr, UPInt newCapacity);

        void ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
        {
            UPInt oldSize = Size;
            if (newSize < oldSize)
            {
                if (newSize < (Policy.GetCapacity() >> 1))
                {
                    Reserve(pheapAddr, newSize);
                }
            }
            else if (newSize > Policy.GetCapacity())
            {
                Reserve(pheapAddr, newSize + (newSize >> 2));
            }
            Size = newSize;
        }

        T*         Data;
        UPInt      Size;
        SizePolicy Policy;
    };

    template<class T, class Allocator, class SizePolicy>
    struct ArrayData : ArrayDataBase<T, Allocator, SizePolicy>
    {
        typedef ArrayDataBase<T, Allocator, SizePolicy> BaseType;

        // src: PC_PDB_2019 0x1421b4930
        void Resize(UPInt newSize)
        {
            UPInt oldSize = this->Size;
            BaseType::ResizeNoConstruct(this, newSize);
            if (newSize > oldSize)
                Allocator::ConstructArray(this->Data + oldSize, newSize - oldSize);
        }
    };

    template void ArrayData<long, AllocatorLH_POD<long, 338>, ArrayDefaultPolicy>::Resize(UPInt newSize);
}
}   // namespace f4m_1421b4930

// @f4 0x1421b49a0
// Scaleform::ArrayDataBase<int,Scaleform::AllocatorLH_POD<int,338>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421b49b0 {
namespace Scaleform {

template<class T, int N> struct AllocatorLH_POD {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x1421b49b0
template<>
void ArrayDataBase<int, AllocatorLH_POD<int, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
{
    if (newSize < Size)
    {
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_1421b49b0

// @f4 0x1421b4a00
// Scaleform::ArrayDataBase<unsigned int,Scaleform::AllocatorLH_POD<unsigned int,338>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421b4a10 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T*, UPInt) {}
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421b4a10
template <>
void ArrayDataBase<unsigned int, AllocatorLH_POD<unsigned int, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH_POD<unsigned int, 338> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1421b4a10

// @f4 0x1421b4a60
// Scaleform::ArrayDataBase<long,Scaleform::AllocatorLH_POD<long,338>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421b4a70 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

    T* Data;
    UPInt Size;
    SizePolicy Policy;
};
}

namespace Scaleform {
template <class T, int SID>
struct AllocatorLH_POD
{
    static void* Alloc(const void* pheapAddr, UPInt size)
    {
        AllocInfo info(SID);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(pheapAddr, size, &info);
    }
    static void* Realloc(void* p, UPInt newSize) { return Scaleform_Memory_pGlobalHeap->Realloc(p, newSize); }
    static void Free(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    static void DestructArray(T*, UPInt) {}
};
}



namespace Scaleform {
// src: PC_PDB_2019 0x1421b4a70
template <>
void ArrayDataBase<long, AllocatorLH_POD<long, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH_POD<long, 338> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1421b4a70

// @f4 0x1421b4ac0
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::MetadataInfo::Item,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::MetadataInfo::Item,338>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421b4ad0 {
namespace Scaleform {

template<class T, int N> struct AllocatorLH {};
struct ArrayDefaultPolicy { uint64_t Capacity; };

namespace GFx { namespace AS3 { namespace Abc { namespace MetadataInfo { class Item; } } } }

template<class T, class A, class P>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, uint64_t newCapacity) throw();
    void ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw();
    T* Data;
    uint64_t Size;
    P Policy;
};

// src: PC_PDB_2019 0x1421b4ad0
template<>
void ArrayDataBase<GFx::AS3::Abc::MetadataInfo::Item, AllocatorLH<GFx::AS3::Abc::MetadataInfo::Item, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, uint64_t newSize) throw()
{
    if (newSize < Size)
    {
        if (newSize < (Policy.Capacity >> 1))
            Reserve(pheapAddr, newSize);
    }
    else if (newSize > Policy.Capacity)
    {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}

}
}   // namespace f4m_1421b4ad0

// @f4 0x1421b4b20
// Scaleform::ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail,Scaleform::AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail,338>,Scaleform::ArrayDefaultPolicy>::ResizeNoConstruct   sf_array.h:176
namespace f4m_1421b4b30 {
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

struct ArrayDefaultPolicy
{
    UPInt GetCapacity() const { return Capacity; }
    void SetCapacity(UPInt capacity) { Capacity = capacity; }
    bool NeverShrinking() const { return false; }
    UPInt GetGranularity() const { return 4; }
    UPInt Capacity;
};

template <class T, class Allocator, class SizePolicy>
struct ArrayDataBase
{
    void Reserve(const void* pheapAddr, UPInt newCapacity);
    void ResizeNoConstruct(const void* pheapAddr, UPInt newSize);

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
    static void DestructArray(T* p, UPInt count)
    {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }
};
}

namespace Scaleform {
namespace GFx {
namespace AS3 {
namespace Abc {
class ValueDetail
{
public:
    unsigned char Kind;
    long ValueIndex;
};
}
}
}
}

namespace Scaleform {
// src: PC_PDB_2019 0x1421b4b30
template <>
void ArrayDataBase<Scaleform::GFx::AS3::Abc::ValueDetail, AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338>, ArrayDefaultPolicy>::ResizeNoConstruct(const void* pheapAddr, UPInt newSize)
{
    typedef AllocatorLH<Scaleform::GFx::AS3::Abc::ValueDetail, 338> Allocator;
    UPInt oldSize = Size;
    if (newSize < oldSize) {
        Allocator::DestructArray(Data + newSize, oldSize - newSize);
        if (newSize < (Policy.GetCapacity() >> 1))
            Reserve(pheapAddr, newSize);
    } else if (newSize > Policy.GetCapacity()) {
        Reserve(pheapAddr, newSize + (newSize >> 2));
    }
    Size = newSize;
}
}
}   // namespace f4m_1421b4b30
