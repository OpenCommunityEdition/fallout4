#include "f4_common.h"
#include "NiPoint3.h"
#include <new>
#include "BSTArray.h"
#include <cstdint>
#include <float.h>
#include <stdint.h>
#include <memory>
#include "BSSpinLock.h"
#include <string.h>
#include "havok_base.h"

// @f4 0x14256bdf0
// BSPlatform::BSBNetAccountInfo::AcceptLegalDocument   bsbnetaccountinfo.cpp:41
namespace f4m_14256be00 {
// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope_14256be00
{
    FunctorScope_14256be00(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope_14256be00() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

// The element store is reserved while the functor lives; the item is written after it is gone.
static __forceinline uint32_t Reserve(BSTArrayHeapAllocator* apAllocator, BSTArrayBase* apBase)
{
    FunctorScope_14256be00<BSTArrayHeapAllocator> scope(apAllocator);
    return apBase->AddUninitialized(scope.functor, apAllocator->capacity, 4);
}

namespace BSPlatform {
class BSBNetAccountInfo {
public:
    void AcceptLegalDocument(int aiDocumentId);
    char pad0[0x28];
    typedef struct {
        void* data;
        uint32_t capacity;
        char pad_c[4];
        BSTArrayBase base;
    } Array;
    Array AcceptedLegalDocuments;
};
}

// src: PC_PDB_2019 0x14256be00
void BSPlatform::BSBNetAccountInfo::AcceptLegalDocument(int aiDocumentId)
{
    typedef struct { uint32_t v; } I; I i; i.v = 0;
    typedef struct { uint32_t v; } N; N n; n.v = AcceptedLegalDocuments.base.size;
    if (n.v != 0) {
        typedef struct { int* p; } P; P d; d.p = (int*)AcceptedLegalDocuments.data;
        do { if (d.p[i.v] == aiDocumentId) return; ++i.v; } while (i.v < n.v);
    }
    BSPlatform::BSBNetAccountInfo::Array* a = &AcceptedLegalDocuments;
    BSTArrayHeapAllocator* alloc = (BSTArrayHeapAllocator*)a;
    uint32_t index = Reserve(alloc, &a->base);
    if (index == 0xffffffff) return;
    int* item = (int*)a->data + index;
    if (item) *item = aiDocumentId;
}
}   // namespace f4m_14256be00

// @f4 0x14256be80
// BSPlatform::BSBNetAccountInfo::GetAcceptedLegalDocuments   bsbnetaccountinfo.cpp:64
namespace f4m_14256be90 {
struct Object;

struct Object
{
    uint8_t pad0[0x28];
    unsigned char m28; // +0x28
};

void BSTArray_CopyTo(void*);

void BSPlatform_BSBNetAccountInfo_GetAcceptedLegalDocuments(Object* apArg1)
{
    BSTArray_CopyTo(&apArg1->m28);
}
}   // namespace f4m_14256be90

// @f4 0x14256be90
// BSPlatform::BSBNetAccountInfo::Clear   bsbnetaccountinfo.cpp:72
namespace f4m_14256bea0 {
// src: PC_PDB_2019 0x14256bea0
// void BSPlatform::BSBNetAccountInfo::Clear() (BSPlatform/BSBNetAccountInfo.cpp): empties the account details.

extern const char DAT_142c4bb83[];   // ""

// src: PC_PDB_2019 (DynamicMemoryManagementPol<T,N>)
template <class T, int N>
class DynamicMemoryManagementPol
{
};

// src: PC_PDB_2019 (BSStringT<char,-1,DynamicMemoryManagementPol>)
template <class T, int N, template <class, int> class Pol>
class BSStringT : public Pol<T, N>
{
public:
    bool Set(const T* string, uint64_t maxLength = 0);

    T* pString;         // 00
    uint16_t sLen;      // 08
    uint16_t sMaxLen;   // 0a
};

// The heap array of accepted legal documents (BSTArray<int, BSTArrayHeapAllocator>).
struct IntArray14256bea0 : BSTArrayHeapAllocator, BSTArrayBase
{
    void Clear(bool abFreeMemory)
    {
        if (data) {
            if (abFreeMemory)
                Deallocate();
            size = 0;
        }
    }
};

namespace BSPlatform {

// src: PC_PDB_2019 (BSPlatform::BSBNetAccountInfo)
class BSBNetAccountInfo
{
public:
    void Clear();

    BSStringT<char, -1, DynamicMemoryManagementPol> sEmailAddress;   // 00
    BSStringT<char, -1, DynamicMemoryManagementPol> sUsername;       // 10
    bool bNewsOptIn;                                                 // 20
    bool bCoppaCompliant;                                            // 21
    IntArray14256bea0 AcceptedLegalDocuments;                        // 28
};

void BSBNetAccountInfo::Clear()
{
    sEmailAddress.Set(DAT_142c4bb83);
    sUsername.Set(DAT_142c4bb83);
    bNewsOptIn = false;
    bCoppaCompliant = false;
    AcceptedLegalDocuments.Clear(true);
}

}   // namespace BSPlatform
}   // namespace f4m_14256bea0

// @f4 0x14256bef0
// BSPlatform::BSBNetAccountInfo::ValidForQuickCreate   bsbnetaccountinfo.cpp:87
namespace f4m_14256bf00 {
// Answers whether the 16-bit count at offset 0x8 is non-zero and the flag at offset 0x21 is set.
bool BSPlatform_BSBNetAccountInfo_ValidForQuickCreate(const char* object)
{
    return *reinterpret_cast<const unsigned short*>(object + 0x8) != 0 && object[0x21] != 0;
}
}   // namespace f4m_14256bf00

// @f4 0x14256bf10
// BSTArray<int,BSTArrayHeapAllocator>::CopyTo<int,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_14256bf20 {
#define BSTARRAY_SPECIAL_MEMBERS


struct BNetPlatformConstIter {
    const int* p;
    BNetPlatformConstIter() : p(0) {}
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BNetPlatformConstIter BSTArray_begin() const;
    BNetPlatformConstIter BSTArray_end() const;
    bool BSTArray_SetSize(uint32_t newSize);

    BNetPlatformConstIter begin() const { return BSTArray_begin(); }
    BNetPlatformConstIter end() const { return BSTArray_end(); }

    T& operator[](uint32_t index)
    {
        return static_cast<T*>(Allocator::data)[index];
    }

    bool Reserve(uint32_t count)
    {
        if (Allocator::capacity < count)
        {
            return BSTArrayBase::SetAllocSize(
                BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, count, sizeof(T));
        }
        return true;
    }

    void PushBack(const T& item)
    {
        uint32_t idx = BSTArrayBase::AddUninitialized(
            BSTArrayAllocatorFunctor<Allocator>(this), Allocator::capacity, sizeof(T));
        if (idx != 0xFFFFFFFFu)
        {
            new (&(*this)[idx]) T(item);
        }
    }

    template <class U, class DestAlloc>
    bool CopyTo(BSTArray<U, DestAlloc>& arDestArray) const;
};

// src: PC_PDB_2019 0x14256bf20
template <>
template <>
bool BSTArray<int, BSTArrayHeapAllocator>::CopyTo<int, BSTArrayHeapAllocator>(
    BSTArray<int, BSTArrayHeapAllocator>& arDestArray) const
{
    struct Iter {
        const int* p;
        Iter(const int* ptr) : p(ptr) {}
        bool operator!=(const Iter& o) const { return p != o.p; }
        Iter& operator++() { ++p; return *this; }
        const int& operator*() const { return *p; }
    };

    if (arDestArray.size >= size)
    {
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            arDestArray[index] = *it;
            ++index;
        }
        arDestArray.BSTArray_SetSize(size);
    }
    else
    {
        if (!arDestArray.Reserve(size))
            return false;

        uint32_t oldSize = arDestArray.size;
        uint32_t index = 0;
        BNetPlatformConstIter itObj = begin();
        BNetPlatformConstIter lastObj = end();
        for (Iter it(itObj.p), last(lastObj.p); it != last; ++it)
        {
            if (index < oldSize)
            {
                arDestArray[index] = *it;
                ++index;
            }
            else
            {
                arDestArray.PushBack(*it);
            }
        }
    }

    return true;
}
}   // namespace f4m_14256bf20

// @f4 0x14256c090
// BSTArray<int,BSTArrayHeapAllocator>::BSTArray<int,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_14256c0a0 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_ctor(BSTArrayBase& base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator& allocator);
void BSTArrayBase_dtor(BSTArrayBase& base);
bool BSTArrayBase_InitialReserve(BSTArrayBase& base,
    const BSTArrayBase::IAllocatorFunctor& functor, unsigned int reserveSize,
    unsigned int itemSize);

// Delegate base construction and cleanup to the engine using the shared layouts.
class BSTArrayHeapStorage : public BSTArrayHeapAllocator
{
protected:
    BSTArrayHeapStorage() { BSTArrayHeapAllocator_ctor(*this); }
    ~BSTArrayHeapStorage() { BSTArrayHeapAllocator_dtor(*this); }
};

class BSTArrayStorageBase : public BSTArrayBase
{
protected:
    BSTArrayStorageBase() { BSTArrayBase_ctor(*this); }
    ~BSTArrayStorageBase() { BSTArrayBase_dtor(*this); }

    bool InitialReserve(const IAllocatorFunctor& functor, unsigned int reserveSize, unsigned int itemSize)
    {
        return BSTArrayBase_InitialReserve(*this, functor, reserveSize, itemSize);
    }
};

// The array's allocator functor for the length of one call.
template <class A> struct FunctorScope
{
    FunctorScope(A* apAllocator) : functor(apAllocator) {}
    ~FunctorScope() { functor.allocator = 0; }
    BSTArrayAllocatorFunctor<A> functor;
};

template <class T, class Allocator>
class BSTArray;

template <class T>
class BSTArray<T, BSTArrayHeapAllocator> : public BSTArrayHeapStorage, public BSTArrayStorageBase
{
public:
    explicit BSTArray(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x14256c0a0
template <>
BSTArray<int, BSTArrayHeapAllocator>::BSTArray(unsigned int aiReserveSize)
{
    FunctorScope<BSTArrayHeapAllocator> scope(this);
    InitialReserve(scope.functor, aiReserveSize, sizeof(int));
}
}   // namespace f4m_14256c0a0

// @f4 0x14256c120
// BSTArray<int,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14256c130 {
extern bool BSTArrayBase_InitialReserve(BSTArrayBase& self, const BSTArrayBase::IAllocatorFunctor& functor, unsigned int aiReserveSize, unsigned int aiItemSize);

extern const void* const DAT_142c4a948[];

struct BSTArrayAllocatorFunctor_14256c130
{
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;

    BSTArrayAllocatorFunctor_14256c130(BSTArrayHeapAllocator* apAllocator) : vtable(DAT_142c4a948), allocator(apAllocator) {}
    ~BSTArrayAllocatorFunctor_14256c130()
    {
        vtable = DAT_142c4a948;
    }
};

class BSTArrayIntHeapAllocatorReserve : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    bool InitialReserve(unsigned int aiReserveSize);
};

// src: PC_PDB_2019 0x14256c130
bool BSTArrayIntHeapAllocatorReserve::InitialReserve(unsigned int aiReserveSize)
{
    BSTArrayAllocatorFunctor_14256c130 functor(this);
    return BSTArrayBase_InitialReserve(*(BSTArrayBase*)((uint8_t*)this + 0x10), *(const BSTArrayBase::IAllocatorFunctor*)&functor, aiReserveSize, 4u);
}
}   // namespace f4m_14256c130

// @f4 0x14256c170
// BSTArray<int,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_14256c180 {
// bool BSTArray<int,BSTArrayHeapAllocator>::SetAllocSize(unsigned int aiAllocSize)
// src: PC_PDB_2019 0x14256c180
bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t allocSize, uint32_t itemSize); // BSTArrayBase::SetAllocSize

// The functor as a scoped object. The game keeps an unwind state for it (probably its unmodelled virtual destructor,
// see BSTArray.h); a destructor whose only store is dead reproduces that without emitting any code.
struct Functor_14256c180
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor;
    Functor_14256c180(BSTArrayHeapAllocator* allocator) : functor(allocator) {}
    ~Functor_14256c180() { functor.allocator = 0; }
};

struct Array_14256c180
{
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    bool BSTArray_SetAllocSize(uint32_t allocSize);
};

bool Array_14256c180::BSTArray_SetAllocSize(uint32_t allocSize)
{
    Functor_14256c180 f(&allocator);
    return BSTArrayBase_SetAllocSize(&base, f.functor, allocator.capacity, allocSize, 4);
}
}   // namespace f4m_14256c180

// @f4 0x14256c1c0
// BSTArray<int,BSTArrayHeapAllocator>::begin   bstarray.inl:276
namespace f4m_14256c1d0 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_14256c1d0 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin(Source_14256c1d0* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_14256c1d0

// @f4 0x14256c1e0
// BSTArray<int,BSTArrayHeapAllocator>::end   bstarray.inl:297
namespace f4m_14256c1f0 {
struct SourceStruct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    if (self->unk10 == 0) {
        *dest = 0;
    } else {
        
        
        
        
        
        
        
        
        
        
        
        
        uint32_t count = self->unk10;
        uintptr_t* base = (uintptr_t*)self;
        uintptr_t first_element = base[0];
        
        *dest = (uint64_t)(first_element + (uint64_t)count * 4);
    }

    return dest;
}
}   // namespace f4m_14256c1f0

// @f4 0x142b40bd0
// `dynamic initializer for 'DEG_10''   bscoremath.h:46
namespace f4m_142b40be0 {
extern float DEG_1_f;
extern float DEG_10_f;

// Derives one global setting from another at startup.
void init_DEG_10()
{
    DEG_10_f = DEG_1_f * 10.0f;
}
}   // namespace f4m_142b40be0

// @f4 0x142b40bf0
// `dynamic initializer for 'DEG_120''   bscoremath.h:53
namespace f4m_142b40c00 {
extern float DEG_1_f;
extern float DEG_120_f;

// Derives one global setting from another at startup.
void init_DEG_120()
{
    DEG_120_f = DEG_1_f * 120.0f;
}
}   // namespace f4m_142b40c00

// @f4 0x142b40c10
// `dynamic initializer for 'DEG_135''   bscoremath.h:54
namespace f4m_142b40c20 {
extern float DEG_1_f;
extern float DEG_135_f;

// Derives one global setting from another at startup.
void init_DEG_135()
{
    DEG_135_f = DEG_1_f * 135.0f;
}
}   // namespace f4m_142b40c20

// @f4 0x142b40c30
// `dynamic initializer for 'DEG_150''   bscoremath.h:55
namespace f4m_142b40c40 {
extern float DEG_1_f;
extern float DEG_150_f;

// Derives one global setting from another at startup.
void init_DEG_150()
{
    DEG_150_f = DEG_1_f * 150.0f;
}
}   // namespace f4m_142b40c40

// @f4 0x142b40c50
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b40c60 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142b40c60

// @f4 0x142b40c70
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b40c80 {
extern float DEG_1_f;
extern float DEG_180_f;

// Derives one global setting from another at startup.
void init_DEG_180()
{
    DEG_180_f = DEG_1_f * 180.0f;
}
}   // namespace f4m_142b40c80

// @f4 0x142b40c90
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b40ca0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b40ca0

// @f4 0x142b40cb0
// `dynamic initializer for 'DEG_270''   bscoremath.h:57
namespace f4m_142b40cc0 {
extern float DEG_1_f;
extern float DEG_270_f;

// Derives one global setting from another at startup.
void init_DEG_270()
{
    DEG_270_f = DEG_1_f * 270.0f;
}
}   // namespace f4m_142b40cc0

// @f4 0x142b40cd0
// `dynamic initializer for 'DEG_30''   bscoremath.h:48
namespace f4m_142b40ce0 {
extern float DEG_1_f;
extern float DEG_30_f;

// Derives one global setting from another at startup.
void init_DEG_30()
{
    DEG_30_f = DEG_1_f * 30.0f;
}
}   // namespace f4m_142b40ce0

// @f4 0x142b40cf0
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b40d00 {
extern float DEG_1_f;
extern float DEG_360_f;

// Derives one global setting from another at startup.
void init_DEG_360()
{
    DEG_360_f = DEG_1_f * 360.0f;
}
}   // namespace f4m_142b40d00

// @f4 0x142b40d10
// `dynamic initializer for 'DEG_45''   bscoremath.h:49
namespace f4m_142b40d20 {
extern float DEG_1_f;
extern float DEG_45_f;

// Derives one global setting from another at startup.
void init_DEG_45()
{
    DEG_45_f = DEG_1_f * 45.0f;
}
}   // namespace f4m_142b40d20

// @f4 0x142b40d30
// `dynamic initializer for 'DEG_5''   bscoremath.h:45
namespace f4m_142b40d40 {
extern float DEG_1_f;
extern float DEG_5_f;

// Derives one global setting from another at startup.
void init_DEG_5()
{
    DEG_5_f = DEG_1_f * 5.0f;
}
}   // namespace f4m_142b40d40

// @f4 0x142b40d50
// `dynamic initializer for 'DEG_60''   bscoremath.h:50
namespace f4m_142b40d60 {
extern float DEG_1_f;
extern float DEG_60_f;

// Derives one global setting from another at startup.
void init_DEG_60()
{
    DEG_60_f = DEG_1_f * 60.0f;
}
}   // namespace f4m_142b40d60

// @f4 0x142b40d70
// `dynamic initializer for 'DEG_75''   bscoremath.h:51
namespace f4m_142b40d80 {
extern float DEG_1_f;
extern float DEG_75_f;

// Derives one global setting from another at startup.
void init_DEG_75()
{
    DEG_75_f = DEG_1_f * 75.0f;
}
}   // namespace f4m_142b40d80

// @f4 0x142b40d90
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b40da0 {
extern float DEG_1_f;
extern float DEG_90_f;

// Derives one global setting from another at startup.
void init_DEG_90()
{
    DEG_90_f = DEG_1_f * 90.0f;
}
}   // namespace f4m_142b40da0
