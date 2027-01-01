#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <string.h>
#include "BSScrapArray.h"
#include <stdint.h>

// @f4 0x14250e260
// BSNavmeshInfo::BSNavmeshInfo   bsnavmeshinfo.cpp:49
namespace f4m_14250e270 {
// src: PC_PDB_2019 0x14250e270
// BSPathfinding/BSNavmeshInfo.cpp

// BSTArrayHeapAllocator::BSTArrayHeapAllocator and BSTArrayBase::BSTArrayBase (not declared in BSTArray.h yet; see there)
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* pAllocator);
void BSTArrayBase_ctor(BSTArrayBase* pBase);

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    // The real constructor runs both base constructors; they are called by placeholder (see BSTArray.h).
    // __assume stands in for base-subobject construction, which never null-checks this.
    BSTArray()
    {
        __assume(this != 0);
        BSTArrayHeapAllocator_ctor(this);
        BSTArrayBase_ctor(this);
    }
};

class NiPoint3
{
public:
    NiPoint3(const NiPoint3& kPt) : x(kPt.x), y(kPt.y), z(kPt.z) {}

    float x;
    float y;
    float z;
};

extern const NiPoint3 NiPoint3_ZERO;  // NiPoint3::ZERO

template <class T, class RefManager>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}

    T* pPtr;
};

struct BSTSmartPointerIntrusiveRefCount;
class BSPathingDoor;
class BSPathingCell;
class BSNavmesh;
class BSCompressedNavmeshBounds;

class BSNavmeshInfo
{
public:
    BSNavmeshInfo();

    unsigned int NavMeshID;
    NiPoint3 ApproxLocation;
    BSTSmartPointer<BSPathingDoor, BSTSmartPointerIntrusiveRefCount>* pConnectedDoorsA;
    unsigned int* pAdjacentMeshesA;
    BSTArray<unsigned int, BSTArrayHeapAllocator> AdjacentDynamicMeshesA;
    unsigned short usConnectedDoorCount;
    unsigned short usAdjacentMeshCount;
    float fPreferredPercent;
    BSNavmesh* pNavMesh;
    BSCompressedNavmeshBounds* pBounds;
    BSTSmartPointer<BSPathingCell, BSTSmartPointerIntrusiveRefCount> spCell;
    unsigned short usPreferredStartIndex;
    unsigned char uiFlags;
};

BSNavmeshInfo::BSNavmeshInfo()
    : NavMeshID(0), ApproxLocation(NiPoint3_ZERO), pConnectedDoorsA(0), pAdjacentMeshesA(0), usConnectedDoorCount(0),
      usAdjacentMeshCount(0), fPreferredPercent(0.0f), pNavMesh(0), pBounds(0), usPreferredStartIndex(0), uiFlags(0)
{
}
}   // namespace f4m_14250e270

// @f4 0x14250e2f0
// BSNavmeshInfo::~BSNavmeshInfo   bsnavmeshinfo.cpp:55
namespace f4m_14250e300 {
struct MemoryManager
{
    static MemoryManager& GetSingleton();
};

extern MemoryManager DAT_1438cc980;
extern uint32_t      DAT_1438cce00; // 2 once the heap is initialised

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned); // frees a block

inline MemoryManager& MemoryManager::GetSingleton()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return DAT_1438cc980;
}

void BSTArrayBase_dtor(BSTArrayBase* base);               // destructor
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator); // destructor

// src: modding community (NiRefObject: reference count at 0x08)
struct NiRefObject_14250e300
{
    virtual void DeleteThis(uint32_t flags); // slot 0, deleting destructor

    volatile long refCount; // 0x08
};

struct Owned_14250e300
{
    void BSCompressedNavmeshBounds_dtor(); // destructor
};

struct Array_14250e300
{
    // Destructor body: frees the storage.
    void Destroy()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
        BSTArrayHeapAllocator_dtor(&allocator);
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase          base;
};

struct Object_14250e300
{
    void BSNavmeshInfo_dtor();

    uint8_t                unk00[0x20];
    Array_14250e300        items;  // 0x20
    uint8_t                unk38[0x10];
    Owned_14250e300*       owned;  // 0x48
    NiRefObject_14250e300* shared; // 0x50
};

// Destructor: deletes the owned object, releases the shared one and frees the array.
void Object_14250e300::BSNavmeshInfo_dtor()
{
    Owned_14250e300* object = owned;
    if (object)
    {
        object->BSCompressedNavmeshBounds_dtor();
        MemoryManager_Deallocate(&MemoryManager::GetSingleton(), object, false);
    }
    NiRefObject_14250e300* reference = shared;
    if (reference && _InterlockedDecrement(&reference->refCount) == 0)
    {
        reference->DeleteThis(1);
    }
    items.Destroy();
}
}   // namespace f4m_14250e300

// @f4 0x14250ed00
// BSNavmeshInfo::FixupNumericIDs   bsnavmeshinfo.cpp:250
namespace f4m_14250ed10 {
class Visitor_14250ed10
{
public:
    virtual void unk00();
    virtual void unk08(void* value);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(void* context);
    virtual void unk28(void* context);
};

class Item_14250ed10
{
public:
    virtual void unk00();
    virtual void unk08(void* context);
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* context);
};

struct Owner_14250ed10
{
    uint8_t unk00[0x10];
    Item_14250ed10** items;      
    uint32_t* values;            
    uint8_t unk20[0x18];
    uint16_t itemCount;          
    uint16_t valueCount;         
    uint8_t unk3e[0x12];
    Visitor_14250ed10* tail;     
};

void BSNavmeshInfo_FixupNumericIDs(Owner_14250ed10* owner, Visitor_14250ed10* visitor)
{
    visitor->unk08(owner);

    uint32_t valueCount = owner->valueCount;
    uint32_t* value = owner->values;
    for (uint32_t i = 0; i < valueCount; ++i)
    {
        visitor->unk08(value);
        ++value;
    }

    uint32_t itemCount = owner->itemCount;
    Item_14250ed10** item = owner->items;
    for (uint32_t i = 0; i < itemCount; ++i)
    {
        (*item)->unk28(visitor);
        ++item;
    }

    owner->tail->unk20(visitor);
}
}   // namespace f4m_14250ed10

// @f4 0x14250eda0
// BSNavmeshInfo::GetNavMesh   bsnavmeshinfo.cpp:97
namespace f4m_14250edb0 {
struct Counted_14250edb0 {
    virtual void DeletingDestructor(uint32_t flags);
    volatile long refCount;
};

// Hands out the reference-counted object held at +0x40 through *out (a reference taken, the old one released);
// answers whether there is one.
bool BSNavmeshInfo_GetNavMesh(const char* object, Counted_14250edb0** out)
{
    Counted_14250edb0* held = *reinterpret_cast<Counted_14250edb0* const*>(object + 0x40);
    if (held) {
        _InterlockedIncrement(&held->refCount);
    }
    Counted_14250edb0* old = *out;
    if (old != held) {
        *out = held;
        held = old;
    }
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        held->DeletingDestructor(1);
    }
    return *out != 0;
}
}   // namespace f4m_14250edb0

// @f4 0x14250edf0
// BSNavmeshInfo::GetNavMesh   bsnavmeshinfo.cpp:109
namespace f4m_14250ee00 {
// Copies the object's pointer at offset 0x40 into *out and answers whether it is set.
bool BSNavmeshInfo_GetNavMesh_2(char* object, void** out)
{
    *out = *reinterpret_cast<void**>(object + 0x40);
    return *reinterpret_cast<void**>(object + 0x40) != 0;
}
}   // namespace f4m_14250ee00

// @f4 0x14250ee10
// BSNavmeshInfo::SetNavMesh   bsnavmeshinfo.cpp:120
namespace f4m_14250ee20 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    void* unk40;
};

void BSNavmeshInfo_SetNavMesh(UnkObject* self, void* value) {
    self->unk40 = value;
}
}   // namespace f4m_14250ee20

// @f4 0x14250ee20
// BSNavmeshInfo::GetBounds   bsnavmeshinfo.cpp:65
namespace f4m_14250ee30 {
struct NavigationQuery;

struct NavigationContext
{
    uint8_t queryState[0x48];
    NavigationQuery* query;
};

void BSCompressedNavmeshBounds_ToBSNavmeshBounds(NavigationQuery* query);

uint32_t BSNavmeshInfo_GetBounds(NavigationContext* context)
{
    NavigationQuery* query = context->query;
    const bool available = query != 0;
    if (available)
        BSCompressedNavmeshBounds_ToBSNavmeshBounds(query);
    return available;
}
}   // namespace f4m_14250ee30

// @f4 0x14250ef30
// BSNavmeshInfo::RemoveAdjacentMeshByIndex   bsnavmeshinfo.cpp:260
namespace f4m_14250ef40 {
struct MemAccess;
class MemoryManager {
public:
    friend struct MemAccess;
    void* Allocate(size_t size, uint32_t alignment, bool aligned);
    void Deallocate(void* mem, bool aligned);
protected:
    static void UpdateInitState(char* mgr, unsigned int* state);
};
extern char DAT_1438cc980;
extern unsigned int DAT_1438cce00;
struct MemAccess {
    static void Update() { MemoryManager::UpdateInitState(&DAT_1438cc980, &DAT_1438cce00); }
};
class BSNavmeshInfo {
public:
    void RemoveAdjacentMeshByIndex(unsigned short auiIndex);
    char pad0[0x18];
    unsigned int* pAdjacentMeshesA;
    char pad1[0x30 - 0x20];
    unsigned short usA;
    char pad2[0x3a - 0x32];
    unsigned short usAdjacentCount;
    char pad3[0x58 - 0x3c];
    unsigned short usB;
};

// src: PC_PDB_2019 0x14250ef40
void BSNavmeshInfo::RemoveAdjacentMeshByIndex(unsigned short auiIndex)
{
    if (!pAdjacentMeshesA)
        return;
    unsigned short n = usA + usAdjacentCount;
    if (auiIndex < n) {
        unsigned short newCount = n - 1;
        unsigned int* newArr = 0;
        if (newCount) {
            newArr = new unsigned int[newCount];
            memcpy_s(newArr, (unsigned short)(auiIndex * 4), pAdjacentMeshesA, (unsigned short)(auiIndex * 4));
            if (auiIndex < newCount)
                memcpy_s(newArr + auiIndex, (unsigned short)((newCount - auiIndex) * 4), pAdjacentMeshesA + auiIndex + 1, (unsigned short)((newCount - auiIndex) * 4));
        }
        if (auiIndex < usB)
            --usB;
        unsigned int* old = pAdjacentMeshesA;
        if (DAT_1438cce00 != 2)
            MemAccess::Update();
        ((MemoryManager*)&DAT_1438cc980)->Deallocate(old, false);
        pAdjacentMeshesA = newArr;
        usAdjacentCount = newCount;
    }
}
}   // namespace f4m_14250ef40

// @f4 0x14250f050
// BSNavmeshInfo::PrintDebugText   bsnavmeshinfo.cpp:297
namespace f4m_14250f060 {
int FormatTextBuffer(char* buf, size_t size, const char* fmt, ...);

struct FormEntry_14250f060 { uint32_t formID; };

void BSNavmeshInfo_PrintDebugText(FormEntry_14250f060* form, char* out, uint32_t size) {
    char name[0x104];
    FormatTextBuffer(name, sizeof(name), "<Unknown Cell>");
    FormatTextBuffer(out, size, "0x%08x (%s)", form->formID, name);
}
}   // namespace f4m_14250f060

// @f4 0x14250f0c0
// BSNavmeshArrayLock::BSNavmeshArrayLock   bsnavmeshinfo.cpp:314
namespace f4m_14250f0d0 {
class BSNavmesh
{
public:
    virtual ~BSNavmesh();
    volatile long uiRefCount;       // 0x08
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() throw() : ptr(0) {}
    BSTSmartPointer& operator=(const BSTSmartPointer& rhs) throw()
    {
        T* newPtr = rhs.ptr;
        if (newPtr)
            _InterlockedIncrement(&newPtr->uiRefCount);
        T* oldPtr = ptr;
        if (oldPtr != newPtr)
        {
            ptr = newPtr;
            newPtr = oldPtr;
        }
        if (newPtr && _InterlockedDecrement(&newPtr->uiRefCount) == 0)
            delete newPtr;
        return *this;
    }
    T* ptr;
};

template <unsigned int N>
class BSTSmallArrayHeapAllocator
{
public:
    BSTSmallArrayHeapAllocator() throw() : capacity(0), usingInternal(1) {}
    uint32_t capacity : 31;
    uint32_t usingInternal : 1;
    uint32_t pad04;
    union
    {
        void* external;
        char internal[N];
    };
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase_FUN_141b10d00
{
public:
    bool SetSize(unsigned int newSize);

    T* GetData() { return Allocator::usingInternal ? (T*)Allocator::internal : (T*)Allocator::external; }
};

class BSNavmeshInfo
{
public:
    char pad[0x40];
    BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount> spNavmesh;     // 0x40
};

template <class T>
class BSScrapArray
{
public:
    void* allocator;
    T* data;
    char pad[8];
    uint32_t size;
};

class BSNavmeshArrayLock
{
public:
    BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes);

    BSTArray<BSTSmartPointer<BSNavmesh, BSTSmartPointerIntrusiveRefCount>, BSTSmallArrayHeapAllocator<256> > Navmeshes;
};

// src: PC_PDB_2019 0x14250f0d0
BSNavmeshArrayLock::BSNavmeshArrayLock(const BSScrapArray<const BSNavmeshInfo*>& arNavmeshes)
{
    unsigned int count = arNavmeshes.size;
    Navmeshes.SetSize(count);
    for (unsigned int i = 0; i < count; ++i)
    {
        const BSNavmeshInfo* info = arNavmeshes.data[i];
        if (info)
            Navmeshes.GetData()[i] = info->spNavmesh;
    }
}
}   // namespace f4m_14250f0d0

// @f4 0x14250f180
// BSPathingNumericIDVisitorHelper::ArrayFixupNumericID<unsigned int>   bspathingnumericidvisitorhelper.h:62
namespace f4m_14250f190 {
class Writer_14250f190
{
public:
    virtual void unk00();
    virtual void unk08(uint32_t* value);
};

void BSPathingNumericIDVisitorHelper_ArrayFixupNumericID(Writer_14250f190* writer, uint32_t* values, uint16_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        writer->unk08(&values[i]);
}
}   // namespace f4m_14250f190

// @f4 0x14250f1d0
// BSPathingNumericIDVisitorHelper::ArrayFixupNumericID<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >   bspathingnumericidvisitorhelper.h:62
namespace f4m_14250f1e0 {
class ArrayItem_14250f1e0
{
public:
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28(void* context);
};

void BSPathingNumericIDVisitorHelper_ArrayFixupNumericID_2(void* context, ArrayItem_14250f1e0** items, uint16_t count)
{
    for (uint32_t i = 0; i < count; ++i)
        items[i]->unk28(context);
}
}   // namespace f4m_14250f1e0

// @f4 0x14250f500
// BSTCreateFactoryManager<unsigned int,BSPathingDoor,64>::Create   bstcreatefactory.h:79
namespace f4m_14250f510 {
class BSFixedString;
class FactoryManager_14250f510;

class FactoryCreator_14250f510
{
public:
    virtual ~FactoryCreator_14250f510();
    virtual void* Create();
};

FactoryManager_14250f510* BSTSingletonImplicit_QInstance();
FactoryCreator_14250f510* BSTFactoryManager_GetFactory(FactoryManager_14250f510* manager, const BSFixedString& name);

// src: reasoned name (singleton creator table lookup by name, then the creator's Create slot)
void* CreateByName_14250f510(const BSFixedString& name)
{
    void* result = 0;
    FactoryCreator_14250f510* creator = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), name);
    if (creator)
        result = creator->Create();
    return result;
}
}   // namespace f4m_14250f510

// @f4 0x14250f7e0
// BSTPathingFactoryManager<BSPathingDoor,BSTSmartPointerIntrusiveRefCount,64>::Read   bstpathingfactory.h:42
namespace f4m_14250f7f0 {
struct BSStream_14250f7f0 {
    void (**vtbl)(void);
    __forceinline void ReadU32(uint32_t& out) {
        ((void (*)(BSStream_14250f7f0*, uint32_t&))vtbl[4])(this, out);
    }
};

struct PathingObj_14250f7f0 {
    void (**vtbl)(void);
    volatile long refCount;

    __forceinline void Read(BSStream_14250f7f0* stream) {
        ((void (*)(PathingObj_14250f7f0*, BSStream_14250f7f0*))vtbl[4])(this, stream);
    }
    __forceinline void Delete() {
        ((void (*)(PathingObj_14250f7f0*, int32_t))vtbl[0])(this, 1);
    }
};

struct Creator_14250f7f0 {
    void (**vtbl)(void);
    __forceinline PathingObj_14250f7f0* Create() {
        return ((PathingObj_14250f7f0* (*)(Creator_14250f7f0*))vtbl[1])(this);
    }
};

struct FactoryEntry_14250f7f0 {
    uint32_t key;
    uint32_t unk04;
    Creator_14250f7f0* creator;
    FactoryEntry_14250f7f0* next;
};

struct FactoryManager_14250f7f0 {
    uint8_t unk00[0x0c];
    uint32_t capacity;
    uint8_t unk10[0x08];
    FactoryEntry_14250f7f0* sentinel;
    uint8_t unk20[0x600];
    FactoryEntry_14250f7f0* entries;

    __forceinline FactoryEntry_14250f7f0* Find(uint32_t key, uint32_t hash) {
        FactoryEntry_14250f7f0* found = 0;
        if (entries != 0) {
            FactoryEntry_14250f7f0* e = &entries[hash & (capacity - 1)];
            if (e != 0 && e->next != 0) {
                do {
                    if (e->key == key) {
                        found = e;
                        break;
                    }
                    e = e->next;
                } while (e != 0 && e != sentinel);
            }
        }
        return found;
    }
};

struct SmartPtr_14250f7f0 {
    PathingObj_14250f7f0* ptr;

    __forceinline void Assign(PathingObj_14250f7f0* p) {
        PathingObj_14250f7f0* old = ptr;
        if (p != old) {
            if (p) {
                _InterlockedIncrement(&p->refCount);
            }
            ptr = p;
            if (old) {
                if (_InterlockedDecrement(&old->refCount) == 0) {
                    old->Delete();
                }
            }
        }
    }

    __forceinline void Clear() {
        if (ptr != 0) {
            PathingObj_14250f7f0* old = ptr;
            ptr = 0;
            if (old && (_InterlockedExchangeAdd(&old->refCount, -1) - 1) == 0) {
                old->Delete();
            }
        }
    }
};

extern "C" {
FactoryManager_14250f7f0& BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC(uint32_t& outCrc, uint32_t val, uint32_t seed);
}

// src: PC_PDB_2019 0x14250f7f0
bool Read_14250f7f0(BSStream_14250f7f0* stream, SmartPtr_14250f7f0& outPtr) {
    uint32_t typeId;
    stream->ReadU32(typeId);
    if (typeId != 0) {
        PathingObj_14250f7f0* created = 0;
        FactoryManager_14250f7f0& mgr = BSTSingletonImplicit_QInstance();
        uint32_t crc;
        BSCRC32_GenerateCRC(crc, typeId, 0);
        FactoryEntry_14250f7f0* e = mgr.Find(typeId, crc);
        if (e != 0 && e->creator != 0) {
            created = e->creator->Create();
        }
        outPtr.Assign(created);
        outPtr.ptr->Read(stream);
    } else {
        outPtr.Clear();
    }
    return true;
}
}   // namespace f4m_14250f7f0
