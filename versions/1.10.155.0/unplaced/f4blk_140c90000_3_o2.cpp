#include "f4_common.h"
#include "BSPointerHandle.h"
#include <intrin.h>
#include "BSTArray.h"
#include <cstdint>
#include "BSSpinLock.h"


// 1.10.163: 0x140c93c30
namespace f4m_140c93c30 {
void FUN_140c94430(void* self, void** value);

void FUN_140c93c30(void* self, void* value)
{
    void* saved = value;
    FUN_140c94430((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140c93c30

// 1.10.163: 0x140c93ce0
namespace f4m_140c93ce0 {
extern "C" void FUN_140d09aa0(void*, void*, int);
extern "C" void* FUN_140d0a110(void*, int);

struct SaveBufferLayout_140c93ce0 {
    void* pVTable;
    char* pBuffer;
    uint32_t uiCapacity;
    uint32_t uiPosition;
};

class BGSSaveGameBuffer : public SaveBufferLayout_140c93ce0 {
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            FUN_140d0a110(this, uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }
};

struct SnapshotEntry_140c93ce0 {
    void* pForm;
    float fValue;
};

struct SaveFormFunctor_140c93ce0 {
    BGSSaveGameBuffer** ppBuffer;
};

struct SnapshotEntryArray_140c93ce0 : BSTArrayHeapAllocator, BSTArrayBase {
    struct iterator_140c93ce0 {
        SnapshotEntry_140c93ce0* p;
        iterator_140c93ce0(SnapshotEntry_140c93ce0* apEntry) : p(apEntry) {}
        bool operator!=(const iterator_140c93ce0& arOther) const { return p != arOther.p; }
        void operator++() { ++p; }
        SnapshotEntry_140c93ce0* operator->() const { return p; }
    };
    iterator_140c93ce0 begin() { return iterator_140c93ce0(size == 0 ? 0 : static_cast<SnapshotEntry_140c93ce0*>(data)); }
    iterator_140c93ce0 end() { return iterator_140c93ce0(size == 0 ? 0 : static_cast<SnapshotEntry_140c93ce0*>(data) + size); }

    int FUN_140c93ce0(SaveFormFunctor_140c93ce0& arFunctor);
};

int SnapshotEntryArray_140c93ce0::FUN_140c93ce0(SaveFormFunctor_140c93ce0& arFunctor)
{
    for (iterator_140c93ce0 iter = begin(), iterEnd = end(); iter != iterEnd; ++iter) {
        FUN_140d09aa0(arFunctor.ppBuffer[0], iter->pForm, 0);
        arFunctor.ppBuffer[0]->Put(iter->fValue, sizeof(float));
    }
    return 1;
}
}   // namespace f4m_140c93ce0

// 1.10.163: 0x140c93db0
namespace f4m_140c93db0 {
void FUN_140c94510(void* self, void** value);

void FUN_140c93db0(void* self, void* value)
{
    void* saved = value;
    FUN_140c94510((uint8_t*)self + 8, &saved);
}
}   // namespace f4m_140c93db0

// 1.10.163: 0x140c93dd0
namespace f4m_140c93dd0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140c915e0(void* context, void* item);

void FUN_140c93dd0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140c915e0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140c93dd0

// 1.10.163: 0x140c93e40
namespace f4m_140c93e40 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140c93e40Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A form.  src: RTTI (TESForm)
class TESForm {
public:
    virtual ~TESForm();

    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return (formFlags >> 5) & 1; }
};

// The part of the form that is collected.
class Unknown140c93e40Part {
public:
    virtual ~Unknown140c93e40Part();

    void* unk08;
    void* unk10;
    void* unk18;
};

// A form of the type walked here.
class Unknown140c93e40Form : public TESForm {
public:
    Unknown140c93e40Part part;
    uint32_t flags;

    bool IsMarked() const { return (flags >> 4) & 1; }
};

// A position in a BSTArray.
template <class T>
class Unknown140c93e40Iterator {
public:
    explicit Unknown140c93e40Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140c93e40Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140c93e40Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSTArray of pointers on the heap allocator.
template <class T>
class Unknown140c93e40Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    Unknown140c93e40Iterator<T> begin()
    {
        T* first = nullptr;
        if (size) {
            first = static_cast<T*>(data);
        }
        return Unknown140c93e40Iterator<T>(first);
    }
    Unknown140c93e40Iterator<T> end()
    {
        T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<T*>(data) + size;
        }
        return Unknown140c93e40Iterator<T>(last);
    }
};

// The parts collected from the forms.
extern Unknown140c93e40Array<Unknown140c93e40Part*> DAT_145a6b118;

// The event source the data handler starts with.  src: PC_PDB_2019 (BSTEventSource layout)
class Unknown140c93e40EventSource {
public:
    BSSpinLock lock;
    Unknown140c93e40Array<void*> sinks;
    Unknown140c93e40Array<void*> pendingRegisters;
    Unknown140c93e40Array<void*> pendingUnregisters;
    int8_t notifying;
};

// src: PC_PDB_2019 (BSTSingletonSDM)
class Unknown140c93e40Singleton {
};

class TESObjectList;

// The function object passed in: it has no state.
struct Unknown140c93e40Lambda {
};

// The game's form tables.  src: PC_PDB_2019 0x140c93e40 (TESDataHandler layout)
class TESDataHandler {
public:
    // TESDataHandler::ForEachFormOfType<lambda>  src: PC_PDB_2019 0x140c93e40
    void FUN_140c93e40(int aeType, const Unknown140c93e40Lambda& arFunc);

    Unknown140c93e40EventSource hotloadEvents;
    Unknown140c93e40Singleton singleton;
    TESObjectList* pObjectList;
    Unknown140c93e40Array<TESForm*> pFormArrayA[159];
};

// Collects the part of every form of the type whose flags mark it, skipping deleted forms.
void TESDataHandler::FUN_140c93e40(int aeType, const Unknown140c93e40Lambda& arFunc)
{
    (void)arFunc;
    for (auto& entry : pFormArrayA[aeType]) {
        Unknown140c93e40Form* form = static_cast<Unknown140c93e40Form*>(entry);
        if (form && !form->IsDeleted() && form->IsMarked()) {
            Unknown140c93e40Functor functor;
            functor.vtable = DAT_142c4a948;
            functor.allocator = &DAT_145a6b118;
            uint32_t index = DAT_145a6b118.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), DAT_145a6b118.capacity, sizeof(Unknown140c93e40Part*));
            functor.vtable = DAT_142c496c8;
            if (index != (uint32_t)-1) {
                Unknown140c93e40Part** slot = static_cast<Unknown140c93e40Part**>(DAT_145a6b118.data) + index;
                if (slot) {
                    *slot = &form->part;
                }
            }
        }
    }
}
}   // namespace f4m_140c93e40

// 1.10.163: 0x140c93f30
namespace f4m_140c93f30 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140c8fd80(void* context, void* item);

void FUN_140c93f30(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140c8fd80(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140c93f30

// 1.10.163: 0x140c93fa0
namespace f4m_140c93fa0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int FUN_140c905d0(void* context, void* item);

void FUN_140c93fa0(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && FUN_140c905d0(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140c93fa0
