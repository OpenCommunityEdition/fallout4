#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "TESForm.h"
#include "NiRefObject.h"
#include <string.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include "Actor.h"
#include "NiPoint3.h"
#include "BSSimpleList.h"
#include "ENUM_FORM_ID.h"
#include <stdio.h>
#include "BSPointerHandle.h"
#include "BSReadWriteLock.h"
#include "NiTransform.h"
#include "BSUntypedPointerHandle_21_5.h"
#include "NiObject.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "BSFixedString.h"

// @f4 0x1403cd3b0
// BSTArray<NiPointer<NiNode>,BSTArrayHeapAllocator>::Add<NiPointer<BSFadeNode> >   bstarray.inl:629
namespace f4m_1403cd3c0 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long m_uiRefCount;
};

class NiAVObject : public NiRefObject
{
};

class BSMultiBoundRoom : public NiAVObject
{
};

template <class T>
class NiPointer
{
public:
    NiPointer(T* object) : m_pObject(object)
    {
        if (object)
            _InterlockedIncrement(&object->m_uiRefCount);
    }
    NiPointer(const NiPointer& other) : m_pObject(other.m_pObject)
    {
        if (m_pObject)
            _InterlockedIncrement(&m_pObject->m_uiRefCount);
    }
    ~NiPointer()
    {
        T* object = m_pObject;
        if (object)
        {
            long count = _InterlockedDecrement(&object->m_uiRefCount);
            if (count == 0)
                object->DeleteThis();
        }
    }
    operator T*() const { return m_pObject; }

    T* m_pObject;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class Arg>
    unsigned int Add_1403cd3c0(Arg aP0);

};

// src: PC_PDB_2019 0x1403cd3c0
template <>
template <>
unsigned int BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>::Add_1403cd3c0<NiPointer<BSMultiBoundRoom> >(NiPointer<BSMultiBoundRoom> aP0)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    unsigned int index = AddUninitialized(functor, currentCapacity, sizeof(NiPointer<NiAVObject>));
    if (index != 0xFFFFFFFF)
    {
        NiPointer<NiAVObject> item(aP0);
        new (static_cast<NiPointer<NiAVObject>*>(data) + index) NiPointer<NiAVObject>(item);
    }
    return index;
}
}   // namespace f4m_1403cd3c0

// @f4 0x1403cfec0
// TESObjectCELL::ForEachReference<enum BSContainer::ForEachResult __cdecl(NiPointer<TESObjectREFR> &)>   tesobjectcell.h:780
namespace f4m_1403cfed0 {
namespace BSContainer {
enum ForEachResult {
    kStop = 0,
    kContinue = 1
};
}

class TESObjectREFR;

template <class T>
class NiPointer {
public:
    T* m_pObject;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    __forceinline uint32_t QSize() const { return size; }
    __forceinline T& operator[](uint32_t auiIndex) { T* p = static_cast<T*>(data);
        return *(p + auiIndex); }
    __forceinline const T& operator[](uint32_t auiIndex) const { return static_cast<const T*>(data)[auiIndex]; }
};

class TESFullName {
public:
    virtual ~TESFullName();
    void* pFullName;
};

class TESObjectCELL : public TESForm, public TESFullName {
public:
    BSSpinLock GrassCreateLock;
    BSSpinLock GrassTaskLock;
    uint16_t sCellFlags;
    uint16_t sCellGameFlags;
    uint8_t cCellState;
    bool bAutoWaterLoaded;
    bool bCellDetached;
    uint8_t unk47;
    void* spExtraList;
    void* pCellData;
    void* pCellLand;
    float fWaterHeight;
    uint32_t unk64;
    void* pNavMeshes;
    BSTArray<NiPointer<TESObjectREFR> > ReferencesA;
    void* spAutoWater;
    uint8_t WaterSet[0x30];
    BSSpinLock kSpinLock;
    void* pWorldSpace;
    void* pLoadedData;
    void* pLightingTemplate;
    void* hVisibilityData;
    uint32_t RootVisibilityCellID;
    uint16_t usVisCalcDate;
    uint16_t usPreCombineDate;

    template <class TFunc>
    BSContainer::ForEachResult ForEachReference(TFunc& aFunc);
};

// src: PC_PDB_2019 0x1403cfed0
template <>
BSContainer::ForEachResult TESObjectCELL::ForEachReference<BSContainer::ForEachResult(NiPointer<TESObjectREFR>&)>(
    BSContainer::ForEachResult (&aFunc)(NiPointer<TESObjectREFR>&))
{
    BSAutoLock<BSSpinLock> lock(kSpinLock);
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (int32_t i = static_cast<int32_t>(ReferencesA.QSize()) - 1; i >= 0 && result == BSContainer::kContinue; --i) {
        result = aFunc(ReferencesA[static_cast<uint32_t>(i)]);
    }
    return result;
}
}   // namespace f4m_1403cfed0

// @f4 0x1403d4b10
// BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>::~BSTObjectArena<NiPointer<BSTriShape>,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:149
namespace f4m_1403d4b20 {
// The scrap heap: a fast per-thread heap for short-lived blocks.  src: RTTI
class ScrapHeap {
public:
    // ScrapHeap::Deallocate  // src: PC_PDB_2019 0x141b14580
    void Deallocate(void* block);
};

// The base of the scrap-heap page allocators: holds the heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAllocBase::~BSTObjectArenaScrapAllocBase  // src: PC_PDB_2019 0x141b13890
    ~BSTObjectArenaScrapAllocBase();

    ScrapHeap* heap;  // src: reasoned (the pointer the free call is made on)
};

// The page allocator of an object arena: pages from the scrap heap.  src: PC_PDB_2019 (class name)
struct BSTObjectArenaScrapAlloc : public BSTObjectArenaScrapAllocBase {
    // BSTObjectArenaScrapAlloc::Deallocate  // src: PC_PDB_2019 0x141b138c0
    void Deallocate(void* block) const;
};

// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// A pointer that holds a reference to a Gamebryo object.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    T* object;
};

// src: PC_PDB_2019 (class name)
class BSTriShape : public NiRefObject {
};

// An arena of objects in pages of N items, used as a queue: items are added at the back and removed from the front.
// src: PC_PDB_2019 (class name)
template <class T, class Allocator, uint32_t N>
class BSTObjectArena : public Allocator {
public:
    // One page: N items, then the link to the next page.  src: reasoned (the link follows the items)
    struct Page {
        T items[N];
        Page* next;
    };

    typedef T value_type;

    ~BSTObjectArena();

    void ClearFront(bool freePages);
    void Clear(bool freePages);

    // src: reasoned (the field offsets are read from the code)
    Page* head;
    Page** tail;
    Page* last;
    Page* freePages;
    T* back;
    T* front;
    uint32_t size;
};

// Removes the front item; frees its page when it was the page's last item.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::ClearFront(bool freePages)
{
    front->~T();
    ++front;
    Page* page = head;
    Page** link = &page->next;
    if (front >= reinterpret_cast<T*>(link)) {
        Page* next = *link;
        if (page == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(page);
            head = next;
        } else {
            *link = this->freePages;
            this->freePages = head;
            head = next;
        }
    }
    --size;
}

// Removes every item and page; with freePages, also frees the pages kept for reuse.  src: PC_PDB_2019 (method name)
template <class T, class Allocator, uint32_t N>
inline void BSTObjectArena<T, Allocator, N>::Clear(bool freePages)
{
    while (size) {
        ClearFront(freePages);
    }
    while (head) {
        Page* next = head->next;
        if (head == last) {
            back = 0;
            front = 0;
            tail = &head;
            last = 0;
        } else {
            front = next->items;
        }
        if (freePages) {
            this->Deallocate(head);
        } else {
            head->next = this->freePages;
            this->freePages = head;
        }
        head = next;
    }
    last = 0;
    back = 0;
    front = 0;
    tail = &head;
    if (freePages) {
        while (this->freePages) {
            Page* next = this->freePages->next;
            this->Deallocate(this->freePages);
            this->freePages = next;
        }
    }
}

// Frees every item and page.  src: PC_PDB_2019 0x1403d4b20
template <>
BSTObjectArena<NiPointer<BSTriShape>, BSTObjectArenaScrapAlloc, 32>::~BSTObjectArena()
{
    Clear(true);
}
}   // namespace f4m_1403d4b20

// @f4 0x1403de4b0
// NiTArray<NiPointer<NiAVObject>,NiTNewInterface<NiPointer<NiAVObject> > >::SetSize   nitarray.inl:77
namespace f4m_1403de4c0 {
// The base of Gamebryo's reference-counted objects.  src: RTTI
class NiRefObject {
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    void IncRefCount() { _InterlockedIncrement(&refCount); }
    void DecRefCount()
    {
        long count = _InterlockedDecrement(&refCount);
        if (count == 0) {
            DeleteThis();
        }
    }

    long refCount;
};

// src: RTTI (class key)
class NiAVObject : public NiRefObject {
};

// A counted reference to a NiRefObject.  src: PC_PDB_2019 (class name)
template <class T>
class NiPointer {
public:
    NiPointer(T* p = 0) : object(p)
    {
        if (object) {
            object->IncRefCount();
        }
    }
    ~NiPointer()
    {
        if (object) {
            object->DecRefCount();
        }
    }
    bool operator!=(const NiPointer& other) const { return object != other.object; }

    NiPointer& operator=(const NiPointer& other)
    {
        T* old = object;
        T* newObject = other.object;
        if (old != newObject) {
            if (newObject) {
                newObject->IncRefCount();
            }
            object = newObject;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }
    NiPointer& operator=(T* other)
    {
        T* old = object;
        if (old != other) {
            if (other) {
                other->IncRefCount();
            }
            object = other;
            if (old) {
                old->DecRefCount();
            }
        }
        return *this;
    }

    T* object;
};

// Gamebryo's array allocator that uses new and delete.  src: PC_PDB_2019 (class name)
template <class T>
class NiTNewInterface {
public:
    static T* Allocate(unsigned int count);
    static void Deallocate(T* block);
};

// Gamebryo's growable array.  src: PC_PDB_2019 (class name); layout src: modding community (CommonLibF4 NiTArray)
template <class T, class Allocator>
class NiTArray {
public:
    virtual ~NiTArray();

    void SetSize(unsigned int maxSize);

    T* base;               // +08
    uint16_t maxSize;      // +10
    uint16_t size;         // +12 (one past the last used slot)
    uint16_t emptyCount;   // +14 (used slots)
    uint16_t growBy;       // +16
};

// Changes the capacity: items past the new size are released, the rest are moved to a new block.
// src: PC_PDB_2019 0x1403de4c0
template <>
void NiTArray<NiPointer<NiAVObject>, NiTNewInterface<NiPointer<NiAVObject> > >::SetSize(unsigned int newSize)
{
    uint16_t newMax = static_cast<uint16_t>(newSize);
    if (newMax == maxSize) {
        return;
    }
    if (newMax < size) {
        for (uint16_t i = newMax; i < size; i++) {
            if (base[i] != NiPointer<NiAVObject>(0)) {
                base[i] = NiPointer<NiAVObject>(0);
                emptyCount--;
            }
        }
        size = newMax;
    }
    NiPointer<NiAVObject>* saved = base;
    maxSize = newMax;
    if (newMax) {
        base = NiTNewInterface<NiPointer<NiAVObject> >::Allocate(maxSize);
        for (uint16_t i = 0; i < size; i++) {
            base[i] = saved[i];
        }
        for (uint16_t i = size; i < maxSize; i++) {
            base[i] = NiPointer<NiAVObject>(0);
        }
    } else {
        base = 0;
    }
    NiTNewInterface<NiPointer<NiAVObject> >::Deallocate(saved);
}
}   // namespace f4m_1403de4c0
