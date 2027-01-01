#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <string.h>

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
