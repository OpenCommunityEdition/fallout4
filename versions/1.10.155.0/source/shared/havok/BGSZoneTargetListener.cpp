#include "f4_common.h"
#include <stdint.h>
#include <xmmintrin.h>
#include <new>
#include "MemoryManager.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include <intrin.h>

// @f4 0x14062f700
// ZoneEntry::ZoneEntry   bgszonetargetlistener.cpp:29
namespace f4m_14062f710 {
extern uint8_t DAT_142cbe2d0[];

uint64_t * ZoneEntry_ctor(uint64_t *argument1,uint32_t *argument2,uint32_t argument3)

{
  uint32_t value1;
  
  value1 = *argument2;
  *(uint32_t *)(argument1 + 3) = argument3;
  *(uint32_t *)(argument1 + 1) = 0;
  argument1[2] = 0;
  *(uint32_t *)((int64_t)argument1 + 0x1c) = value1;
  argument1[4] = 0;
  *argument1 = (uint64_t)DAT_142cbe2d0;
  return argument1;
}
}   // namespace f4m_14062f710

// @f4 0x14062f730
// ZoneEntry::~ZoneEntry   bgszonetargetlistener.cpp:33
namespace f4m_14062f740 {
extern "C" void* DAT_142cbe2d0;
extern "C" void* DAT_142cbe2a0;

struct Node_14062f740 {
    void** vtable;
    uint64_t unk08;
    Node_14062f740* next;
};

struct ZoneEntry_14062f740 {
    void* vtable;
    uint64_t unk08[3];
    Node_14062f740* head;
};

extern "C" void ZoneEntry_dtor(ZoneEntry_14062f740* self)
{
    self->vtable = &DAT_142cbe2d0;
    Node_14062f740* node = self->head;
    if (node != nullptr) {
        do {
            void** vt = node->vtable;
            Node_14062f740* next = node->next;
            typedef void (*Fn)(Node_14062f740*, int);
            reinterpret_cast<Fn>(vt[0])(node, 1);
            node = next;
        } while (node != nullptr);
    }
    self->head = nullptr;
    self->vtable = &DAT_142cbe2a0;
}
}   // namespace f4m_14062f740

// @f4 0x14062f8b0
// ZoneEntry::AddTrapTarget   bgszonetargetlistener.cpp:71
#pragma push_macro("BSUntypedPointerHandle_14062f8c0")
#pragma push_macro("MemoryManager_14062f8c0")
#pragma push_macro("ZoneEntry_14062f8c0")
#pragma push_macro("bhkTTNode_14062f8c0")
#pragma push_macro("hknpBodyId_14062f8c0")
namespace f4m_14062f8c0 {
// addr: 0x14062f8c0
// src: PC_PDB_2019 0x14062f8c0
// src: public symbol name, PC_PDB_2019 0x14062f8c0

#define MemoryManager_14062f8c0 MemoryManager
#define BSUntypedPointerHandle_14062f8c0 BSUntypedPointerHandle
#define hknpBodyId_14062f8c0 hknpBodyId
#define bhkTTNode_14062f8c0 bhkTTNode
#define ZoneEntry_14062f8c0 ZoneEntry

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager_14062f8c0 {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

    static MemoryManager_14062f8c0* Instance() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager_14062f8c0*>(DAT_1438cc980);
    }
};

class TESObjectREFR;

template <unsigned int T_BITS, unsigned int T_AGE>
class BSUntypedPointerHandle_14062f8c0 {
public:
    unsigned int uiHandle;

    BSUntypedPointerHandle_14062f8c0() : uiHandle(0) {}
    BSUntypedPointerHandle_14062f8c0(const BSUntypedPointerHandle_14062f8c0& arOther) : uiHandle(arOther.uiHandle) {}

    bool operator==(const BSUntypedPointerHandle_14062f8c0& arOther) const {
        return uiHandle == arOther.uiHandle;
    }
};

template <class T, class THandle>
class BSPointerHandle : public THandle {
public:
    BSPointerHandle() : THandle() {}
    BSPointerHandle(const BSPointerHandle& arOther) : THandle(arOther) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle_14062f8c0<21, 5> > ObjectRefHandle;

struct hknpBodyId_14062f8c0 {
    unsigned int m_serialAndIndex;
};

class TargetEntry;

template <class T>
class bhkTTNode_14062f8c0 {
public:
    void* pUnk00;
    unsigned int uiFlags;
    unsigned int uiPad0C;
    TargetEntry* pNext;
    unsigned int uiPad18;
    T hTarget;
};

class TargetEntry : public bhkTTNode_14062f8c0<ObjectRefHandle> {
public:
    char cPad20[0x30];

    TargetEntry* Find(ObjectRefHandle ahTarget) {
        TargetEntry* pCurr = this;
        while (pCurr) {
            if (pCurr->hTarget == ahTarget) {
                break;
            }
            pCurr = pCurr->pNext;
        }
        return pCurr;
    }
};

class TrapTargetEntry : public TargetEntry {
public:
    char cPad50[0x10];

    TrapTargetEntry(ObjectRefHandle ahTarget, hknpBodyId_14062f8c0 aBodyId) throw();

    void* operator new(size_t aSize) throw() {
        return MemoryManager_14062f8c0::Instance()->Allocate(aSize, 16, true);
    }
};

struct ZoneEntry_14062f8c0 : public bhkTTNode_14062f8c0<ObjectRefHandle> {
public:
    TargetEntry* pTargets;

    TargetEntry* ZoneEntry_AddTrapTarget(ObjectRefHandle ahTarget, hknpBodyId_14062f8c0 aBodyId, unsigned int aiFlags, bool& arbAdded);

};

TargetEntry* ZoneEntry_14062f8c0::ZoneEntry_AddTrapTarget(ObjectRefHandle ahTarget, hknpBodyId_14062f8c0 aBodyId, unsigned int aiFlags, bool& arbAdded) {
    TargetEntry* pEntry = pTargets ? pTargets->Find(ahTarget) : 0;
    arbAdded = (pEntry == 0);
    if (!pEntry) {
        TrapTargetEntry* pNew = new TrapTargetEntry(ahTarget, aBodyId);
        pNew->uiFlags |= aiFlags;
        pNew->pNext = pTargets;
        pTargets = pNew;
        return pNew;
    }
    return pEntry;
}
}   // namespace f4m_14062f8c0
#pragma pop_macro("BSUntypedPointerHandle_14062f8c0")
#pragma pop_macro("MemoryManager_14062f8c0")
#pragma pop_macro("ZoneEntry_14062f8c0")
#pragma pop_macro("bhkTTNode_14062f8c0")
#pragma pop_macro("hknpBodyId_14062f8c0")

// @f4 0x14062f990
// ZoneEntry::EmptyList   bgszonetargetlistener.cpp:110
namespace f4m_14062f9a0 {
struct ListNode {
    virtual void Destroy(int arg) = 0;
    void* unk08;
    ListNode* next;
};

class ListOwner {
public:
    void ZoneEntry_EmptyList();
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    ListNode* head;
};

void ListOwner::ZoneEntry_EmptyList() {
    ListNode* p = head;
    while (p) {
        ListNode* next = p->next;
        p->Destroy(1);
        p = next;
    }
    head = 0;
}
}   // namespace f4m_14062f9a0

// @f4 0x14062fa70
// BGSZoneTargetListener::BGSZoneTargetListener   bgszonetargetlistener.cpp:142
namespace f4m_14062fa80 {
extern void* DAT_142cbe2f0[];

void** BGSZoneTargetListener_ctor(void** apThis)
{
	apThis[1] = 0;
	*apThis = DAT_142cbe2f0;
	return apThis;
}
}   // namespace f4m_14062fa80

// @f4 0x14062fa90
// BGSZoneTargetListener::~BGSZoneTargetListener   bgszonetargetlistener.cpp:147
namespace f4m_14062faa0 {
extern "C" void* DAT_142cbe2f0;

struct BGSZoneTargetListener_14062faa0 {
    void* vtable;
    void* unk08;
};

struct Node_14062faa0 {
    void* vtable;
    uint64_t unk08;
    Node_14062faa0* next;
};

extern "C" void BGSZoneTargetListener_dtor(BGSZoneTargetListener_14062faa0* self)
{
    self->vtable = &DAT_142cbe2f0;
    Node_14062faa0* node = static_cast<Node_14062faa0*>(self->unk08);
    if (node != nullptr) {
        do {
            void** vtbl = *reinterpret_cast<void***>(node);
            Node_14062faa0* next = node->next;
            reinterpret_cast<void(*)(Node_14062faa0*, int)>(vtbl[0])(node, 1);
            node = next;
        } while (node != nullptr);
    }
    self->unk08 = nullptr;
}
}   // namespace f4m_14062faa0

// @f4 0x14062fae0
// BGSZoneTargetListener::RemoveTarget   bgszonetargetlistener.cpp:156
namespace f4m_14062faf0 {
// src: PC_PDB_2019 0x14062faf0
// BGSZoneTargetListener::RemoveTarget (Shared/Havok/BGSZoneTargetListener.cpp): removes the target from every zone and
// unlinks and deletes the zones that are left without targets.

class TESObjectREFR;

// src: PC_PDB_2019 (BSUntypedPointerHandle<21,5>, reduced)
template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
    BSUntypedPointerHandle(const BSUntypedPointerHandle& arHandle) : iHandle(arHandle.iHandle) {}

    operator bool() const { return iHandle != 0; }

    uint32_t iHandle;   // 00
};

// src: PC_PDB_2019 (BSPointerHandle<T, Handle>)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
public:
    BSPointerHandle(const BSPointerHandle& arHandle) : Handle(arHandle) {}
};

// src: PC_PDB_2019 (ZoneEntry, reduced)
class ZoneEntry
{
public:
    virtual ~ZoneEntry();

    void RemoveTarget(BSPointerHandle<TESObjectREFR> ahTarget);

    void* pZone;          // 08
    ZoneEntry* pNext;     // 10
    void* pOwner;         // 18
    void* pTargets;       // 20
};

// src: PC_PDB_2019 (BGSZoneTargetListener)
class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener();

    void RemoveTarget(BSPointerHandle<TESObjectREFR> ahTarget);

    ZoneEntry* pZones;   // 08
};

void BGSZoneTargetListener::RemoveTarget(BSPointerHandle<TESObjectREFR> ahTarget)
{
    if (ahTarget) {
        ZoneEntry* pEntry = pZones;
        while (pEntry) {
            ZoneEntry* pNext = pEntry->pNext;
            if (ahTarget) {
                if (pEntry->pTargets) {
                    pEntry->RemoveTarget(ahTarget);
                }
                if (!pEntry->pTargets) {
                    ZoneEntry* pHead = pZones;
                    if (pEntry == pHead) {
                        pHead = pEntry->pNext;
                    } else {
                        ZoneEntry* pPrev = pHead;
                        while (pPrev) {
                            ZoneEntry* pCur = pPrev->pNext;
                            if (pEntry == pCur) {
                                pPrev->pNext = pCur->pNext;
                                break;
                            }
                            pPrev = pCur;
                        }
                    }
                    pZones = pHead;
                    delete pEntry;
                }
            }
            pEntry = pNext;
        }
    }
}
}   // namespace f4m_14062faf0

// @f4 0x14062fbb0
// BGSZoneTargetListener::EmptyList   bgszonetargetlistener.cpp:191
namespace f4m_14062fbc0 {
struct Node_14062fbc0 {
    void** vtable;
    uint64_t unk08;
    Node_14062fbc0* next;
};

struct List_14062fbc0 {
    uint64_t unk00;
    Node_14062fbc0* head;
};

extern "C" void BGSZoneTargetListener_EmptyList(List_14062fbc0* self)
{
    Node_14062fbc0* node = self->head;
    if (node != nullptr) {
        do {
            void** vtbl = node->vtable;
            Node_14062fbc0* next = node->next;
            reinterpret_cast<void(__fastcall*)(Node_14062fbc0*, int)>(vtbl[0])(node, 1);
            node = next;
        } while (node != nullptr);
    }
    self->head = nullptr;
}
}   // namespace f4m_14062fbc0

// @f4 0x14062ff90
// BGSZoneTargetListener::RemoveTargetFromZone   bgszonetargetlistener.cpp:319
namespace f4m_14062ffa0 {
struct KeyListNode58 {
    void* unk00;
    void* unk08;
    KeyListNode58* next;  // +0x10
    int key;              // +0x18
};

struct KeyList58 {
    void* unk00;
    KeyListNode58* head;  // +0x08
};

void BGSZoneTargetListener_RemoveTargetFromZone(KeyList58* self, KeyListNode58* node, int* value);
KeyListNode58* BGSZoneTargetListener_RemoveTargetFromZone_2(KeyList58* self, int key, int* value) {
    KeyListNode58* node = self->head;
    while (node) {
        if (node->key == key) {
            break;
        }
        node = node->next;
    }
    KeyListNode58* found = node;
    if (!node)
        return 0;
    int copy = *value;
    BGSZoneTargetListener_RemoveTargetFromZone(self, found, &copy);
    return found;
}
}   // namespace f4m_14062ffa0

// @f4 0x14062ffe0
// BGSZoneTargetListener::AddZone   bgszonetargetlistener.cpp:212
namespace f4m_14062fff0 {
uint8_t * BGSZoneTargetListener_AddZone(uint8_t *self,uint32_t *a2,int a3)
{
    uint8_t *v1;
    uint32_t home_8;

    v1 = *(uint8_t **)(self + 8);
    if (v1 != (uint8_t *)0x0) {
        do {
            if (*(int *)(v1 + 0x18) == a3) break;
            v1 = *(uint8_t **)(v1 + 0x10);
        } while (v1 > 0);
        if (v1 != (uint8_t *)0x0) {
            return v1;
        }
    }
    home_8 = *a2;
    v1 = (uint8_t *)(*(uint64_t (**)(uint8_t *, uint32_t *))(*(int64_t *)self + 8))(self,&home_8);
    *(uint64_t *)(v1 + 0x10) = *(uint64_t *)(self + 8);
    *(uint8_t **)(self + 8) = v1;
    return v1;
}
}   // namespace f4m_14062fff0

// @f4 0x140630030
// BGSZoneTargetListener::RemoveZoneEntry   bgszonetargetlistener.cpp:302
namespace f4m_140630040 {
// One zone in the listener's list.  src: PC_PDB_2019 0x140630040
class ZoneEntry {
public:
    virtual ~ZoneEntry();

    uint8_t m_pad008[8];
    ZoneEntry* m_pNext;    // +0x10
    uint8_t m_pad018[8];
    void* m_pTargets;      // +0x20
};

// Tracks the zones a reference is inside.  src: PC_PDB_2019 0x140630040
class BGSZoneTargetListener {
public:
    virtual ~BGSZoneTargetListener();

    ZoneEntry* pZones;     // +0x08

protected:
    // Unlinks one zone and releases it.  src: PC_PDB_2019 0x140630040
    void RemoveZoneEntry(ZoneEntry* apZone);
};

// Unlinks the zone from the singly linked list and deletes it.
void BGSZoneTargetListener::RemoveZoneEntry(ZoneEntry* apZone)
{
    if (!apZone)
        return;

    ZoneEntry* pHead = pZones;
    if (apZone == pHead)
    {
        pHead = apZone->m_pNext;
    }
    else
    {
        ZoneEntry* pNode = pHead;
        ZoneEntry* pNext = 0;
        while (pNode && apZone != (pNext = pNode->m_pNext))
            pNode = pNext;

        if (pNode)
            pNode->m_pNext = pNext->m_pNext;
    }

    pZones = pHead;
    delete apZone;
}
}   // namespace f4m_140630040

// @f4 0x140630090
// BGSZoneTargetListener::RemoveTargetFromZone   bgszonetargetlistener.cpp:341
namespace f4m_1406300a0 {
struct Node_1406300a0 {
    virtual void unk00(int flags) = 0;

    uint64_t unk08;
    Node_1406300a0* next;
    uint64_t unk18;
    void* unk20;
};

struct List_1406300a0 {
    uint64_t field00;
    Node_1406300a0* head;
};

void ZoneEntry_RemoveTarget(Node_1406300a0* node, uint32_t* value);

void BGSZoneTargetListener_RemoveTargetFromZone(List_1406300a0* list, Node_1406300a0* node, uint32_t* value)
{
    uint32_t v = *value;
    if (v == 0)
        return;

    if (node->unk20 != 0)
    {
        uint32_t local = v;
        ZoneEntry_RemoveTarget(node, &local);
    }

    if (node->unk20 != 0)
        return;

    Node_1406300a0* head = list->head;
    Node_1406300a0* replacement;

    if (node == head)
    {
        replacement = node->next;
    }
    else
    {
        replacement = head;
        Node_1406300a0* current = head;
        while (current)
        {
            Node_1406300a0* next = current->next;
            if (node == next)
            {
                current->next = next->next;
                break;
            }
            current = next;
        }
    }

    list->head = replacement;
    node->unk00(1);
}
}   // namespace f4m_1406300a0

// @f4 0x140630130
// <lambda_b291a72a8cb0b0ec2c9bab2d511c3897>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140630140 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b291a72a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140630140

// @f4 0x1406301b0
// <lambda_d04ac3a22a2084ba824c269a5185b013>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406301c0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_d04ac3a2_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1406301c0

// @f4 0x140630240
// <lambda_8aece887216a0991f96ab9cf40842af6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140630250 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_8aece887_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140630250

// @f4 0x140630290
// <lambda_8aece887216a0991f96ab9cf40842af6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1406302a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8aece887(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1406302a0

// @f4 0x140630310
// <lambda_fa282fbf57fe17c2c677043b0dc3a18d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140630320 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_fa282fbf_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140630320

// @f4 0x140630330
// <lambda_fa282fbf57fe17c2c677043b0dc3a18d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140630340 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_fa282fbf(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140630340

// @f4 0x140630380
// BSPrecisionTimeStamp::BSPrecisionTimeStamp   bsprecisiontimer.h:61
namespace f4m_140630390 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 BSPrecisionTimer_GetTimer();

Object* BSPrecisionTimeStamp_ctor(Object* apThis)
{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	apThis->u0 = r0;
	return apThis;
}
}   // namespace f4m_140630390

// @f4 0x1406303a0
// TrapTargetEntry::TrapTargetEntry   testraplistener.h:148
namespace f4m_1406303b0 {
extern __m128 DAT_143828470;

uint64_t BSPrecisionTimer_GetTimer();   // BSPrecisionTimer::GetTimer

class TESObjectREFR;

struct hknpBodyId
{
	uint32_t value;
};

template <unsigned long N, unsigned long M>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : handle(other.handle) {}
	uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
	BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

template <class T>
class bhkTTNode
{
public:
	bhkTTNode(hknpBodyId k, T v) throw() : pad08(0), pad10(0), key(k.value), value(v) {}
	virtual ~bhkTTNode() throw();

	uint32_t pad08;
	void* pad10;
	uint32_t key;
	T value;
};

struct Box_1406303b0
{
	Box_1406303b0() { a = DAT_143828470; b = DAT_143828470; }
	__m128 a;
	__m128 b;
};

// src: RTTI (class name)
class TargetEntry : public bhkTTNode<REFRHandle>
{
public:
	TargetEntry(REFRHandle ahRef, hknpBodyId aBodyId) throw() : bhkTTNode<REFRHandle>(aBodyId, ahRef), size(0) {}
	virtual ~TargetEntry() throw();

	Box_1406303b0 box;
	uint32_t size;
};

// src: RTTI (class name)
class TrapTargetEntry : public TargetEntry
{
public:
	TrapTargetEntry(REFRHandle ahRef, hknpBodyId aBodyId) throw();
	virtual ~TrapTargetEntry() throw();

	uint64_t kTrapEventTimer;
};

// src: PC_PDB_2019 0x1406303b0
TrapTargetEntry::TrapTargetEntry(REFRHandle ahRef, hknpBodyId aBodyId) throw()
	: TargetEntry(ahRef, aBodyId), kTrapEventTimer(BSPrecisionTimer_GetTimer())
{
	kTrapEventTimer = BSPrecisionTimer_GetTimer();
}
}   // namespace f4m_1406303b0

// @f4 0x140630440
// TargetEntry::operator new   bgszonetargetlistener.h:51
namespace f4m_140630450 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* TargetEntry_op_new(size_t bytes)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, bytes, 16, true);
}
}   // namespace f4m_140630450

// @f4 0x140630490
// TargetEntry::operator delete   bgszonetargetlistener.h:51
namespace f4m_1406304a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void TargetEntry_op_delete(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, true);
}
}   // namespace f4m_1406304a0

// @f4 0x1406304e0
// bhkTTNode<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::`scalar deleting destructor'
namespace f4m_1406304f0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cbe2a0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* bhkTTNode_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cbe2a0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_1406304f0

// @f4 0x140630530
// BGSZoneTargetListener::`scalar deleting destructor'
namespace f4m_140630540 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

struct ZoneTarget;

struct ZoneTargetLink
{
    virtual ~ZoneTargetLink();

    ZoneTarget* target;
    ZoneTargetLink* next;
};

class BGSZoneTargetListener
{
public:
    virtual ~BGSZoneTargetListener()
    {
        ZoneTargetLink* link = targets;
        while (link)
        {
            ZoneTargetLink* next = link->next;
            delete link;
            link = next;
        }
        targets = 0;
    }

    BGSZoneTargetListener* BGSZoneTargetListener_scalar_deleting_destructor(uint32_t deleteFlags);

private:
    ZoneTargetLink* targets;
};

BGSZoneTargetListener* BGSZoneTargetListener::BGSZoneTargetListener_scalar_deleting_destructor(uint32_t deleteFlags)
{
    this->BGSZoneTargetListener::~BGSZoneTargetListener();
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140630540

// @f4 0x1406305d0
// TargetEntry::`scalar deleting destructor'
namespace f4m_1406305e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cbe2a0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

void* TargetEntry_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142cbe2a0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_1406305e0

// @f4 0x140630620
// TrapTargetEntry::`scalar deleting destructor'
namespace f4m_140630630 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cbe2a0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, unsigned char);
void* MemoryManager_UpdateInitState(void*, void*);

void* TrapTargetEntry_scalar_deleting_destructor(Object* apArg1, unsigned char apArg2)
{
    apArg1->m0 = DAT_142cbe2a0;
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 1);
    }
    return apArg1;
}
}   // namespace f4m_140630630

// @f4 0x140630670
// ZoneEntry::`scalar deleting destructor'
namespace f4m_140630680 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
};

struct Object2
{
    virtual void* vf0(int);
    uint8_t pad8[0x8];
    void* m10; // +0x10
};

extern int DAT_1438cce00;
extern unsigned char DAT_142cbe2a0[];
extern unsigned char DAT_142cbe2d0[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);

void* ZoneEntry_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142cbe2d0;
    if (apArg1->m20 != 0)
    {
        void* value = apArg1->m20;
        Object2* cur = (Object2*)value;
        void* value3;
        do
        {
            value3 = cur->m10;
            cur->vf0(1);
            cur = (Object2*)value3;
        } while (cur != 0);
    }
    apArg1->m0 = DAT_142cbe2a0;
    apArg1->m20 = 0;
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
}   // namespace f4m_140630680

// @f4 0x140630710
// BGSZoneTargetListener::CreateTargetEntry   bgszonetargetlistener.h:208
namespace f4m_140630720 {
class MemoryManager
{
public:
	void* Allocate(size_t size, uint32_t alignment, bool aligned);
	static MemoryManager& GetSingleton();
protected:
	static void UpdateInitState(char* manager, uint32_t* state);
};

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

inline MemoryManager& MemoryManager::GetSingleton()
{
	if (DAT_1438cce00 != 2)
		UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	return *(MemoryManager*)&DAT_1438cc980;
}
extern __m128 DAT_143828470;

class TESObjectREFR;

template <int INDEX_BITS, int AGE_BITS>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& rhs) throw() : iBits(rhs.iBits) {}
	uint32_t iBits;
};

template <class T, class H>
class BSPointerHandle : public H
{
public:
	BSPointerHandle(const BSPointerHandle& rhs) throw() : H(rhs) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

struct hknpBodyIdBaseDiscriminant;
template <class T, T INVALID, class D>
struct hkHandle
{
	T m_value;
};
struct hknpBodyId : public hkHandle<unsigned int, 2147483647, hknpBodyIdBaseDiscriminant>
{
};

struct hkVector4f
{
	hkVector4f() throw() : m_quad(DAT_143828470) {}
	__m128 m_quad;
};

template <class T>
class bhkTTNode
{
public:
	bhkTTNode(hknpBodyId aBodyId, const T& aData) throw() : uiFlags(0), pNext(0), BodyId(aBodyId), Data(aData) {}
	virtual ~bhkTTNode() throw();

	uint32_t uiFlags;
	void* pNext;
	hknpBodyId BodyId;
	T Data;
};

// src: PC_PDB_2019 0x140630720 (layout)
class TargetEntry : public bhkTTNode<REFRHandle>
{
public:
	TargetEntry(REFRHandle ahZone, hknpBodyId aBodyId) throw() : bhkTTNode<REFRHandle>(aBodyId, ahZone), eMaterialAtHit(0) {}
	virtual ~TargetEntry() throw();

	hkVector4f PositionAtHit;
	hkVector4f VelocityAtHit;
	unsigned int eMaterialAtHit;
};

class BGSZoneTargetListener
{
public:
	virtual void v0();
	virtual void v1();
	virtual TargetEntry* CreateTargetEntry(REFRHandle ahZone, hknpBodyId aBodyId);
	void* pZones;
};

// src: PC_PDB_2019 0x140630720
TargetEntry* BGSZoneTargetListener::CreateTargetEntry(REFRHandle ahZone, hknpBodyId aBodyId)
{
	void* memory = MemoryManager::GetSingleton().Allocate(0x50, 0x10, true);
	return memory ? new (memory) TargetEntry(ahZone, aBodyId) : 0;
}
}   // namespace f4m_140630720

// @f4 0x1406307b0
// BGSZoneTargetListener::CreateZoneEntry   bgszonetargetlistener.h:205
namespace f4m_1406307c0 {
extern char DAT_1438cc980;   // cbuffer
extern int DAT_1438cce00;    // uiinitFence

void MemoryManager_UpdateInitState(void* manager, int* state);   // MemoryManager::UpdateInitState

class TESObjectREFR;
class TargetEntry;

struct hknpBodyId
{
	uint32_t value;
};

template <unsigned long N, unsigned long M>
class BSUntypedPointerHandle
{
public:
	BSUntypedPointerHandle(const BSUntypedPointerHandle& other) throw() : handle(other.handle) {}
	uint32_t handle;
};

template <class T, class U>
class BSPointerHandle : public U
{
public:
	BSPointerHandle(const BSPointerHandle& other) throw() : U(other) {}
};

typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > REFRHandle;

template <class T>
class bhkTTNode
{
public:
	bhkTTNode(hknpBodyId k, T v) throw() : pad08(0), pad10(0), key(k.value), value(v) {}
	virtual ~bhkTTNode() throw();

	uint32_t pad08;
	void* pad10;
	uint32_t key;
	T value;
};

// src: RTTI (class name)
class ZoneEntry : public bhkTTNode<REFRHandle>
{
public:
	ZoneEntry(REFRHandle ahZone, hknpBodyId aBodyId) throw() : bhkTTNode<REFRHandle>(aBodyId, ahZone), pTargets(0) {}
	virtual ~ZoneEntry() throw();

	TargetEntry* pTargets;      // 0x20
};

// src: RTTI (class name)
class BGSZoneTargetListener
{
public:
	virtual void v0();
	virtual ZoneEntry* CreateZoneEntry(REFRHandle ahZone, hknpBodyId aBodyId);

	ZoneEntry* pZones;          // 0x08
};

// src: PC_PDB_2019 0x1406307c0
ZoneEntry* BGSZoneTargetListener::CreateZoneEntry(REFRHandle ahZone, hknpBodyId aBodyId)
{
	if (DAT_1438cce00 != 2)
		MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
	void* memory = ((MemoryManager*)&DAT_1438cc980)->Allocate(0x28, 0, false);
	return memory ? new (memory) ZoneEntry(ahZone, aBodyId) : 0;
}
}   // namespace f4m_1406307c0

// @f4 0x140630840
// TargetEntry::DataSetupFinished   bgszonetargetlistener.h:107
namespace f4m_140630850 {
// src: RTTI .?AVTargetEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TargetEntry {
public:
    virtual void TargetEntry_Run();  // vtable slot 1
    virtual void TargetEntry_DataSetupFinished();  // vtable slot 2
};

// Does nothing in this class.
void TargetEntry::TargetEntry_DataSetupFinished()
{
}
}   // namespace f4m_140630850

// @f4 0x140630850
// bhkTTNode<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::GetEntry   bhkttnode.h:148
namespace f4m_140630860 {
struct BSTreeNode_140630860 {
    uint64_t unk00;
    uint64_t unk08;
    BSTreeNode_140630860* left;
    uint32_t key;
    uint32_t unk1c;
};

BSTreeNode_140630860* bhkTTNode_GetEntry(BSTreeNode_140630860* node, int key) {
    while (node != 0 && node->key != key)
        node = node->left;
    return node;
}
}   // namespace f4m_140630860

// @f4 0x140630870
// TargetEntry::GetTargetEntry   bgszonetargetlistener.h:69
namespace f4m_140630880 {
struct TargetHandle_140630880
{
    uint32_t handle;
};

struct TargetEntry_140630880
{
    uint64_t unk00, unk08;
    TargetEntry_140630880* next;
    uint32_t unk18;
    uint32_t handle;
};

TargetEntry_140630880* TargetEntry_GetTargetEntry(TargetEntry_140630880* entry, TargetHandle_140630880* ahTarget)
{
    TargetHandle_140630880 target = *ahTarget;
    TargetEntry_140630880* result = entry;
    while (result != 0 && result->handle != target.handle)
        result = result->next;
    return result;
}
}   // namespace f4m_140630880

// @f4 0x140630890
// ZoneEntry::GetTargetEntry   bgszonetargetlistener.h:147
namespace f4m_1406308a0 {
struct Key
{
    unsigned int value;
};

struct Entry
{
    unsigned char data[0x10];
    Entry* next;
    unsigned int flags;
    Key key;
};

struct EntryList
{
    unsigned char data[0x20];
    Entry* first;
};

extern "C" Entry* ZoneEntry_GetTargetEntry(const EntryList* list, const Key& key)
{
    const Key target = key;
    Entry* entry = list->first;
    while (entry && entry->key.value != target.value)
        entry = entry->next;
    return entry;
}
}   // namespace f4m_1406308a0

// @f4 0x1406308b0
// ZoneEntry::GetZoneEntry   bgszonetargetlistener.h:143
namespace f4m_1406308c0 {
// Reasoned: a singly linked list of entries keyed by id.
struct FUN_1406308c0_Node
{
    uint8_t             unk00[0x10];
    FUN_1406308c0_Node* next; // 0x10
    int32_t             id;   // 0x18
};

FUN_1406308c0_Node* ZoneEntry_GetZoneEntry(FUN_1406308c0_Node* node, int32_t id)
{
    for (; node; node = node->next)
    {
        if (node->id == id)
            break;
    }
    return node;
}
}   // namespace f4m_1406308c0

// @f4 0x1406308d0
// bhkTTNode<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::QBodyId   bhkttnode.h:109
namespace f4m_1406308e0 {
// bhkTTNode_QBodyId: returns the 32-bit handle at +0x18 by value (through the caller's buffer).
// src: reasoned (name unknown)
struct Handle_1406308e0 {
    Handle_1406308e0(uint32_t a_value) : value(a_value) {}

    uint32_t value;  // 00
};

struct Object_1406308e0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t handle;  // 18

    Handle_1406308e0 bhkTTNode_QBodyId();
};

Handle_1406308e0 Object_1406308e0::bhkTTNode_QBodyId()
{
    return Handle_1406308e0(handle);
}
}   // namespace f4m_1406308e0

// @f4 0x1406308e0
// TargetEntry::QNextEntry   bgszonetargetlistener.h:64
namespace f4m_1406308f0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* TargetEntry_QNextEntry(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1406308f0

// @f4 0x1406308f0
// ZoneEntry::QNextEntry   bgszonetargetlistener.h:135
namespace f4m_140630900 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ZoneEntry_QNextEntry(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140630900

// @f4 0x140630900
// ZoneEntry::QTargetEntryList   bgszonetargetlistener.h:154
namespace f4m_140630910 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* ZoneEntry_QTargetEntryList(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140630910

// @f4 0x140630910
// BGSZoneTargetListener::QZoneEntryList   bgszonetargetlistener.h:176
namespace f4m_140630920 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* BGSZoneTargetListener_QZoneEntryList(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140630920

// @f4 0x140630920
// bhkTTNode<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::RemoveFromList   bhkttnode.h:65
namespace f4m_140630930 {
// A linked list node.  src: reasoned name
struct Node
{
    char pad000[0x10];
    Node* m_p10;  // 0x10
};

// Unlinks the node from the list and returns the list head.
// src: reasoned name
void* bhkTTNode_RemoveFromList(Node* a1, Node* a2)
{
    if (a1 == a2)
        return a1->m_p10;

    Node* cur = a2;
    while (cur != NULL)
    {
        Node* next = cur->m_p10;
        if (a1 == next)
        {
            cur->m_p10 = next->m_p10;
            break;
        }
        cur = next;
    }

    return a2;
}
}   // namespace f4m_140630930

// @f4 0x140630960
// ZoneEntry::RemoveTarget   bgszonetargetlistener.h:129
namespace f4m_140630970 {
struct ListNode
{
    virtual void* Destroy(uint32_t flags);

    uint64_t unk08;
    ListNode* next;
    uint32_t unk18;
    uint32_t id;
};

struct NodeOwner
{
    uint8_t unk00[0x20];
    ListNode* nodes;

    // Unlinks node from the list starting at head.
    static void Unlink(ListNode*& head, ListNode* node)
    {
        if (node == head)
        {
            head = node->next;
        }
        else
        {
            for (ListNode* previous = head; previous; previous = previous->next)
            {
                ListNode* candidate = previous->next;
                if (node == candidate)
                {
                    previous->next = candidate->next;
                    break;
                }
            }
        }
    }

    void ZoneEntry_RemoveTarget(const uint32_t& id);
};

// Removes and destroys the node with the given id.
void NodeOwner::ZoneEntry_RemoveTarget(const uint32_t& id)
{
    uint32_t key = id;
    ListNode* node = nodes;
    while (node && node->id != key)
        node = node->next;
    if (!node)
        return;
    ListNode* head = nodes;
    Unlink(head, node);
    nodes = head;
    node->Destroy(1);
}
}   // namespace f4m_140630970

// @f4 0x1406309e0
// BSPrecisionTimeStamp::Reset   bsprecisiontimer.h:63
namespace f4m_1406309f0 {
struct Object;

struct Object
{
	unsigned __int64 u0;
};

unsigned __int64 BSPrecisionTimer_GetTimer();

void BSPrecisionTimeStamp_Reset(Object* apThis)
{
	unsigned __int64 r0 = BSPrecisionTimer_GetTimer();
	unsigned __int64 v0 = r0;
	apThis->u0 = v0;
}
}   // namespace f4m_1406309f0

// @f4 0x140630a00
// TargetEntry::Run   bgszonetargetlistener.h:103
namespace f4m_140630a10 {
// src: RTTI .?AVTargetEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class TargetEntry {
public:
    virtual void TargetEntry_Run();  // vtable slot 1
    virtual void TargetEntry_DataSetupFinished();  // vtable slot 2
};

// Does nothing in this class.
void TargetEntry::TargetEntry_Run()
{
}
}   // namespace f4m_140630a10

// @f4 0x140630a10
// ZoneEntry::Run   bgszonetargetlistener.h:160
namespace f4m_140630a20 {
// src: RTTI .?AVZoneEntry@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class ZoneEntry {
public:
    virtual void ZoneEntry_Run();  // vtable slot 2
};

// Does nothing in this class.
void ZoneEntry::ZoneEntry_Run()
{
}
}   // namespace f4m_140630a20

// @f4 0x140630a20
// bhkTTNode<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::SetFlags   bhkttnode.h:51
namespace f4m_140630a30 {
struct Record_140630a30
{
    unsigned __int64 field00;
    unsigned int flags;
};

// src: reasoned - sets or clears the supplied mask in the record's flags.
void UpdateFlagMask(Record_140630a30* record, unsigned int mask, bool enabled)
{
    if (enabled)
        record->flags |= mask;
    else
        record->flags &= ~mask;
}
}   // namespace f4m_140630a30

// @f4 0x140630a30
// TargetEntry::SetMaterialAtHit   bgszonetargetlistener.h:92
namespace f4m_140630a40 {
// Stand-in for the owner class until include/ defines it.
struct Owner_140630a40 {
    uint8_t unknown0[64];
    int value;
};

// Stores the incoming value into the object's field.
void TargetEntry_SetMaterialAtHit(Owner_140630a40* p, int value) { p->value = value; }
}   // namespace f4m_140630a40

// @f4 0x140630a40
// bhkTTNode<BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > >::SetNext   bhkttnode.h:45
namespace f4m_140630a50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void bhkTTNode_SetNext(UnkObject* self, void* value) {
    self->unk10 = value;
}
}   // namespace f4m_140630a50

// @f4 0x140630a50
// TargetEntry::SetPositionAtHit   bgszonetargetlistener.h:86
namespace f4m_140630a60 {
struct Record_140630a60
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    __m128 value;
};
void TargetEntry_SetPositionAtHit(Record_140630a60* destination, const __m128* source)
{
    destination->value = *source;
}
}   // namespace f4m_140630a60

// @f4 0x140630a60
// TargetEntry::SetVelocityAtHit   bgszonetargetlistener.h:89
namespace f4m_140630a70 {
struct Record_140630a70
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    __m128 value;
};
void TargetEntry_SetVelocityAtHit(Record_140630a70* destination, const __m128* source)
{
    destination->value = *source;
}
}   // namespace f4m_140630a70

// @f4 0x140630a70
// hknpMotion::getLinearVelocity   hknpmotion.inl:157
namespace f4m_140630a80 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint8_t unk40;
};

void* hknpMotion_getLinearVelocity(UnkObject* self) {
    return &self->unk40;
}
}   // namespace f4m_140630a80

// @f4 0x140630a80
// hkVector4f::setZero4   hkvector4f.inl:885
namespace f4m_140630a90 {
void hkVector4f_setZero4(__m128* value)
{
    *value = _mm_setzero_ps();
}
}   // namespace f4m_140630a90

// @f4 0x1429d8f30
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d8f40 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d8f40

// @f4 0x1429d8f40
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d8f50 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d8f50

// @f4 0x1429d8f50
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d8f60 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d8f60

// @f4 0x1429d8f60
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d8f70 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d8f70

// @f4 0x1429d8f80
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d8f90 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459db5c4;
extern float DAT_1459db5c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459db5c4 = fBS2HkScaleSC_f;
	DAT_1459db5c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d8f90

// @f4 0x1429d8fb0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d8fc0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459db5b4;
extern float DAT_1459db5b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459db5b4 = fHk2BSScaleSC;
	DAT_1459db5b8 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d8fc0

// @f4 0x142b70090
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b700a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b700a0

// @f4 0x142b700a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b700b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b700b0
