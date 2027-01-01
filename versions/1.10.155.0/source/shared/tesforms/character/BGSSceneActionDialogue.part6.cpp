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

// @f4 0x1429d4fa0
// `dynamic initializer for 'BGSSceneActionDialogue::PlayerDialogueFOVOverrideMap''   bgssceneactiondialogue.cpp:45
namespace f4m_1429d4fb0 {
extern uint8_t destroy_PlayerDialogueFOVOverrideMap;
void* atexit_f(void*);

void* init_PlayerDialogueFOVOverrideMap(void) {
    return atexit_f(&destroy_PlayerDialogueFOVOverrideMap);
}
}   // namespace f4m_1429d4fb0

// @f4 0x142b6def0
// `dynamic atexit destructor for 'BGSSceneActionDialogue::PlayerDialogueFOVOverrideMap''
namespace f4m_142b6df00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_143714980;
void BSTScatterTableBase_dtor(void *object);

void destroy_PlayerDialogueFOVOverrideMap_2() { BSTScatterTableBase_dtor(&DAT_143714980); }
}   // namespace f4m_142b6df00
