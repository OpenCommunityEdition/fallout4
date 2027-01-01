#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

// @f4 0x14072f140
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072f150 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072f150

// @f4 0x14072f190
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072f1a0 {
// Control word of a model database entry. // src: PDB 1.10.155
struct ModelDBEntry
{
    char Reserved[0xC];
    volatile uint32_t Ctrl;
};

extern unsigned __int64 DAT_1458cd0a0;

extern "C" void BSResource_EntryDBBase_ForceLoadEntry(void* aDatabase, ModelDBEntry* aEntry);

// Force-loads the model entry when its control word is in the pending state.
// src: PDB 1.10.155 (<lambda_4b8419320259b2f2cc53891aa22d910e>::operator())
char lambda_4b841932_op_call(void* aHandle, ModelDBEntry** aEntryPtr)
{
    (void)aHandle;
    ModelDBEntry* entry = *aEntryPtr;
    unsigned __int64 databasePtr = DAT_1458cd0a0;
    uint32_t state = entry->Ctrl & 0x70000000u;
    state += 0xF0000000u;
    if ((state & 0xEFFFFFFFu) == 0)
    {
        BSResource_EntryDBBase_ForceLoadEntry((void*)(databasePtr + 0x100), entry);
        (void)entry->Ctrl;
    }
    return 1;
}
}   // namespace f4m_14072f1a0

// @f4 0x14072f1e0
// BSTempEffectDebris::BSTempEffectDebris   bstempeffectdebris.cpp:66
namespace f4m_14072f1f0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x28];
	unsigned __int64 u30;
	unsigned __int64 u38;
	unsigned short u40;
	unsigned char u42;
};

extern void* DAT_142cfd338[];
void BSTempEffect_ctor(Object*, unsigned int, float);

Object* BSTempEffectDebris_ctor(Object* apThis)
{
	BSTempEffect_ctor(apThis, 0, 0.0f);
	apThis->pVtable = DAT_142cfd338;
	apThis->u30 = 0;
	apThis->u38 = 0;
	apThis->u40 = 0;
	apThis->u42 = 0;
	return apThis;
}
}   // namespace f4m_14072f1f0

// @f4 0x14072f600
// BSTempEffectDebris::~BSTempEffectDebris   bstempeffectdebris.cpp:168
namespace f4m_14072f610 {
class BSTempEffectDebris;
class NiAVObject;
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData;
}
void BSTempEffectDebris_dtor(uint8_t *self);
namespace BSPrecomputedVisibility {
class MultiCellVisibilityData {
public:
    void UnregisterDynamicObject(NiAVObject *);
};
}
class BSTempEffectDebris {
public:
    static void RemoveFromDebrisCounter(BSTempEffectDebris *);
};

extern uint8_t DAT_142cfd338;
extern uint8_t * DAT_1458d0aa8;
extern uint8_t * TaskQueueInterface_pInstance;
void BSTempEffect_dtor(uint8_t *);

void TaskQueueInterface_QueueHavokRemove(uint8_t *, uint8_t *);

inline uint32_t decref_18(int64_t * v1, int64_t * v3)
{
    uint32_t count = _InterlockedDecrement((long *)&*(int *)v1);
    if (count == 0) {
        (*(void (**)(int64_t *))(*v3 + 8))(v3);
    }
    return count;
}

void BSTempEffectDebris_dtor(uint8_t *self)
{
    int64_t *v1;
    int64_t v2;
    int64_t *v3;

    v2 = *(int64_t *)(self + 0x30);
    *(uint8_t ***)self = (uint8_t **)(&DAT_142cfd338);
    if ((v2 != 0) && (v3 = *(int64_t **)(v2 + 0x28), v3 != (int64_t *)0x0)) {
        (*(void (**)(int64_t *, int64_t))(*v3 + 0x1e8))(v3,v2);
    }
    TaskQueueInterface_QueueHavokRemove(TaskQueueInterface_pInstance,*(uint8_t **)(self + 0x30));
    if (self[0x40] != (uint8_t)0x0) {
        BSTempEffectDebris::RemoveFromDebrisCounter((BSTempEffectDebris *)(self));
    }
    ((BSPrecomputedVisibility::MultiCellVisibilityData *)(DAT_1458d0aa8))->UnregisterDynamicObject((NiAVObject *)(*(uint8_t **)(self + 0x30)));
    v3 = *(int64_t **)(self + 0x30);
    if (v3 != (int64_t *)0x0) {
        *(uint64_t *)(self + 0x30) = 0;
        v1 = v3 + 1;
        decref_18(v1, v3);
    }
    v3 = *(int64_t **)(self + 0x30);
    if (v3 != (int64_t *)0x0) {
        v1 = v3 + 1;
        if (_InterlockedDecrement((long *)&*(int *)v1) == 0) {
            (*(void (**)(int64_t *))(*v3 + 8))(v3);
        }
    }
    BSTempEffect_dtor((uint8_t *)self);
    return;
}
}   // namespace f4m_14072f610

// @f4 0x14072f6b0
// BSTempEffectDebris::InitHavok   bstempeffectdebris.cpp:241
namespace f4m_14072f6c0 {
class NiNode;
class Actor;
class BSFadeNode;
class bhkNPCollisionObject;

class NiAVObject {
public:
    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual NiNode* IsNode();
    virtual void V05();
    virtual BSFadeNode* IsFadeNode();

    bool GetSelectiveUpdate() const { return ((uiFlags >> 14) & 1) != 0; }

    char objectState[0x100];
    unsigned __int64 uiFlags;
};

class NiNode : public NiAVObject {
public:
    NiAVObject* GetAt(unsigned int i) const
    {
        if (usChildSize > i)
            return pChildren[i];
        return 0;
    }

    char nodeState[0x10];
    void* childVtable;
    NiAVObject** pChildren;
    unsigned short usChildMax;
    unsigned short usChildSize;
};

class BSFadeNode : public NiNode {
};

class bhkNPCollisionObject {
public:
    static bhkNPCollisionObject* GetbhkNPCollisionObject(NiAVObject* apObj) throw();
};

class CFilter {
public:
    CFilter() {}
    unsigned short GetSystemGroup() const { return static_cast<unsigned short>(uiFilter >> 16); }
    unsigned int uiFilter;
};

class hknpBSWorld;
class bhkWorld {
public:
    bool AddObjectsAndMoveController(NiAVObject* apObject, NiAVObject* apRoot) throw();
    static bool SetCollisionGroup(NiAVObject* apObject, unsigned int aiGroup, bool abRecurse, bool abForce) throw();

    char worldState[0x60];
    hknpBSWorld* world;
};

extern __declspec(thread) bool bhkAutoWorldMark_UseEmptyMarks;
extern void hknpBSWorld_markForWrite(hknpBSWorld const* self) throw();
extern void hknpBSWorld_unmarkForRead(hknpBSWorld const* self) throw();
extern void hknpBSWorld_unmarkForWrite(hknpBSWorld const* self) throw();

struct WorldLock {
    enum Mode { Read, Write, None };
    hknpBSWorld* world;
    Mode mode;
    WorldLock(bhkWorld* owner) throw() : mode(Write)
    {
        if (!bhkAutoWorldMark_UseEmptyMarks) {
            world = owner ? owner->world : 0;
            if (world)
                hknpBSWorld_markForWrite(world);
        } else {
            world = 0;
            mode = None;
        }
    }
    ~WorldLock() throw()
    {
        if (world) {
            if (mode == Read)
                hknpBSWorld_unmarkForRead(world);
            else
                hknpBSWorld_unmarkForWrite(world);
        }
    }
};

class TESObjectCELL {
public:
    bhkWorld* GetHavokWorld() throw();
};

class TESForm {
public:
    virtual ~TESForm();
    char formState[0x12];
    unsigned char formType;
};

class TESObjectREFR : public TESForm {
public:
    Actor* AsActor() { return formType == 0x41 ? (Actor*)this : 0; }
};

class Actor : public TESObjectREFR {
public:
    CFilter GetCollisionFilter() const throw();
};

class BSTempEffect {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
    virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
    virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
    virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
    virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
    virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
    virtual void V20(); virtual void V21(); virtual void V22(); virtual void V23();
    virtual void V24(); virtual void V25(); virtual void V26(); virtual void V27();
    virtual void V28(); virtual void V29(); virtual void V2a(); virtual void V2b();
    virtual NiAVObject* Get3D() const throw();

    unsigned int uiRefCount;
    unsigned int uiPad0c;
    float fLifetime;
    TESObjectCELL* pCell;
    char effectState[0x10];
};

class BSTempEffectDebris : public BSTempEffect {
public:
    void InitHavok(TESObjectREFR* apSourceRef);

    NiAVObject* sp3D;
    const char* pFilename;
    bool bUseDebrisCounter;
    bool bForceDelete;
    bool b1stPerson;
};

// src: PC_PDB_2019 0x14072f6c0
void BSTempEffectDebris::InitHavok(TESObjectREFR* apSourceRef)
{
    NiAVObject* p3D = Get3D();
    NiAVObject* pObject = p3D;
    if (!p3D)
        return;

    
    BSFadeNode* pFadeNode = p3D->GetSelectiveUpdate() ? p3D->IsFadeNode() : 0;
    if (pFadeNode) {
        pObject = pFadeNode->GetAt(0);
    } else {
        NiNode* pNode = p3D->IsNode();
        if (!bhkNPCollisionObject::GetbhkNPCollisionObject(p3D) && pNode && pNode->usChildSize != 0) {
            NiAVObject* pChild = pNode->pChildren[0];
            if (pChild) {
                pObject = pChild;
                if (!bhkNPCollisionObject::GetbhkNPCollisionObject(pChild)) {
                    pChild = pNode->GetAt(1);
                    if (pChild)
                        pObject = pChild;
                }
            }
        }
    }

    if (!pObject || !pCell)
        return;

    bhkWorld* pWorld = pCell->GetHavokWorld();
    if (!pWorld)
        return;

    WorldLock lock(pWorld);
    pWorld->AddObjectsAndMoveController(pObject, p3D);
    Actor* pActor = apSourceRef ? apSourceRef->AsActor() : 0;
    if (pActor)
        bhkWorld::SetCollisionGroup(pObject, pActor->GetCollisionFilter().GetSystemGroup(), true, true);
}
}   // namespace f4m_14072f6c0

// @f4 0x14072f9d0
// BSTempEffectDebris::Get3D   bstempeffectdebris.cpp:355
namespace f4m_14072f9e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    void* unk30;
};

void* BSTempEffectDebris_Get3D(UnkObject* self) {
    return self->unk30;
}
}   // namespace f4m_14072f9e0

// @f4 0x14072f9e0
// BSTempEffectDebris::AddtoDebrisCounter   bstempeffectdebris.cpp:305
namespace f4m_14072f9f0 {
// A node of the global doubly-linked list.  src: reasoned from the field accesses.
struct ListNode {
    ListNode* next;   // +0x00
    ListNode* prev;   // +0x08
    void*     value;  // +0x10
};

// The global pool whose second virtual slot hands out a fresh node.  src: reasoned.
struct NodeAllocator {
    virtual void*     slot0();
    virtual ListNode* allocate();
};

extern NodeAllocator BSTempEffectDebris_DebrisLimitList;  // allocator object (vtable at +0)
extern ListNode*     DAT_143743928;  // list head
extern ListNode*     DAT_143743930;  // list tail
extern uint32_t      DAT_143743938;  // element count

// BSTempEffectDebris_AddtoDebrisCounter: insert value at the head of the global list.
// Name unknown; kept as the address placeholder (Q9).
void BSTempEffectDebris_AddtoDebrisCounter(void* value) {
    if (!value)
        return;

    NodeAllocator* allocator = &BSTempEffectDebris_DebrisLimitList;
    ListNode* node = allocator->allocate();
    node->value = value;
    node->prev = nullptr;
    node->next = DAT_143743928;

    if (DAT_143743928) {
        DAT_143743928->prev = node;
        ++DAT_143743938;
        DAT_143743928 = node;
    } else {
        ++DAT_143743938;
        DAT_143743930 = node;
        DAT_143743928 = node;
    }
}
}   // namespace f4m_14072f9f0

// @f4 0x14072fa60
// BSTempEffectDebris::RemoveFromDebrisCounter   bstempeffectdebris.cpp:315
namespace f4m_14072fa70 {
// A node of the global list: next, previous and the item.
struct GlobalListNode {
    GlobalListNode* next;   // 00
    GlobalListNode* prev;   // 08
    void* item;             // 10
};

// The global list: its node allocator interface (slot 2 frees a node), head, tail and count.
class GlobalList {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void FreeNode(GlobalListNode* node);  // 2

    GlobalListNode* head;   // 08
    GlobalListNode* tail;   // 10
    uint32_t count;         // 18
};

extern GlobalList BSTempEffectDebris_DebrisLimitList;  // the list

// The list as its node allocator interface.
inline GlobalList* GlobalListAllocator()
{
    return &BSTempEffectDebris_DebrisLimitList;
}

// src: reasoned name (removes an item from a global list; the real name is not known yet).
// Removes the last node holding the item (searching from the tail), relinking its neighbours or the list's ends,
// and frees it.
void BSTempEffectDebris_RemoveFromDebrisCounter(void* item)
{
    if (!item || !BSTempEffectDebris_DebrisLimitList.count) {
        return;
    }
    GlobalListNode* tail = BSTempEffectDebris_DebrisLimitList.tail;
    bool removed = false;
    GlobalListNode* node = tail;
    while (node && !removed) {
        if (node->item == item) {
            GlobalListNode* head = BSTempEffectDebris_DebrisLimitList.head;
            GlobalListNode* current = node;
            if (node == head) {
                GlobalListNode* newHead = head->next;
                node = node->next;
                BSTempEffectDebris_DebrisLimitList.head = newHead;
                if (BSTempEffectDebris_DebrisLimitList.head) {
                    BSTempEffectDebris_DebrisLimitList.head->prev = NULL;
                } else {
                    BSTempEffectDebris_DebrisLimitList.tail = NULL;
                }
                GlobalListAllocator()->FreeNode(head);
            } else if (node == tail) {
                BSTempEffectDebris_DebrisLimitList.tail = tail->prev;
                node = NULL;
                if (BSTempEffectDebris_DebrisLimitList.tail) {
                    BSTempEffectDebris_DebrisLimitList.tail->next = NULL;
                } else {
                    BSTempEffectDebris_DebrisLimitList.head = NULL;
                }
                GlobalListAllocator()->FreeNode(tail);
            } else {
                GlobalListNode* prev = node->prev;
                GlobalListNode* next = node->next;
                node = next;
                if (prev) {
                    prev->next = next;
                }
                if (next) {
                    next->prev = prev;
                }
                GlobalListAllocator()->FreeNode(current);
            }
            --BSTempEffectDebris_DebrisLimitList.count;
            tail = BSTempEffectDebris_DebrisLimitList.tail;
            removed = true;
        } else {
            node = node->prev;
        }
    }
}
}   // namespace f4m_14072fa70

// @f4 0x14072fb80
// BSTempEffectDebris::LimitDebrisObjects   bstempeffectdebris.cpp:336
namespace f4m_14072fb90 {
struct QueueItem {
    uint8_t unk00[0x41];
    bool expired;
};

struct QueueNode {
    void* unk00;
    QueueNode* next;
    QueueItem* item;
};

struct ItemQueue {
    QueueNode* head;
    uint32_t count;
};

extern ItemQueue DAT_143743930;
extern uint32_t DAT_143727698;

// Marks the oldest items beyond the limit as expired.
void BSTempEffectDebris_LimitDebrisObjects() {
    uint32_t count = DAT_143743930.count;
    if (count && count > DAT_143727698) {
        int32_t excess = count - DAT_143727698;
        for (QueueNode* node = DAT_143743930.head; node && excess > 0; node = node->next) {
            QueueItem* item = node->item;
            if (item) {
                item->expired = true;
                --excess;
            }
        }
    }
}
}   // namespace f4m_14072fb90

// @f4 0x14072fbd0
// <lambda_aab271de8951d9e021d628a84cfb2b52>::<lambda_aab271de8951d9e021d628a84cfb2b52>   bsqueuedresourcecollection.h:216
namespace f4m_14072fbe0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_aab271de_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_14072fbe0

// @f4 0x14072fbe0
// <lambda_aab271de8951d9e021d628a84cfb2b52>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072fbf0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_aab271de_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072fbf0

// @f4 0x14072fc60
// <lambda_e6675e91324c0b26c6570aac9f8c8a5e>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072fc70 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e6675e91_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072fc70

// @f4 0x14072fcf0
// <lambda_f57227a33c00bbbcc288b2fe0bcfd35b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072fd00 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_f57227a3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14072fd00

// @f4 0x14072fd10
// <lambda_f57227a33c00bbbcc288b2fe0bcfd35b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072fd20 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_f57227a3(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14072fd20

// @f4 0x14072fd60
// <lambda_2a5ef3b933836eaff32fd0b8f5670f5f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072fd70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a5ef3b9_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072fd70

// @f4 0x14072fdb0
// <lambda_2a5ef3b933836eaff32fd0b8f5670f5f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072fdc0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2a5ef3b9(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_14072fdc0

// @f4 0x14072feb0
// BSList<BSTempEffectDebris *>::~BSList<BSTempEffectDebris *>
namespace f4m_14072fec0 {
extern "C" void* DAT_142cfd2f8;
extern "C" void* DAT_142cfd2d8;

struct BSListBase_14072fec0 {
    void* vtable;
    void* head;
    void* unk10;
    uint32_t count;
};

struct Node_14072fec0 {
    Node_14072fec0* next;
};

extern "C" void BSList_dtor(BSListBase_14072fec0* self)
{
    Node_14072fec0* node = static_cast<Node_14072fec0*>(self->head);
    self->vtable = &DAT_142cfd2f8;
    if (node != nullptr) {
        do {
            void** vtbl = *reinterpret_cast<void***>(self);
            Node_14072fec0* cur = node;
            node = node->next;
            typedef void (*FreeFn)(void*, void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vtbl[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &DAT_142cfd2d8;
}
}   // namespace f4m_14072fec0

// @f4 0x14072ff20
// BSPointerListBase<BSTempEffectDebris *>::~BSPointerListBase<BSTempEffectDebris *>   bslist.inl:267
namespace f4m_14072ff30 {
extern "C" void* DAT_142cfd2f8;
extern "C" void* DAT_142cfd2d8;

struct BSListBase_14072fec0 {
    void* vtable;
    void* head;
    void* unk10;
    uint32_t count;
};

struct Node_14072fec0 {
    Node_14072fec0* next;
};

extern "C" void BSPointerListBase_dtor(BSListBase_14072fec0* self)
{
    Node_14072fec0* node = static_cast<Node_14072fec0*>(self->head);
    self->vtable = &DAT_142cfd2f8;
    if (node != nullptr) {
        do {
            void** vtbl = *reinterpret_cast<void***>(self);
            Node_14072fec0* cur = node;
            node = node->next;
            typedef void (*FreeFn)(void*, void*);
            FreeFn fn = reinterpret_cast<FreeFn>(vtbl[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &DAT_142cfd2d8;
}
}   // namespace f4m_14072ff30

// @f4 0x14072ff80
// BSList<BSTempEffectDebris *>::`scalar deleting destructor'
namespace f4m_14072ff90 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142cfd2f8;
extern "C" void* DAT_142cfd2d8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14072ff90 {
    Node_14072ff90* next;
};

struct Cls_14072ff90 {
    void* vtable;
    Node_14072ff90* head;
    void* unk10;
    uint32_t count;
};

extern "C" Cls_14072ff90* BSList_scalar_deleting_destructor(Cls_14072ff90* self, uint32_t flags)
{
    Node_14072ff90* node = self->head;
    self->vtable = &DAT_142cfd2f8;
    if (node != nullptr) {
        do {
            void** vt = *reinterpret_cast<void***>(self);
            Node_14072ff90* cur = node;
            node = node->next;
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vt[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &DAT_142cfd2d8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_14072ff90

// @f4 0x140730030
// BSListBase<BSTempEffectDebris *>::`scalar deleting destructor'
namespace f4m_140730040 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cfd2d8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSListBase_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cfd2d8;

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
}   // namespace f4m_140730040

// @f4 0x140730080
// BSPointerListBase<BSTempEffectDebris *>::`scalar deleting destructor'
namespace f4m_140730090 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void* DAT_142cfd2f8;
extern "C" void* DAT_142cfd2d8;
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14072ff90 {
    Node_14072ff90* next;
};

struct Cls_14072ff90 {
    void* vtable;
    Node_14072ff90* head;
    void* unk10;
    uint32_t count;
};

extern "C" Cls_14072ff90* BSPointerListBase_scalar_deleting_destructor(Cls_14072ff90* self, uint32_t flags)
{
    Node_14072ff90* node = self->head;
    self->vtable = &DAT_142cfd2f8;
    if (node != nullptr) {
        do {
            void** vt = *reinterpret_cast<void***>(self);
            Node_14072ff90* cur = node;
            node = node->next;
            typedef void (*Fn)(void*, void*);
            Fn fn = reinterpret_cast<Fn>(vt[2]);
            fn(self, cur);
        } while (node != nullptr);
    }
    self->count = 0;
    self->head = nullptr;
    self->unk10 = nullptr;
    self->vtable = &DAT_142cfd2d8;
    if (flags & 1) {
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140730090

// @f4 0x140730130
// BSTempEffectDebris::`scalar deleting destructor'
namespace f4m_140730140 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTempEffectDebris_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTempEffectDebris_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSTempEffectDebris_dtor(apArg1, apArg2);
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
}   // namespace f4m_140730140

// @f4 0x140730190
// BSPointerListBase<BSTempEffectDebris *>::AddHead   bslist.inl:438
namespace f4m_1407301a0 {
class DispatchInterface1407301a0_13 {
public:
    virtual void ReservedSlot0() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t BSPointerListBase_AddHead(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1407301a0_13*>(arg1)->Invoke();
    const uint64_t value3 = *reinterpret_cast<const uint64_t*>(arg2);
    *reinterpret_cast<uint64_t*>(callResult1 + 0x10) = value3;
    *reinterpret_cast<uint64_t*>(callResult1 + 0x8) = 0;
    const uint64_t value6 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    *reinterpret_cast<uint64_t*>(callResult1) = value6;
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x8);
    if (!(value8 == 0)) {
        *reinterpret_cast<uint64_t*>(value8 + 0x8) = callResult1;
        *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) + 1);
        *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
        return callResult1;
    }
    *reinterpret_cast<uint32_t*>(arg1 + 0x18) = (*reinterpret_cast<const uint32_t*>(arg1 + 0x18) + 1);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = callResult1;
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = callResult1;
    return callResult1;
}
}   // namespace f4m_1407301a0

// @f4 0x140730230
// BSPointerListBase<BSTempEffectDebris *>::DeleteItem   bslist.inl:283
namespace f4m_140730240 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void BSPointerListBase_DeleteItem(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_140730240

// @f4 0x1407302b0
// BSTempEffectDebris::GetRTTI   bstempeffectdebris.h:47
namespace f4m_1407302c0 {
struct NiRTTI;
extern const NiRTTI BSTempEffectDebris_ms_RTTI;

class BSTempEffectDebris {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSTempEffectDebris::GetRTTI() const
{
    return &BSTempEffectDebris_ms_RTTI;
}
}   // namespace f4m_1407302c0

// @f4 0x1407302c0
// BSListBase<BSTempEffectDebris *>::GetSize   bslist.inl:40
namespace f4m_1407302d0 {
struct Object_1407302d0
{
    uint8_t unk00[0x18];
    uint32_t value; // 0x18
};

// Returns the 32-bit field at offset 0x18.
uint32_t BSListBase_GetSize(const Object_1407302d0* object)
{
    return object->value;
}
}   // namespace f4m_1407302d0

// @f4 0x1407302d0
// BSListBase<BSTempEffectDebris *>::GetTailPos   bslist.inl:74
namespace f4m_1407302e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* BSListBase_GetTailPos(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_1407302e0

// @f4 0x1407302e0
// BSTempEffectDebris::GetType   bstempeffectdebris.h:63
namespace f4m_1407302f0 {
// src: RTTI .?AVBSTempEffectDebris@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BSTempEffectDebris {
public:
    virtual uint32_t BSTempEffectDebris_GetType();  // vtable slot 47
};

// Returns the constant 5 for this class.
uint32_t BSTempEffectDebris::BSTempEffectDebris_GetType()
{
    return 5;
}
}   // namespace f4m_1407302f0

// @f4 0x1407302f0
// BSListBase<BSTempEffectDebris *>::IsEmpty   bslist.inl:46
namespace f4m_140730300 {
// BSListBase_IsEmpty: whether the 32-bit value at +0x18 is zero.
// src: reasoned (name unknown)
struct Object_140730300 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint32_t value;  // 18

    bool BSListBase_IsEmpty();
};

bool Object_140730300::BSListBase_IsEmpty()
{
    return value == 0;
}
}   // namespace f4m_140730300

// @f4 0x140730300
// BSPointerListBase<BSTempEffectDebris *>::NewItem   bslist.inl:277
namespace f4m_140730310 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSPointerListBase_NewItem()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    return MemoryManager_Allocate(&DAT_1438cc980, 24, 0, false);
}
}   // namespace f4m_140730310

// @f4 0x140730340
// BSListBase<BSTempEffectDebris *>::RemoveAll   bslist.inl:52
namespace f4m_140730350 {
// Layout of BSListItem from PDB 1.10.155 (src: data/pdb155_types.h)
struct BSListItem
{
    BSListItem *m_pkNext;   // 0x00
    BSListItem *m_pkPrev;   // 0x08
    void *m_element;        // 0x10
};

// Layout of BSListBase from PDB 1.10.155 (src: data/pdb155_types.h)
// VTable slots:
//   0: dtr_BSListBase (destructor)
//   1: NewItem
//   2: DeleteItem
struct BSListBase
{
    virtual ~BSListBase();              // 0x00 slot 0
    virtual BSListItem *NewItem();      // slot 1
    virtual void DeleteItem(BSListItem *); // slot 2
    BSListItem *m_pkHead;               // 0x08
    BSListItem *m_pkTail;               // 0x10
    unsigned int m_uiCount;             // 0x18
};

// BSListBase_RemoveAll: BSListBase<BSTempEffectDebris *>::RemoveAll  // src: PDB 1.10.155
void BSListBase_RemoveAll(BSListBase *apList)
{
    BSListItem *pkCurrent = apList->m_pkHead;
    while (pkCurrent != nullptr)
    {
        BSListItem *pkItem = pkCurrent;
        pkCurrent = pkCurrent->m_pkNext;
        apList->DeleteItem(pkItem);
    }
    apList->m_uiCount = 0;
    apList->m_pkHead = nullptr;
    apList->m_pkTail = nullptr;
}
}   // namespace f4m_140730350

// @f4 0x140730390
// BSPointerListBase<BSTempEffectDebris *>::RemoveHead   bslist.inl:333
namespace f4m_1407303a0 {
// Adapted from the saved reviewed reference; original concrete FO4 type is unknown.
struct Node { Node* next; Node* previous; void* data; };
struct List {
 virtual void slot0(); virtual void slot1(); virtual void release(Node*);
 Node* head; Node* tail; unsigned int count;
 void* BSPointerListBase_RemoveHead();
};
void* List::BSPointerListBase_RemoveHead() {
 Node* item=head; head=head->next;
 if(head) head->previous=0; else tail=0;
 void* result=item->data; release(item); --count; return result;
}
}   // namespace f4m_1407303a0

// @f4 0x1407303e0
// BSPointerListBase<BSTempEffectDebris *>::RemovePos   bslist.inl:379
namespace f4m_1407303f0 {
class BSTempEffectDebris;

template <class T>
struct BSPointerListItem
{
	BSPointerListItem* m_pkNext;  // 00
	BSPointerListItem* m_pkPrev;  // 08
	T m_element;                  // 10
};

template <class T>
class BSPointerListBase
{
public:
	typedef BSPointerListItem<T> Item;
	virtual void Unk00();
	virtual void Unk01();
	virtual void DeleteItem(Item* pkItem);  // 10

	T RemovePos(void*& kPos);

	Item* m_pkHead;      // 08
	Item* m_pkTail;      // 10
	unsigned m_uiCount;  // 18
};

// src: PC_PDB_2019 0x1407303f0
template <>
BSTempEffectDebris* BSPointerListBase<BSTempEffectDebris*>::RemovePos(void*& kPos)
{
	Item* pkNode = static_cast<Item*>(kPos);
	if (pkNode == m_pkHead) {
		kPos = pkNode->m_pkNext;
		pkNode = m_pkHead;
		m_pkHead = pkNode->m_pkNext;
		if (m_pkHead)
			m_pkHead->m_pkPrev = 0;
		else
			m_pkTail = 0;
	} else if (pkNode == m_pkTail) {
		kPos = 0;
		pkNode = m_pkTail;
		m_pkTail = pkNode->m_pkPrev;
		if (m_pkTail)
			m_pkTail->m_pkNext = 0;
		else
			m_pkHead = 0;
	} else {
		Item* pkPrev = pkNode->m_pkPrev;
		Item* pkNext = pkNode->m_pkNext;
		kPos = pkNext;
		if (pkPrev)
			pkPrev->m_pkNext = pkNext;
		if (pkNext)
			pkNext->m_pkPrev = pkPrev;
	}
	BSTempEffectDebris* element = pkNode->m_element;
	DeleteItem(pkNode);
	m_uiCount--;
	return element;
}
}   // namespace f4m_1407303f0

// @f4 0x140730480
// BSPointerListBase<BSTempEffectDebris *>::RemoveTail   bslist.inl:356
namespace f4m_140730490 {
struct Node_140730490 {
    Node_140730490* prev;
    Node_140730490* next;
    void* data;
};

struct List_140730490 {
    void** vtable;
    Node_140730490* head;
    Node_140730490* tail;
    uint32_t count;
};

extern "C" void* BSPointerListBase_RemoveTail(List_140730490* self)
{
    Node_140730490* node = self->tail;
    self->tail = node->next;
    if (self->tail != nullptr) {
        self->tail->prev = nullptr;
    } else {
        self->head = nullptr;
    }
    void* result = node->data;
    void** vt = self->vtable;
    reinterpret_cast<void(*)(List_140730490*, Node_140730490*)>(vt[2])(self, node);
    self->count--;
    return result;
}
}   // namespace f4m_140730490

// @f4 0x142a63d10
// `dynamic initializer for 'BSTempEffectDebris::DebrisLimitList''   bstempeffectdebris.cpp:62
namespace f4m_142a63d20 {
void destroy_DebrisLimitList();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object BSTempEffectDebris_DebrisLimitList is statically initialised with the BSList<BSTempEffectDebris*> vtable)
// Registers the exit-time destructor of that BSList<BSTempEffectDebris*> object.
int RegisterExitDestructor_BSList_BSTempEffectDebris()
{
    return atexit_f(destroy_DebrisLimitList);
}
}   // namespace f4m_142a63d20

// @f4 0x142a63d20
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a63d30 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a63d30

// @f4 0x142a63d50
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a63d60 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a63d60

// @f4 0x142a63d60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a63d70 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a63d70

// @f4 0x142a63d70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a63d80 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a63d80

// @f4 0x142a63d80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a63d90 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a63d90

// @f4 0x142a63d90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a63da0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a63da0

// @f4 0x142a63da0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a63db0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a63db0

// @f4 0x142a63db0
// `dynamic initializer for 'BSTempEffectDebris::ms_RTTI''   bstempeffectdebris.cpp:60
namespace f4m_142a63dc0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration BSTempEffectDebris_ms_RTTI;
extern TypeInfo BSTempEffect_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the BSTempEffectDebris type by name.  src: STRING "BSTempEffectDebris"
void init_ms_RTTI()
{
    NiRTTI_ctor(&BSTempEffectDebris_ms_RTTI, "BSTempEffectDebris", &BSTempEffect_ms_RTTI);
}
}   // namespace f4m_142a63dc0

// @f4 0x142a63dd0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a63de0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a63de0

// @f4 0x142a63df0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a63e00 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a63e00

// @f4 0x142a63e10
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a63e20 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a63e20

// @f4 0x142a63e20
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a63e30 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a63e30

// @f4 0x142a63e40
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a63e50 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a63e50

// @f4 0x142a63e60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a63e70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a63e70

// @f4 0x142a63e80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a63e90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a63e90

// @f4 0x142a63ea0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a63eb0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05e94;
extern float DAT_145a05e98;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05e94 = fBS2HkScaleSC_f;
    DAT_145a05e98 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a63eb0

// @f4 0x142a63ed0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a63ee0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05e84;
extern float DAT_145a05e88;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05e84 = fHk2BSScaleSC;
    DAT_145a05e88 = fHk2BSScaleSC;
}
}   // namespace f4m_142a63ee0

// @f4 0x142bbd2b0
// `dynamic atexit destructor for 'BSTempEffectDebris::DebrisLimitList''
namespace f4m_142bbd2c0 {
struct Node_142bbd2c0 {
    Node_142bbd2c0* next;                                       
};

struct VTable_142bbd2c0 {
    void* unk00;                                                
    void* unk08;                                                
    void (*unk10)(void* list, Node_142bbd2c0* node);             
};

extern VTable_142bbd2c0* BSTempEffectDebris_DebrisLimitList;
extern Node_142bbd2c0* DAT_143743928;
extern Node_142bbd2c0* DAT_143743930;
extern uint32_t DAT_143743938;
extern VTable_142bbd2c0 DAT_142cfd2f8;
extern VTable_142bbd2c0 DAT_142cfd2d8;

void destroy_DebrisLimitList()
{
    Node_142bbd2c0* node = DAT_143743928;
    BSTempEffectDebris_DebrisLimitList = &DAT_142cfd2f8;
    while (node != 0) {
        Node_142bbd2c0* current = node;
        node = node->next;
        BSTempEffectDebris_DebrisLimitList->unk10(&BSTempEffectDebris_DebrisLimitList, current);
    }
    DAT_143743938 = 0;
    DAT_143743928 = 0;
    DAT_143743930 = 0;
    BSTempEffectDebris_DebrisLimitList = &DAT_142cfd2d8;
}
}   // namespace f4m_142bbd2c0

// @f4 0x142bbd320
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbd330 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bbd330

// @f4 0x142bbd380
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbd390 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbd390

// @f4 0x142bbd390
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbd3a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbd3a0

// @f4 0x142bbd3a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbd3b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbd3b0

// @f4 0x142bbd3b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbd3c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbd3c0

// @f4 0x142bbd3c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbd3d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbd3d0
