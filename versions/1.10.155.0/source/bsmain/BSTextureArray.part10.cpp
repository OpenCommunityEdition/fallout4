#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include <string.h>
#include "BSTArray.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include <stdint.h>
#include "BSTArray_inst.h"
#include "BSReadWriteLock.h"
#include "NiPoint3.h"
#include <stdlib.h>
#include <stdio.h>
#include <wchar.h>
#include <math.h>
#include "Setting.h"

// @f4 0x141ce79d0
// BSTArray<BSTextureArray::MasterTexture *,BSTArrayHeapAllocator>::BSTArray<BSTextureArray::MasterTexture *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141ce79e0 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_2: construct the array allocator and base, then return it.
void* BSTArray_ctor_2(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141ce79e0

// @f4 0x141ce79f0
// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry,BSTArrayHeapAllocator>::BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_141ce7a00 {
void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// An array of 32-byte records, built on the stack or inside another object.
class RecordArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Builds the array with room for the requested number of records and returns it.
RecordArray* BSTArray_ctor_3(RecordArray* array, uint32_t initialCapacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->base, &reserve, initialCapacity, 32);
    return array;
}
}   // namespace f4m_141ce7a00

// @f4 0x141ce7a50
// BSTArray<NiPointer<BSTextureArray::MasterTexture>,BSTArrayHeapAllocator>::BSTArray<NiPointer<BSTextureArray::MasterTexture>,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_141ce7a60 {
extern "C" {
void BSTArrayHeapAllocator_ctor(void* self);
void BSTArrayBase_ctor(void* self);
}

// BSTArray_ctor_4: construct the array allocator and base, then return it.
void* BSTArray_ctor_4(void* array)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor((char*)array + 0x10);
    return array;
}
}   // namespace f4m_141ce7a60

// @f4 0x141ce8460
// BSTArray<BSTextureArray::MasterTexture *,BSScrapArrayAllocator>::~BSTArray<BSTextureArray::MasterTexture *,BSScrapArrayAllocator>   bstarray.inl:155
namespace f4m_141ce8470 {
// An array with an allocator pointer in front: data at +0x08, count at +0x18.  src: reasoned name
struct ArrayCount {
    uint32_t size;
};

struct AllocatorArray {
    void* allocator;
    void* data;
    uint32_t capacity;
    uint32_t unknown014;
    ArrayCount count;

    void BSTArray_dtor();
};

void BSScrapArrayAllocator_Deallocate(AllocatorArray* array);
void BSTArrayBase_dtor(ArrayCount* count);

// Frees the array's block, empties it and destroys the count.
void AllocatorArray::BSTArray_dtor()
{
    if (data) {
        BSScrapArrayAllocator_Deallocate(this);
        count.size = 0;
    }
    BSTArrayBase_dtor(&count);
}
}   // namespace f4m_141ce8470

// @f4 0x141ce8490
// BSTArray<BSTextureArray::MasterTexture *,BSTArrayHeapAllocator>::~BSTArray<BSTextureArray::MasterTexture *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ce84a0 {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTextureArray::MasterTexture*, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTextureArray_MasterTexturePtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141ce84a0

// @f4 0x141ce84d0
// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry,BSTArrayHeapAllocator>::~BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ce84e0 {
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntry;  // BSTextureArray::MasterTexture::VirtualToPhysicalEntry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_141ce84e0

// @f4 0x141ce8510
// BSTArray<NiPointer<BSTextureArray::MasterTexture>,BSTArrayHeapAllocator>::~BSTArray<NiPointer<BSTextureArray::MasterTexture>,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_141ce8520 {
struct RefBase_141ce8520 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem_141ce8520 { RefBase_141ce8520* obj; };

struct ScrapArr_141ce8520 {
    Elem_141ce8520* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArrayHeapAllocator_dtor();
    void BSTArray_dtor_4();
};

void BSTArrayBase_dtor(uint32_t* pSize);

// src: reasoned name (clear refcounted scrap array and release allocator)
void ScrapArr_141ce8520::BSTArray_dtor_4() {
    Elem_141ce8520* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        BSTArrayHeapAllocator_Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(&size);
    BSTArrayHeapAllocator_dtor();
}
}   // namespace f4m_141ce8520

// @f4 0x141ce8e10
// BSTArray<BSTextureArray::MasterTexture *,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_141ce8e20 {
// BSScrapArrayAllocator: the heap block of a scrap array.  src: RTTI (class key)
class BSScrapArrayAllocator
{
public:
    void* heap;
    void** elements;
    uint32_t capacity;
};

typedef BSTArrayAllocatorFunctor<BSScrapArrayAllocator> ScrapAllocatorFunctor;

// BSTArray<void*, BSScrapArrayAllocator>
struct ScrapPointerArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// Appends one element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(ScrapPointerArray* array, void* const& value)
{
    const uint32_t available = array->capacity;
    ScrapAllocatorFunctor allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, available, sizeof(value));
    if (index != uint32_t(-1))
    {
        new (array->elements + index) void*(value);
    }
    return index;
}
}   // namespace f4m_141ce8e20

// @f4 0x141ce8e70
// BSTArray<BSTextureArray::MasterTexture *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_141ce8e80 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add_2(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add_2(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_141ce8e80

// @f4 0x141ce8ed0
// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141ce8ee0 {
struct Object;
struct Arg1;
struct Elem2_0;

struct Object
{
	BSTArrayHeapAllocator k0;
	BSTArrayBase k10;
};

struct Arg1
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
};

struct Elem2_0
{
	unsigned int u0;
	unsigned int u4;
	unsigned int u8;
	unsigned int uc;
	unsigned __int64 u10;
	unsigned int u18;
	unsigned int u1c;
};



unsigned int BSTArray_Add_3(Object* apThis, Arg1* apArg1)
{
	unsigned int v0 = apThis->k0.capacity;
	BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kLocalm18(&apThis->k0);
	unsigned int r0 = apThis->k10.AddUninitialized(kLocalm18, v0, 0x20);
	Elem2_0* v1 = (Elem2_0*)&((Elem2_0*)apThis->k0.data)[(unsigned __int64)((unsigned int)r0)];
	unsigned int v2 = (unsigned int)r0;
	if (v1)
	{
	v1->u0 = apArg1->u0;
	v1->u4 = apArg1->u4;
	v1->u8 = apArg1->u8;
	v1->uc = apArg1->uc;
	v1->u10 = apArg1->u10;
	v1->u18 = apArg1->u18;
	v1->u1c = apArg1->u1c;
	}
	return v2;
}
}   // namespace f4m_141ce8ee0

// @f4 0x141ce8f60
// BSTArray<NiPointer<BSTextureArray::MasterTexture>,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_141ce8f70 {
// bstarray-template.h: BSTArray<T, Allocator>, the engine's dynamic array template, written over the shared base
// types of kit include/BSTArray.h (standards Q5: BSTArrayBase, BSTArrayHeapAllocator and BSTArrayAllocatorFunctor
// come from there and are never redefined here).
//
// Layout (PC_PDB_2019 class records: 24 bytes for the heap form, 32 for the scrap form, header bscore/bstarray.h):
//   class BSTArray<T, A> : public A, public BSTArrayBase    A at +0, BSTArrayBase (size) after it
//   BSTArrayHeapAllocator  { void* data; uint32_t capacity; }                     BSTArrayBase at +0x10
//   BSScrapArrayAllocator  { ScrapHeap* heap; void* data; uint32_t capacity; }    BSTArrayBase at +0x18
//
// Member and parameter names are the game's (PC_PDB_2019): Add(aValue) in a const& and an && form, AddUninitialized()
// and DestructItems(aiStartIndex, aiCount) (both private), Clear(abFreeMemory), the copy constructor (out of line).
// Every member is inline, so a function that uses them gets the code the game's compiler inlined. An out-of-line copy
// of a member is matched by explicit instantiation under its real name, e.g.
//   class bhkPhysicsSystem;
//   // src: PC_PDB_2019 0x141d93e40
//   template uint32_t BSTArray<bhkPhysicsSystem*, BSScrapArrayAllocator>::Add(bhkPhysicsSystem* const&);
// (forward declarations are enough for pointer elements), or by a FUN_ wrapper that calls the member.
//
// The base constructors and destructors are out of line in the game, but kit BSTArray.h does not declare them yet, so
// they are called by placeholder (as the kit header says). That is exact for functions WITHOUT an exception frame.
// Functions WITH a frame, and the append sites of rule R1450, need the kit change in the notes at the end.
//
// Needs, before this text: #include "f4_common.h", #include <new>, #include "BSTArray.h".

// ---------------------------------------------------------------------------------------------------------------
// Out-of-line base constructors and destructors (bound in the shared symbol map under their real names).
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::BSTArrayHeapAllocator()
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator() (protected)
void BSTArrayBase_ctor(BSTArrayBase* base);                 // BSTArrayBase::BSTArrayBase()
void BSTArrayBase_dtor(BSTArrayBase* base);                 // BSTArrayBase::~BSTArrayBase() (protected)

// ---------------------------------------------------------------------------------------------------------------
// The thread scrap-heap allocator. Its constructor is inline in the game (three zero stores); Deallocate is out of
// line (0x141b114b0, bound by name). No destructor runs for it.  src: RTTI (class key), PC_PDB_2019 (Deallocate)
class ScrapHeap;
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : heap(0), data(0), capacity(0) {}
    void Deallocate();

    ScrapHeap* heap;
    void* data;
    uint32_t capacity;
};

// Allocator-specific halves of the BSTArray constructor and destructor (overloads, so no traits types are needed).
inline void BSTArrayConstructAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_ctor(allocator); }
inline void BSTArrayConstructAllocator(BSScrapArrayAllocator*) {}
inline void BSTArrayDestroyAllocator(BSTArrayHeapAllocator* allocator) { BSTArrayHeapAllocator_dtor(allocator); }
inline void BSTArrayDestroyAllocator(BSScrapArrayAllocator*) {}

// ---------------------------------------------------------------------------------------------------------------
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    // In a constructor body the compiler null-tests `this` before converting it to a base pointer (measured: 53 bytes
    // instead of 32). The base subobject starts at its only member, so its address is taken there instead. This goes
    // away with the kit change (base constructors declared): then the body is empty.
    BSTArray()
    {
        BSTArrayConstructAllocator(this);
        BSTArrayBase_ctor(reinterpret_cast<BSTArrayBase*>(&size));
    }

    ~BSTArray()
    {
        Clear(true);
        BSTArrayBase_dtor(this);
        BSTArrayDestroyAllocator(this);
    }

    // Out of line in the game (one per element type, bound by its real name where the symbol map has it, e.g.
    // BSTArray<NVFlex::DebrisTemplate*>::BSTArray(const BSTArray&) at 0x140260820).
    BSTArray(const BSTArray& aRhs);

    T& operator[](uint32_t aIndex) const { return static_cast<T*>(this->data)[aIndex]; }

    // push_back: grow by one through the allocator's functor, then copy-construct in place unless the grow failed.
    uint32_t Add(const T& aValue)
    {
        uint32_t index = AddUninitialized();
        if (index != 0xFFFFFFFF) {
            new (&static_cast<T*>(this->data)[index]) T(aValue);
        }
        return index;
    }

    // The rvalue overload. It has no -1 test in the game (0x141ce8f70, 0x1402617d0, 0x141d7a2e0); with no move
    // constructor in T it copy-constructs.
    uint32_t Add(T&& aValue)
    {
        uint32_t index = AddUninitialized();
        new (&static_cast<T*>(this->data)[index]) T(aValue);
        return index;
    }

    // Destroys the items, frees the block only when asked; the size drops to 0 either way (if there is a block).
    void Clear(bool abFreeMemory)
    {
        if (this->data) {
            DestructItems(0, size);
            if (abFreeMemory) {
                this->Deallocate();
            }
            size = 0;
        }
    }

    // BSTArrayBase::MoveItems over this array's block and element size.
    void MoveItems(uint32_t aiDestIndex, uint32_t aiSrcIndex, uint32_t aiCount)
    {
        BSTArrayBase::MoveItems(this->data, aiDestIndex, aiSrcIndex, aiCount, sizeof(T));
    }

private:
    // The capacity is read before the functor is built: the other order moves `this` to rax (measured, 0x14005f340).
    // (The EH-framed copies, e.g. 0x141d2f7c0, have the other order; they need the kit change anyway.)
    uint32_t AddUninitialized()
    {
        uint32_t capacity = this->capacity;
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        return BSTArrayBase::AddUninitialized(functor, capacity, sizeof(T));
    }

    // Exactly this loop: a count-down, an end pointer or a do/while each give a different size (measured, 0x14005f400).
    void DestructItems(uint32_t aiStartIndex, uint32_t aiCount)
    {
        T* item = static_cast<T*>(this->data) + aiStartIndex;
        for (uint32_t i = 0; i < aiCount; ++i) {
            item[i].~T();
        }
    }
};

// ---------------------------------------------------------------------------------------------------------------
// Notes
// - Kit change that unlocks the rest (measured with a local copy of the kit header carrying it): declare in
//   kit BSTArray.h
//     BSTArrayHeapAllocator();            protected: ~BSTArrayHeapAllocator();     (0x141b10fd0, 0x141b11250)
//     BSTArrayBase();                     protected: ~BSTArrayBase();              (0x141b10d00, 0x141b10fc0)
//     IAllocatorFunctor: virtual ~IAllocatorFunctor() {}    (the vtables' fourth entry, the scalar deleting dtor)
//   and drop the placeholders here (empty constructor body, destructor body Clear(true) only). Measured: the EH-framed
//   constructor 0x141d23650, destructor 0x141d236d0, scrap destructor 0x142935d80 and Add 0x141d344e0 match; the
//   R1450 append site 0x1402617d0 matches (the functor's base destructor gives the IAllocatorFunctor vtable store);
//   and the non-EH copies 0x140e0d490, 0x141722190, 0x141d93e40, 0x140010660, 0x1406fd5f0 still match (checked
//   without /EHsc, as the verifier does). That covers rule R1450 (1,074 open functions) and the EH-framed users (112).
// - NiPointer<T> elements: the copy constructor that matches the game stores the pointer, re-reads the source,
//   counts, and stores again (0x141da2df0).
// - Near miss: Clear of NiPointer elements (0x14005f380, 0x141da3020): only the register-save slots differ (the game
//   leaves `this`'s home slot unused); not solved by six spellings of Clear and four of DestructItems.


// Gamebryo's intrusive count (+8) and its smart pointer; DeleteThis is virtual slot 1.  src: modding community
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            DeleteThis();
        }
    }

    volatile long refCount;
};

template <class T>
class NiPointer {
public:
    NiPointer() : object(0) {}
    // Copy, then re-read the source (it may alias), count, and store again: the game's code (0x141da2df0).
    NiPointer(const NiPointer& aRhs) : object(aRhs.object)
    {
        T* p = aRhs.object;
        if (p) {
            p->IncRefCount();
        }
        object = p;
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }

    T* object;
};

class BSTextureArray {
public:
    class MasterTexture;
};
class BSTextureArray::MasterTexture : public NiRefObject {
};

// src: PC_PDB_2019 0x141ce8f70
template uint32_t BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>::Add(NiPointer<BSTextureArray::MasterTexture>&&);
}   // namespace f4m_141ce8f70

// @f4 0x141ce9340
// BSTArray<BSTextureArray::MasterTexture *,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ce9350 {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture
class ScrapHeap;

// BSTArray<BSTextureArray::MasterTexture*, BSScrapArrayAllocator>
struct BSTextureArray_MasterTexturePtrArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTextureArray_MasterTexturePtrArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTextureArray_MasterTexture*));
}
}   // namespace f4m_141ce9350

// @f4 0x141ce9380
// BSTArray<BSTextureArray::MasterTexture *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ce9390 {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture

// BSTArray<BSTextureArray::MasterTexture*, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTextureArray_MasterTexturePtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BSTextureArray_MasterTexture*));
}
}   // namespace f4m_141ce9390

// @f4 0x141ce93c0
// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ce93d0 {
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntry;  // BSTextureArray::MasterTexture::VirtualToPhysicalEntry

// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(BSTextureArray::MasterTexture::VirtualToPhysicalEntry) */);
}
}   // namespace f4m_141ce93d0

// @f4 0x141ce9400
// BSTArray<NiPointer<BSTextureArray::MasterTexture>,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_141ce9410 {
struct NiPointerBSTextureArray_MasterTexture;  // NiPointer<BSTextureArray::MasterTexture>

// BSTArray<NiPointer<BSTextureArray::MasterTexture>, BSTArrayHeapAllocator>
struct NiPointerBSTextureArray_MasterTextureArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerBSTextureArray_MasterTextureArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<BSTextureArray::MasterTexture>) */);
}
}   // namespace f4m_141ce9410

// @f4 0x141ce9d90
// BSTArray<BSTextureArray::MasterTexture *,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ce9da0 {
class NiAVObject {
public:
    uint8_t pad0[0x8];
    void* unk08;
};

void BSScrapArrayAllocator_Deallocate(NiAVObject* object);

class NiCamera : public NiAVObject {
public:
    void BSTArray_Clear(bool enable);
};

void NiCamera::BSTArray_Clear(bool enable)
{
    if (unk08) {
        if (enable) {
            BSScrapArrayAllocator_Deallocate(this);
        }
        *((uint32_t*)this + 6) = 0;
    }
}
}   // namespace f4m_141ce9da0

// @f4 0x141ce9dc0
// BSTArray<BSTextureArray::MasterTexture *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ce9dd0 {
struct BSTextureArray_MasterTexture;  // BSTextureArray::MasterTexture

// BSTArray<BSTextureArray::MasterTexture*, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexturePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTextureArray_MasterTexturePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ce9dd0

// @f4 0x141ce9df0
// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ce9e00 {
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntry;  // BSTextureArray::MasterTexture::VirtualToPhysicalEntry

// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry, BSTArrayHeapAllocator>
struct BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTextureArray_MasterTexture_VirtualToPhysicalEntryArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ce9e00

// @f4 0x141ce9e20
// BSTArray<NiPointer<BSTextureArray::MasterTexture>,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_141ce9e30 {
struct RefBase_141ce9e30 {
    virtual void Delete0();
    virtual void Destroy();
    volatile long refCount;

    void DecRefCount() {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            Destroy();
        }
    }
};

struct Elem8_141ce9e30 {
    RefBase_141ce9e30* obj;
};
struct Elem16_141ce9e30 {
    RefBase_141ce9e30* obj;
    uint64_t unk08;
};

struct ScrapArr_141ce9e30 {
    Elem8_141ce9e30* data;
    uint64_t cap;
    uint32_t size;

    void BSTArrayHeapAllocator_Deallocate();
    void BSTArray_Clear_2(bool freeMem);
};

// src: reasoned name (clear 24-byte refcounted scrap array, optionally freeing buffer)
void ScrapArr_141ce9e30::BSTArray_Clear_2(bool freeMem) {
    Elem8_141ce9e30* p = data;
    if (p) {
        if (size) {
            size_t i = size;
            do {
                if (p->obj) {
                    p->obj->DecRefCount();
                }
                ++p;
                --i;
            } while (i);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_141ce9e30

// @f4 0x141cebac0
// BSTArray<NiPointer<BSTextureArray::MasterTexture>,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_141cebad0 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	virtual void DeleteThis();
	long iRefCount;
};

void BSTArray_DestructItems(RefCounted*** apThis, unsigned int auiStart, unsigned int auiCount)
{
	RefCounted** ppEntry = *apThis + auiStart;
	for (unsigned int i = 0; i < auiCount; ++i)
	{
		RefCounted* pObject = ppEntry[i];
		if (pObject && !_InterlockedDecrement(&pObject->iRefCount))
			pObject->DeleteThis();
	}
}
}   // namespace f4m_141cebad0

// @f4 0x141cec5c0
// BSTSingletonSDM<BSTextureArray::MasterTextureDB,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141cec5d0 {
extern unsigned char DAT_14609a150[];
extern void* DAT_14609a148;
void* BSTextureArray_MasterTextureDB_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_14609a148 == 0)
    {
        DAT_14609a148 = BSTextureArray_MasterTextureDB_ctor(DAT_14609a150);
    }
}
}   // namespace f4m_141cec5d0

// @f4 0x141cec5f0
// BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB,BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB> > >::InitSDM   bstsingleton.h:101
namespace f4m_141cec600 {
extern unsigned char DAT_14609a150[];
extern void* DAT_14609a148;
void* BSTextureArray_MasterTextureDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_14609a148 == 0)
    {
        DAT_14609a148 = BSTextureArray_MasterTextureDB_ctor(DAT_14609a150);
    }
}
}   // namespace f4m_141cec600

// @f4 0x141cec620
// BSTArray<BSTextureArray::MasterTexture *,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141cec630 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray141cec630 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray141cec630::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_141cec630

// @f4 0x141cec660
// BSTArray<BSTextureArray::MasterTexture::VirtualToPhysicalEntry,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_141cec670 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve_2(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve_2(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_141cec670

// @f4 0x141cecee0
// BSTSingletonSDM<BSTextureArray::MasterTextureDB,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141cecef0 {
extern void* DAT_14609a148;
void BSTextureArray_MasterTextureDB_dtor(void*);

void BSTSingletonSDM_KillSDM()
{
    if (DAT_14609a148 != 0)
    {
        BSTextureArray_MasterTextureDB_dtor(DAT_14609a148);
        DAT_14609a148 = 0;
    }
}
}   // namespace f4m_141cecef0

// @f4 0x141cecf10
// BSTSingletonSDMBase<BSTSDMTraits<BSTextureArray::MasterTextureDB,BSTSingletonSDMOpStaticBuffer<BSTextureArray::MasterTextureDB> > >::KillSDM   bstsingleton.h:128
namespace f4m_141cecf20 {
extern void* DAT_14609a148;
void BSTextureArray_MasterTextureDB_dtor(void*);

void BSTSingletonSDMBase_KillSDM()
{
    if (DAT_14609a148 != 0)
    {
        BSTextureArray_MasterTextureDB_dtor(DAT_14609a148);
        DAT_14609a148 = 0;
    }
}
}   // namespace f4m_141cecf20

// @f4 0x141cee2d0
// BSTArray<BSResource::ID,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_141cee2e0 {
extern "C" {
bool __fastcall BSTArrayHeapAllocator_Allocate(void* alloc, uint32_t newCap, uint32_t elemSize);
bool __fastcall BSTArrayHeapAllocator_Reallocate(void* alloc, uint32_t newCap, uint32_t oldSize, uint32_t a4, uint32_t a5, uint32_t elemSize);
}

struct Elem_141cee2e0 {
    uint32_t a;
    uint32_t b;
    uint32_t c;
    Elem_141cee2e0() : a(0), b(0), c(0) {}
};

struct Arr_141cee2e0 : public BSTArrayHeapAllocator {
    uint32_t uiSize;

    __forceinline void ConstructRange(uint32_t start, uint32_t count) {
        Elem_141cee2e0* p = reinterpret_cast<Elem_141cee2e0*>(data) + start;
        for (uint32_t i = 0; i < count; ++i) {
            new (p) Elem_141cee2e0();
            ++p;
        }
    }

    bool SetSize(uint32_t auiNewSize);
};

// Resizes the BSTArray to auiNewSize elements, growing storage and default-initializing new entries.
// src: PC_PDB_2019 0x141cee2e0
bool Arr_141cee2e0::SetSize(uint32_t auiNewSize) {
    bool bResult = true;
    if (auiNewSize == 0) {
        if (reinterpret_cast<Elem_141cee2e0*>(data)) {
            uiSize = 0;
        }
    } else if (auiNewSize == uiSize) {
        bResult = true;
    } else {
        if (auiNewSize > capacity) {
            if (capacity == 0) {
                bResult = BSTArrayHeapAllocator_Allocate(this, auiNewSize, sizeof(Elem_141cee2e0));
            } else {
                bResult = BSTArrayHeapAllocator_Reallocate(this, auiNewSize, uiSize, 0, 0, sizeof(Elem_141cee2e0));
            }
            if (bResult) {
                ConstructRange(uiSize, auiNewSize - uiSize);
            }
        } else if (auiNewSize >= uiSize) {
            ConstructRange(uiSize, auiNewSize - uiSize);
        }
    }
    if (bResult) {
        uiSize = auiNewSize;
    }
    return bResult;
}
}   // namespace f4m_141cee2e0
