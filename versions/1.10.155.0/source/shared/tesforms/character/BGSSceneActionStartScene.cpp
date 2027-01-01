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

// @f4 0x1402c9140
// BSCRC32::CRC<BGSScene *>   bscrc32.h:107
namespace f4m_1402c9150 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_1402c9150

// @f4 0x1402c9160
// BSCRC32::CRC<BGSScene *>   bscrc32.h:96
namespace f4m_1402c9170 {
void BSCRC32_GenerateCRC(uint32_t*, uint64_t, uint32_t);

// Scales the value the source points at and returns the result.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t scale, uint32_t count)
{
    uint32_t value;
    BSCRC32_GenerateCRC(&value, *source, scale);
    return value;
}
}   // namespace f4m_1402c9170

// @f4 0x1402c9180
// ClearArray<STARTSCENEACTIONDATA,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_1402c9190 {
extern "C" unsigned char DAT_1438cc980[];
extern "C" unsigned int DAT_1438cce00;

// TESCondition // src: PDB 1.10.155
struct TESCondition
{
    unsigned __int64 data[3];
};

struct BGSScene; // src: PDB 1.10.155
struct TESQuest; // src: PDB 1.10.155

// One queued "start scene" action entry.  src: PDB 1.10.155
struct STARTSCENEACTIONDATA
{
    BGSScene* pScene;
    unsigned __int16 usSceneStartPhase;
    TESQuest* pParentQuest;
    TESCondition SceneConditions;
};

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator> // src: PDB 1.10.155
struct StartSceneActionArray : BSTArrayHeapAllocator, BSTArrayBase
{
    STARTSCENEACTIONDATA** Items() { return (STARTSCENEACTIONDATA**)data; }
};

extern "C" void TESCondition_dtor(void* pCondition);    // TESCondition::~TESCondition // src: PDB 1.10.155
extern "C" void MemoryManager_UpdateInitState(void*, void*);        // MemoryManager::UpdateInitState
extern "C" void MemoryManager_Deallocate(void*, void*, bool);  // MemoryManager::Deallocate

// ClearArray<STARTSCENEACTIONDATA, BSTArrayHeapAllocator> // src: PDB 1.10.155
// Frees every entry of the action's start-scene array.
void ClearArray_f(StartSceneActionArray* arArray, bool abFreeMemory)
{
    unsigned int iSize = arArray->size;

    STARTSCENEACTIONDATA** pBuffer = (iSize == 0) ? (STARTSCENEACTIONDATA**)nullptr : arArray->Items();

    STARTSCENEACTIONDATA** pEnd;
    if (iSize == 0)
    {
        pEnd = (STARTSCENEACTIONDATA**)nullptr;
    }
    else
    {
        pEnd = (STARTSCENEACTIONDATA**)((char*)arArray->data + iSize * sizeof(void*));
    }

    for (; pBuffer != pEnd; ++pBuffer)
    {
        STARTSCENEACTIONDATA* pEntry = *pBuffer;
        if (pEntry != nullptr)
        {
            TESCondition_dtor(&pEntry->SceneConditions);
            if (DAT_1438cce00 != 2u)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, pEntry, false);
        }
    }

    if (arArray->data != nullptr)
    {
        if (abFreeMemory)
        {
            arArray->Deallocate();
        }
        arArray->size = 0;
    }
}
}   // namespace f4m_1402c9190

// @f4 0x1402c9280
// BSTArray<STARTSCENEACTIONDATA *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA> >   bstarray.h:676
namespace f4m_1402c9290 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A condition on a form.  src: RTTI
class TESCondition {
public:
    // TESCondition::~TESCondition  // src: modding community (Buffout 4 PDB)
    void TESCondition_dtor();

    void* head;
};

// The data of a scene action that starts a scene.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct STARTSCENEACTIONDATA {
    ~STARTSCENEACTIONDATA() { conditions.TESCondition_dtor(); }

    static void operator delete(void* memory) { GetMemoryManager().Deallocate(memory, false); }

    uint8_t pad00[0x18];
    TESCondition conditions;  // src: reasoned (+0x18)
};

// Deletes every item of the array.
template <>
template <>
BSContainer::ForEachResult BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>::ForEach<
    BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA> >(BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>& functor)
{
    for (STARTSCENEACTIONDATA*& item : *this) {
        if (functor(item) == BSContainer::kStop) {
            return BSContainer::kStop;
        }
    }
    return BSContainer::kContinue;
}
}   // namespace f4m_1402c9290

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

// @f4 0x1402c9410
// BSTArray<STARTSCENEACTIONDATA *,BSTArrayHeapAllocator>::BSTArray<STARTSCENEACTIONDATA *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1402c9420 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_1402c9420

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

// @f4 0x1402c9490
// BSTArray<STARTSCENEACTIONDATA *,BSTArrayHeapAllocator>::~BSTArray<STARTSCENEACTIONDATA *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_1402c94a0 {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void STARTSCENEACTIONDATAPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_1402c94a0

// @f4 0x1402c9550
// BSContainer::ArrayElementDeleter<STARTSCENEACTIONDATA>::operator()   bstarrayalg.h:114
namespace f4m_1402c9560 {
extern "C" void TESCondition_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

extern "C" int BSContainer_ArrayElementDeleter_op_call(void* self, void* obj)
{
    if (obj != nullptr) {
        TESCondition_dtor(reinterpret_cast<uint8_t*>(obj) + 0x18);
        if (DAT_1438cce00 != 2U) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
    }
    return 1;
}
}   // namespace f4m_1402c9560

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

// @f4 0x1402c9680
// STARTSCENEACTIONDATA::`scalar deleting destructor'
namespace f4m_1402c9690 {
extern "C" void TESCondition_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void* STARTSCENEACTIONDATA_scalar_deleting_destructor(void* self, uint32_t flags)
{
    void* obj = self;
    TESCondition_dtor(static_cast<uint8_t*>(self) + 0x18);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, obj, false);
    }
    return obj;
}
}   // namespace f4m_1402c9690

// @f4 0x1402c96e0
// BSTArray<STARTSCENEACTIONDATA *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1402c96f0 {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(STARTSCENEACTIONDATA* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t STARTSCENEACTIONDATAPtrArray::BSTArray_Add(STARTSCENEACTIONDATA* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(STARTSCENEACTIONDATA*));
    if (index != (uint32_t)-1) {
        new (&static_cast<STARTSCENEACTIONDATA**>(data)[index]) STARTSCENEACTIONDATA*(item);
    }
    return index;
}
}   // namespace f4m_1402c96f0

// @f4 0x1402c9740
// BSTArray<STARTSCENEACTIONDATA *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_1402c9750 {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t STARTSCENEACTIONDATAPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(STARTSCENEACTIONDATA*));
}
}   // namespace f4m_1402c9750

// @f4 0x1402c9780
// BSTArray<STARTSCENEACTIONDATA *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_1402c9790 {
struct STARTSCENEACTIONDATA;  // STARTSCENEACTIONDATA

// BSTArray<STARTSCENEACTIONDATA*, BSTArrayHeapAllocator>
struct STARTSCENEACTIONDATAPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void STARTSCENEACTIONDATAPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_1402c9790

// @f4 0x1402c97d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,f   bstscattertable.h:301
namespace f4m_1402c97e0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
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
}   // namespace f4m_1402c97e0

// @f4 0x1402c9830
// BSTScatterTableBase<BSTScatterTableTraits<BGSScene *,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSScene *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSScene *,flo   bstscattertable.h:1133
namespace f4m_1402c9840 {
struct BGSScene;

struct SceneEntry1402c9840
{
    BGSScene* key;
    float value;
    SceneEntry1402c9840* next;
};

struct SceneTable1402c9840
{
    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x8];
    SceneEntry1402c9840* sentinel;
    uint8_t pad18[0x8];
    SceneEntry1402c9840* entries;
};

extern void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);

// src: PC_PDB_2019 0x1402c9840
bool BSTScatterTableBase_GetAtImpl(const SceneTable1402c9840* table, BGSScene* const& aKey, float& aValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, (uint64_t)aKey, 0);
    SceneEntry1402c9840* result = 0;
    SceneEntry1402c9840* buckets = table->entries;
    if (buckets) {
        SceneEntry1402c9840* entry = &buckets[hash & (table->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == aKey) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != table->sentinel);
        }
    }
    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_1402c9840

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

// @f4 0x1402c9980
// BSTScatterTableDefaultHashPolicy<BGSScene *>::Hash   bstscattertable.h:1634
namespace f4m_1402c9990 {
// Hashes one 64-bit value and stores the result through the first pointer.
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Hashes the value the caller points at, starting from a zero seed.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_1402c9990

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

// @f4 0x1429c0690
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c06a0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c06a0

// @f4 0x1429c06b0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c06c0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c06c0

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
