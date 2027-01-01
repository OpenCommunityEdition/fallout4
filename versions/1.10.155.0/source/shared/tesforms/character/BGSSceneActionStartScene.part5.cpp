#include "f4_common.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x1402c8380
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c8390 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c8390

// @f4 0x1402c83d0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c83e0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1402c83e0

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

// @f4 0x1402c89c0
// BGSSceneActionStartScene::GetActionType   bgssceneactionstartscene.cpp:256
namespace f4m_1402c89d0 {
class BGSSceneActionStartScene;

unsigned int BGSSceneActionStartScene_GetActionType(const BGSSceneActionStartScene*)
{
    return 0x4u;
}
}   // namespace f4m_1402c89d0

// @f4 0x1402c8d00
// BGSSceneActionStartScene::EndAction   bgssceneactionstartscene.cpp:208
namespace f4m_1402c8d10 {
struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned short u40;
};
void BGSSceneAction_EndAction(Object* apThis);

void BGSSceneActionStartScene_EndAction(Object* apThis)
{
	apThis->u38 = 0;
	apThis->u40 = 0;
	BGSSceneAction_EndAction(apThis);
}
}   // namespace f4m_1402c8d10

// @f4 0x1402c8d20
// BGSSceneActionStartScene::ResetActionData   bgssceneactionstartscene.cpp:217
namespace f4m_1402c8d30 {
void BGSSceneAction_ResetActionData();

void BGSSceneActionStartScene_ResetActionData(void)
{
    BGSSceneAction_ResetActionData();
    return;
}
}   // namespace f4m_1402c8d30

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

// @f4 0x1402c8e80
// BGSSceneActionStartScene::Revert   bgssceneactionstartscene.cpp:244
namespace f4m_1402c8e90 {
struct Object
{
	char pad00[0x38];
	unsigned __int64 u38;
	unsigned short u40;
};
void BGSSceneAction_Revert(Object* apThis);

void BGSSceneActionStartScene_Revert(Object* apThis)
{
	apThis->u38 = 0;
	apThis->u40 = 0;
	BGSSceneAction_Revert(apThis);
}
}   // namespace f4m_1402c8e90

// @f4 0x1402c8ea0
// <lambda_44aa3296aa4565815008fb5a290667e1>::operator()   bgsbasealias.h:166
namespace f4m_1402c8eb0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_44aa3296_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1402c8eb0

// @f4 0x1402c8ed0
// <lambda_44aa3296aa4565815008fb5a290667e1>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1402c8ee0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_44aa3296(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1402c8ee0

// @f4 0x1402c8f10
// <lambda_34023c4f0add7d16589522d7a29c385c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c8f20 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_34023c4f_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c8f20

// @f4 0x1402c8f90
// <lambda_8dd4b20e5bbf917b8eabc0a4da8ee5a0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c8fa0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_8dd4b20e_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c8fa0

// @f4 0x1402c9020
// <lambda_f216289978071c38c044cec1ad6cc87a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c9030 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f2162899_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c9030

// @f4 0x1402c9070
// <lambda_f216289978071c38c044cec1ad6cc87a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402c9080 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f2162899(ManagedObject* const& object)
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
}   // namespace f4m_1402c9080

// @f4 0x1402c90f0
// <lambda_fa2e78c4ca8bc38c5f1afe8e1b14f6fa>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c9100 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_fa2e78c4_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402c9100

// @f4 0x1402c9110
// <lambda_fa2e78c4ca8bc38c5f1afe8e1b14f6fa>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402c9120 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_fa2e78c4(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402c9120

// @f4 0x1402c9380
// TESForm::InitItemTT<TESQuest,TESForm::DefaultFormIDResolver<TESQuest> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESQuest_DEFINED")
namespace f4m_1402c9390 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESQuest_DEFINED
#define F4_FORM_REFERENCE_TESQuest_DEFINED
class TESQuest : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESQuest>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESQuest*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402c9390
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESQuest_DEFINED")

// @f4 0x1402c9450
// STARTSCENEACTIONDATA::STARTSCENEACTIONDATA   bgssceneactionstartscene.h:33
namespace f4m_1402c9460 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned short u8;
	char pad0a[0x6];
	unsigned __int64 u10;
	Member18_Object k18;
};

void TESCondition_ctor(void*);

Object* STARTSCENEACTIONDATA_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	TESCondition_ctor(&apThis->k18);
	apThis->u10 = auiArg1;
	apThis->u0 = 0;
	apThis->u8 = 0;
	return apThis;
}
}   // namespace f4m_1402c9460

// @f4 0x1402c95a0
// TESForm::DefaultFormIDResolver<TESQuest>::operator()   tesform.h:1147
namespace f4m_1402c95b0 {
// src: RTTI
class TESQuest : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESQuest.
TESQuest* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESQuest*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1402c95b0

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

// @f4 0x1402c9900
// BGSScene::GetMaxDialogueDistanceRaw   bgsscene.h:475
namespace f4m_1402c9910 {
// src: RTTI (class key)
class BGSScene;


// CRC-32 hashes.  src: modding community (Buffout 4 PDB)
struct BSCRC32 {
    // BSCRC32::GenerateCRC(uint&, unsigned __int64, uint)  // src: modding community (Buffout 4 PDB)
    static void BSCRC32_GenerateCRC(uint32_t& crc, uint64_t value, uint32_t start);
};

// One slot of the max-dialogue-distance-raw hash table.  src: reasoned (key, value, next: 24 bytes)
struct MaxDialogueDistanceRawEntry {
    const BGSScene* key;
    float value;
    MaxDialogueDistanceRawEntry* next;
};

// A hash table from scene to max dialogue distance raw.  src: reasoned (the BSTScatterTable layout: capacity at +0x0C, the end
// marker at +0x18, the entries at +0x28)
struct MaxDialogueDistanceRawMap {
    MaxDialogueDistanceRawEntry* Find(const BGSScene* const& key) const
    {
        uint32_t hash;
        BSCRC32::BSCRC32_GenerateCRC(hash, reinterpret_cast<uint64_t>(key), 0);
        if (!entries) {
            return 0;
        }
        MaxDialogueDistanceRawEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) {
            return 0;
        }
        while (entry && entry->key != key) {
            entry = entry->next;
            if (entry && entry == sentinel) {
                return 0;
            }
        }
        return entry;
    }

    uint64_t pad00;
    uint32_t pad08;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
    MaxDialogueDistanceRawEntry* sentinel;
    uint64_t pad20;
    MaxDialogueDistanceRawEntry* entries;
};

// The max dialogue distance raw of each scene.  src: reasoned (read by GetMaxDialogueDistanceRaw)
extern MaxDialogueDistanceRawMap BGSScene_PlayerDialogueDistanceOverrideMap;

// src: RTTI
class BGSScene {
public:
    float GetMaxDialogueDistanceRaw() const;
};

// The max dialogue distance raw of this scene.  src: modding community (Buffout 4 PDB)
float BGSScene::GetMaxDialogueDistanceRaw() const
{
    float result = 0.0f;
    MaxDialogueDistanceRawEntry* entry = BGSScene_PlayerDialogueDistanceOverrideMap.Find(this);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_1402c9910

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

// @f4 0x1429c0660
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c0670 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c0670

// @f4 0x1429c0670
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c0680 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c0680

// @f4 0x1429c0680
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c0690 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c0690

// @f4 0x1429c06d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c06e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c06e0

// @f4 0x1429c06e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c06f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c06f0

// @f4 0x1429c0700
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c0710 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c0710

// @f4 0x1429c0720
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c0730 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c0730

// @f4 0x1429c0740
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c0750 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c0750

// @f4 0x1429c0760
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c0770 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e2bc4;
extern "C" float DAT_1458e2bc8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e2bc4 = v;
    DAT_1458e2bc8 = v;
}
}   // namespace f4m_1429c0770

// @f4 0x1429c0790
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c07a0 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e2bb4;
extern "C" float DAT_1458e2bb8;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e2bb4 = v;
    DAT_1458e2bb8 = v;
}
}   // namespace f4m_1429c07a0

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

// @f4 0x142b623b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b623c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b623c0

// @f4 0x142b623c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b623d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b623d0

// @f4 0x142b623d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b623e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b623e0
