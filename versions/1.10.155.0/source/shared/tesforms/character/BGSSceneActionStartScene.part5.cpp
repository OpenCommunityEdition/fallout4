#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1402c8550
// BGSSceneActionStartScene::InitItem   bgssceneactionstartscene.cpp:263
namespace f4m_1402c8560 {
class TESFile;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsInitialized() const { return (m_flags >> 3) & 1; }

    uint8_t pad08[0x10 - 0x08];
    uint32_t m_flags;           // 10
    uint32_t m_formID;          // 14
    uint8_t pad18[0x1a - 0x18];
    uint8_t m_formType;         // 1a
    uint8_t pad1b[0x20 - 0x1b];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                          // looks a form up by its form ID

class TESQuest : public TESForm
{
};

class BGSScene : public TESForm
{
public:
    uint8_t pad20[0xa8 - 0x20];
    TESQuest* m_parentQuest;    // a8
};

template <class T>
__forceinline bool FixupForm(T*& form, TESForm* owner)
{
    uint32_t formID = (uint32_t)(uintptr_t)form;
    if (formID && owner) {
        TESForm::AddCompileIndex(formID, owner->GetFile(-1));
        form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
        return form != 0;
    }
    return true;
}

class SceneConditions
{
public:
    void TESCondition_InitItem(TESQuest* quest);                          // binds the conditions to the quest
};

struct StartSceneData
{
    BGSScene* m_scene;              // 00
    uint64_t unk08;                 // 08
    TESQuest* m_quest;              // 10
    SceneConditions m_conditions;   // 18
};

// stand-in: BSTArray<StartSceneData*> (the template is not in include/ yet)
class StartSceneDataArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    StartSceneData** data_() const { return static_cast<StartSceneData**>(data); }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    void BGSSceneAction_InitItem(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionStartScene)
class BGSSceneActionStartScene : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    StartSceneDataArray m_scenes;   // 20
};

// src: RTTI (vtable slot 2 of BGSSceneActionStartScene)
void BGSSceneActionStartScene::InitItem(BGSScene* scene)
{
    BGSSceneAction_InitItem(scene);
    for (uint32_t i = 0; i < m_scenes.size; ++i) {
        StartSceneData* data = m_scenes.data_()[i];
        uint32_t formID = (uint32_t)(uintptr_t)data->m_scene;
        TESForm::AddCompileIndex(formID, scene->GetFile(-1));
        if (formID) {
            TESForm* form = TESForm_GetFormByNumericID(formID);
            if (form && form->m_formType == 0x7e) {
                BGSScene* target = (BGSScene*)form;
                data->m_scene = target;
                data->m_quest = target->m_parentQuest;
                if (!target->IsInitialized() && target != scene)
                    FixupForm(data->m_quest, target);
                data->m_conditions.TESCondition_InitItem(data->m_quest);
            } else {
                data->m_scene = 0;
            }
        }
    }
}
}   // namespace f4m_1402c8560

// @f4 0x1402c8840
// BGSSceneActionStartScene::ClearData   bgssceneactionstartscene.cpp:113
namespace f4m_1402c8850 {
extern "C" {
    void BGSSceneAction_ClearData(void* param_rcx);
    void ClearArray_f(void* param_rcx, uint8_t param_rdx);
}

void BGSSceneActionStartScene_ClearData(void* param_rcx) {
    void* rbx = param_rcx;

    BGSSceneAction_ClearData(rbx);

    ClearArray_f((uint8_t*)rbx + 0x20, 1);
}
}   // namespace f4m_1402c8850

// @f4 0x1402c8d30
// BGSSceneActionStartScene::LoadGame   bgssceneactionstartscene.cpp:224
namespace f4m_1402c8d40 {
class BGSScene : public TESForm { };

TESForm* TESForm_GetFormByNumericID(uint32_t id);
void BGSLoadGameBuffer_LoadFormID(void* stream, uint32_t* out);
void BGSLoadGameBuffer_LoadDataEndian(void* stream, void* buf, uint32_t size, uint32_t align);

inline uint32_t ReadFormID(void* stream)
{
    uint32_t id = 0;
    BGSLoadGameBuffer_LoadFormID(stream, &id);
    return id;
}

class BGSSceneActionStartScene;
void BGSSceneAction_LoadGame(BGSSceneActionStartScene* self, void* arg, void* stream);

// src: RTTI (owner of vtable slot 11: loads the scene form id and two small fields)
class BGSSceneActionStartScene
{
public:
    char pad0[0x38];
    BGSScene* scene;        // 0x38
    uint16_t value;         // 0x40
    uint8_t flag;           // 0x42
    void BGSSceneActionStartScene_LoadGame(void* arg, void* stream);
};

void BGSSceneActionStartScene::BGSSceneActionStartScene_LoadGame(void* arg, void* stream)
{
    scene = dynamic_cast<BGSScene*>(TESForm_GetFormByNumericID(ReadFormID(stream)));
    BGSLoadGameBuffer_LoadDataEndian(stream, &value, 2, 2);
    BGSLoadGameBuffer_LoadDataEndian(stream, &flag, 1, 1);
    BGSSceneAction_LoadGame(this, arg, stream);
}
}   // namespace f4m_1402c8d40

// @f4 0x1402c8de0
// BGSSceneActionStartScene::SaveGame   bgssceneactionstartscene.cpp:234
namespace f4m_1402c8df0 {
struct ByteBufferWriter_1402c8df0 {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

struct Source_1402c8df0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    void* unk38;
    uint16_t unk40;
    uint8_t unk42;
};

void BGSSaveGameBuffer_SaveFormID(ByteBufferWriter_1402c8df0* buffer, void* value, int flags);
void BGSSaveGameBuffer_ExpandBuffer(ByteBufferWriter_1402c8df0* buffer, uint32_t newSize);
void BGSSceneAction_SaveGame(Source_1402c8df0* source, ByteBufferWriter_1402c8df0* buffer);

void BGSSceneActionStartScene_SaveGame(Source_1402c8df0* source, ByteBufferWriter_1402c8df0* buffer)
{
    BGSSaveGameBuffer_SaveFormID(buffer, source->unk38, 0);

    uint32_t position = buffer->position + 2;
    uint16_t word = source->unk40;
    if (position > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, position);
    *(uint16_t*)(buffer->data + buffer->position) = word;
    buffer->position = position;

    uint8_t byte = source->unk42;
    ++position;
    if (position > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, position);
    buffer->data[buffer->position] = byte;
    buffer->position = position;

    BGSSceneAction_SaveGame(source, buffer);
}
}   // namespace f4m_1402c8df0

// @f4 0x1402c95d0
// BGSSceneActionStartScene::`scalar deleting destructor'
namespace f4m_1402c95e0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x18];
    void* m20; // +0x20
    uint8_t pad28[0x8];
    int m30; // +0x30
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6b658[];
extern unsigned char DAT_142c6bd88[];
extern unsigned char DAT_1438cc980[];
void* ClearArray_f(void*, unsigned char);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

void* BGSSceneActionStartScene_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142c6bd88;
    ClearArray_f(&apArg1->m20, 1);
    if (apArg1->m20 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m20);
        apArg1->m30 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m30);
    BSTArrayHeapAllocator_dtor(&apArg1->m20);
    apArg1->m0 = DAT_142c6b658;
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
}   // namespace f4m_1402c95e0

// @f4 0x1429c0620
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c0630 {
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
}   // namespace f4m_1429c0630

// @f4 0x1429c0650
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c0660 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c0660

// @f4 0x142b62350
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b62360 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142b62360() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142b62360
