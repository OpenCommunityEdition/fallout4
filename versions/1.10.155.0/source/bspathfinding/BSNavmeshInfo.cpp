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

// @f4 0x14250f220
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:342
namespace f4m_14250f230 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_14250f230

// @f4 0x14250f290
// BSPathingStreamRead::Read<BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator> >   bspathingstream.h:122
namespace f4m_14250f2a0 {
// The destination list; the element pointer array is at +0x08.  src: reasoned name
struct Destination
{
    uint8_t pad000[8];
    void**  items;   // +0x08
};

// The source object; virtual slot +0x20 reports the entry count.  src: reasoned name
struct Source
{
    virtual void slot00();
    virtual void slot08();
    virtual void slot10();
    virtual void slot18();
    virtual void getCount(uint32_t* count);
};

extern "C" void BSTArray_SetSize(Destination* dest, uint32_t count);
extern "C" void BSTPathingFactoryManager_Read(Source* self, void** item);

// Copies every entry of the source into the destination list.  src: reasoned name
bool BSPathingStreamRead_Read(Source* self, Destination* dest)
{
    uint32_t count;
    self->getCount(&count);

    BSTArray_SetSize(dest, count);

    for (uint32_t i = 0; i < count; ++i)
        BSTPathingFactoryManager_Read(self, &dest->items[i]);

    return true;
}
}   // namespace f4m_14250f2a0

// @f4 0x14250f300
// BSPathingStreamRead::ReadNumericIDArray<BSScrapArrayAllocator>   bspathingstream.h:152
namespace f4m_14250f310 {
extern "C" void BSTArray_SetSize_2(void* self, uint32_t count);

struct Cls_14250f310 {
    void** vtable;
};

struct Cls_14250f310_arg {
    uint8_t unk00[8];
    uint32_t* data;
};

extern "C" bool BSPathingStreamRead_ReadNumericIDArray(Cls_14250f310* self, Cls_14250f310_arg* arg)
{
    uint32_t count;
    reinterpret_cast<void(*)(Cls_14250f310*, uint32_t*)>(self->vtable[4])(self, &count);
    BSTArray_SetSize_2(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            uint32_t* elem = arg->data + i;
            void** vtbl = self->vtable;
            reinterpret_cast<void(*)(Cls_14250f310*, uint32_t*)>(vtbl[12])(self, elem);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14250f310

// @f4 0x14250f380
// BSPathingStreamWrite::WriteNumericIDArray<BSScrapArrayAllocator>   bspathingstream.h:236
namespace f4m_14250f390 {
struct Stream_140250f390_14250f390;

struct Source_140250f390_14250f390 {
    uint8_t unk00[0x8];
    uint32_t* values;
    uint8_t unk10[0x8];
    uint32_t count;
};

struct Stream_140250f390_14250f390 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20(uint32_t count);
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58(uint32_t value);
};

bool BSPathingStreamWrite_WriteNumericIDArray(Stream_140250f390_14250f390* stream, Source_140250f390_14250f390* source)
{
    uint32_t count = source->count;
    stream->unk20(count);
    for (uint32_t i = 0; i < count; i++)
    {
        stream->unk58(source->values[i]);
    }
    return true;
}
}   // namespace f4m_14250f390

// @f4 0x14250f3f0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<256> >::BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<   bstarray.inl:43
namespace f4m_14250f400 {
void BSTArrayBase_ctor(void*);

void* BSTArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_14250f400

// @f4 0x14250f420
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>   bstarray.inl:72
namespace f4m_14250f430 {
struct Object
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint32_t unknown010;
    uint8_t unknown014[4];
    uint8_t unknown018;
};

void BSTArrayBase_ctor(void* field);
void BSTArray_InitialSetup(Object* object, uint32_t count, uint32_t flags);

Object* BSTArray_ctor_2(Object* object, uint32_t count, uint32_t flags)
{
    void* field = &object->unknown018;
    object->unknown000 = 0;
    object->unknown008 = 0;
    object->unknown010 = 0;
    BSTArrayBase_ctor(field);
    BSTArray_InitialSetup(object, count, flags);
    return object;
}
}   // namespace f4m_14250f430

// @f4 0x14250f470
// BSTSmallArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,32>::BSTSmallArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,32>   bstsmallarray.inl:129
namespace f4m_14250f480 {
void BSTArrayBase_ctor(void*);

void* BSTSmallArray_ctor(void* apArg1)
{
    *reinterpret_cast<int32_t*>(apArg1) = 0x80000000;
    BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(apArg1) + 0x108);
    return apArg1;
}
}   // namespace f4m_14250f480

// @f4 0x14250f4c0
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<256> >::ConstructDefaultItems   bstarray.inl:1313
namespace f4m_14250f4d0 {
extern "C" void BSTArray_ConstructDefaultItems(void* self, uint32_t index, uint32_t count)
{
    uint8_t* base;
    if ((*reinterpret_cast<uint32_t*>(self) & 0x80000000U) != 0) {
        base = reinterpret_cast<uint8_t*>(self) + 8;
    } else {
        base = *reinterpret_cast<uint8_t**>(reinterpret_cast<uint8_t*>(self) + 8);
    }
    uint64_t* elem = reinterpret_cast<uint64_t*>(base + static_cast<uint64_t>(index) * 8);
    if (count != 0) {
        uint64_t n = count;
        do {
            if (elem != nullptr) {
                *elem = 0;
            }
            ++elem;
        } while (--n);
    }
}
}   // namespace f4m_14250f4d0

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

// @f4 0x14250f570
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned   bstscattertable.h:301
namespace f4m_14250f580 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_14250f580

// @f4 0x14250f5d0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,IBSTCreator<BSPathingDoor> const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTStaticHashMapBase<unsigned i   bstscattertable.h:1133
namespace f4m_14250f5e0 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl(const void* table, const uint32_t* key, uint64_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x618);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + static_cast<size_t>(hash & (capacity - 1)) * 0x18;
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x10) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x10);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint64_t*>(found + 0x8);
    }
    return ok;
}
}   // namespace f4m_14250f5e0

// @f4 0x14250f670
// BSTFactoryManager<unsigned int,IBSTCreator<BSPathingDoor>,64,BSTSingletonImplicit>::GetFactory   bstfactory.h:124
namespace f4m_14250f680 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct ScatterEntry_14250f680 { uint32_t key; void* value; ScatterEntry_14250f680* next; };

struct ScatterTable_14250f680 {
    uint32_t pad0;
    uint32_t capacity;
    uint8_t pad8[8];
    ScatterEntry_14250f680* sentinel;
    uint8_t pad18[0x600];
    ScatterEntry_14250f680* entries;

    __forceinline ScatterEntry_14250f680* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ScatterEntry_14250f680* result = 0;
        if (entries) {
            ScatterEntry_14250f680* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_14250f680 {
    uint8_t pad0[0x8];
    ScatterTable_14250f680 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_14250f680(Owner_14250f680* self, const uint32_t& key)
{
    void* value = 0;
    ScatterEntry_14250f680* e = self->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_14250f680

// @f4 0x14250f720
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_14250f730 {
// Reserve the first block through the allocator functor.
bool BSTArrayBase_InitialReserve(BSTArrayBase* array, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity, uint32_t itemSize);

// A BSScrapArray of pointers: the allocator, then the element count.
struct ScrapPointerArray14250f730 {
    BSScrapArrayAllocator allocator;  // 00
    BSTArrayBase base;                // 18

    bool BSTArray_InitialReserve(uint32_t capacity);
};

// Reserve room for `capacity` pointers.
bool ScrapPointerArray14250f730::BSTArray_InitialReserve(uint32_t capacity)
{
    BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
    return BSTArrayBase_InitialReserve(&base, functor, capacity, sizeof(void*));
}
}   // namespace f4m_14250f730

// @f4 0x14250f760
// BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator>::InitialSetup   bstarray.inl:1495
namespace f4m_14250f770 {
struct AttenIndexArray
{
    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct AttenIndexPair
{
    uint32_t uiIndex;
    float fVolume;
};

struct ScrapFunctor
{
    const void* vftable;
    BSScrapArrayAllocator* allocator;
};

extern "C" {
extern const unsigned char DAT_142c49db8[];
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, ScrapFunctor* functor, uint32_t count, uint32_t elemSize);
}

// BSTArray<AttenIndexPair,BSScrapArrayAllocator>::InitialSetup  // src: PDB 1.10.155
bool AttenIndexArrayInitialSetup_14250f770(AttenIndexArray* this_, uint32_t aiReserveSize, uint32_t aiInitialSize)
{
    this_->base.size = 0;
    uint32_t initial = aiInitialSize;
    if (aiReserveSize > aiInitialSize)
        aiInitialSize = aiReserveSize;

    ScrapFunctor functor;
    functor.allocator = &this_->allocator;
    functor.vftable = DAT_142c49db8;

    bool result = BSTArrayBase_InitialReserve(&this_->base, &functor, aiInitialSize, sizeof(AttenIndexPair));
    if (result && initial != 0)
    {
        uint64_t* pBuffer = (uint64_t*)this_->allocator.data;
        for (uint64_t i = initial; i != 0; --i)
        {
            if (pBuffer != nullptr)
                *pBuffer = 0;
            ++pBuffer;
        }
        this_->base.size = initial;
    }
    return result;
}
}   // namespace f4m_14250f770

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

// @f4 0x14250f900
// BSPathingStream::Trait<BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator> >::Read   bspathingstreamhelper.h:239
namespace f4m_14250f910 {
extern "C" void BSTArray_SetSize(void* self, uint32_t count);
extern "C" void BSTPathingFactoryManager_Read(void* self, void* item);

struct Cls_14250f910 {
    void* vtable;
};

struct Cls_14250f910_arg {
    uint8_t unk00[8];
    void** data;
};

extern "C" bool BSPathingStream_Trait_Read(Cls_14250f910* self, Cls_14250f910_arg* arg)
{
    uint32_t count;
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, uint32_t*)>(vtbl[4])(self, &count);
    BSTArray_SetSize(arg, count);
    uint32_t i = 0;
    if (count > 0) {
        do {
            void** data = arg->data;
            BSTPathingFactoryManager_Read(self, &data[i]);
            ++i;
        } while (i < count);
    }
    return true;
}
}   // namespace f4m_14250f910

// @f4 0x14250f980
// BSTArray<BSTSmartPointer<BSNavmesh,BSTSmartPointerIntrusiveRefCount>,BSTSmallArrayHeapAllocator<256> >::SetSize   bstarray.inl:380
namespace f4m_14250f990 {
extern "C" {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* alloc, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSScrapArrayAllocator_Allocate(void* alloc, uint32_t count, uint32_t itemSize);
bool BSScrapArrayAllocator_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);
bool BSTSmallArrayHeapAllocatorCore_Allocate(void* alloc, uint32_t count, uint32_t itemSize, uint32_t localSize);
bool BSTSmallArrayHeapAllocatorCore_Reallocate(void* alloc, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
void BSTSmallArrayHeapAllocatorCore_Deallocate(void* alloc);
void BSTArrayBase_dtor(void* base);
void op_delete_array(void* ptr);
}

extern "C" void BSTArray_ConstructDefaultItems(void* arr, uint32_t startIndex, uint32_t count);
extern "C" void BSTArray_DestructItems(void* arr, uint32_t startIndex, uint32_t count);

class SmallAlloc_14250f990 {
public:
    void* GetData() {
        return local ? static_cast<void*>(localBuf) : heapData;
    }
    uint32_t GetCapacity() const {
        return capacity;
    }
    bool Allocate(uint32_t count, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Allocate(this, count, itemSize, 256u);
    }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize) {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(this, minCount, frontCount, shiftCount, backCount, itemSize, 256u);
    }

    uint32_t capacity : 31;
    uint32_t local : 1;
    uint32_t unk04;
    union {
        void* heapData;
        uint8_t localBuf[256];
    };
};


struct BSIntrusiveObj_14250f990 {
    virtual ~BSIntrusiveObj_14250f990();
    volatile long refCount;
};
struct BSSmartPtr_14250f990 {
    BSIntrusiveObj_14250f990* ptr;
    BSSmartPtr_14250f990() : ptr(0) {}
    ~BSSmartPtr_14250f990() {
        BSIntrusiveObj_14250f990* p = ptr;
        if (p && _InterlockedDecrement(&p->refCount) == 0) {
            delete p;
        }
    }
};

struct Elem_14250f990 {
    BSSmartPtr_14250f990 ptr;
};

class BSTArraySetSize_14250f990 : public SmallAlloc_14250f990, public BSTArrayBase {
public:

    bool SetSize(uint32_t newSize);
};

// src: PC_PDB_2019 0x14250f990
bool BSTArraySetSize_14250f990::SetSize(uint32_t newSize) {
    bool ok = true;
    if (newSize == 0) {
        if (GetData()) {
            uint32_t count = size;
            Elem_14250f990* p = static_cast<Elem_14250f990*>(GetData());
            for (uint32_t i = 0; i < count; ++i) {
                p->~Elem_14250f990();
                ++p;
            }
            size = 0;
        }
    } else if (newSize == size) {
        ok = true;
    } else if (newSize > GetCapacity()) {
        if (GetCapacity() == 0) {
            ok = Allocate(newSize, sizeof(Elem_14250f990));
        } else {
            ok = Reallocate(newSize, size, 0, 0, sizeof(Elem_14250f990));
        }
        if (ok) {
            BSTArray_ConstructDefaultItems(this, size, newSize - size);
        }
    } else if (newSize < size) {
        BSTArray_DestructItems(this, newSize, size - newSize);
    } else {
        BSTArray_ConstructDefaultItems(this, size, newSize - size);
    }
    if (ok) {
        size = newSize;
    }
    return ok;
}
}   // namespace f4m_14250f990

// @f4 0x14250fac0
// BSTPathingFactoryManager<BSPathingDoor,BSTSmartPointerIntrusiveRefCount,64>::Write   bstpathingfactory.h:67
namespace f4m_14250fad0 {
// BSTPathingFactoryManager_Write: writes an object to a stream: its 32-bit type (the object's virtual at +8) through the stream's
// virtual at +0x20, then the object itself (its virtual at +0x18); for no object only a 0 is written. Always returns
// true. The stream and the object are private stand-ins with their virtuals named by offset.

class SaveStream
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020(uint32_t value);   // writes a 32-bit value
};

class SavedObject
{
public:
    virtual void unknown000();
    virtual uint32_t unknown008();             // the object's type
    virtual void unknown010();
    virtual void unknown018(SaveStream& stream);   // writes the object
};

bool BSTPathingFactoryManager_Write(SaveStream& stream, SavedObject* const& object)
{
    if (object)
    {
        uint32_t type = object->unknown008();
        stream.unknown020(type);
        object->unknown018(stream);
    }
    else
    {
        stream.unknown020(0);
    }
    return true;
}
}   // namespace f4m_14250fad0

// @f4 0x14250fb20
// BSPathingStream::Trait<BSTArray<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount>,BSScrapArrayAllocator> >::Write   bspathingstreamhelper.h:226
namespace f4m_14250fb30 {
// Writes a count followed by each entry's type id and the entry itself
// (a null entry writes a zero id).

struct Saver_FUN_14250fb30;

struct Item_FUN_14250fb30 {
    virtual void Unk00();
    virtual uint32_t GetTypeID();
    virtual void Unk10();
    virtual void Save(Saver_FUN_14250fb30* saver);
};

struct Saver_FUN_14250fb30 {
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void WriteUInt(uint32_t value);
};

struct ItemList_FUN_14250fb30 {
    void* unk00;
    Item_FUN_14250fb30** items;  // +0x08
    uint64_t unk10;
    uint32_t count;              // +0x18
};

bool BSPathingStream_Trait_Write(Saver_FUN_14250fb30* saver, ItemList_FUN_14250fb30* list)
{
    uint32_t count = list->count;
    saver->WriteUInt(count);
    for (uint32_t i = 0; i < count; ++i) {
        Item_FUN_14250fb30** items = list->items;
        if (items[i]) {
            uint32_t id = items[i]->GetTypeID();
            saver->WriteUInt(id);
            items[i]->Save(saver);
        } else {
            saver->WriteUInt(0);
        }
    }
    return true;
}
}   // namespace f4m_14250fb30

// @f4 0x14250fbb0
// BSPathingStream::Trait<BSTSmartPointer<BSPathingDoor,BSTSmartPointerIntrusiveRefCount> >::Write   bspathingstreamhelper.h:196
namespace f4m_14250fbc0 {
struct RecordWriter
{
    virtual ~RecordWriter();
    virtual void BeginRecord();
    virtual void EndRecord();
    virtual void WriteBytes(const void* data, size_t size);
    virtual void WriteType(uint32_t type);
};

struct SerializableRecord
{
    virtual ~SerializableRecord();
    virtual uint32_t Type();
    virtual void Read(RecordWriter* stream);
    virtual void Write(RecordWriter* stream);
};

bool BSPathingStream_Trait_Write_2(RecordWriter* stream, SerializableRecord* const& record)
{
    if (record)
    {
        const uint32_t type = record->Type();
        stream->WriteType(type);
        record->Write(stream);
    }
    else
    {
        stream->WriteType(0);
    }
    return true;
}
}   // namespace f4m_14250fbc0
