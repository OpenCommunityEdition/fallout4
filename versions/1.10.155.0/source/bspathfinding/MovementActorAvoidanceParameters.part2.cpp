#include "f4_common.h"
#include <stdint.h>
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSTSmallArrayHeapAllocator_4.h"
#include <float.h>

// @f4 0x142562500
// MovementActorAvoidanceParameters::MovementActorAvoidanceParameters   movementactoravoidanceparameters.cpp:27
namespace f4m_142562510 {
void BSTArrayBase_ctor(void* array);  // the array base's constructor

// Sets the first field to 0x80000000, constructs the array at +0x10 and sets the 32-bit value at +0x18 to 12.
char* MovementActorAvoidanceParameters_ctor(char* object)
{
    *reinterpret_cast<uint32_t*>(object) = 0x80000000;
    BSTArrayBase_ctor(object + 0x10);
    *reinterpret_cast<uint32_t*>(object + 0x18) = 0xC;
    return object;
}
}   // namespace f4m_142562510

// @f4 0x142562530
// MovementActorAvoidanceParameters::~MovementActorAvoidanceParameters   movementactoravoidanceparameters.cpp:34
namespace f4m_142562540 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void MovementActorAvoidanceParameters_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::MovementActorAvoidanceParameters_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_142562540

// @f4 0x142562570
// MovementActorAvoidanceParameters::ShouldAvoidActor   movementactoravoidanceparameters.cpp:41
namespace f4m_142562580 {
struct ActorPriority
{
    uint32_t uiPriority;
    uint32_t uiSubPriority;

    bool operator>(const ActorPriority& aOther) const
    {
        return uiPriority > aOther.uiPriority ||
               (uiPriority == aOther.uiPriority && uiSubPriority > aOther.uiSubPriority);
    }
};

struct ActorSmallArray
{
    uint32_t uiFlags;
    uint32_t uiReserved04;
    union
    {
        uint32_t* pHeap;
        uint32_t aInline[1];
    };
    uint32_t uiSize;
    uint32_t uiReserved14;

    const uint32_t* GetData() const
    {
        return (uiFlags & 0x80000000u) ? aInline : pHeap;
    }
};

class IMovementAvoidanceManager
{
public:
    virtual void VFunc00() = 0;
    virtual void VFunc08() = 0;
    virtual void VFunc10() = 0;
    virtual void GetActorPriority(uint32_t aiActorID, ActorPriority& arOut) = 0;
    virtual bool CanAvoidActor(uint32_t aiThisActorID, uint32_t aiOtherActorID) = 0;
};

extern IMovementAvoidanceManager* DAT_145ad2fc0;

enum AvoidanceMode
{
    AVOIDANCE_MODE_PRIORITY = 0,
    AVOIDANCE_MODE_NEVER = 1,
    AVOIDANCE_MODE_INCLUDE = 2,
    AVOIDANCE_MODE_EXCLUDE = 3
};

class MovementActorAvoidanceParameters
{
public:
    bool ShouldAvoidActor(unsigned int aiThisActorID, unsigned int aiOtherActorID) const;

    ActorSmallArray Actors;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x142562580
bool MovementActorAvoidanceParameters::ShouldAvoidActor(unsigned int aiThisActorID, unsigned int aiOtherActorID) const
{
    ActorPriority otherPriority;
    ActorPriority thisPriority;
    thisPriority.uiPriority = 0xffffffffu;
    thisPriority.uiSubPriority = 0;
    DAT_145ad2fc0->GetActorPriority(aiThisActorID, thisPriority);

    otherPriority.uiPriority = 0xffffffffu;
    otherPriority.uiSubPriority = 0;
    DAT_145ad2fc0->GetActorPriority(aiOtherActorID, otherPriority);

    bool bAvoid = DAT_145ad2fc0->CanAvoidActor(aiThisActorID, aiOtherActorID);
    if (bAvoid) {
        switch (static_cast<AvoidanceMode>(uiFlags & 3)) {
        case AVOIDANCE_MODE_INCLUDE: {
            uint32_t uiFound = 0xffffffffu;
            for (uint32_t i = 0; i < Actors.uiSize && uiFound == 0xffffffffu; ++i) {
                if (Actors.GetData()[i] == aiOtherActorID)
                    uiFound = i;
            }
            if (uiFound != 0xffffffffu) {
                bAvoid = true;
                break;
            }
        }
        case AVOIDANCE_MODE_PRIORITY:
            bAvoid = (otherPriority > thisPriority);
            break;
        case AVOIDANCE_MODE_NEVER:
            bAvoid = false;
            break;
        case AVOIDANCE_MODE_EXCLUDE: {
            uint32_t uiFound = 0xffffffffu;
            for (uint32_t i = 0; i < Actors.uiSize && uiFound == 0xffffffffu; ++i) {
                if (Actors.GetData()[i] == aiOtherActorID)
                    uiFound = i;
            }
            if (uiFound != 0xffffffffu) {
                bAvoid = false;
                break;
            }
            bAvoid = (otherPriority > thisPriority);
            break;
        }
        }
    }
    return bAvoid;
}
}   // namespace f4m_142562580

// @f4 0x1425626c0
// MovementActorAvoidanceParameters::ShouldAvoidActor   movementactoravoidanceparameters.cpp:58
namespace f4m_1425626d0 {
class MovementAvoidancePriority
{
public:
    bool operator>(const MovementAvoidancePriority& arOther) const
    {
        return iPriority > arOther.iPriority || (iPriority == arOther.iPriority && iTieBreaker > arOther.iTieBreaker);
    }

    unsigned int iPriority;
    unsigned int iTieBreaker;
};

class IMovementAvoidanceManager
{
public:
    virtual ~IMovementAvoidanceManager();
    virtual void Update();
    virtual void GetNClosestActorsWithinRangeOfPoint();
    virtual void GetAvoidancePriority();
    virtual bool CanActorDetectActorForAvoidance(unsigned int aiActorID, unsigned int aiOtherActorID) const;
};

// BSTSingletonExplicit<IMovementAvoidanceManager>::pInstanceS
extern IMovementAvoidanceManager* DAT_145ad2fc0;

template <class T, int N>
class BSTSmallArray
{
public:
    __forceinline const T* QBuffer() const
    {
        return (uiAllocSize & 0x80000000) ? kBuffer.aLocal : kBuffer.pHeap;
    }

    unsigned int GetSize() const { return uiSize; }

    __forceinline unsigned int Find(const T& arValue) const
    {
        unsigned int uiIndex = (unsigned int)-1;
        for (unsigned int i = 0; i < uiSize && uiIndex == (unsigned int)-1; ++i)
        {
            if (QBuffer()[i] == arValue)
                uiIndex = i;
        }
        return uiIndex;
    }

    unsigned int uiAllocSize;
    union
    {
        T* pHeap;
        T aLocal[N];
    } kBuffer;
    unsigned int uiSize;
};

class MovementActorAvoidanceParameters
{
public:
    enum ACTOR_AVOIDANCE_TYPE
    {
        kAvoidByPriority = 0,
        kNeverAvoid = 1,
        kAlwaysAvoidListed = 2,
        kNeverAvoidListed = 3
    };

    ACTOR_AVOIDANCE_TYPE GetActorAvoidanceType() const { return (ACTOR_AVOIDANCE_TYPE)(uiFlags & 3); }

    bool ShouldAvoidActor(unsigned int aiThisActorID, const MovementAvoidancePriority& arThisActorPriority, unsigned int aiOtherActorID, const MovementAvoidancePriority& arOtherActorPriority) const;

    BSTSmallArray<unsigned int, 1> Actors;
    unsigned int uiFlags;
};

// src: PC_PDB_2019 0x1425626d0
bool MovementActorAvoidanceParameters::ShouldAvoidActor(unsigned int aiThisActorID, const MovementAvoidancePriority& arThisActorPriority, unsigned int aiOtherActorID, const MovementAvoidancePriority& arOtherActorPriority) const
{
    bool bShouldAvoid = DAT_145ad2fc0->CanActorDetectActorForAvoidance(aiThisActorID, aiOtherActorID);
    if (bShouldAvoid)
    {
        switch (GetActorAvoidanceType())
        {
        case kAvoidByPriority:
            bShouldAvoid = arOtherActorPriority > arThisActorPriority;
            break;
        case kNeverAvoid:
            bShouldAvoid = false;
            break;
        case kAlwaysAvoidListed:
            bShouldAvoid = Actors.Find(aiOtherActorID) != (unsigned int)-1 || arOtherActorPriority > arThisActorPriority;
            break;
        case kNeverAvoidListed:
            bShouldAvoid = Actors.Find(aiOtherActorID) == (unsigned int)-1 && arOtherActorPriority > arThisActorPriority;
            break;
        }
    }
    return bShouldAvoid;
}
}   // namespace f4m_1425626d0

// @f4 0x1425627d0
// MovementActorAvoidanceParameters::SetActorAvoidanceType   movementactoravoidanceparameters.cpp:91
namespace f4m_1425627e0 {
extern "C" void BSTSmallArrayHeapAllocatorCore_Deallocate(void* self);

extern "C" void MovementActorAvoidanceParameters_SetActorAvoidanceType(void* self, uint32_t mode)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    if (mode <= 1) {
        uint32_t flags = *reinterpret_cast<uint32_t*>(p);
        void* data;
        if ((flags & 0x80000000U) != 0) {
            data = p + 8;
        } else {
            data = *reinterpret_cast<void**>(p + 8);
        }
        if (data != nullptr) {
            BSTSmallArrayHeapAllocatorCore_Deallocate(self);
            *reinterpret_cast<uint32_t*>(p + 0x10) = 0;
        }
    }
    *reinterpret_cast<uint32_t*>(p + 0x18) &= 0xFFFFFFFCU;
    *reinterpret_cast<uint32_t*>(p + 0x18) |= mode;
}
}   // namespace f4m_1425627e0

// @f4 0x142562820
// MovementActorAvoidanceParameters::AddActor   movementactoravoidanceparameters.cpp:109
namespace f4m_142562830 {
template <uint32_t Size>
class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t pad04;
    union {
        void* heapData;
        uint8_t localData[Size];
    };

    void* GetData() { return local ? static_cast<void*>(localData) : heapData; }
};

template <class T, uint32_t N>
class BSTSmallArray : public BSTSmallArrayHeapAllocator<N * sizeof(T)>, public BSTArrayBase {
public:
    T& operator[](uint32_t index) { return static_cast<T*>(this->GetData())[index]; }

    uint32_t Find(const T& item) {
        uint32_t result = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < size && result == 0xFFFFFFFFu; ++i) {
            if ((*this)[i] == item) {
                result = i;
            }
        }
        return result;
    }

    uint32_t Add(const T& item) {
        BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<N * sizeof(T)> > functor(this);
        uint32_t index = AddUninitialized(functor, this->capacity, sizeof(T));
        if (index != 0xFFFFFFFFu) {
            new (&(*this)[index]) T(item);
        }
        return index;
    }
};

class MovementActorAvoidanceParameters {
public:
    void AddActor(unsigned int aiActorID);

    BSTSmallArray<unsigned int, 1> actors;
};

// src: PC_PDB_2019 0x142562830
void MovementActorAvoidanceParameters::AddActor(unsigned int aiActorID) {
    if (actors.Find(aiActorID) == 0xFFFFFFFFu) {
        actors.Add(aiActorID);
    }
}
}   // namespace f4m_142562830

// @f4 0x1425628d0
// MovementActorAvoidanceParameters::RemoveActor   movementactoravoidanceparameters.cpp:120
namespace f4m_1425628e0 {
struct Uint32Array_1425628e0
{
    uint32_t capacityAndStorage;
    union
    {
        uint32_t inlineEntries[2];
        uint32_t* heapEntries;
    };
    BSTArrayBase base;
};

void BSTArrayBase_MoveItems(BSTArrayBase* array, void* items, uint32_t destIndex, uint32_t srcIndex, uint32_t count, uint32_t itemSize);

__forceinline uint32_t* Entries_1425628e0(Uint32Array_1425628e0* array)
{
    return array->capacityAndStorage & 0x80000000 ? array->inlineEntries : array->heapEntries;
}

void MovementActorAvoidanceParameters_RemoveActor(Uint32Array_1425628e0* array, uint32_t value)
{
    uint32_t count = array->base.size;
    uint32_t found = ~0u;
    for (uint32_t index = 0; index < count && found == ~0u; ++index)
    {
        if (Entries_1425628e0(array)[index] == value)
            found = index;
    }

    if (found != ~0u)
    {
        uint32_t moveCount = 1;
        uint32_t tail = array->base.size - found - 1;
        if (tail < moveCount)
            moveCount = tail;
        uint32_t source = array->base.size - moveCount;
        BSTArrayBase_MoveItems(&array->base, Entries_1425628e0(array), found, source, moveCount, sizeof(uint32_t));
        --array->base.size;
    }
}
}   // namespace f4m_1425628e0

// @f4 0x142562970
// MovementActorAvoidanceParameters::Write   movementactoravoidanceparameters.cpp:132
namespace f4m_142562980 {
struct Stream_142562980 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(uint32_t value);
};

void BSPathingStreamWrite_WriteNumericIDArray(Stream_142562980* stream, void* object);

// Writes the object's common part with BSPathingStreamWrite_WriteNumericIDArray, then its 32-bit value at +0x18 (the stream's fifth virtual function).
void MovementActorAvoidanceParameters_Write(char* object, Stream_142562980* stream)
{
    BSPathingStreamWrite_WriteNumericIDArray(stream, object);
    stream->Write(*reinterpret_cast<uint32_t*>(object + 0x18));
}
}   // namespace f4m_142562980

// @f4 0x1425629b0
// MovementActorAvoidanceParameters::Read   movementactoravoidanceparameters.cpp:141
namespace f4m_1425629c0 {
struct Stream_1425629c0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Write(void* value);
};

void BSPathingStreamRead_ReadNumericIDArray(Stream_1425629c0* stream, void* object);

// Writes the object's common part with BSPathingStreamRead_ReadNumericIDArray, then its member at +0x18 (the stream's fifth virtual function).
void MovementActorAvoidanceParameters_Read(char* object, Stream_1425629c0* stream)
{
    BSPathingStreamRead_ReadNumericIDArray(stream, object);
    stream->Write(object + 0x18);
}
}   // namespace f4m_1425629c0

// @f4 0x1425629f0
// MovementActorAvoidanceParameters::CopyTo   movementactoravoidanceparameters.cpp:149
namespace f4m_142562a00 {
extern "C" {
    void BSTArray_CopyTo(void* self);
}

struct TargetObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

struct SourceObject {
    uint64_t unk_field_0;
    uint64_t unk_field_8;
    uint32_t unk_field_16;
    uint32_t unk_field_20;
    uint32_t unk_field_24;
    uint32_t unk_field_28;
};

void MovementActorAvoidanceParameters_CopyTo(TargetObject* self, SourceObject* source) {
    BSTArray_CopyTo(self);
    uint32_t val = self->unk_field_24;
    source->unk_field_24 = val;
}
}   // namespace f4m_142562a00

// @f4 0x142562a60
// BSTArray<unsigned int,BSTSmallArrayHeapAllocator<4> >::CopyTo<unsigned int,BSTSmallArrayHeapAllocator<4> >   bstarray.inl:166
namespace f4m_142562a70 {
template <class T, class Allocator>
class BSTArray;

template <>
class BSTArray<uint32_t, BSTSmallArrayHeapAllocator<4> > : public BSTSmallArrayHeapAllocator<4>, public BSTArrayBase
{
    typedef uint32_t T;

public:
    struct const_iterator {
        const_iterator(const T* apCurrent) : pCurrent(apCurrent) {}
        const T& operator*() const { return *pCurrent; }
        const_iterator& operator++()
        {
            ++pCurrent;
            return *this;
        }
        bool operator!=(const const_iterator& arOther) const { return pCurrent != arOther.pCurrent; }
        const T* pCurrent;
    };

    uint32_t QAllocFlags() const { return *reinterpret_cast<const uint32_t*>(ExtendedBuffer); }
    uint32_t QCapacity() const { return QAllocFlags() & 0x7FFFFFFF; }
    T* QData() { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<T*>(ExtendedBuffer + 8) : *reinterpret_cast<T**>(ExtendedBuffer + 8); }
    const T* QData() const { return (QAllocFlags() & 0x80000000) ? reinterpret_cast<const T*>(ExtendedBuffer + 8) : *reinterpret_cast<T* const*>(ExtendedBuffer + 8); }

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : QData()); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : QData() + size); }
    T& operator[](uint32_t auiIndex) { return QData()[auiIndex]; }

    uint32_t Add(const T& arItem);
    bool SetSize(uint32_t auiSize);

    template <class T2, class Allocator2>
    bool CopyTo(BSTArray<T2, Allocator2>& arDestArray) const;
};

// src: PC_PDB_2019 0x142562a70
template <>
bool BSTArray<uint32_t, BSTSmallArrayHeapAllocator<4> >::CopyTo<uint32_t, BSTSmallArrayHeapAllocator<4> >(BSTArray<uint32_t, BSTSmallArrayHeapAllocator<4> >& arDestArray) const
{
    bool bResult = false;
    if (arDestArray.size >= size)
    {
        uint32_t uiIndex = 0;
        for (auto& rItem : *this)
            arDestArray[uiIndex++] = rItem;
        arDestArray.SetSize(size);
        bResult = true;
    }
    else
    {
        const uint32_t uiCapacity = arDestArray.QCapacity();
        if (uiCapacity >= size || arDestArray.SetAllocSize(BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<4> >(&arDestArray), uiCapacity, size, sizeof(T)))
        {
            uint32_t uiIndex = 0;
            const uint32_t uiDestSize = arDestArray.size;
            for (auto& rItem : *this)
            {
                if (uiIndex < uiDestSize)
                    arDestArray[uiIndex++] = rItem;
                else
                    arDestArray.Add(rItem);
            }
            bResult = true;
        }
    }
    return bResult;
}
}   // namespace f4m_142562a70

// @f4 0x142562e40
// BSTSmallArray<unsigned int,1>::~BSTSmallArray<unsigned int,1>
namespace f4m_142562e50 {
// An array that keeps a few items inline: the top bit of the first word says which storage is live.  src: modding community (BSTSmallArray)
struct SmallArray {
    uint32_t capacity;
    uint32_t unknown004;
    union {
        void* heap;
        char local[8];
    } storage;
    BSTArrayBase base;

    void BSTSmallArray_dtor();
};

void BSTSmallArrayHeapAllocatorCore_Deallocate(SmallArray* array);
// The count's destructor.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);

// Frees the storage if there is any, empties the array and destroys the count.
void SmallArray::BSTSmallArray_dtor()
{
    void* data = (capacity & 0x80000000) ? storage.local : storage.heap;
    if (data) {
        BSTSmallArrayHeapAllocatorCore_Deallocate(this);
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_142562e50
