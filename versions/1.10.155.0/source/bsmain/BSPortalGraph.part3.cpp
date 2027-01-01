#include "f4_common.h"
#include <string.h>
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include <math.h>
#include "NiPoint3.h"
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include <emmintrin.h>
#include <new>
#include "BSFixedString.h"
#include "NiObject.h"
#include "Setting.h"

// @f4 0x141cbbd70
// BSPortalGraphEntry::~BSPortalGraphEntry   bsportalgraph.cpp:45
namespace f4m_141cbbd80 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    void* m0;
    uint8_t pad8[0x8];
    void* m10;
    void* m18;
    uint8_t pad20[0x8];
    int m28;
    uint8_t pad2c[0x4];
    Object4* m30;
    uint8_t pad38[0x8];
    unsigned char m40;
    uint8_t pad41[0x27];
    unsigned char m68;
    uint8_t pad69[0xd7];
    int m140;
};

struct Object2
{
    Object3* m0;
};

struct Object3
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

struct Object4
{
    virtual void vf0();
    virtual void* vf1();
    int m8;
};

extern int NiRefObject_ms_uiObjects;
extern unsigned char DAT_142c4cc38[];
extern unsigned char DAT_142e2f298[];
void BSTArrayHeapAllocator_Deallocate(void*);
void BSPortalGraphEntry_ClearVisibility(void*);
void BSTArray_dtor(void*);
void BSTScatterTableBase_dtor(void*);
void BSCompoundFrustum_dtor(void*);

void BSPortalGraphEntry_dtor(Object* apArg1)
{
    Object* thisPtr = apArg1;
    void* vt0 = DAT_142e2f298;
    thisPtr->m0 = vt0;
    BSPortalGraphEntry_ClearVisibility(thisPtr);
    Object2* value10 = (Object2*)thisPtr->m18;
    if (value10 != 0)
    {
        Object2* value8 = value10;
        if (thisPtr->m28 != 0)
        {
            uint64_t count = (uint32_t)thisPtr->m28;
            do
            {
                Object3* ptr = value8->m0;
                if (ptr != 0)
                {
                    long refCount = _InterlockedDecrement((long*)&ptr->m8);
                    if (refCount == 0)
                    {
                        ptr->vf1();
                    }
                }
                value8 = (Object2*)((uint8_t*)value8 + 8);
                --count;
            } while (count != 0);
        }
        BSTArrayHeapAllocator_Deallocate(&thisPtr->m18);
        thisPtr->m28 = 0;
    }
    Object4* root = thisPtr->m30;
    if (root != 0)
    {
        thisPtr->m30 = 0;
        long refCount = _InterlockedDecrement((long*)&root->m8);
        if (refCount == 0)
        {
            root->vf1();
        }
    }
    thisPtr->m10 = 0;
    thisPtr->m140 = 0;
    BSCompoundFrustum_dtor(&thisPtr->m68);
    BSTScatterTableBase_dtor(&thisPtr->m40);
    Object4* root2 = thisPtr->m30;
    if (root2 != 0)
    {
        long refCount = _InterlockedDecrement((long*)&root2->m8);
        if (refCount == 0)
        {
            root2->vf1();
        }
    }
    BSTArray_dtor(&thisPtr->m18);
    void* vt1 = DAT_142c4cc38;
    thisPtr->m0 = vt1;
    _InterlockedDecrement((long*)&NiRefObject_ms_uiObjects);
}
}   // namespace f4m_141cbbd80

// @f4 0x141cbbe60
// BSPortalGraphEntry::SetRoomRoot   bsportalgraph.cpp:178
namespace f4m_141cbbe70 {
// A reference-counted object that frees itself.  src: reasoned name
struct RefObject {
    virtual void Unknown00();
    virtual void DeleteThis() = 0;  // vtable +0x8
    volatile long refCount;
};

// An object holding a counted pointer at +0x30.  src: reasoned name
struct Holder {
    char unknown000[0x30];
    RefObject* object;

    void BSPortalGraphEntry_SetRoomRoot(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
void Holder::BSPortalGraphEntry_SetRoomRoot(RefObject* other)
{
    RefObject* old = object;
    if (old != other) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_141cbbe70

// @f4 0x141cbbea0
// BSPortalGraphEntry::ResetRoomAccumList   bsportalgraph.cpp:184
namespace f4m_141cbbeb0 {
inline long AtomicDecrement(volatile long* v) { long count = _InterlockedDecrement(v); return count; }

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();

    volatile long refCount;   // 0x08
};

class BSMultiBoundRoom;

class BSPortalGraphEntry
{
public:
    void ResetRoomAccumList();

    char pad00[0x18];
    NiRefObject** roomData;       // 0x18
    uint32_t roomCapacity;        // 0x20
    uint32_t pad24;
    uint32_t roomCount;           // 0x28
};

// src: PC_PDB_2019 0x141cbbeb0
void BSPortalGraphEntry::ResetRoomAccumList()
{
    NiRefObject** data = roomData;
    if (data)
    {
        uint32_t size = roomCount;
        if (size != 0)
        {
            uint64_t count = size;
            NiRefObject** it = data;
            do
            {
                NiRefObject* room = *it;
                if (room && AtomicDecrement(&room->refCount) == 0)
                    room->DeleteThis();
                ++it;
            } while (--count != 0);
        }
        roomCount = 0;
    }
}
}   // namespace f4m_141cbbeb0

// @f4 0x141cbbf00
// BSPortalGraphEntry::AddRoomToAccumList   bsportalgraph.cpp:161
namespace f4m_141cbbf10 {
extern void* DAT_142c4a948;
extern unsigned int BSTArrayBase_AddUninitialized(void* array, void* functor, unsigned int capacity, unsigned int elemSize);

class BSMultiBoundRoom {
public:
    virtual void vf0() throw();
    virtual void DeleteThis() throw();
    volatile long m_uiRefCount;
};

struct RoomArray {
    void* data;
    unsigned int capacity;
    unsigned int pad;
    unsigned int size;
};

class BSPortalGraphEntry {
    char pad0[0x18];
    RoomArray lMultiBoundRoomAccumList;
public:
    void AddRoomToAccumList(BSMultiBoundRoom* apRoom) throw();
};

static inline void incRef(BSMultiBoundRoom* p) throw()
{
    if (p) _InterlockedIncrement(&p->m_uiRefCount);
}

static inline void decRef(BSMultiBoundRoom* p) throw()
{
    if (p) {
        long count0 = _InterlockedDecrement(&p->m_uiRefCount);
        if (count0 == 0)
            p->DeleteThis();
    }
}

// src: PC_PDB_2019 0x141cbbf10
void BSPortalGraphEntry::AddRoomToAccumList(BSMultiBoundRoom* apRoom) throw()
{
    RoomArray* arr = &lMultiBoundRoomAccumList;
    unsigned int n = arr->size;
    unsigned int found = 0xffffffff;
    unsigned int i = 0;

    if (n != 0) {
        do {
            if (found != 0xffffffff) break;
            BSMultiBoundRoom** p = (BSMultiBoundRoom**)arr->data;
            if (p[i] == apRoom) found = i;
            ++i;
        } while (i < n);
        if (found != 0xffffffff) return;
    }

    incRef(apRoom);

    void* functor[2];
    functor[0] = &DAT_142c4a948;
    functor[1] = arr;
    unsigned int idx = BSTArrayBase_AddUninitialized((char*)arr + 0x10, functor, arr->capacity, 8);
    BSMultiBoundRoom** slot = (BSMultiBoundRoom**)arr->data + idx;
    if (slot) {
        *slot = apRoom;
        incRef(apRoom);
        *slot = apRoom;
    }
    decRef(apRoom);
}
}   // namespace f4m_141cbbf10

// @f4 0x141cbbfc0
// BSPortalGraphEntry::ClearVisibility   bsportalgraph.cpp:149
namespace f4m_141cbbfd0 {
extern "C" unsigned char DAT_146098c08[];
extern "C" long _InterlockedDecrement(volatile long* value);

void BSReadWriteLock_LockForWrite(void* lock);    // BSReadWriteLock::LockForWrite
void BSReadWriteLock_UnlockWrite(void* lock);    // BSReadWriteLock::UnlockWrite
void BSCompoundFrustum_Free(void* frustum); // BSCompoundFrustum::Free

struct BSCompoundFrustum;

// Entry of the visibility scatter table: key, value, then the collision link.
struct VisibilityEntry
{
    const void* pKey;
    BSCompoundFrustum* pValue;
    VisibilityEntry* pNext;
};

struct VisibilityMap
{
    char gap0;
    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    VisibilityEntry* pTerminator;
    char gap18;
    char reserved[7];
    VisibilityEntry* pTable;
};

struct BSMultiBoundRoom
{
    void** pVtable;
    volatile long m_uiRefCount;
};

struct RoomPointer
{
    BSMultiBoundRoom* m_pObject;
};

struct BSPortalGraphEntry
{
    char base[0x30];
    RoomPointer spMultiBoundRoomRoot;
    char gap38[0x04];
    VisibilityMap kVisibilityMap;
};

// BSPortalGraphEntry::ClearVisibility  // src: PDB 1.10.155
void BSPortalGraphEntry_ClearVisibility(BSPortalGraphEntry* entry)
{
    int count;
    BSMultiBoundRoom* room;
    VisibilityEntry** p_pNext;
    VisibilityEntry* pTable = nullptr;
    int uiSize;

    BSReadWriteLock_LockForWrite(DAT_146098c08);

    pTable = entry->kVisibilityMap.pTable;
    if (pTable != nullptr)
    {
        uiSize = entry->kVisibilityMap.uiSize;
        if (uiSize != 0)
        {
            p_pNext = &pTable->pNext;
            do
            {
                --uiSize;
                if (*p_pNext != nullptr)
                {
                    BSCompoundFrustum_Free(*(BSCompoundFrustum**)(p_pNext - 1));
                    *p_pNext = nullptr;
                }
                p_pNext += 3;
            } while (uiSize != 0);
        }
    }
    else
    {
        entry->kVisibilityMap.uiSize = 0;
    }

    count = entry->kVisibilityMap.uiSize;
    entry->kVisibilityMap.uiFree = count;
    entry->kVisibilityMap.uiLastFree = count;
    BSReadWriteLock_UnlockWrite(DAT_146098c08);

    room = entry->spMultiBoundRoomRoot.m_pObject;
    if (room != nullptr)
    {
        entry->spMultiBoundRoomRoot.m_pObject = nullptr;
        long remaining = _InterlockedDecrement(&room->m_uiRefCount);
        if (remaining == 0)
        {
            void** vtable = (void**)room->pVtable;
            ((void(__fastcall*)(BSMultiBoundRoom*))vtable[1])(room);
        }
    }
}
}   // namespace f4m_141cbbfd0

// @f4 0x141cbc070
// BSPortalGraphEntry::SetPortalGraph   bsportalgraph.cpp:170
namespace f4m_141cbc080 {
class DispatchInterface141cbc080_21 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

void BSPortalGraphEntry_SetPortalGraph(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg2;
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (value2 == 0) {
        return;
    }
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
    const uint32_t atomicValue4 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>(value2 + 0x8)->fetch_sub(1) - 1);
    if (atomicValue4 != 0) {
        return;
    }
    reinterpret_cast<DispatchInterface141cbc080_21*>(value2)->Invoke();
    return;
}
}   // namespace f4m_141cbc080

// @f4 0x141cbc1e0
// BSPortalGraphEntry::AddVisibilityToMap   bsportalgraph.cpp:98
namespace f4m_141cbc1f0 {
struct BSCompoundFrustum;

struct Map
{
    uint8_t pad0[0x20];
    void* entries;
};

void BSCRC32_GenerateCRC(void*, uint64_t, int);
void BSReadWriteLock_LockForWrite(void*);
__declspec(noalias) void BSReadWriteLock_UnlockWrite(void* __restrict);
unsigned char BSTScatterTableKernel_SetAt(void*, void*, int, void*, void*, void*);
void BSTScatterTableBase_Rehash(void*);
extern void* DAT_146098c08;

class BSPortalGraphEntry
{
public:
    void AddVisibilityToMap(void* apSpace, BSCompoundFrustum* apCompoundFrustum);
};

void BSPortalGraphEntry::AddVisibilityToMap(void* apSpace, BSCompoundFrustum* apCompoundFrustum)
{
    {
        uint32_t crc;
        uint8_t scratch;
    uint64_t space = (uint64_t)(uintptr_t)apSpace;
    BSReadWriteLock_LockForWrite(&DAT_146098c08);
    Map* map = (Map*)((uint8_t*)this + 0x40);
    BSCRC32_GenerateCRC(&crc, space, 0);
    uint32_t hash = crc;
    void* entries = map->entries;
    if (!BSTScatterTableKernel_SetAt(map, entries, hash, &apSpace, &apCompoundFrustum, &scratch))
    {
        do
        {
            BSTScatterTableBase_Rehash(map);
        } while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, &apSpace, &apCompoundFrustum, &scratch));
    }
    }
    return BSReadWriteLock_UnlockWrite(&DAT_146098c08);
}
}   // namespace f4m_141cbc1f0

// @f4 0x141cbc2a0
// BSPortalGraphEntry::GetVisibilityFromMap   bsportalgraph.cpp:109
namespace f4m_141cbc2b0 {
struct Object;

void BSCRC32_GenerateCRC(unsigned int*, unsigned __int64, unsigned int);

struct HashEntry0
{
	unsigned __int64 key;
	unsigned __int64 value;
	HashEntry0* next;
};

struct HashTable0
{
	char pad00[0xc];
	unsigned int capacity;
	char pad10[0x8];
	HashEntry0* sentinel;
	char pad20[0x8];
	HashEntry0* entries;
};

struct HashIter0
{
	HashEntry0* entry;
	bool operator!=(const HashIter0& aOther) const { return entry != aOther.entry; }
	HashEntry0* operator->() const { return entry; }
};

inline HashIter0 Find(HashTable0& aTable, const unsigned __int64& arKey)
{
	unsigned int hash;
	BSCRC32_GenerateCRC(&hash, arKey, 0);
	HashEntry0* result = 0;
	if (aTable.entries)
	{
		HashEntry0* entry = &aTable.entries[hash & (aTable.capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == arKey)
				{
					result = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != aTable.sentinel);
		}
	}
	HashIter0 it = { result };
	return it;
}

inline bool Get(HashTable0& aTable, const unsigned __int64& arKey, unsigned __int64& arValue)
{
	HashIter0 it = Find(aTable, arKey);
	HashIter0 end = { 0 };
	const bool found = it != end;
	if (found)
		arValue = it->value;
	return found;
}

#pragma pack(push, 1)
struct Object
{
	char pad00[0x38];
	HashTable0 k38;
};
#pragma pack(pop)

extern char DAT_146098c08[];
void BSReadWriteLock_LockForRead(void*);
void BSReadWriteLock_UnlockRead(void*);

unsigned __int64 BSPortalGraphEntry_GetVisibilityFromMap(Object* apThis, unsigned __int64 auiArg1)
{
	BSReadWriteLock_LockForRead(DAT_146098c08);
	unsigned __int64 hv0;
	hv0 = 0;
	Get(apThis->k38, auiArg1, hv0);
	BSReadWriteLock_UnlockRead(DAT_146098c08);
	return hv0;
}
}   // namespace f4m_141cbc2b0

// @f4 0x141cbc350
// BSPortalGraphEntry::RemoveVisibilityFromMap   bsportalgraph.cpp:122
namespace f4m_141cbc360 {
struct BSReadWriteLock {
    void BSReadWriteLock_LockForWrite() throw();     // LockForWrite
    void UnlockWrite() throw();

    uint32_t writerThread;
    volatile uint32_t lockCount;
};
extern BSReadWriteLock DAT_146098c08;

struct Value_141cbc360;
void BSCompoundFrustum_Free(Value_141cbc360* value) throw();
void BSCRC32_GenerateCRC(uint32_t* hash, const void* key, uint32_t seed) throw();

struct Entry_141cbc360 {
    const void* key;            // 0x00
    Value_141cbc360* value;     // 0x08
    Entry_141cbc360* next;      // 0x10
};

struct Table_141cbc360 {
    uint8_t pad00[0x44];
    uint32_t capacity;          // 0x44
    uint32_t free;              // 0x48
    uint32_t pad4c;
    Entry_141cbc360* sentinel;  // 0x50
    uint8_t pad58[8];
    Entry_141cbc360* entries;   // 0x60

    void BSPortalGraphEntry_RemoveVisibilityFromMap(const void* key) throw();
};

void Table_141cbc360::BSPortalGraphEntry_RemoveVisibilityFromMap(const void* key) throw()
{
    Value_141cbc360* removed = 0;
    DAT_146098c08.BSReadWriteLock_LockForWrite();
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    if (entries) {
        Entry_141cbc360* entry = &entries[(capacity - 1) & hash];
        if (entry->next) {
            Entry_141cbc360* previous = 0;
            do {
                if (entry->key == key) {
                    Entry_141cbc360* following = entry->next;
                    removed = entry->value;
                    if (following == sentinel) {
                        if (previous)
                            previous->next = sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), following, sizeof(*following));
                        following->next = 0;
                    }
                    ++free;
                    break;
                }
                previous = entry;
                entry = entry->next;
            } while (entry != sentinel);
        }
    }
    DAT_146098c08.UnlockWrite();
    if (removed)
        BSCompoundFrustum_Free(removed);
}
}   // namespace f4m_141cbc360

// @f4 0x141cbc5a0
// BSPortalGraph::~BSPortalGraph   bsportalgraph.cpp:201
namespace f4m_141cbc5b0 {
// Count of live reference-counted objects.
extern long NiRefObject_ms_uiObjects;

// src: RTTI (NiRefObject): a reference-counted object; DeleteThis is its second virtual function.
class NiRefObject
{
public:
	virtual ~NiRefObject() { _InterlockedDecrement(&NiRefObject_ms_uiObjects); }
	virtual void DeleteThis();

	uint32_t DecRefCount()
	{
		uint32_t count = _InterlockedDecrement(&refCount);
		if (count == 0) {
			DeleteThis();
		}
		return count;
	}

	long refCount;
};

inline void ReleaseRef(NiRefObject* obj)
{
	if (obj) {
		obj->DecRefCount();
	}
}

struct PortalListNode
{
	PortalListNode* next;
	void* unk08;
	void* item;
};

struct PortalNodePool
{
	void BSPointerAllocator_Deallocate(PortalListNode* node);

	uint32_t count;
};

struct PortalList
{
	void Clear()
	{
		PortalListNode* node = head;
		while (node) {
			PortalListNode* current = node;
			node = node->next;
			current->item = 0;
			pool.BSPointerAllocator_Deallocate(current);
		}
		pool.count = 0;
		head = 0;
		tail = 0;
	}

	~PortalList() { Clear(); }

	PortalListNode* head;
	PortalListNode* tail;
	PortalNodePool pool;
};

struct RefArray : BSTArrayHeapAllocator, BSTArrayBase
{
	void Clear()
	{
		if (data) {
			NiRefObject** items = (NiRefObject**)data;
			uint32_t count = size;
			for (uint32_t i = 0; i < count; ++i) {
				ReleaseRef(items[i]);
			}
			Deallocate();
			size = 0;
		}
	}
};

void BSTArray_dtor_2(void* obj);
void BSTArray_dtor_3(void* obj);
void BSTArray_dtor(void* obj);

// src: RTTI (BSPortalGraph)
class BSPortalGraph : public NiRefObject
{
public:
	virtual ~BSPortalGraph() throw();

	PortalList list10;
	PortalList list28;
	RefArray array40;
	RefArray array58;
	NiRefObject* ref70;
	RefArray array78;
	RefArray array90;
	RefArray arrayA8;
	uint32_t unkC0;
};

BSPortalGraph::~BSPortalGraph() throw()
{
	list28.Clear();
	array40.Clear();
	list10.Clear();
	array58.Clear();
	NiRefObject* ref = ref70;
	if (ref) {
		ref70 = 0;
		ReleaseRef(ref);
	}
	unkC0 = 0;
	BSTArray_dtor_2(&arrayA8);
	BSTArray_dtor_3(&array90);
	BSTArray_dtor_3(&array78);
	ReleaseRef(ref70);
	BSTArray_dtor_3(&array58);
	BSTArray_dtor(&array40);
}
}   // namespace f4m_141cbc5b0

// @f4 0x141cbc7b0
// BSPortalGraph::AddOccluder   bsportalgraph.cpp:219
namespace f4m_141cbc7c0 {
extern "C" void* BSPointerAllocator_Allocate(void* self);

struct Node_141cbc7c0 {
    Node_141cbc7c0* next;
    Node_141cbc7c0* prev;
    void* key;
};

struct List_141cbc7c0 {
    uint8_t unk00[0x10];
    Node_141cbc7c0* head;
    Node_141cbc7c0* tail;
    uint32_t count;
};

extern "C" void BSPortalGraph_AddOccluder(List_141cbc7c0* self, void* key)
{
    if (key == nullptr) {
        return;
    }
    Node_141cbc7c0* node = self->head;
    if (node != nullptr) {
        do {
            void** keyPtr = &node->key;
            Node_141cbc7c0* cur = node;
            node = node->next;
            if (key == *keyPtr) {
                if (cur != nullptr) {
                    return;
                }
                break;
            }
        } while (node != nullptr);
    }
    Node_141cbc7c0* newNode = static_cast<Node_141cbc7c0*>(BSPointerAllocator_Allocate(&self->count));
    newNode->key = key;
    newNode->next = nullptr;
    newNode->prev = self->tail;
    Node_141cbc7c0* tail = self->tail;
    if (tail != nullptr) {
        tail->next = newNode;
    } else {
        self->head = newNode;
    }
    ++self->count;
    self->tail = newNode;
}
}   // namespace f4m_141cbc7c0

// @f4 0x141cbc840
// BSPortalGraph::RemoveOccluder   bsportalgraph.cpp:234
namespace f4m_141cbc850 {
// An entry of the list; the next link is first and the key trails at +0x10.
// src: reasoned name
struct Node
{
    Node*   next;      // +0x00
    uint8_t pad008[8];
    void*   key;       // +0x10
};

// The object owning the list head at +0x10.  src: reasoned name
struct Object
{
    uint8_t pad000[0x10];
    Node*   head;      // +0x10
};

extern "C" void NiTPointerListBase_RemovePos(Node** head, Node** node);

// Finds the entry whose key matches.  src: reasoned name
inline Node* Find(Node** link, void* key)
{
    Node* node = *link;
    while (node != NULL)
    {
        void*& nodeKey = node->key;
        Node* cur = node;
        node = node->next;
        if (key == nodeKey)
            return cur;
    }
    return NULL;
}

// Finds the entry whose key matches and removes it.  src: reasoned name
void BSPortalGraph_RemoveOccluder(Object* self, void* key)
{
    if (key != NULL)
    {
        Node* found = Find(&self->head, key);
        if (found != NULL)
            NiTPointerListBase_RemovePos(&self->head, &found);
    }
}
}   // namespace f4m_141cbc850

// @f4 0x141cbc8a0
// BSPortalGraph::AddRoom   bsportalgraph.cpp:248
namespace f4m_141cbc8b0 {
struct Sub
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0x40];
    Sub sub;
};

void BSTArray_Add(Sub* sub, void* value);

void BSPortalGraph_AddRoom(Object* object, void* value)
{
    if (value == nullptr)
        return;
    uint32_t count = object->sub.count;
    Sub* sub = &object->sub;
    int found = -1;
    uint32_t index = 0;
    if (count != 0)
    {
        uint64_t offset = 0;
        do
        {
            if (found != -1)
                break;
            void** entries = sub->entries;
            if (entries[offset] == value)
                found = index;
            ++index;
            ++offset;
        } while (index < count);
    }
    if (found != -1)
        return;
    BSTArray_Add(sub, value);
}
}   // namespace f4m_141cbc8b0

// @f4 0x141cbc900
// BSPortalGraph::RemoveRoom   bsportalgraph.cpp:263
namespace f4m_141cbc910 {
struct ListenerArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

void BSTArray_RemoveFast(ListenerArray* array, uint32_t index, uint32_t count);

struct ListenerOwner {
    uint8_t unk00[0x40];
    ListenerArray listeners;
};

// Removes listener from the owner's list when it is there.
void BSPortalGraph_RemoveRoom(ListenerOwner* owner, void* listener) {
    ListenerArray& listeners = owner->listeners;
    uint32_t index = 0xffffffff;
    uint32_t size = listeners.base.size;
    for (uint32_t i = 0; i < size && index == 0xffffffff; ++i) {
        if (static_cast<void**>(listeners.heap.data)[i] == listener) {
            index = i;
        }
    }
    if (listener && index != 0xffffffff) {
        BSTArray_RemoveFast(&listeners, index, 1);
    }
}
}   // namespace f4m_141cbc910

// @f4 0x141cbc960
// BSPortalGraph::AddPortal   bsportalgraph.cpp:278
namespace f4m_141cbc970 {
uint64_t BSPointerAllocator_Allocate(uint64_t);

void BSPortalGraph_AddPortal(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult301 = BSPointerAllocator_Allocate((arg1 + 0x38));
        *reinterpret_cast<uint64_t*>(callResult301 + 0x10) = arg2;
        *reinterpret_cast<uint64_t*>(callResult301) = 0;
        const uint64_t value461 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        *reinterpret_cast<uint64_t*>(callResult301 + 0x8) = value461;
        const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
        if (!(value541 == 0)) {
            *reinterpret_cast<uint64_t*>(value541) = callResult301;
        } else {
            *reinterpret_cast<uint64_t*>(arg1 + 0x28) = callResult301;
        }
        *reinterpret_cast<uint32_t*>(arg1 + 0x38) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x38) + 1);
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = callResult301;
    }
}
}   // namespace f4m_141cbc970

// @f4 0x141cbc9d0
// BSPortalGraph::RemovePortal   bsportalgraph.cpp:292
namespace f4m_141cbc9e0 {
// src: PC_PDB_2019 0x141cbc9e0
class BSPortal;

struct BSPortalListNode {
    BSPortalListNode* m_pkNext;
    BSPortalListNode* m_pkPrev;
    BSPortal* m_element;
};

typedef BSPortalListNode* NiTListIterator;

struct BSPortalPtrList {
    BSPortalListNode* m_pkHead;

    NiTListIterator GetHeadPos() const { return m_pkHead; }

    BSPortal* const& GetNext(NiTListIterator& kPos) const
    {
        BSPortal* const& element = kPos->m_element;
        kPos = kPos->m_pkNext;
        return element;
    }

    NiTListIterator FindPos(BSPortal* const& element) const
    {
        NiTListIterator kPos = GetHeadPos();
        while (kPos) {
            NiTListIterator kPrev = kPos;
            if (element == GetNext(kPos))
                return kPrev;
        }
        return 0;
    }
};

class BSPortalGraph {
public:
    void* vtbl;
    unsigned int m_uiRefCount;
    BSPortalPtrList lOccluderList;  // at +0x10
    void* lOccluderTail;
    unsigned int lOccluderCount;
    BSPortalPtrList lPortalList;  // at +0x28

    void RemovePortal(BSPortal* apPortal);
};

// NiTPointerListBase<NiTPointerAllocator<unsigned __int64>,BSPortal * __ptr64>::RemovePos
void NiTPointerListBase_RemovePos_2(BSPortalPtrList* list, NiTListIterator* pos);

void BSPortalGraph::RemovePortal(BSPortal* apPortal)
{
    if (apPortal) {
        NiTListIterator kPos = lPortalList.FindPos(apPortal);
        if (kPos)
            NiTPointerListBase_RemovePos_2(&lPortalList, &kPos);
    }
}
}   // namespace f4m_141cbc9e0

// @f4 0x141cbca30
// BSPortalGraph::AttachAlwaysRenderChild   bsportalgraph.cpp:303
namespace f4m_141cbca40 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);
extern "C" volatile long DAT_146098c00;

class NiAVObject;

template <class T> class NiPointer {
public:
    operator T*() const { return object; }

private:
    T* object;
};

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase {
public:
    template <class U> unsigned int Add(U value);
    void RemoveFast(unsigned int index, unsigned int count);

    template <class U> unsigned int Find(const U& value) const
    {
        unsigned int result = UINT32_MAX;
        for (unsigned int index = 0; index < size && result == UINT32_MAX; ++index) {
            if (static_cast<const T*>(data)[index] == value)
                result = index;
        }
        return result;
    }
};

class BSPortalGraph : public NiRefObject {
public:
    void AttachAlwaysRenderChild(NiAVObject* child);

private:
    unsigned char visibilityLists[0x78 - sizeof(NiRefObject)];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> alwaysRenderChildren;
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> queuedRemovals;
};

// src: PC_PDB_2019 0x141cbca40
void BSPortalGraph::AttachAlwaysRenderChild(NiAVObject* child)
{
    if (child) {
        unsigned int spins = 0;
        while (_InterlockedCompareExchange(&DAT_146098c00, 1, 0) != 0) {
            if (spins < 10000) {
                ++spins;
                Sleep(0);
            } else {
                Sleep(1);
            }
        }
        _mm_mfence();

        if (alwaysRenderChildren.Find(child) == UINT32_MAX) {
            alwaysRenderChildren.Add(child);
            const unsigned int removalIndex = queuedRemovals.Find(child);
            if (removalIndex != UINT32_MAX)
                queuedRemovals.RemoveFast(removalIndex, 1);
        }

        _mm_mfence();
        _InterlockedExchange(&DAT_146098c00, 0);
    }
}
}   // namespace f4m_141cbca40

// @f4 0x141cbcb50
// BSPortalGraph::DetachAlwaysRenderChild   bsportalgraph.cpp:325
namespace f4m_141cbcb60 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

// DAT_146098c00: spin lock serializing the always-render queues.  src: reasoned
extern "C" unsigned DAT_146098c00;

// NiAVObject: only the refcount member is needed here.  src: PDB 1.10.155
struct NiAVObject
{
    void* vftable;                  // +0x00  NiRefObject vftable
    unsigned int m_uiRefCount;      // +0x08  NiRefObject::m_uiRefCount
};

// NiPointer<T>: intrusive smart pointer; construction attaches the object.  src: PDB 1.10.155
template <class T>
struct NiPointer
{
    T* m_pObject;

    NiPointer(T* pObject)
    {
        m_pObject = pObject;
        if (m_pObject != nullptr)
            _InterlockedIncrement(reinterpret_cast<long*>(&m_pObject->m_uiRefCount));
    }

    operator T*() const
    {
        return m_pObject;
    }
};

// BSTArray<T,Allocator>: the heap block, its size in bytes and the element count.
template <class T, class Allocator>
class BSTArray
{
public:
    T* pBuffer;          // +0x00  BSTArrayHeapAllocator::data
    uint32_t iAllocSize; // +0x08  BSTArrayHeapAllocator::capacity
    uint32_t pad;        // +0x0c
    BSTArrayBase base;   // +0x10
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>  // src: PDB 1.10.155
struct HeapAllocatorFunctor
{
    const void* vftable;
    void* allocator;
};

// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>::`vftable'  // src: PDB 1.10.155
extern const unsigned char DAT_142c4a948[];

// BSTArray<NiPointer<NiAVObject>,BSTArrayHeapAllocator>::RemoveFast  // src: PDB 1.10.155
extern "C" void BSTArray_RemoveFast_2(BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>* pArray,
                              unsigned int aiIndex, unsigned int aiHowMany);

// BSPortalGraph  src: PDB 1.10.155
struct BSPortalGraph
{
    char pad_0000[0x78];
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kAttachAlwaysRenderQueue;  // +0x78
    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator> kDetachAlwaysRenderQueue;  // +0x90
};

// BSPortalGraph::DetachAlwaysRenderChild  // src: PDB 1.10.155
void BSPortalGraph_DetachAlwaysRenderChild(BSPortalGraph* pGraph, NiAVObject* pkChild)
{
    unsigned int spinCount = 0;
    while (_InterlockedCompareExchange(reinterpret_cast<long*>(&DAT_146098c00), 1, 0) != 0)
    {
        if (spinCount < 0x2710)
        {
            ++spinCount;
            Sleep(0);
        }
        else
        {
            Sleep(1);
        }
    }
    _mm_mfence();

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& detachQueue = pGraph->kDetachAlwaysRenderQueue;
    uint32_t allocSize = detachQueue.iAllocSize;

    HeapAllocatorFunctor arFunctor;
    arFunctor.vftable = DAT_142c4a948;
    arFunctor.allocator = &detachQueue;

    uint32_t index = detachQueue.base.AddUninitialized(
        reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(arFunctor), allocSize,
        sizeof(NiPointer<NiAVObject>));

    if (index != 0xFFFFFFFFu)
    {
        NiPointer<NiAVObject>* element = &detachQueue.pBuffer[index];
        if (element != nullptr)
            new (element) NiPointer<NiAVObject>(pkChild);
    }

    BSTArray<NiPointer<NiAVObject>, BSTArrayHeapAllocator>& attachQueue = pGraph->kAttachAlwaysRenderQueue;
    unsigned int foundIndex = 0xFFFFFFFFu;
    for (uint32_t i = 0; i < attachQueue.base.size && foundIndex == 0xFFFFFFFFu; ++i)
    {
        if (attachQueue.pBuffer[i] == pkChild)
            foundIndex = i;
    }
    if (foundIndex != 0xFFFFFFFFu)
        BSTArray_RemoveFast_2(&attachQueue, foundIndex, 1);

    _mm_mfence();
    _InterlockedExchange(reinterpret_cast<long*>(&DAT_146098c00), 0);
}
}   // namespace f4m_141cbcb60

// @f4 0x141cbcc70
// BSPortalGraph::RemoveAllAlwaysRenderChildren   bsportalgraph.cpp:338
namespace f4m_141cbcc80 {
// A reference-counted scene object: vtable, then the count.
struct RefObject_141cbcc80 {
    void** vtable;
    long refCount;
};

typedef void (*DeleteThis_141cbcc80)(RefObject_141cbcc80*);
typedef void (*DetachCall_141cbcc80)(RefObject_141cbcc80*, void*);

// Drops one reference and deletes the object when it was the last.
inline void DecRef_141cbcc80(RefObject_141cbcc80* object)
{
    if (_InterlockedDecrement(&object->refCount) == 0)
        ((DeleteThis_141cbcc80)object->vtable[1])(object);
}

// An array of counted references: heap block, then the element count.
struct RefArray_141cbcc80 : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear()
    {
        if (data) {
            RefObject_141cbcc80** items = static_cast<RefObject_141cbcc80**>(data);
            uint32_t count = size;
            for (uint32_t i = 0; i < count; ++i) {
                RefObject_141cbcc80* child = items[i];
                if (child) {
                    long left = _InterlockedDecrement(&child->refCount);
                    if (left == 0)
                        ((DeleteThis_141cbcc80)child->vtable[1])(child);
                }
            }
            Deallocate();
            size = 0;
        }
    }
};

// src: RTTI
class BSPortalGraph {
public:
    uint8_t pad00[0x58];
    RefArray_141cbcc80 m_kAlwaysRenderChildren;

    void RemoveAllAlwaysRenderChildren();
};

// src: PC_PDB_2019 0x141cbcc80
void BSPortalGraph::RemoveAllAlwaysRenderChildren()
{
    for (uint32_t i = 0; i < m_kAlwaysRenderChildren.size; ++i) {
        RefObject_141cbcc80* child = static_cast<RefObject_141cbcc80**>(m_kAlwaysRenderChildren.data)[i];
        if (child) {
            _InterlockedIncrement(&child->refCount);
            ((DetachCall_141cbcc80)child->vtable[45])(child, 0);
            DecRef_141cbcc80(child);
        }
    }
    m_kAlwaysRenderChildren.Clear();
}
}   // namespace f4m_141cbcc80

// @f4 0x141cbcd20
// BSPortalGraph::GetAlwaysRenderAt   bsportalgraph.cpp:352
namespace f4m_141cbcd30 {
struct ChildObject;

struct ChildTable
{
    uint8_t unknown00[0x58];
    ChildObject** children;  // 0x58

    ChildObject* BSPortalGraph_GetAlwaysRenderAt(uint32_t index);
};

// Returns the child at index.
ChildObject* ChildTable::BSPortalGraph_GetAlwaysRenderAt(uint32_t index)
{
    return children[index];
}
}   // namespace f4m_141cbcd30

// @f4 0x141cbcd40
// BSPortalGraph::GetAlwaysRenderArrayCount   bsportalgraph.cpp:357
namespace f4m_141cbcd50 {
struct UnknownRecord
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
    int unk40;
    int unk44;
    int unk48;
    int unk4c;
    int unk50;
    int unk54;
    int unk58;
    int unk5c;
    int unk60;
    int unk64;
    int unk68;
};
int BSPortalGraph_GetAlwaysRenderArrayCount(const UnknownRecord* record)
{
    return record->unk68;
}
}   // namespace f4m_141cbcd50

// @f4 0x141cbcd50
// BSPortalGraph::GetAlwaysRenderObjectByName   bsportalgraph.cpp:363
namespace f4m_141cbcd60 {
// src: PC_PDB_2019 0x141cbcd60

class NiAVObject;
class NiNode;
class BSOcclusionShape;
class BSPortal;
class BSMultiBoundRoom;

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* m_pObject;
};

template <class T>
class NiTPointerList
{
public:
    void* m_pkFirst;
    void* m_pkLast;
    uint32_t m_uiSize;
};

template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    T& operator[](uint32_t index) { return static_cast<T*>(data)[index]; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(data)[index]; }
    T* GetData() const { return static_cast<T*>(data); }
};

class NiRefObject
{
public:
    void* m_pkMeta;
    uint32_t m_uiRefCount;
    uint32_t m_uiFlags;
};

class BSPortalGraph : public NiRefObject
{
public:
    NiAVObject* GetAlwaysRenderObjectByName(BSFixedString const& aName);

    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<BSPortal*> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom> > lMultiBoundRoomList;
    BSTArray<NiPointer<NiAVObject> > m_kAlwaysRenderChildren;
    NiPointer<NiNode> spPortalNodeRoot;
    BSTArray<NiPointer<NiAVObject> > kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject> > kDetachAlwaysRenderQueue;
    BSTArray<NiPointer<NiNode> > kUnboundNodes;
    uint32_t uiWorldID;
};

class BSUtilities
{
public:
    static NiAVObject* GetObjectByName(NiAVObject* apObject, BSFixedString const& arName, bool abFirst, bool abRecurse);
};

NiAVObject* BSPortalGraph::GetAlwaysRenderObjectByName(BSFixedString const& aName)
{
    NiAVObject* pObject = 0;
    uint32_t i = 0;
    while (i < m_kAlwaysRenderChildren.size) {
        pObject = BSUtilities::GetObjectByName(m_kAlwaysRenderChildren[i], aName, true, true);
        i++;
        if (!pObject)
            continue;
        return pObject;
    }
    return pObject;
}
}   // namespace f4m_141cbcd60

// @f4 0x141cbcdb0
// BSPortalGraph::AttachQAlwaysRenderChild   bsportalgraph.cpp:377
namespace f4m_141cbcdc0 {
// src: PC_PDB_2019 0x141cbcdc0
extern "C" void BSPortalGraph_AttachSafeQAlwaysRenderChild(void* self, void* child);
extern "C" volatile long DAT_146098c00;
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
struct Graph { void* vtable; };
void BSPortalGraph_AttachQAlwaysRenderChild(Graph* self, void* child)
{
    uint32_t spins = 0;
    while (_InterlockedCompareExchange(&DAT_146098c00, 1, 0) != 0) {
        if (spins < 10000) { ++spins; Sleep(0); } else { Sleep(1); }
    }
    _mm_mfence();
    BSPortalGraph_AttachSafeQAlwaysRenderChild(self, child);
    _mm_mfence();
    _InterlockedExchange(&DAT_146098c00, 0);
}
}   // namespace f4m_141cbcdc0

// @f4 0x141cbce50
// BSPortalGraph::DetachQAlwaysRenderChild   bsportalgraph.cpp:383
namespace f4m_141cbce60 {
extern "C" void BSPortalGraph_DetachSafeQAlwaysRenderChild(void* a, void* b);
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long ms);
extern "C" volatile long DAT_146098c00;

extern "C" void BSPortalGraph_DetachQAlwaysRenderChild(void* a, void* b)
{
    unsigned int spin = 0;
    while (_InterlockedCompareExchange(&DAT_146098c00, 1, 0) != 0) {
        if (spin < 0x2710U) {
            ++spin;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
    _mm_mfence();
    BSPortalGraph_DetachSafeQAlwaysRenderChild(a, b);
    _mm_mfence();
    _InterlockedExchange(&DAT_146098c00, 0);
}
}   // namespace f4m_141cbce60

// @f4 0x141cbd070
// BSPortalGraph::ProcessQueuedRemovals   bsportalgraph.cpp:490
namespace f4m_141cbd080 {
// src: PC_PDB_2019 0x141cbd080

class NiRefObject
{
public:
    virtual ~NiRefObject();
    virtual void DeleteThis();
    volatile long lRefCount;   // +08
};

class NiAVObject : public NiRefObject
{
};

template <class T>
class NiPointer
{
public:
    ~NiPointer()
    {
        T* p = pObject;
        if (p)
        {
            const long lCount = _InterlockedDecrement(&p->lRefCount);
            if (lCount == 0)
                p->DeleteThis();
        }
    }
    operator T*() const { return pObject; }
    T* pObject;
};

template <class T>
struct BSTArrayIterator
{
    BSTArrayIterator(T* apItem) : pItem(apItem) {}
    bool operator!=(const BSTArrayIterator& arOther) const { return pItem != arOther.pItem; }
    BSTArrayIterator& operator++() { ++pItem; return *this; }
    T& operator*() const { return *pItem; }
    T* pItem;
};


template <class T>
class PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    typedef BSTArrayIterator<T> iterator;
    iterator begin() { return iterator(!size ? 0 : static_cast<T*>(data)); }
    iterator end() { return iterator(!size ? 0 : static_cast<T*>(data) + size); }

    __forceinline void clear()
    {
        T* pItems = static_cast<T*>(data);
        if (pItems)
        {
            const unsigned int uiSize = size;
            if (uiSize)
            {
                unsigned __int64 uiCount = uiSize;
                do
                {
                    pItems->~T();
                    ++pItems;
                } while (--uiCount);
            }
            size = 0;
        }
    }
};

class BSPortalGraph : public NiRefObject
{
public:
    void ProcessQueuedRemovals();
private:
    
    void DetachSafeQAlwaysRenderChild(NiAVObject* apChild);
public:
    typedef PointerArray<NiPointer<NiAVObject> > ObjectArray;

    char pad10[0x90 - 0x10];
    ObjectArray kDetachAlwaysRenderQueue;   // +0x90
};

void BSPortalGraph::ProcessQueuedRemovals()
{
    for (ObjectArray::iterator it = kDetachAlwaysRenderQueue.begin(), itEnd = kDetachAlwaysRenderQueue.end(); it != itEnd; ++it)
    {
        auto DetachChild = [&]()
        {
            if (*it != nullptr)
                DetachSafeQAlwaysRenderChild(*it);
        };
        DetachChild();
    }
    kDetachAlwaysRenderQueue.clear();
}
}   // namespace f4m_141cbd080

// @f4 0x141cbd130
// BSPortalGraph::AddUnboundNode   bsportalgraph.cpp:507
namespace f4m_141cbd140 {
struct Resource
{
    const void* dispatch;
    long references;
};

struct ResourceArray
{
    Resource** entries;
    uint32_t capacity;
    uint32_t allocatorState;
    uint32_t count;
};

struct ResourceCollection
{
    uint8_t collectionState[0xa8];
    ResourceArray resources;
};

extern const char DAT_142c4a948;

struct ArrayAllocatorBinding
{
    const void* dispatch;
    ResourceArray* array;

    explicit ArrayAllocatorBinding(ResourceArray* storage) : dispatch(&DAT_142c4a948), array(storage) {}
};

uint32_t BSTArrayBase_AddUninitialized(uint32_t* count, ArrayAllocatorBinding* allocator, uint32_t capacity, uint32_t entrySize);

struct ResourcePtr
{
    Resource* resource;

    explicit ResourcePtr(Resource* value) throw() : resource(value)
    {
        _InterlockedIncrement(&value->references);
    }
};

void BSPortalGraph_AddUnboundNode(ResourceCollection* collection, Resource* resource)
{
    if (resource)
    {
        ResourceArray& resources = collection->resources;
        ArrayAllocatorBinding allocator(&resources);
        const uint32_t index = BSTArrayBase_AddUninitialized(&resources.count, &allocator, resources.capacity, sizeof(ResourcePtr));
        if (index != uint32_t(-1))
            new (resources.entries + index) ResourcePtr(resource);
    }
}
}   // namespace f4m_141cbd140

// @f4 0x141cbd1a0
// BSPortalGraph::RemoveUnboundNode   bsportalgraph.cpp:518
namespace f4m_141cbd1b0 {
struct EntryArray
{
    void** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0xa8];
    EntryArray items;
};

void BSTArray_RemoveFast_3(EntryArray* array, int index, int flag);

void BSPortalGraph_RemoveUnboundNode(Object* object, void* value)
{
    EntryArray* array = &object->items;
    int index = -1;
    uint32_t count = array->count;
    for (uint32_t i = 0; i < count && index == -1; ++i)
    {
        if (array->entries[i] == value)
            index = (int)i;
    }
    if (index != -1)
        BSTArray_RemoveFast_3(array, index, 1);
}
}   // namespace f4m_141cbd1b0

// @f4 0x141cbd200
// BSPortalGraph::IsCompatibleEntry   bsportalgraph.cpp:532
namespace f4m_141cbd210 {
struct Item_141cbd210 {
    char unk00[0xc0];
    int stamp;  // c0
};

struct Ref_141cbd210 {
    char unk000[0x10];
    Item_141cbd210* item;  // 10
    char unk018[0x128];
    int stamp;             // 140
};

// src: reasoned; true when the reference still points at the item with the same stamp. Name unknown.
bool BSPortalGraph_IsCompatibleEntry(const Item_141cbd210* item, const Ref_141cbd210* ref)
{
    return item == ref->item && item->stamp == ref->stamp;
}
}   // namespace f4m_141cbd210

// @f4 0x141cbd220
// BSPortalGraph::AttachSafeQAlwaysRenderChild   bsportalgraph.cpp:392
namespace f4m_141cbd230 {
// src: modding community, scene graph inheritance
class NiObjectNET : public NiObject {};
class NiAVObject : public NiObjectNET {};

class NiNode;
class BSMultiBoundRoom;
class BSOcclusionShape;
class BSPortal;

// src: modding community, intrusive scene graph pointer
template <class T>
class NiPointer {
public:
    explicit NiPointer(T* object) : object(object)
    {
        if (object)
            object->IncRefCount();
    }

    NiPointer(const NiPointer& other) : object(other.object)
    {
        if (object)
            object->IncRefCount();
    }

    ~NiPointer() throw() // Q14: Releasing a reference is a non-throwing operation.
    {
        if (object)
            object->DecRefCount();
    }

    T* Get() const { return object; } // src: reasoned, access to the retained object

private:
    T* object; // src: reasoned, retained object
};

// src: modding community, linked list with head, tail and count
template <class T>
class NiTPointerList {
    struct Node {
        Node* next;
        Node* previous;
        T item;
    };

    Node* head;
    Node* tail;
    uint32_t count;
};

// src: PC_PDB_2019, array layout and element construction
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t GetSize() const { return size; }
    const T& operator[](uint32_t index) const { return static_cast<const T*>(this->data)[index]; }

    template <class U>
    uint32_t Add(U item) throw() // Q14: Allocation failure is reported by the index.
    {
        BSTArrayAllocatorFunctor<Allocator> allocator(this);
        const uint32_t index = AddUninitialized(allocator, this->capacity, sizeof(T));
        if (index != UINT32_MAX)
            new (static_cast<T*>(this->data) + index) T(item);
        return index;
    }
};

// src: PC_PDB_2019 0x141cbd230
class BSPortalGraph : public NiRefObject {
    void AttachSafeQAlwaysRenderChild(NiAVObject* pkChild);

    NiTPointerList<BSOcclusionShape*> lOccluderList;
    NiTPointerList<BSPortal*> lPortalList;
    BSTArray<NiPointer<BSMultiBoundRoom>> lMultiBoundRoomList;
    BSTArray<NiPointer<NiAVObject>> m_kAlwaysRenderChildren;
    NiPointer<NiNode> spPortalNodeRoot;
    BSTArray<NiPointer<NiAVObject>> kAttachAlwaysRenderQueue;
    BSTArray<NiPointer<NiAVObject>> kDetachAlwaysRenderQueue;
    BSTArray<NiPointer<NiNode>> kUnboundNodes;
    uint32_t uiWorldID;
};

// src: PC_PDB_2019 0x1400078e0
class AutoMemContext {
public:
    explicit AutoMemContext(uint32_t context) : previousContext(etMemContextS)
    {
        etMemContextS = context;
    }

    ~AutoMemContext() { etMemContextS = previousContext; }

private:
    uint32_t previousContext;
};

// src: PC_PDB_2019 0x141cbd230
void BSPortalGraph::AttachSafeQAlwaysRenderChild(NiAVObject* pkChild)
{
    const uint32_t portalGraphMemoryContext = 24; // src: reasoned, allocation context used for portal graph children
    AutoMemContext memoryContext(portalGraphMemoryContext);
    if (!pkChild)
        return;

    bool alreadyAttached = false;
    for (uint32_t index = 0; index < m_kAlwaysRenderChildren.GetSize(); ++index) {
        const NiPointer<NiAVObject> child = m_kAlwaysRenderChildren[index];
        if (child.Get() && child.Get() == pkChild)
            alreadyAttached = true;
    }

    if (!alreadyAttached)
        m_kAlwaysRenderChildren.Add(pkChild);
}
}   // namespace f4m_141cbd230

// @f4 0x141cbd590
// BSTScatterTableKernel<BSTScatterTableTraits<void const *,BSCompoundFrustum *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void const *>,BSTScatterTableHeapAllocator<BSTScatterTable   bstscattertable.h:606
namespace f4m_141cbd5a0 {
struct ScatterTableEntry141cbd5a0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry141cbd5a0* next;
};

struct ScatterTable141cbd5a0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry141cbd5a0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_141cbd5a0(ScatterTable141cbd5a0* table, ScatterTableEntry141cbd5a0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry141cbd5a0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry141cbd5a0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry141cbd5a0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_141cbd5a0

// @f4 0x141cbdae0
// BSTScatterTableBase<BSTScatterTableTraits<void const *,BSCompoundFrustum *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void const *>,BSTScatterTableHeapAllocator<BSTScatterTableEn   bstscattertable.h:962
namespace f4m_141cbdaf0 {
struct Entry {
    uint64_t reserved00;
    void* value;
    void* handle;
};

struct Owner {
    uint32_t reserved00;
    int32_t count;
    int32_t size08;
    int32_t size0C;
    uint8_t pad10[0x10];
    Entry* entries;
};

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSCompoundFrustum_Free(void* value);
void MemoryManager_UpdateInitState(void* manager, int* state);
void MemoryManager_Deallocate(void* manager, Entry* entries, int zero);

void BSTScatterTableBase_KillTable_2(Owner* self, void*, bool clearEntries)
{
    if (self->entries != NULL) {
        int n = self->count;
        if (n != 0) {
            Entry* cursor = self->entries;
            do {
                --n;
                if (cursor->handle != NULL) {
                    BSCompoundFrustum_Free(cursor->value);
                    cursor->handle = NULL;
                }
                ++cursor;
            } while (n != 0);
        }
        if (clearEntries) {
            Entry* entries = self->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, entries, 0);
            self->count = 0;
            self->entries = NULL;
        }
    } else {
        self->count = 0;
    }
    self->size08 = self->count;
    self->size0C = self->count;
}
}   // namespace f4m_141cbdaf0

// @f4 0x141cbe180
// DoClearVisibilityMap::operator()   bsportalgraph.cpp:139
namespace f4m_141cbe190 {
void BSCompoundFrustum_Free(void*);

uint32_t DoClearVisibilityMap_op_call(void*, void*, void* object)
{
    BSCompoundFrustum_Free(object);
    return 1;
}
}   // namespace f4m_141cbe190

// @f4 0x141cbe260
// BSPortalGraph::`scalar deleting destructor'
namespace f4m_141cbe270 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPortalGraph_dtor(void*, int);

void* BSPortalGraph_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPortalGraph_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cbe270

// @f4 0x141cbe2c0
// BSPortalGraphEntry::`scalar deleting destructor'
namespace f4m_141cbe2d0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSPortalGraphEntry_dtor(void*, int);

void* BSPortalGraphEntry_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSPortalGraphEntry_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_141cbe2d0

// @f4 0x141cbe7f0
// BSPortalGraphEntry::QRoomAccumList   bsportalgraph.h:85
namespace f4m_141cbe800 {
// lea rax, [rcx + 0x18]. // src: reasoned name

void* BSPortalGraphEntry_QRoomAccumList(void* self)
{
    return (char*)self + 0x18;
}
}   // namespace f4m_141cbe800

// @f4 0x141cbe830
// BSPortalGraphEntry::QWorldID   bsportalgraph.h:154
namespace f4m_141cbe840 {
struct Obj {
    char m_pad[0x140];
    int m_value;
};

int BSPortalGraphEntry_QWorldID(Obj* self) { return self->m_value; }
}   // namespace f4m_141cbe840

// @f4 0x142af47c0
// `anonymous namespace'::`dynamic initializer for 'VisMapLock''   bsportalgraph.cpp:89
namespace f4m_142af47d0 {
extern unsigned char DAT_146098c08[];
void BSReadWriteLock_ctor(void*);

void init_VisMapLock()
{
    BSReadWriteLock_ctor(DAT_146098c08);
}
}   // namespace f4m_142af47d0

// @f4 0x142af47d0
// `anonymous namespace'::`dynamic initializer for 'kAlwaysQueueCrit''   bsportalgraph.cpp:33
namespace f4m_142af47e0 {
void destroy_kAlwaysQueueCrit();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_kAlwaysQueueCrit()
{
    atexit_f(destroy_kAlwaysQueueCrit);
}
}   // namespace f4m_142af47e0

// @f4 0x142bfe500
// `anonymous namespace'::`dynamic atexit destructor for 'kAlwaysQueueCrit''
namespace f4m_142bfe510 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_kAlwaysQueueCrit()
{
}
}   // namespace f4m_142bfe510
