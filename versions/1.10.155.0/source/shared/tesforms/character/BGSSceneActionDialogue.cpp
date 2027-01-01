#include "f4_common.h"
#include "BSTArray.h"
#include <stdint.h>
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140598400
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140598410 {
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
}   // namespace f4m_140598410

// @f4 0x140598450
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140598460 {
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

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140598460

// @f4 0x1405984a0
// BGSSceneActionDialogue::Load   bgssceneactiondialogue.cpp:57
namespace f4m_1405984b0 {
enum ChunkID
{
    CHUNK_HTID = 0x44495448,
    CHUNK_VENC = 0x434E4556,
    CHUNK_DATA = 0x41544144,
    CHUNK_ONAM = 0x4D414E4F,
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_PNAM = 0x4D414E50,
    CHUNK_DMIN = 0x4E494D44,
    CHUNK_CRIS = 0x53495243,
    CHUNK_DMAX = 0x58414D44,
};

class TESFile
{
public:
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool TESFile_NextChunk();                                         // moves to the next chunk
    bool TESFile_GetChunkData(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b8];
    uint32_t m_chunkSize;   // 2b8
};

struct ScrapBuffer
{
    void MemoryManager_AutoScrapBuffer_ctor(size_t size, size_t alignment);            // constructor: allocates the buffer
    void MemoryManager_AutoScrapBuffer_dtor();                                         // destructor: frees it

    char* m_data;
};

class TESForm;

// stand-in: BSTArray<uint32_t> (the template is not in include/ yet)
class HeadTrackingIDArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    void BSTArray_SetSize(uint32_t count);                           // resizes the array to count elements

    uint32_t* data_() const { return static_cast<uint32_t*>(data); }
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    bool BGSSceneAction_Load(TESFile* file);                            // BGSSceneAction::Load (slot 1), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionDialogue)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual bool Load(TESFile* file);                             // slot 1

    void BGSSceneActionDialogue_SetMaxDialogueFOV(float value);                              // CRIS first value
    void BGSSceneActionDialogue_SetFOVChangeRate(float value);                              // CRIS second value

    TESForm* m_topic;                   // 20 DATA
    float m_maxDistance;                // 28 DMAX
    float m_minDistance;                // 2c DMIN
    HeadTrackingIDArray m_headTrackIDs; // 30 HTID
    uint64_t unk48;                     // 48
    TESForm* m_pnam;                    // 50 PNAM
    TESForm* m_venc;                    // 58 VENC
    TESForm* m_onam;                    // 60 ONAM
};

// src: RTTI (vtable slot 1 of BGSSceneActionDialogue)
bool BGSSceneActionDialogue::Load(TESFile* file)
{
    bool result = BGSSceneAction_Load(file);
    bool done = false;
    while (!done && result) {
        file->TESFile_NextChunk();
        switch (file->TESFile_GetTESChunk()) {
        case CHUNK_ANAM:
            done = true;
            break;
        case CHUNK_DATA: {
            uint32_t formID = 0;
            result = file->TESFile_GetChunkData(&formID, 4);
            m_topic = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_HTID: {
            const uint32_t count = file->m_chunkSize >> 2;
            if (count) {
                ScrapBuffer buffer;
                buffer.MemoryManager_AutoScrapBuffer_ctor(count * sizeof(uint32_t), 8);
                uint32_t* ids = (uint32_t*)buffer.m_data;
                file->TESFile_GetChunkData(ids, count * sizeof(uint32_t));
                m_headTrackIDs.BSTArray_SetSize(count);
                for (uint32_t i = 0; i < count; ++i)
                    m_headTrackIDs.data_()[i] = ids[i];
                buffer.MemoryManager_AutoScrapBuffer_dtor();
            }
            break;
        }
        case CHUNK_VENC: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_venc = (TESForm*)(uintptr_t)(formID == 2 ? 0 : formID);
            break;
        }
        case CHUNK_ONAM: {
            uint32_t formID = 0;
            if (file->TESFile_GetChunkData(&formID, 4))
                m_onam = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_PNAM: {
            uint32_t formID = 0;
            file->TESFile_GetChunkData(&formID, 4);
            m_pnam = (TESForm*)(uintptr_t)formID;
            break;
        }
        case CHUNK_DMIN:
            file->TESFile_GetChunkData(&m_minDistance, 4);
            break;
        case CHUNK_DMAX:
            file->TESFile_GetChunkData(&m_maxDistance, 4);
            break;
        case CHUNK_CRIS: {
            float values[2] = { 0.0f, 0.0f };
            file->TESFile_GetChunkData(values, sizeof(values));
            if (values[0] > 0.0f) {
                BGSSceneActionDialogue_SetMaxDialogueFOV(values[0]);
                BGSSceneActionDialogue_SetFOVChangeRate(values[1]);
            }
            break;
        }
        }
    }
    return result;
}
}   // namespace f4m_1405984b0

// @f4 0x140598730
// BGSSceneActionDialogue::InitItem   bgssceneactiondialogue.cpp:146
namespace f4m_140598740 {
// src: RTTI .?AVBGSSoundOutput@@ (a TESForm)
class BGSSoundOutput : public TESForm {
};

// src: RTTI .?AVBGSKeyword@@ (a TESForm)
class BGSKeyword : public TESForm {
};

// A topic as this code reads it: its type at +0x1A and its quest at +0x40.
struct A8740Topic {
    char unk00[0x1A];        // 00
    uint8_t formType;        // 1A
    char unk1B[0x25];        // 1B
    void* quest;             // 40
};

// The quest the action belongs to: its owner at +0xA8.
struct A8740Quest {
    char unk00[0xA8];        // 00
    void* owner;             // A8
};

// A dialogue scene action as this fixup reads it: form ids until they are resolved.
struct A8740Action {
    char unk00[0x20];             // 00
    A8740Topic* topic;            // 20
    char unk28[0x28];             // 28
    BGSKeyword* keyword2;         // 50
    BGSKeyword* keyword1;         // 58
    BGSSoundOutput* sound;        // 60
};

void BGSSceneAction_InitItem(A8740Action* action, A8740Quest* quest);   // the base action's fixup
void* TESForm_GetFile(A8740Quest* form, int32_t unk);            // the form's id map
void TESForm_AddCompileIndex(uint32_t* formID, void* map);               // remaps a form id
TESForm* TESForm_GetFormByNumericID(uint32_t formID);                       // looks a form up
void TESTopic_SetSceneforTopic(A8740Topic* topic, A8740Quest* quest);      // attaches the topic to the quest

// Resolves a stored form id to a form of the wanted kind (NULL for none or another kind).
template <class T>
__forceinline T* A8740Resolve(A8740Quest* quest, uint32_t& formID)
{
    TESForm_AddCompileIndex(&formID, TESForm_GetFile(quest, -1));
    return dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
}

// src: reasoned name (a dialogue scene action's fixup after loading; the real name is not known yet).
// Resolves the topic (type 0x4E, attached to the quest), the sound output and the two keywords from their ids.
void BGSSceneActionDialogue_InitItem(A8740Action* action, A8740Quest* quest)
{
    BGSSceneAction_InitItem(action, quest);
    uint32_t topicID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(action->topic));
    TESForm_AddCompileIndex(&topicID, TESForm_GetFile(quest, -1));
    if (topicID) {
        A8740Topic* topic = reinterpret_cast<A8740Topic*>(TESForm_GetFormByNumericID(topicID));
        if (topic && topic->formType == 0x4E) {
            action->topic = topic;
            topic->quest = quest->owner;
            TESTopic_SetSceneforTopic(action->topic, quest);
        } else {
            action->topic = NULL;
        }
    }
    BGSSoundOutput* sound = action->sound;
    uint32_t formID;
    if (sound) {
        formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sound));
        if (formID && quest) {
            sound = A8740Resolve<BGSSoundOutput>(quest, formID);
        }
        action->sound = sound;
    }
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(action->keyword1));
    if (formID && quest) {
        action->keyword1 = A8740Resolve<BGSKeyword>(quest, formID);
    }
    formID = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(action->keyword2));
    if (formID && quest) {
        action->keyword2 = A8740Resolve<BGSKeyword>(quest, formID);
    }
    action->sound = sound;
}
}   // namespace f4m_140598740

// @f4 0x1405988c0
// BGSSceneActionDialogue::KillSDM   bgssceneactiondialogue.cpp:50
namespace f4m_1405988d0 {
// One registered buffer slot: its heap block, its allocator state and a live flag.
struct TrackedSlot {
    void* block;
    void* allocator;
    uint64_t liveFlag;
};

extern "C" {
extern TrackedSlot* DAT_1437149a0;
extern uint64_t DAT_143714984;
extern uint32_t DAT_14371498c;
extern uint32_t DAT_1438cce00;
extern char DAT_1438cc980;
void BSTScatterTableKernel_NoOpFunctor(TrackedSlot* slot, void* allocator);
void MemoryManager_UpdateInitState(void* destination, void* state);
void MemoryManager_Deallocate(void* destination, void* source, void* unused);
}

// Releases every registered buffer slot and resets the tracking globals.
void BGSSceneActionDialogue_KillSDM()
{
    TrackedSlot* slot = DAT_1437149a0;
    if (slot == 0)
        goto finish;

    {
        unsigned int remaining = (unsigned int)DAT_143714984;
        if (remaining != 0) {
            do {
                --remaining;
                if (slot->liveFlag != 0) {
                    BSTScatterTableKernel_NoOpFunctor(slot, &slot->allocator);
                    slot->liveFlag = 0;
                }
                ++slot;
            } while (remaining != 0);
            slot = DAT_1437149a0;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, slot, 0);
        DAT_1437149a0 = 0;
    }

finish:
    DAT_143714984 = 0;
    DAT_14371498c = 0;
}
}   // namespace f4m_1405988d0

// @f4 0x140598970
// BGSSceneActionDialogue::Copy   bgssceneactiondialogue.cpp:871
namespace f4m_140598980 {
class BGSSceneAction {
public:
    virtual void Copy(BGSSceneAction* source);

    void* subject;
    uint32_t actionKind;
    uint32_t actionFlags;
    void* scene;
};

template <class T, class Allocator>
class BSTArray : public Allocator {
public:
    uint32_t size;
};

class BGSSceneActionDialogue : public BGSSceneAction {
public:
    void BGSSceneActionDialogue_Copy(BGSSceneActionDialogue* source);
    void CopyHeadTrackArray(BSTArray<unsigned int, BSTArrayHeapAllocator>& array);
    float GetMaxDialogueFOV() const;
    void SetMaxDialogueFOV(float value);
    float GetFOVChangeRate() const;
    void SetFOVChangeRate(float value);

    void* dialogueTarget;                                             // 0x20
    uint32_t startFrame;                                              // 0x28
    uint32_t endFrame;                                                // 0x2c
    BSTArray<unsigned int, BSTArrayHeapAllocator> headTracks;         // 0x30
    uint32_t dialogueFlags;                                           // 0x48
    uint32_t trackFlags;                                              // 0x4c
    void* cameraHandle;                                               // 0x50
    void* cameraRef;                                                  // 0x58
    void* targetRef;                                                  // 0x60
};

void BGSSceneActionDialogue::BGSSceneActionDialogue_Copy(BGSSceneActionDialogue* source)
{
    BGSSceneAction::Copy(source);
    this->dialogueTarget = source->dialogueTarget;
    BSTArray<unsigned int, BSTArrayHeapAllocator>* tracks = &this->headTracks;
    if (tracks->data != 0) {
        tracks->Deallocate();
        tracks->size = 0;
    }
    source->CopyHeadTrackArray(*tracks);
    this->startFrame = source->startFrame;
    this->endFrame = source->endFrame;
    this->cameraHandle = source->cameraHandle;
    this->SetMaxDialogueFOV(source->GetMaxDialogueFOV());
    this->SetFOVChangeRate(source->GetFOVChangeRate());
    this->cameraRef = source->cameraRef;
    this->targetRef = source->targetRef;
}
}   // namespace f4m_140598980

// @f4 0x140598a20
// BGSSceneActionDialogue::CopyHeadTrackArray   bgssceneactiondialogue.cpp:890
namespace f4m_140598a30 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140598a30Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

// A BSTArray<unsigned int, BSTArrayHeapAllocator>.  src: PC_PDB_2019 0x140598a30 (parameter type)
class Unknown140598a30Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void Add(const uint32_t& item)
    {
        Unknown140598a30Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(uint32_t));
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            uint32_t* slot = static_cast<uint32_t*>(data) + index;
            if (slot) {
                *slot = item;
            }
        }
    }
};

class TESTopic;
class BGSKeyword;
class BGSSoundOutput;

// One action of a scene.  src: PC_PDB_2019 BGSSceneAction
class BGSSceneAction {
public:
    virtual ~BGSSceneAction();

    uint32_t iActorID;
    uint16_t iStartPhase;
    uint16_t iEndPhase;
    uint32_t iFlags;
    bool bActive : 1;
    bool bActionComplete : 1;
    uint32_t iUniqueID : 30;
};

class BSInputEnableLayer;

// A scene action in which an actor speaks a topic.  src: PC_PDB_2019 BGSSceneActionDialogue
class BGSSceneActionDialogue : public BGSSceneAction {
public:
    void CopyHeadTrackArray(Unknown140598a30Array& aiCopyTo);

    TESTopic* pTopic;
    float fMaxLoopTime;
    float fMinLoopTime;
    Unknown140598a30Array iHeadTrackTargetA;
    float fCurrentLoopTimer;
    BGSKeyword* pAnimFaceArchType;
    BGSKeyword* pSubtypeKeyword;
    BGSSoundOutput* pOutputModel;
    BSInputEnableLayer* pInputLayer;
    uint32_t iHeadTargetValue;
    float fHeadTrackChangeTimer;
};

// src: PC_PDB_2019 0x140598a30
void BGSSceneActionDialogue::CopyHeadTrackArray(Unknown140598a30Array& aiCopyTo)
{
    for (uint32_t i = 0; i < iHeadTrackTargetA.size; ++i) {
        uint32_t* items = static_cast<uint32_t*>(iHeadTrackTargetA.data);
        aiCopyTo.Add(items[i]);
    }
}
}   // namespace f4m_140598a30

// @f4 0x140598ad0
// BGSSceneActionDialogue::OnDelete   bgssceneactiondialogue.cpp:212
namespace f4m_140598ae0 {
struct FUN_140598ae0_Array
{
    void Free()
    {
        if (allocator.data)
        {
            allocator.Deallocate();
            base.size = 0;
        }
    }
    BSTArrayHeapAllocator allocator; // +0x00
    BSTArrayBase          base;      // +0x10 (size)
};

// Reasoned: frees the array at 0x30 and empties it.
struct FUN_140598ae0_Object
{
    void BGSSceneActionDialogue_OnDelete();

    uint8_t             unk00[0x30];
    FUN_140598ae0_Array array; // 0x30
};

void FUN_140598ae0_Object::BGSSceneActionDialogue_OnDelete()
{
    array.Free();
}
}   // namespace f4m_140598ae0

// @f4 0x140598b00
// BGSSceneActionDialogue::GetActionType   bgssceneactiondialogue.cpp:857
namespace f4m_140598b10 {
class BGSSceneActionDialogue;

int BGSSceneActionDialogue_GetActionType(const BGSSceneActionDialogue*)
{
    return 0;
}
}   // namespace f4m_140598b10

// @f4 0x140598b10
// BGSSceneActionDialogue::QIsLooping   bgssceneactiondialogue.cpp:865
namespace f4m_140598b20 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskWordAt12By1(const uint16_t* fields) {
    return static_cast<uint32_t>(fields[9]) & 0x1;
}
}   // namespace f4m_140598b20

// @f4 0x14059a1a0
// BGSSceneActionDialogue::LoadGame   bgssceneactiondialogue.cpp:740
namespace f4m_14059a1b0 {
uint64_t BGSLoadGameBuffer_LoadDataEndian(uint64_t, uint64_t, uint32_t, uint32_t);
uint64_t BGSSceneAction_LoadGame(uint64_t, uint64_t, uint64_t);
uint64_t BSInputEnableManager_GetLayerFromIDAlways(uint64_t, uint32_t, uint64_t);

extern uint64_t DAT_1458d0780;

uint64_t BGSSceneActionDialogue_LoadGame(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    uint32_t outputValue1;
    BGSLoadGameBuffer_LoadDataEndian(arg3, arg1 + 0x48, 4, 4);
    outputValue1 = 0xffffffffu;
    BGSLoadGameBuffer_LoadDataEndian(arg3, reinterpret_cast<uintptr_t>(&outputValue1), 4, 4);
    const uint32_t value4 = outputValue1;
    if (value4 == 0xffffffffu) {
        const uint64_t callResult3 = BGSSceneAction_LoadGame(arg1, arg2, arg3);
        return callResult3;
    }
    const uint64_t value5 = DAT_1458d0780;
    const uint64_t callResult3 = BSInputEnableManager_GetLayerFromIDAlways(value5, value4, arg1 + 0x68);
    const uint64_t callResult4 = BGSSceneAction_LoadGame(arg1, arg2, arg3);
    return callResult4;
}
}   // namespace f4m_14059a1b0

// @f4 0x14059a230
// BGSSceneActionDialogue::SaveGame   bgssceneactiondialogue.cpp:752
namespace f4m_14059a240 {
// addr: 0x14059a240
// src: reasoned name, PC_PDB_2019 0x14059a240, BGSSceneActionDialogue SaveGame

struct SaveBufferLayout_14059a240
{
    void* pVTable;           // +0x00
    char* pBuffer;           // +0x08
    uint32_t uiCapacity;     // +0x10
    uint32_t uiPosition;     // +0x14
};

class BGSSaveGameBuffer : public SaveBufferLayout_14059a240
{
public:
    template <class T>
    void Put(T aValue, uint32_t auiSize)
    {
        uint32_t uiNewPos = uiPosition + auiSize;
        if (uiNewPos > uiCapacity)
            ExpandBuffer(uiNewPos);
        *reinterpret_cast<T*>(pBuffer + uiPosition) = aValue;
        uiPosition = uiNewPos;
    }

    void SaveData(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta)
    {
        if (auiSize == 4)
            Put(*static_cast<const uint32_t*>(apData), auiSize);
        else
            SaveDataEndian(apData, auiSize, auiType, auiMeta);
    }

    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiType, uint32_t auiMeta);

protected:
    void ExpandBuffer(uint32_t auiSize);
};

class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

struct BSInputEnableLayer_14059a240
{
    uint32_t uiLayerID;
};

struct SceneActionLayout_14059a240
{
};

class BGSSceneAction : public SceneActionLayout_14059a240
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class BGSSceneActionDialogue_14059a240 : public BGSSceneAction
{
public:
    char pad8[0x40];
    float fCurrentLoopTimer;          // +0x48
    char pad4C[0x1C];
    BSInputEnableLayer_14059a240* pInputLayer;  // +0x68

    virtual void BGSSceneActionDialogue_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

// Saves the loop timer and input layer, then the base action state.
void BGSSceneActionDialogue_14059a240::BGSSceneActionDialogue_SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Put(fCurrentLoopTimer, sizeof(float));
    uint32_t uilayerID;
    if (!pInputLayer)
        uilayerID = 0xFFFFFFFF;
    else
        uilayerID = pInputLayer->uiLayerID;
    apSaveGameBuffer->SaveData(&uilayerID, sizeof(uilayerID), 1, 0);
    BGSSceneAction::SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_14059a240

// @f4 0x14059a2e0
// BGSSceneActionDialogue::Revert   bgssceneactiondialogue.cpp:764
namespace f4m_14059a2f0 {
// src: RTTI (BGSSceneActionDialogue : BGSSceneAction). Virtual slot 13: resets the dialogue state (+0x48), drops
// its shared block (+0x68: released by BSInputEnableLayer_DecRef, freed to the MemoryManager on the last reference), clears
// flag 0x4000 (+0x10), then runs the BGSSceneAction version (BGSSceneAction_Revert). Real slot name unknown.

extern int DAT_1438cce00;               // MemoryManager singleton init state
extern MemoryManager DAT_1438cc980;     // MemoryManager singleton
void MemoryManager_UpdateInitState(MemoryManager* singleton, int* state);

struct SharedBlock14059a2f0;
int BSInputEnableLayer_DecRef(SharedBlock14059a2f0* block) throw();   // drops a reference, returns the remaining count

inline void FreeBlock14059a2f0(void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    DAT_1438cc980.Deallocate(block, false);
}

// A counted handle to the shared block.
struct SharedRef14059a2f0
{
    void Reset()
    {
        if (SharedBlock14059a2f0* block = ptr) {
            ptr = 0;
            if (BSInputEnableLayer_DecRef(block) == 0)
                FreeBlock14059a2f0(block);
        }
    }

    SharedBlock14059a2f0* ptr;
};

// src: RTTI (BGSSceneAction)
class BGSSceneAction
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Reset(void* scene);   // slot 13

    void BGSSceneAction_Revert(void* scene);   // BGSSceneAction::Reset

    char unk08[0x10 - 0x08];
    uint32_t flags;   // 10
};

// src: RTTI (BGSSceneActionDialogue)
class BGSSceneActionDialogue : public BGSSceneAction
{
public:
    virtual void Reset(void* scene);

    char unk18[0x48 - 0x18];
    uint32_t state;                  // 48
    char unk4c[0x68 - 0x4c];
    SharedRef14059a2f0 shared;       // 68
};

void BGSSceneActionDialogue::Reset(void* scene)
{
    state = 0;
    shared.Reset();
    flags &= ~0x4000u;
    BGSSceneAction_Revert(scene);
}
}   // namespace f4m_14059a2f0

// @f4 0x14059a570
// <lambda_48cb9cd1f845e3c45061f1403649975c>::operator()   bgsbasealias.h:166
namespace f4m_14059a580 {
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
int lambda_48cb9cd1_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14059a580

// @f4 0x14059a5a0
// <lambda_48cb9cd1f845e3c45061f1403649975c>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14059a5b0 {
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
int lambda_48cb9cd1(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14059a5b0

// @f4 0x14059a5e0
// <lambda_47f8af81d39275aa557fba57bbdd175c>::operator()   aiprocess.h:1380
namespace f4m_14059a5f0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_47f8af81_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_14059a5f0

// @f4 0x14059a610
// <lambda_ee3735f94912810a7b15d1ce7131e4c4>::operator()   aiprocess.h:1395
namespace f4m_14059a620 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ee3735f9_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_14059a620

// @f4 0x14059a650
// <lambda_2633b694cf8b2a29ef2701e4269a0982>::operator()   bgssceneactiondialogue.cpp:268
namespace f4m_14059a660 {
class BSFixedString {
public:
    BSFixedString& operator=(const char* string);

    const char* data;
};

int32_t FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class TESForm {
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void v0c();
    virtual void v0d();
    virtual void v0e();
    virtual void v0f();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v1a();
    virtual void v1b();
    virtual void v1c();
    virtual void v1d();
    virtual void v1e();
    virtual void v1f();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v2a();
    virtual void v2b();
    virtual void v2c();
    virtual void v2d();
    virtual void v2e();
    virtual void v2f();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual const char* GetFormEditorID();

    uint8_t unk08[0xc];
    uint32_t formID;
};

struct TopicInfo {
    uint8_t unk00[0x18];
    uint32_t flags;
};

struct DialogueAction {
    void lambda_2633b694_op_call(BSFixedString* text);

    TESForm** speaker;
    TopicInfo* info;
};

// Builds the debug text for a dialogue action.
void DialogueAction::lambda_2633b694_op_call(BSFixedString* text) {
    uint32_t index = info->flags & 0x3fffffff;
    TESForm* form = *speaker;
    uint32_t formID = form->formID;
    char buffer[0x100];
    FormatTextBuffer(buffer, sizeof(buffer), "%s (%08X) dialogue action %u", form->GetFormEditorID(), formID, index);
    *text = buffer;
}
}   // namespace f4m_14059a660

// @f4 0x14059a6e0
// <lambda_7a3e9d57cb9f9d7c20c00b21f47185ee>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14059a6f0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_7a3e9d57_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14059a6f0

// @f4 0x14059a760
// <lambda_55243d4496d509dd1acce8fe3ff43d64>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14059a770 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_55243d44_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_14059a770

// @f4 0x14059a7f0
// <lambda_4a20d6512074823e36ae8b54e6d56f57>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14059a800 {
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

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_4a20d651_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_14059a800

// @f4 0x14059a840
// <lambda_4a20d6512074823e36ae8b54e6d56f57>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14059a850 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4a20d651(ManagedObject* const& object)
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
}   // namespace f4m_14059a850

// @f4 0x14059a8c0
// <lambda_90ad7b1cfad9be4c59927d3d03caeb2d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14059a8d0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_90ad7b1c_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_14059a8d0

// @f4 0x14059a8e0
// <lambda_90ad7b1cfad9be4c59927d3d03caeb2d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14059a8f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_90ad7b1c(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14059a8f0

// @f4 0x14059a950
// <lambda_eb77ba5f6768530957bfdf74dab6f87d>::operator()   aiprocess.h:1441
namespace f4m_14059a960 {
class TESForm;
class FormEntryArray;

struct FormEntry14059a960 {
    TESForm* form;
};

struct FormTypeCollector14059a960 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry14059a960* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_14059a960(FormTypeCollector14059a960* collector, const FormEntry14059a960& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_14059a960

// @f4 0x14059a990
// <lambda_73eded0cd72588d0da574a9e0963d6f2>::operator()   aiprocess.h:1453
namespace f4m_14059a9a0 {
void BSTArray_Add_2(void* apArg1);

int lambda_73eded0c_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14059a9a0

// @f4 0x14059a9d0
// <lambda_7955090d3f13269f9a6ece8e68784c45>::operator()   aiprocess.h:1441
namespace f4m_14059a9e0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_7955090d_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14059a9e0

// @f4 0x14059aa00
// BSInputEnableManager::AllocateNewLayer<<lambda_2633b694cf8b2a29ef2701e4269a0982> >   bsinputenablemanager.h:157
namespace f4m_14059aa10 {
extern void* DAT_142cb78e8[];

// Reasoned: BSInputEnableManager::DebugNameFunctor<lambda> object: vtable plus the captured name.
struct FUN_14059aa10_Functor
{
    void** vtable;  // 0x00
    void*  capture; // 0x08
};

void BSInputEnableManager_AllocateNewLayerImpl(void* a, void* b, FUN_14059aa10_Functor* functor);

// Reasoned: forwards with a debug-name functor that captures the third argument.
void BSInputEnableManager_AllocateNewLayer(void* a, void* b, void* name)
{
    FUN_14059aa10_Functor functor;
    functor.vtable = DAT_142cb78e8;
    functor.capture = name;
    BSInputEnableManager_AllocateNewLayerImpl(a, b, &functor);
}
}   // namespace f4m_14059aa10

// @f4 0x14059aa40
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:962
namespace f4m_14059aa50 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_14059aa50

// @f4 0x14059ab00
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:438
namespace f4m_14059ab10 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_14059ab10

// @f4 0x14059ac70
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1058
namespace f4m_14059ac80 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_14059ac80

// @f4 0x14059ae80
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1024
namespace f4m_14059ae90 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_14059ae90

// @f4 0x14059af90
// BSInputEnableManager::DebugNameFunctor<<lambda_2633b694cf8b2a29ef2701e4269a0982> >::operator()   bsinputenablemanager.h:148
namespace f4m_14059afa0 {
class PinnedArrayAllocator;
void lambda_2633b694_op_call(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void BSInputEnableManager_DebugNameFunctor_op_call();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::BSInputEnableManager_DebugNameFunctor_op_call()
{
    lambda_2633b694_op_call(allocator);
}
}   // namespace f4m_14059afa0

// @f4 0x14059afa0
// BSInputEnableManager::DebugNameFunctor<<lambda_2633b694cf8b2a29ef2701e4269a0982> >::`scalar deleting destructor'
namespace f4m_14059afb0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142cb78e8;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSInputEnableManager_DebugNameFunctor_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142cb78e8;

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
}   // namespace f4m_14059afb0

// @f4 0x14059aff0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_14059b000 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_14059b000

// @f4 0x14059b090
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_14059b0a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14059b0a0

// @f4 0x14059b0d0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:236
namespace f4m_14059b0e0 {
// One slot of a scatter (open hash) table holding 16-byte key/value pairs; next is the chain link.
struct ScatterEntry24 {
    uint64_t key;          // 00
    uint64_t value;        // 08
    ScatterEntry24* next;  // 10  NULL = free slot; the table's sentinel ends a chain
};

// Header of the table (only the members these functions touch).
struct ScatterTable24 {
    uint32_t pad00;            // 00
    uint32_t capacity;         // 04  power of two
    uint32_t freeCount;        // 08
    uint32_t freeIndex;        // 0C  where the search for a free slot resumes
    ScatterEntry24* sentinel;  // 10  end-of-chain marker
};

// src: reasoned name. Finds a free slot by walking down from the last one handed out, and counts it as used.
ScatterEntry24* BSTScatterTableKernel_GetNewEntry(ScatterTable24* table, ScatterEntry24* entries)
{
    ScatterEntry24* result = NULL;
    const uint32_t freeCount = table->freeCount;
    if (freeCount) {
        const uint32_t mask = table->capacity - 1;
        do {
            table->freeIndex = (table->freeIndex - 1) & mask;
            ScatterEntry24* entry = &entries[table->freeIndex];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        table->freeCount = freeCount - 1;
    }
    return result;
}
}   // namespace f4m_14059b0e0

// @f4 0x14059b170
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:148
namespace f4m_14059b180 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_14059b180

// @f4 0x14059b180
// BGSSceneActionDialogue::QCameraSpeakerTarget   bgssceneactiondialogue.h:143
namespace f4m_14059b190 {
// Reasoned: true while bit 21 of the flags at 0x10 is clear.
struct FUN_14059b190_Object
{
    bool BGSSceneActionDialogue_QCameraSpeakerTarget() const;
    bool IsFlag21() const { return (bool)flag21; }

    uint8_t  unk00[0x10];
    uint32_t unkLow : 21; // 0x10
    uint32_t flag21 : 1;
    uint32_t unkHigh : 10;
};

bool FUN_14059b190_Object::BGSSceneActionDialogue_QCameraSpeakerTarget() const
{
    return IsFlag21() ? false : true;
}
}   // namespace f4m_14059b190

// @f4 0x14059b190
// BGSSceneActionDialogue::QDialogueAnimFaceArchType   bgssceneactiondialogue.h:141
namespace f4m_14059b1a0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    void* unk50;
};

void* BGSSceneActionDialogue_QDialogueAnimFaceArchType(UnkObject* self) {
    return self->unk50;
}
}   // namespace f4m_14059b1a0

// @f4 0x14059b1a0
// BGSSceneActionDialogue::QFaceTargetComplete   bgssceneactiondialogue.h:124
namespace f4m_14059b1b0 {
struct Record_14059b1b0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSSceneActionDialogue_QFaceTargetComplete(const Record_14059b1b0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 22);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b1b0

// @f4 0x14059b1b0
// BGSSceneActionDialogue::QHeadtrackPlayer   bgssceneactiondialogue.h:116
namespace f4m_14059b1c0 {
struct Record_14059b1c0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSSceneActionDialogue_QHeadtrackPlayer(const Record_14059b1c0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 17);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b1c0

// @f4 0x14059b1c0
// BGSSceneActionDialogue::QKeepHeadtrackTarget   bgssceneactiondialogue.h:120
namespace f4m_14059b1d0 {
struct Record_14059b1d0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSSceneActionDialogue_QKeepHeadtrackTarget(const Record_14059b1d0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 12);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b1d0

// @f4 0x14059b1d0
// BGSSceneActionDialogue::QLockPlayerControls   bgssceneactiondialogue.h:134
namespace f4m_14059b1e0 {
struct Record_14059b1e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSSceneActionDialogue_QLockPlayerControls(const Record_14059b1e0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 20);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b1e0

// @f4 0x14059b1e0
// BGSSceneActionDialogue::QMaxLoopTime   bgssceneactiondialogue.h:109
namespace f4m_14059b1f0 {
// src: reasoned name - the object whose level field this accessor returns.
class LevelHolder
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    float unk28;
};

float BGSSceneActionDialogue_QMaxLoopTime(LevelHolder* object)
{
    return object->unk28;
}
}   // namespace f4m_14059b1f0

// @f4 0x14059b1f0
// BGSSceneActionDialogue::QMinLoopTime   bgssceneactiondialogue.h:111
namespace f4m_14059b200 {
// The object whose value this accessor exposes; only the fields before the
// returned one are named here.
struct UnkLevelHolder_14059b200
{
    void* vtable;      // 00
    uint64_t unk08;    // 08
    uint64_t unk10;    // 10
    uint64_t unk18;    // 18
    uint64_t unk20;    // 20
    uint32_t unk28;    // 28
    float unk2C;       // 2C
};

float BGSSceneActionDialogue_QMinLoopTime(UnkLevelHolder_14059b200* self)
{
    return self->unk2C;
}
}   // namespace f4m_14059b200

// @f4 0x14059b200
// BGSSceneActionDialogue::QSoundOutputModel   bgssceneactiondialogue.h:98
namespace f4m_14059b210 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    void* unk60;
};

void* BGSSceneActionDialogue_QSoundOutputModel(UnkObject* self) {
    return self->unk60;
}
}   // namespace f4m_14059b210

// @f4 0x14059b210
// BGSSceneActionDialogue::QStartedTalking   bgssceneactiondialogue.h:128
namespace f4m_14059b220 {
struct Record_14059b220
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned int flags;
};
unsigned char BGSSceneActionDialogue_QStartedTalking(const Record_14059b220* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 14);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_14059b220

// @f4 0x14059b220
// BGSSceneActionDialogue::QSubtypeKeyword   bgssceneactiondialogue.h:138
namespace f4m_14059b230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    void* unk58;
};

void* BGSSceneActionDialogue_QSubtypeKeyword(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_14059b230

// @f4 0x14059b230
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:163
namespace f4m_14059b240 {
extern void* DAT_1437149e0;

// src: reasoned name (a global accessor; its real name is not known yet). Returns the address of global 0x1437149e0.
void* BSTScatterTableKernel_QTerminatorAddr()
{
    return &DAT_1437149e0;
}
}   // namespace f4m_14059b240

// @f4 0x14059b240
// BGSSceneActionDialogue::QUseSubtype   bgssceneactiondialogue.h:131
namespace f4m_14059b250 {
class BGSMovableStatic {
public:
    const void* virtualTable;
    void* sourceFiles;
    uint32_t formFlags;
};

uint8_t BGSSceneActionDialogue_QUseSubtype(const BGSMovableStatic* object)
{
    return (static_cast<uint8_t>(object->formFlags >> 10) & 1) != 0;
}
}   // namespace f4m_14059b250

// @f4 0x14059b250
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:916
namespace f4m_14059b260 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// src: reasoned
struct ActorInventoryMapTag;

// BSTScatterTable  // src: modding community
template <typename Key, typename Value, typename Tag>
struct BSTScatterTable {
    // src: reasoned
    struct Entry {
        Key key;
        Value value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const Entry* sentinel;
    uint64_t allocatorTag;
    Entry* entries;

    // src: reasoned
    void Grow();
};

// src: reasoned
typedef BSTScatterTable<uint64_t, uint64_t, ActorInventoryMapTag> ActorInventoryScatterTable;

// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    ActorInventoryScatterTable* table,
    ActorInventoryScatterTable::Entry* entries,
    uint32_t hash,
    ActorInventoryScatterTable::Entry* sourceEntry);

// BSTScatterTable<uint64_t, uint64_t, ActorInventoryMapTag>::Grow  // src: reasoned
template <>
void BSTScatterTable<uint64_t, uint64_t, ActorInventoryMapTag>::Grow() {
    uint32_t oldCapacity = capacity;
    Entry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    Entry* newEntries = static_cast<Entry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(Entry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        Entry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        Entry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_14059b260

// @f4 0x14059b380
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:370
namespace f4m_14059b390 {
struct HashEntry
{
    uint64_t key;
    uint64_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

bool BSTScatterTableKernel_SetAt_2(HashTable* table, HashEntry* entries, uint32_t hash, const HashEntry* entry)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
            bucket->next = table->chainEnd;
            --table->freeCount;
        } else {
            HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), entry, sizeof(*entry));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket)
                    home = home->next;
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), entry, sizeof(*entry));
                bucket->next = table->chainEnd;
            }
        }
        inserted = true;
    }
    return inserted;
}
}   // namespace f4m_14059b390

// @f4 0x14059b4d0
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1077
namespace f4m_14059b4e0 {
struct HashMap_14059b4e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_14059b4e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_14059b4e0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_14059b4e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_14059b4e0

// @f4 0x14059b570
// BGSSceneActionDialogue::SetFOVChangeRate   bgssceneactiondialogue.h:174
namespace f4m_14059b580 {
namespace BSCRC32
{
    void GenerateCRC(uint32_t& arCRC, uint64_t auiKey, uint32_t auiSeed);
}

// src: symbol map (scatter table template parameters)
struct BSTScatterTableDefaultKVStorage
{
};

// src: symbol map
template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
};

// src: symbol map (BSTScatterTableEntry<Key, Value, Storage>)
template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key key;                        // 00
    Value value;                    // 08
    BSTScatterTableEntry* next;     // 10
};

// src: symbol map
template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

// src: symbol map (BSTScatterTableTraits<Key, Value, Storage, HashPolicy, Allocator, N>)
template <class Key, class Value, class Storage, class HashPolicy, class Allocator, int N>
struct BSTScatterTableTraits
{
    typedef Key KeyType;
    typedef Value ValueType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
};

template <class Traits>
class BSTScatterTable;

// src: symbol map (BSTScatterTableBase<Traits>; layout from the code)
template <class Traits>
class BSTScatterTableBase
{
    template <class> friend class BSTScatterTable;

public:
    typedef typename Traits::EntryType Entry;

    static uint32_t CalcHash(const typename Traits::KeyType& arKey)
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)arKey, 0);
        return hash;
    }

    uint8_t pad00[0x04];
    uint32_t m_capacity;        // 04
    uint32_t m_freeCount;       // 08
    uint32_t m_freeIndex;       // 0c
    Entry* m_sentinel;          // 10
    uint8_t pad18[0x20 - 0x18];
    Entry* m_entries;           // 20

private:
    void Rehash();
};

// src: symbol map (BSTScatterTableKernel<Traits>)
template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;
    typedef typename Traits::ValueType Value;

    // src: symbol map
    struct NoOpPreviousValueFunctor
    {
    };

    Entry* GetNewEntry(Entry* apEntries);

    // src: symbol map (body reconstructed from its out-of-line copy; false when the table has to grow first)
    template <class Functor>
    bool SetAt(Entry* apEntries, uint32_t auiHash, const Key& arKey, const Value& arValue, Functor& arFunctor)
    {
        if (!apEntries)
            return false;
        Entry* entry = &apEntries[auiHash & (this->m_capacity - 1)];
        if (!entry->next) {
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
            --this->m_freeCount;
            return true;
        }
        Entry* iter = entry;
        do {
            if (iter->key == arKey) {
                iter->value = arValue;
                return true;
            }
            iter = iter->next;
        } while (iter != this->m_sentinel);
        Entry* free = GetNewEntry(apEntries);
        if (!free)
            return false;
        Entry* home = &apEntries[this->CalcHash(entry->key) & (this->m_capacity - 1)];
        if (entry == home) {
            Entry* next = entry->next;
            free->key = arKey;
            free->value = arValue;
            free->next = next;
            entry->next = free;
        } else {
            Entry* prev = home;
            while (prev->next != entry)
                prev = prev->next;
            memcpy_s(free, sizeof(Entry), entry, sizeof(Entry));
            prev->next = free;
            Entry* sentinel = this->m_sentinel;
            entry->key = arKey;
            entry->value = arValue;
            entry->next = sentinel;
        }
        return true;
    }
};

// src: symbol map (BSTScatterTable<Traits>)
template <class Traits>
class BSTScatterTable : public BSTScatterTableKernel<Traits>
{
public:
    typedef BSTScatterTableKernel<Traits> Kernel;

    // BSTScatterTable::SetAt, inlined.  src: reasoned name
    __forceinline void SetAt(typename Traits::KeyType arKey, const typename Traits::ValueType& arValue)
    {
        const uint32_t hash = this->CalcHash(arKey);
        typename Kernel::NoOpPreviousValueFunctor functor;
        while (!Kernel::SetAt(this->m_entries, hash, arKey, arValue, functor))
            this->Rehash();
    }
    // BSTScatterTable::GetAt, inlined (copies the key's value out when it is there).  src: reasoned name
    __forceinline bool GetAt(const typename Traits::KeyType& arKey, typename Traits::ValueType& arValue) const
    {
        const typename Kernel::Entry* entry = Find(arKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }
    // Finds the key's entry.  src: reasoned name
    __forceinline const typename Kernel::Entry* Find(const typename Traits::KeyType& arKey) const
    {
        const uint32_t hash = this->CalcHash(arKey);
        const typename Kernel::Entry* result = 0;
        if (this->m_entries) {
            const typename Kernel::Entry* entry = &this->m_entries[hash & (this->m_capacity - 1)];
            if (entry && entry->next) {
                do {
                    if (entry->key == arKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != this->m_sentinel);
            }
        }
        return result;
    }
    // BSTScatterTable remove, inlined (frees the key's entry).  src: reasoned name
    __forceinline void Remove(const typename Traits::KeyType& arKey)
    {
        const uint64_t hash = this->CalcHash(arKey);
        typename Kernel::Entry* entries = this->m_entries;
        if (entries) {
            typename Kernel::Entry* entry = &entries[hash & (this->m_capacity - 1)];
            if (entry->next) {
                typename Kernel::Entry* prev = 0;
                typename Kernel::Entry* sentinel = this->m_sentinel;
                do {
                    if (entry->key == arKey) {
                        typename Kernel::Entry* next = entry->next;
                        if (next == sentinel) {
                            if (prev)
                                prev->next = sentinel;
                            entry->next = 0;
                        } else {
                            entry->next = 0;
                            memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                            next->next = 0;
                        }
                        ++this->m_freeCount;
                        break;
                    }
                    prev = entry;
                    entry = entry->next;
                } while (entry != sentinel);
            }
        }
    }
};

class BGSSceneActionDialogue;

// src: PC_PDB_2019 (layout from the code)
struct FOVDATA
{
    float fFOV;                 // 00
    float fChangeRate;          // 04
};

typedef BSTScatterTableTraits<BGSSceneActionDialogue*, FOVDATA, BSTScatterTableDefaultKVStorage,
                              BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue*>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSSceneActionDialogue*, FOVDATA,
                                                                                BSTScatterTableDefaultKVStorage> >,
                              8>
    FOVDataTraits;

extern BSTScatterTable<FOVDataTraits> DAT_143714980;        // dialogue action -> camera FOV data

// src: PC_PDB_2019
class BGSSceneActionDialogue
{
public:
    void SetFOVChangeRate(float afChange);
};

// src: PC_PDB_2019 0x14059b580
void BGSSceneActionDialogue::SetFOVChangeRate(float afChange)
{
    FOVDATA fovdata;
    if (DAT_143714980.GetAt(this, fovdata) && fovdata.fFOV > 0.0f) {
        fovdata.fChangeRate = afChange;
        DAT_143714980.SetAt(this, fovdata);
    }
}
}   // namespace f4m_14059b580

// @f4 0x1429d4ed0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429d4ee0 {
void atexit_f(void (*callback)());
void destroy_HandleEntries();
extern uint64_t DAT_1438cd038;

// Clears the first quadword of each 16-byte entry in the table, walking
// downward through 0x200000 entries, then hands the completion callback
// to the registrar.
void init_HandleEntries() {
    int remaining = 0x1fffff;
    uint64_t* entry = &DAT_1438cd038;
    do {
        --remaining;
        *entry = 0;
        entry += 2;
    } while (remaining >= 0);
    atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_1429d4ee0

// @f4 0x1429d4f00
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429d4f10 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429d4f10

// @f4 0x1429d4f10
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_1429d4f20 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429d4f20()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429d4f20

// @f4 0x1429d4f60
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d4f70 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d4f70

// @f4 0x1429d4f70
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d4f80 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d4f80

// @f4 0x1429d4f80
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429d4f90 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429d4f90

// @f4 0x1429d4f90
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429d4fa0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429d4fa0

// @f4 0x1429d4fa0
// `dynamic initializer for 'BGSSceneActionDialogue::PlayerDialogueFOVOverrideMap''   bgssceneactiondialogue.cpp:45
namespace f4m_1429d4fb0 {
extern uint8_t destroy_PlayerDialogueFOVOverrideMap;
void* atexit_f(void*);

void* init_PlayerDialogueFOVOverrideMap(void) {
    return atexit_f(&destroy_PlayerDialogueFOVOverrideMap);
}
}   // namespace f4m_1429d4fb0

// @f4 0x1429d4fb0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429d4fc0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429d4fc0

// @f4 0x1429d4fd0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429d4fe0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429d4fe0

// @f4 0x1429d4ff0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d5000 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d5000

// @f4 0x1429d5000
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429d5010 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429d5010

// @f4 0x1429d5020
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429d5030 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429d5030

// @f4 0x1429d5040
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429d5050 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429d5050

// @f4 0x1429d5060
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429d5070 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429d5070

// @f4 0x1429d5080
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429d5090 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429d5090

// @f4 0x1429d50a0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429d50b0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459da9c4;
extern float DAT_1459da9c8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459da9c4 = fBS2HkScaleSC_f;
	DAT_1459da9c8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_1429d50b0

// @f4 0x1429d50d0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429d50e0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459da9b4;
extern float DAT_1459da9b8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459da9b4 = fHk2BSScaleSC;
	DAT_1459da9b8 = fHk2BSScaleSC;
}
}   // namespace f4m_1429d50e0

// @f4 0x142b6de50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b6de60 {
// Object whose reference count is kept in the low ten bits of a flags word.
struct CountedObject
{
    virtual ~CountedObject();
    virtual void DeleteThis();

    long refCountAndFlags;  // 0x08

    void DecRef()
    {
        if (((_InterlockedExchangeAdd(&refCountAndFlags, -1) - 1) & 0x3ff) == 0)
            DeleteThis();
    }
};

// One slot of the global table.
struct TableSlot
{
    CountedObject* object;
    uint64_t data;

    ~TableSlot()
    {
        if (object)
            object->DecRef();
    }
};

extern TableSlot DAT_1438cd038[0x200000];

// Releases the global table's slots at exit, last to first.
void destroy_HandleEntries()
{
    int i = 0x1fffff;
    TableSlot* slot = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --slot;
        slot->~TableSlot();
    }
}
}   // namespace f4m_142b6de60

// @f4 0x142b6deb0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6dec0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b6dec0

// @f4 0x142b6dec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6ded0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b6ded0

// @f4 0x142b6ded0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b6dee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b6dee0

// @f4 0x142b6dee0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b6def0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b6def0

// @f4 0x142b6def0
// `dynamic atexit destructor for 'BGSSceneActionDialogue::PlayerDialogueFOVOverrideMap''
namespace f4m_142b6df00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714980;
void BSTScatterTableBase_dtor(void *object);

void destroy_PlayerDialogueFOVOverrideMap_2() { BSTScatterTableBase_dtor(&DAT_143714980); }
}   // namespace f4m_142b6df00
