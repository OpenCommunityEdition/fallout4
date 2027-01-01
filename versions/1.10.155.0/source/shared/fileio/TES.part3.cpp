#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <intrin.h>
#include <Windows.h>
#include "BSSpinLock.h"

// @f4 0x140109180
// BSTArray<TESObjectREFR *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140109190 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_4(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140109190

// @f4 0x1401091e0
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::Add   bstarray.inl:584
namespace f4m_1401091f0 {
class TESObjectREFR
{
public:
    void IncRefCount()
    {
        _InterlockedIncrement(&m_refCount);
    }

    unsigned char m_pad_0000[0x28];         // +0x00
    long m_refCount;                        // +0x28
};

template <class T>
class NiPointer
{
public:
    T* m_pObject;                           // +0x00
};

class BSScrapArrayAllocator
{
public:
    unsigned __int64 m_owner;               // +0x00
    void* data;                             // +0x08
    unsigned int capacity;                  // +0x10
    unsigned int m_pad_0014;                // +0x14
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    unsigned int Add(const T& aValue);
};

// src: PC_PDB_2019 0x1401091f0
template <class T, class Allocator>
unsigned int BSTArray<T, Allocator>::Add(const T& aValue)
{
    BSTArrayAllocatorFunctor<Allocator> functor(this);
    unsigned int index = AddUninitialized(functor, capacity, sizeof(T));
    if (index != 0xFFFFFFFF)
    {
        T* pNew = &((T*)data)[index];
        if (pNew)
        {
            pNew->m_pObject = aValue.m_pObject;
            auto pObject = aValue.m_pObject;
            if (pObject)
                pObject->IncRefCount();
            pNew->m_pObject = pObject;
        }
    }
    return index;
}

template class BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>;
}   // namespace f4m_1401091f0

// @f4 0x1401093e0
// BSTArray<TESObjectREFR *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1401093f0 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectREFRPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectREFR*));
}
}   // namespace f4m_1401093f0

// @f4 0x140109460
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140109470 {
struct NiPointerTESObjectREFR;  // NiPointer<TESObjectREFR>
class ScrapHeap;

// BSTArray<NiPointer<TESObjectREFR>, BSScrapArrayAllocator>
struct NiPointerTESObjectREFRArrayScrap : BSScrapArrayAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t NiPointerTESObjectREFRArrayScrap::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(NiPointer<TESObjectREFR>) */);
}
}   // namespace f4m_140109470

// @f4 0x140109620
// BSTArray<TESObjectREFR *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140109630 {
struct TESObjectREFR;  // TESObjectREFR

// BSTArray<TESObjectREFR*, BSTArrayHeapAllocator>
struct TESObjectREFRPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectREFRPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140109630

// @f4 0x140109680
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::Clear   bstarray.inl:1188
namespace f4m_140109690 {
// BSTArray_Clear_2: empties a scrap array of counted reference pointers: when it has a buffer, destroys each element
// (releasing its reference), gives the buffer back when asked, and sets the size to 0. The references' objects have
// their BSHandleRefObject part (CommonLibF4 BSHandleRefObject.h: the count in the low 10 bits) at +0x20; the array
// follows CommonLibF4 BSTArray.h (BSScrapArrayAllocator by RTTI); private stand-ins until include/ has them.

class FormPart
{
public:
    virtual ~FormPart();

    uint8_t unknown008[0x18];
};

class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        if ((_InterlockedDecrement(&refCount) & 0x3FF) == 0)
            DeleteThis();
    }

    long refCount;
};

class Reference : public FormPart, public BSHandleRefObject
{
};

class ReferencePointer
{
public:
    ~ReferencePointer()
    {
        if (_ptr)
            _ptr->DecRefCount();
    }

    Reference* _ptr;
};

// src: RTTI (class name); fields after CommonLibF4 BSTArray.h
class BSScrapArrayAllocator
{
public:
    void BSScrapArrayAllocator_Deallocate();   // gives the buffer back to the scrap heap

    uint8_t unknown000[0x8];
    void* _data;
    uint32_t _capacity;
};

struct ReferenceArray
{
    void BSTArray_Clear_2(bool release);

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

void ReferenceArray::BSTArray_Clear_2(bool release)
{
    if (allocator._data)
    {
        ReferencePointer* elements = static_cast<ReferencePointer*>(allocator._data);
        uint32_t size = base.size;
        for (uint32_t i = 0; i < size; ++i)
            elements[i].~ReferencePointer();
        if (release)
            allocator.BSScrapArrayAllocator_Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140109690

// @f4 0x140109a80
// BSTArray<TESObjectREFR *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140109a90 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems_5()
{
}
}   // namespace f4m_140109a90

// @f4 0x140109aa0
// BSTArray<NiPointer<TESObjectREFR>,BSScrapArrayAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140109ab0 {
struct NiRef {
    virtual void Vfn0();
    virtual void Vfn8();
    long refCount;
};
struct Elem {
    uint64_t u00, u08, u10, u18;
    NiRef ref;
};
struct Container {
    uint64_t unk00;
    Elem** items;
    void BSTArray_DestructItems_7(uint32_t startIdx, uint32_t count);
};

void Container::BSTArray_DestructItems_7(uint32_t startIdx, uint32_t count) {
    Elem** p = items + startIdx;
    for (uint32_t i = 0; i < count; ++i) {
        Elem* obj = p[i];
        if (obj) {
            NiRef* r = &obj->ref;
            if (((_InterlockedExchangeAdd(&r->refCount, -1) - 1) & 0x3FF) == 0) {
                r->Vfn8();
            }
        }
    }
}
}   // namespace f4m_140109ab0

// @f4 0x140109b10
// AddCellGrassTask::Finish   tes.h:170
namespace f4m_140109b20 {
// Does nothing (an empty override or callback).
void AddCellGrassTask_Finish()
{
}
}   // namespace f4m_140109b20

// @f4 0x140109b20
// FloatToInt   bsutilities.h:163
namespace f4m_140109b30 {
int FloatToIntTruncate(float value)
{
    return (int)value;
}
}   // namespace f4m_140109b30

// @f4 0x140109b30
// FloatToIntTruncate   bsutilities.h:155
namespace f4m_140109b40 {
int32_t FloatToIntTruncate(float value)
{
    return (int32_t)value;
}
}   // namespace f4m_140109b40

// @f4 0x140109b40
// BSResource::EntryDB<BSMaterialDB::DBTraits>::Force   bsresourceentrydb.h:1569
namespace f4m_140109b50 {
struct BSFixedString { void* p; ~BSFixedString() throw(); };
void BSFixedString_ctor(BSFixedString*) throw();
struct Info { bool flag; BSFixedString name; Info() throw() : flag(false) { BSFixedString_ctor(&name); } };
struct Clip { char pad[0xc]; unsigned int flags; };
struct Graph { void* BSResource_Streamer_PopMatchingEntry(Clip*, Info*) throw(); };
struct Mgr {
    char pad[0x100]; Graph graph;
    void BSResource_EntryDBBase_LoadEntryFromQueue(Clip*, Info*, void*) throw();
};
struct Caps {
    char pad[0x100]; Mgr mgr;
    int BSResource_EntryDB_Force(Clip* const& clip);
};
int Caps::BSResource_EntryDB_Force(Clip* const& clip) {
    Clip* c = clip;
    int result = 0;
    unsigned int s = c->flags & 0x70000000;
    if (s == 0x10000000 || s == 0x20000000) {
        Mgr* m = &mgr;
        {
            Info info;
            if (m->graph.BSResource_Streamer_PopMatchingEntry(c, &info)) m->BSResource_EntryDBBase_LoadEntryFromQueue(c, &info, 0);
        }
        s = c->flags & 0x70000000;
        if (s != 0x30000000 && s != 0x40000000) result = 1;
    }
    return result;
}
}   // namespace f4m_140109b50

// @f4 0x140109bf0
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSMaterialDB::DBTraits,BSResource::EntryDB<BSMaterialDB::DBTraits> > >::ForceLoadEntry   bsresourceentrydb.h:754
namespace f4m_140109c00 {
extern "C" {
void BSFixedString_ctor(uint64_t* scope);
void* BSResource_Streamer_PopMatchingEntry(void* entries, const void* key, bool* found);
void BSResource_EntryDBBase_LoadEntryFromQueue(void* owner, const void* key, bool* found, bool notify);
void BSFixedString_dtor(uint64_t* scope);
}

// src: reasoned name
void RemoveRegisteredEntry(uint8_t* owner, const void* key)
{
    struct {
        bool found;
        uint64_t scope;
    } state;

    state.found = false;
    BSFixedString_ctor(&state.scope);
    if (BSResource_Streamer_PopMatchingEntry(owner + 0x100, key, &state.found)) {
        BSResource_EntryDBBase_LoadEntryFromQueue(owner, key, &state.found, false);
    }
    BSFixedString_dtor(&state.scope);
}
}   // namespace f4m_140109c00

// @f4 0x140109d00
// TESObjectCELL::GetChildNode   tesobjectcell.h:1272
namespace f4m_140109d10 {
extern "C" const uint8_t* TESObjectCELL_Get3D(void* owner);

// src: reasoned name
void* GetEntryAtIndex(void* owner, uint32_t index)
{
    const uint8_t* table = TESObjectCELL_Get3D(owner);
    if (table && index < *reinterpret_cast<const uint16_t*>(table + 0x132))
        return (*reinterpret_cast<void* const* const*>(table + 0x128))[index];

    return nullptr;
}
}   // namespace f4m_140109d10

// @f4 0x140109f30
// BSShaderManager::GetShadowSceneNode   bsshadermanager.h:607
namespace f4m_140109f40 {
class ShadowSceneNode;
extern ShadowSceneNode* BSShaderManager_St[];

// src: directional shadow-light caller and the shadow scene node table in BSShaderManager.
ShadowSceneNode* GetShadowSceneNode(int sceneGraphIndex)
{
    return BSShaderManager_St[sceneGraphIndex];
}
}   // namespace f4m_140109f40

// @f4 0x140109f40
// TESObjectCELL::GetShowSky   tesobjectcell.h:694
namespace f4m_140109f50 {
// The object the accessor reads from. Only one access is visible, so only two things about
// the layout are claimed: the flag sits at +0x40, and it is the top bit of a 16-bit flag
// unit whose other seven bits are read elsewhere. A byte-wide unit would shift and be done;
// the shift-then-mask form needs the wider unit.
struct FlagWordOwner
{
    char reserved[0x40];
    unsigned short lowBits : 7;
    unsigned short highBit : 1;
};

// Reads bit 7 of the flag unit at +0x40 and returns it as 0 or 1. Nothing here says whether
// the caller treats that 0 or 1 as a flag, so the answer is left at the width it is read at.
unsigned char TESObjectCELL_GetShowSky(FlagWordOwner* owner)
{
    return owner->highBit;
}
}   // namespace f4m_140109f50

// @f4 0x140109f60
// TES::GetSky   tes.h:487
namespace f4m_140109f70 {
struct Obj {
    char m_pad_0x0[0x98];
    void* m_value;
};

void* TES_GetSky(Obj* self) { return self->m_value; }
}   // namespace f4m_140109f70

// @f4 0x140109f80
// Sky::GetSun   sky.h:450
namespace f4m_140109f90 {
struct Object {
    uint8_t pad0[0x80];
    void* field;
};

void* Sky_GetSun(Object* obj)
{
    return obj->field;
}
}   // namespace f4m_140109f90

// @f4 0x140109f90
// Sun::GetSunLight   sun.h:101
namespace f4m_140109fa0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* Sun_GetSunLight(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_140109fa0

// @f4 0x140109fa0
// BGSSaveLoadGame::GetThreadAllowChanges   bgssaveloadgame.h:180
namespace f4m_140109fb0 {
enum SaveLoadThreadFlags { kDisallowChanges = 1 };

// This query uses only the low byte of the thread's save/load flags.
extern __declspec(thread) unsigned char BGSSaveLoadGame_iThreadSpecificFlags;

class BGSSaveLoadGame {
public:
    bool GetThreadAllowChanges() const;
};

// src: PC_PDB_2019 0x140109fb0
bool BGSSaveLoadGame::GetThreadAllowChanges() const {
    const bool allowed = (BGSSaveLoadGame_iThreadSpecificFlags & kDisallowChanges) == 0;
    return allowed;
}
}   // namespace f4m_140109fb0

// @f4 0x140109fd0
// BSShaderManager::GetTimer   bsshadermanager.h:297
namespace f4m_140109fe0 {
extern "C" float DAT_146721b98[];

float BSShaderManager_GetTimer(int32_t index)
{
    float val = DAT_146721b98[index];
    return val;
}
}   // namespace f4m_140109fe0

// @f4 0x140109fe0
// TESObjectCELL::GetTransitionCell   tesobjectcell.h:551
namespace f4m_140109ff0 {
struct Record_140109ff0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char TESObjectCELL_GetTransitionCell(const Record_140109ff0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 4);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_140109ff0
