#include "f4_common.h"
#include <intrin.h>
#include "MemoryManager.h"
#include <atomic>
#include <stdint.h>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x1408216d0
// SimpleAnimationGraphManagerHolder::SimpleAnimationGraphManagerHolder   simpleanimationgraphmanagerholder.cpp:65
namespace f4m_1408216e0 {
struct Object
{
	void** pVtable;
	unsigned __int64 u8;
	unsigned __int64 u10;
};
extern void* DAT_142d05f38[];
void IAnimationGraphManagerHolder_ctor(Object* apThis);

Object* SimpleAnimationGraphManagerHolder_ctor(Object* apThis)
{
	IAnimationGraphManagerHolder_ctor(apThis);
	apThis->pVtable = DAT_142d05f38;
	apThis->u8 = 0;
	apThis->u10 = 0;
	return apThis;
}
}   // namespace f4m_1408216e0

// @f4 0x140821710
// SimpleAnimationGraphManagerHolder::~SimpleAnimationGraphManagerHolder   simpleanimationgraphmanagerholder.cpp:70
namespace f4m_140821720 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    void* m0; // +0x0
    Object2* m8; // +0x8
    Object3* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    int m8; // +0x8
};

struct Object3
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
};


extern unsigned char DAT_142d05f38[];
void IAnimationGraphManagerHolder_dtor(void*);
void SimpleAnimationGraphManagerHolder_ClearLoadingTask(Object*);

void SimpleAnimationGraphManagerHolder_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142d05f38;
    SimpleAnimationGraphManagerHolder_ClearLoadingTask(apArg1);
    if (apArg1->m8 != 0)
    {
        Object2* value2 = apArg1->m8;
        apArg1->m8 = 0;
        long count0 = _InterlockedDecrement((long*)&value2->m8);
        if (count0 == 0)
        {
            value2->vf0(1);
        }
    }
    if (apArg1->m10 != 0)
    {
        Object3* value4 = apArg1->m10;
        if (_InterlockedDecrement((long*)&apArg1->m10->m30) == 0)
        {
            value4->vf0(1);
        }
    }
    if (apArg1->m8 != 0)
    {
        Object2* value6 = apArg1->m8;
        if (_InterlockedDecrement((long*)&apArg1->m8->m8) == 0)
        {
            value6->vf0(1);
        }
    }
    IAnimationGraphManagerHolder_dtor(apArg1);
}
}   // namespace f4m_140821720

// @f4 0x140821a70
// SimpleAnimationGraphManagerHolder::HasAnimationLoadingTask   simpleanimationgraphmanagerholder.cpp:118
namespace f4m_140821a80 {
// SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask: whether the pointer at +0x10 is set.
// src: reasoned (name unknown)
struct Object_140821a80 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    void*    value;  // 10

    bool SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask();
};

bool Object_140821a80::SimpleAnimationGraphManagerHolder_HasAnimationLoadingTask()
{
    return value != 0;
}
}   // namespace f4m_140821a80

// @f4 0x140821a80
// SimpleAnimationGraphManagerHolder::IsAnimationLoadingComplete   simpleanimationgraphmanagerholder.cpp:125
namespace f4m_140821a90 {
// src: reasoned name. The fields this function touches.
struct Record_140821a90 {
    char unk0[0x310];
    uint32_t state;  // 310
};

// src: reasoned name. An object holding the record at +0x10.
struct StateHolder {
    char unk00[0x10];
    Record_140821a90* record;  // 10
};

// src: reasoned name. True when there is no record or its state is 3.
bool SimpleAnimationGraphManagerHolder_IsAnimationLoadingComplete(const StateHolder* holder)
{
    Record_140821a90* record = holder->record;
    if (!record || record->state == 3) {
        return true;
    }
    return false;
}
}   // namespace f4m_140821a90

// @f4 0x140821aa0
// SimpleAnimationGraphManagerHolder::ClearAnimationLoadingTask   simpleanimationgraphmanagerholder.cpp:131
namespace f4m_140821ab0 {
void SimpleAnimationGraphManagerHolder_ClearLoadingTask();

void SimpleAnimationGraphManagerHolder_ClearAnimationLoadingTask(void)
{
    SimpleAnimationGraphManagerHolder_ClearLoadingTask();
    return;
}
}   // namespace f4m_140821ab0

// @f4 0x140821ab0
// SimpleAnimationGraphManagerHolder::GetAnimationGraphManagerImpl   simpleanimationgraphmanagerholder.cpp:140
namespace f4m_140821ac0 {
struct RefCounted_140821ac0 {
    void** vtable;
    volatile long refCount;
    uint32_t unk0c;
};

extern "C" bool SimpleAnimationGraphManagerHolder_GetAnimationGraphManagerImpl(RefCounted_140821ac0* self, RefCounted_140821ac0** other)
{
    RefCounted_140821ac0* incoming = *(RefCounted_140821ac0**)((uint8_t*)self + 8);
    RefCounted_140821ac0* cur = *other;
    if (incoming != cur) {
        if (incoming != nullptr) {
            _InterlockedIncrement(&incoming->refCount);
        }
        *other = incoming;
        if (cur != nullptr) {
            if (_InterlockedDecrement(&cur->refCount) == 0) {
                typedef void (*Dtor)(RefCounted_140821ac0*, int);
                Dtor dtor = reinterpret_cast<Dtor>(cur->vtable[0]);
                dtor(cur, 1);
            }
        }
    }
    return *other != nullptr;
}
}   // namespace f4m_140821ac0

// @f4 0x140821b00
// SimpleAnimationGraphManagerHolder::SetAnimationGraphManagerImpl   simpleanimationgraphmanagerholder.cpp:149
namespace f4m_140821b10 {
// Reference-counted object base: the count sits at +0x08 and the virtual
// destructor is the first vtable slot.
struct NiRefObject
{
    virtual void DeleteThis(int freeMemory);  // 0x00
    long refCount;                             // 0x08
};

// Smart pointer that keeps a reference on the object it holds.
template <class T>
class NiPointer
{
public:
    NiPointer& operator=(T* object)
    {
        T* old = m_pObject;
        if (object != old)
        {
            if (object)
                _InterlockedIncrement(&object->refCount);
            m_pObject = object;
            if (old && _InterlockedDecrement(&old->refCount) == 0)
                old->DeleteThis(1);
        }
        return *this;
    }

    T* m_pObject;  // 0x00
};

// Preloads the animation graph of a loaded object.
// src: RTTI ExtraAnimGraphPreload
class ExtraAnimGraphPreload
{
public:
    virtual bool SimpleAnimationGraphManagerHolder_SetAnimationGraphManagerImpl(NiPointer<NiRefObject>* graph);  // slot 5

    NiPointer<NiRefObject> m_spGraph;  // 0x08
};

void SimpleAnimationGraphManagerHolder_ClearLoadingTask(ExtraAnimGraphPreload* self);

bool ExtraAnimGraphPreload::SimpleAnimationGraphManagerHolder_SetAnimationGraphManagerImpl(NiPointer<NiRefObject>* graph)
{
    m_spGraph = graph->m_pObject;
    if (!m_spGraph.m_pObject)
        SimpleAnimationGraphManagerHolder_ClearLoadingTask(this);
    return true;
}
}   // namespace f4m_140821b10

// @f4 0x140821b60
// SimpleAnimationGraphManagerHolder::ConstructAnimationGraph   simpleanimationgraphmanagerholder.cpp:159
namespace f4m_140821b70 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

class Graph_140821b70
{
public:
    virtual void* Delete(uint32_t flags);

    uint32_t pad08;
    char body[0x3c4];
};

Graph_140821b70* BShkbAnimationGraph_ctor(Graph_140821b70* self, int a, int b);

class Holder_140821b70
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool SimpleAnimationGraphManagerHolder_ConstructAnimationGraph(Graph_140821b70** out);
};

bool Holder_140821b70::SimpleAnimationGraphManagerHolder_ConstructAnimationGraph(Graph_140821b70** out)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Graph_140821b70* graph = (Graph_140821b70*)((MemoryManager*)&DAT_1438cc980)->Allocate(0x3d0, 0x10, true);
    Graph_140821b70* created = graph ? BShkbAnimationGraph_ctor(graph, 0, 0) : 0;
    Graph_140821b70* old = *out;
    if (created != old)
    {
        if (created)
            _InterlockedIncrement((long*)&created->pad08);
        *out = created;
        if (old && _InterlockedDecrement((long*)&old->pad08) == 0)
            old->Delete(1);
    }
    return *out != 0;
}
}   // namespace f4m_140821b70

// @f4 0x140821c00
// SimpleAnimationGraphManagerHolder::BackgroundTaskFinishedLoading   simpleanimationgraphmanagerholder.cpp:165
namespace f4m_140821c10 {
// Does nothing (an empty override or callback).
void SimpleAnimationGraphManagerHolder_BackgroundTaskFinishedLoading()
{
}
}   // namespace f4m_140821c10

// @f4 0x140821c10
// SimpleAnimationGraphManagerHolder::ClearLoadingTask   simpleanimationgraphmanagerholder.cpp:169
namespace f4m_140821c20 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0(int);
    uint8_t pad8[0x28];
    int m30; // +0x30
    uint8_t pad34[0x2dc];
    int m310; // +0x310
};


void IAnimationGraphManagerLoadingTask_CancelLoadingTask(void*);
extern "C" __declspec(dllimport) void __stdcall Sleep(int);

void SimpleAnimationGraphManagerHolder_ClearLoadingTask(Object* apArg1)
{
    if (apArg1->m10 != 0)
    {
        if (apArg1->m10->m310 != 3)
        {
            IAnimationGraphManagerLoadingTask_CancelLoadingTask(apArg1->m10);
        }
        if (apArg1->m10->m310 != 4)
        {
            int cur = 0;
            while (apArg1->m10->m310 != 3)
            {
                int value4;
                int value5;
                if ((unsigned int)cur < 0x2710)
                {
                    value4 = cur + 1;
                    value5 = 0;
                }
                else
                {
                    value4 = cur;
                    value5 = 1;
                }
                Sleep(value5);
                cur = value4;
            }
        }
    }
    if (apArg1->m10 != 0)
    {
        Object2* value6 = apArg1->m10;
        apArg1->m10 = 0;
        long count0 = _InterlockedDecrement((long*)&value6->m30);
        if (count0 == 0)
        {
            value6->vf0(1);
            return;
        }
    }
}
}   // namespace f4m_140821c20

// @f4 0x140821cc0
// <lambda_add39a4f5632da4f540e80adbdb792b4>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140821cd0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_add39a4f_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140821cd0

// @f4 0x140821d50
// <lambda_16bc7d47edbffecb5d7d3a6fb185c823>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140821d60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_16bc7d47_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140821d60

// @f4 0x140821da0
// <lambda_16bc7d47edbffecb5d7d3a6fb185c823>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140821db0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_16bc7d47(ManagedObject* const& object)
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
}   // namespace f4m_140821db0

// @f4 0x140821e00
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_16bc7d47edbffecb5d7d3a6fb185c823> >   bsqueuedresourcecollection.h:192
namespace f4m_140821e10 {
struct RefTarget {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    volatile uint32_t flags;
};

struct Slot {
    RefTarget* target;
    uint32_t field_08;
    uint32_t field_0c;
    uint32_t next;
    uint32_t field_14;
};

struct SlotArray {
    uint32_t capacity;
    Slot* heapSlots;

    Slot* at(uint32_t index)
    {
        Slot* base = (capacity & 0x80000000) ? reinterpret_cast<Slot*>(&heapSlots) : heapSlots;
        return base + index;
    }
};

struct SlotTable {
    uint8_t field_00[0x78];
    int32_t count;
    uint8_t field_7c[0xc];
    SlotArray slots;
    uint8_t field_98[0x30];
    uint32_t firstUsed;
};

extern char* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry(void* owner, RefTarget* target);

// Releases every used slot of the table in chain order and returns the remaining count.
int BSQueuedResourceCollection_ProcessBusyHandles(SlotTable* table)
{
    uint32_t& head = table->firstUsed;
    uint32_t index = head;
    if (index != 0xffffffff) {
        do {
            RefTarget* first = table->slots.at(index)->target;
            if (first) {
                uint32_t firstKind = first->flags & 0x70000000;
                if (firstKind == 0x10000000 || firstKind == 0x20000000) {
                    RefTarget* target = table->slots.at(index)->target;
                    char* owner = DAT_1438ccfd0;
                    uint32_t kind = target->flags & 0x70000000;
                    if (kind == 0x10000000 || kind == 0x20000000) {
                        BSResource_EntryDBBase_ForceLoadEntry(owner + 0x100, target);
                        target->flags;
                    }
                }
            }
            index = table->slots.at(index)->next;
            head = index;
            --table->count;
        } while (index != 0xffffffff);
    }
    return table->count;
}
}   // namespace f4m_140821e10

// @f4 0x140821f00
// BSQueuedResourceCollection<BSResource::EntryDB<BShkbHkxDB::DBTraits>,2>::ProcessBusyHandles<<lambda_add39a4f5632da4f540e80adbdb792b4> >   bsqueuedresourcecollection.h:192
namespace f4m_140821f10 {
// addr: 0x141c9e280
// src: reasoned name

extern "C" {
void BSResource_Streamer_RescheduleEntry(void*, void*, uint32_t);
}
extern void* DAT_1438ccfd0;

struct Element141c9e280 {
    void* item;
    uint64_t unk;
    uint32_t next;
};

struct Item141c9e280 {
    char pad[0xc];
    uint32_t state;
};

struct Group141c9e280 {
    char pad1[0x78];
    uint32_t count;
    char pad2[0xc];
    uint32_t flags;
    void* array;
    char pad3[0x30];
    uint32_t index;
};

uint32_t BSQueuedResourceCollection_ProcessBusyHandles_2(Group141c9e280* self, uint32_t* value)
{
    uint32_t* link = &self->index;
    uint32_t idx = *link;
    while (idx != 0xffffffffu) {
        std::atomic_thread_fence(std::memory_order_acquire);
        Element141c9e280* d1 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
        void* item = d1[idx].item;
        bool keep = false;
        if (item) {
            uint32_t state = ((Item141c9e280*)item)->state & 0x70000000u;
            if (state == 0x10000000u || state == 0x20000000u) {
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d2 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                void* item2 = d2[idx].item;
                if (item2) {
                    BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, item2, *value);
                }
                std::atomic_thread_fence(std::memory_order_acquire);
                Element141c9e280* d3 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
                link = &d3[idx].next;
                keep = true;
            }
        }
        if (!keep) {
            std::atomic_thread_fence(std::memory_order_acquire);
            Element141c9e280* d4 = (self->flags & 0x80000000u) ? (Element141c9e280*)&self->array : (Element141c9e280*)self->array;
            *link = d4[idx].next;
            --self->count;
        }
        idx = *link;
    }
    return self->count;
}
}   // namespace f4m_140821f10

// @f4 0x1408220d0
// SimpleAnimationGraphManagerLoadingTask::SimpleAnimationGraphManagerLoadingTask   simpleanimationgraphmanagerholder.cpp:36
namespace f4m_1408220e0 {
struct Object;

struct Object
{
	void** pVtable;
	char pad08[0x58];
	void** pVtable60;
	char pad68[0x2b0];
	unsigned __int64 u318;
};

extern void* DAT_142d06018[];
extern void* DAT_142d060e0[];
void IAnimationGraphManagerLoadingTask_ctor(Object*, unsigned __int64, unsigned int);

Object* SimpleAnimationGraphManagerLoadingTask_ctor(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned int auiArg3)
{
	IAnimationGraphManagerLoadingTask_ctor(apThis, auiArg2, (unsigned int)auiArg3);
	apThis->u318 = auiArg1;
	apThis->pVtable = DAT_142d06018;
	apThis->pVtable60 = DAT_142d060e0;
	return apThis;
}
}   // namespace f4m_1408220e0

// @f4 0x140822140
// SimpleAnimationGraphManagerLoadingTask::~SimpleAnimationGraphManagerLoadingTask   simpleanimationgraphmanagerholder.cpp:40
namespace f4m_140822150 {
extern "C" void* DAT_142d06018;
extern "C" void* DAT_142d060e0;
extern "C" void IAnimationGraphManagerLoadingTask_CancelLoadingTask(void* self);
extern "C" void IAnimationGraphManagerLoadingTask_dtor(void* self);

extern "C" void SimpleAnimationGraphManagerLoadingTask_dtor(void* self)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    int32_t state = *reinterpret_cast<int32_t*>(p + 0x34);
    *reinterpret_cast<void**>(p) = &DAT_142d06018;
    *reinterpret_cast<void**>(p + 0x60) = &DAT_142d060e0;
    if (state < 4) {
        IAnimationGraphManagerLoadingTask_CancelLoadingTask(self);
    }
    IAnimationGraphManagerLoadingTask_dtor(self);
}
}   // namespace f4m_140822150

// @f4 0x140822180
// NiPointer<SimpleAnimationGraphManagerLoadingTask>::operator=   nismartpointer.h:155
namespace f4m_140822190 {
struct RefCounted
{
	virtual void* Dtor(unsigned int auiFlags);
	char pad08[0x28];
	long iRefCount;
};

RefCounted** NiPointer_op_assign(RefCounted** apThis, RefCounted* apObject)
{
	RefCounted* pOld = *apThis;
	if (pOld != apObject)
	{
		if (apObject)
			_InterlockedIncrement(&apObject->iRefCount);
		*apThis = apObject;
		if (pOld && !_InterlockedDecrement(&pOld->iRefCount))
			pOld->Dtor(1);
	}
	return apThis;
}
}   // namespace f4m_140822190

// @f4 0x1408221f0
// SimpleAnimationGraphManagerHolder::`scalar deleting destructor'
namespace f4m_140822200 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void SimpleAnimationGraphManagerHolder_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* SimpleAnimationGraphManagerHolder_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    SimpleAnimationGraphManagerHolder_dtor(apArg1, apArg2);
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
}   // namespace f4m_140822200

// @f4 0x140822250
// SimpleAnimationGraphManagerLoadingTask::`scalar deleting destructor'
namespace f4m_140822260 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x2c];
    int m34; // +0x34
    uint8_t pad38[0x28];
    void* m60; // +0x60
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d06018[];
extern unsigned char DAT_142d060e0[];
extern unsigned char DAT_1438cc980[];
void* IAnimationGraphManagerLoadingTask_dtor(Object*);
void* IAnimationGraphManagerLoadingTask_CancelLoadingTask(Object*, int);
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);

Object* SimpleAnimationGraphManagerLoadingTask_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d06018;
    apArg1->m60 = DAT_142d060e0;
    if (apArg1->m34 < 4)
    {
        IAnimationGraphManagerLoadingTask_CancelLoadingTask(apArg1, apArg2);
    }
    IAnimationGraphManagerLoadingTask_dtor(apArg1);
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
}   // namespace f4m_140822260

// @f4 0x1408222e0
// SimpleAnimationGraphManagerLoadingTask::GetGraphManagerToLoad   simpleanimationgraphmanagerholder.cpp:48
namespace f4m_1408222f0 {
// src: reasoned name. An object with a void* field at +0x318.
struct FieldHolder_ptr_318 {
    char unk00[0x318];
    void* field;  // 318
};

// src: reasoned name (one instance of a field getter). Returns the field.
void* SimpleAnimationGraphManagerLoadingTask_GetGraphManagerToLoad(const FieldHolder_ptr_318* holder)
{
    return holder->field;
}
}   // namespace f4m_1408222f0

// @f4 0x1408222f0
// IOTask::GetTaskFinished   iomanager.h:458
namespace f4m_140822300 {
// src: unknown; tests whether the state value at +0x34 has reached 4.
struct StateRecord_140822300
{
    uint8_t header[0x34];
    int32_t state;      // +0x34
};

bool IOTask_GetTaskFinished(const StateRecord_140822300* record)
{
    return record->state >= 4;
}
}   // namespace f4m_140822300

// @f4 0x140822300
// IAnimationGraphManagerLoadingTask::QAborted   ianimationgraphmanagerholder.h:283
namespace f4m_140822310 {
bool IAnimationGraphManagerLoadingTask_QAborted(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x310) == 0x4u;
}
}   // namespace f4m_140822310

// @f4 0x140822310
// IAnimationGraphManagerLoadingTask::QCompleted   ianimationgraphmanagerholder.h:282
namespace f4m_140822320 {
bool IAnimationGraphManagerLoadingTask_QCompleted(const void* self)
{
    return *reinterpret_cast<const uint32_t*>(static_cast<const unsigned char*>(self) + 0x310) == 0x3u;
}
}   // namespace f4m_140822320

// @f4 0x140822320
// NiPointer<SimpleAnimationGraphManagerLoadingTask>::Release   nismartpointer.h:82
namespace f4m_140822330 {
// src: reasoned name. A counted object (count at +0x30, deleted through its virtual destructor at zero).
class CountedAt30 {
public:
    virtual ~CountedAt30();

    char unk08[0x28];  // 08
    long refCount;     // 30
};

// src: reasoned name (one instance of a release template; the first parameter is the unused owner). Drops one
// reference and deletes the object at zero.
void NiPointer_Release(void* owner, CountedAt30* object)
{
    if (object && _InterlockedDecrement(&object->refCount) == 0) {
        delete object;
    }
}
}   // namespace f4m_140822330

// @f4 0x140822340
// SimpleAnimationGraphManagerLoadingTask::ReportTaskFinished   simpleanimationgraphmanagerholder.cpp:53
namespace f4m_140822350 {
extern "C" bool IAnimationGraphManagerHolder_HasAnimationGraphManager(void* self);

struct Cls_140822350 {
    uint8_t unk00[0x318];
    void* ptr318;
};

extern "C" void SimpleAnimationGraphManagerLoadingTask_ReportTaskFinished(Cls_140822350* self)
{
    if (IAnimationGraphManagerHolder_HasAnimationGraphManager(self->ptr318)) {
        void* p = self->ptr318;
        void** vt = *reinterpret_cast<void***>(p);
        reinterpret_cast<void(*)(void*, int)>(vt[3])(p, 0);
    }
    void* p = self->ptr318;
    void** vt = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*)>(vt[0x1a])(p);
}
}   // namespace f4m_140822350

// @f4 0x142a6ca90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a6caa0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a6caa0

// @f4 0x142a6caa0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a6cab0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a6cab0

// @f4 0x142bc2b10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc2b20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bc2b20
