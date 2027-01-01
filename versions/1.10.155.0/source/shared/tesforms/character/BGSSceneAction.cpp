#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include "BSTArray.h"
#include "TESForm.h"
#include "BSSpinLock.h"
#include <new>
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140597400
// BGSSceneAction::CreateAction   bgssceneaction.cpp:29
namespace f4m_140597410 {
extern __declspec(thread) uint32_t etMemContextS;

struct ScopedMemoryContext {
  explicit ScopedMemoryContext(uint32_t context) throw() : saved(etMemContextS) {
    etMemContextS = context;
  }
  ~ScopedMemoryContext() throw() { etMemContextS = saved; }
  uint32_t saved;
};

void *AllocateDefaultAlignedBytes(unsigned __int64 aSize) throw();

class TESTopic;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BGSKeyword;

enum SCENE_ACTION_TYPE {
  SCENE_ACTION_DIALOGUE,
  SCENE_ACTION_PACKAGE,
  SCENE_ACTION_TIMER,
  SCENE_ACTION_PLAYER_DIALOGUE,
  SCENE_ACTION_START_SCENE,
  SCENE_ACTION_NPC_RESPONSE_DIALOGUE,
  SCENE_ACTION_RADIO
};

class BGSSceneAction {
public:
  static void *operator new(size_t size) throw() {
    return AllocateDefaultAlignedBytes(size);
  }
  BGSSceneAction() throw()
      : iActorID(0xffffffff), iStartPhase(0), iEndPhase(0), iFlags(0),
        bActive(false), bActionComplete(false), iUniqueID(0) {}
  virtual ~BGSSceneAction() throw();
  static BGSSceneAction *CreateAction(SCENE_ACTION_TYPE aeType);

  unsigned int iActorID;
  unsigned short iStartPhase;
  unsigned short iEndPhase;
  unsigned int iFlags;
  bool bActive : 1;
  bool bActionComplete : 1;
  unsigned int iUniqueID : 30;
};

class BGSSceneActionDialogue : public BGSSceneAction {
public:
  BGSSceneActionDialogue() throw();
  char data[0x78 - 0x20];
};

class BGSSceneActionPackage : public BGSSceneAction {
public:
  BGSSceneActionPackage() throw();
  char data[0x40 - 0x20];
};

class BGSSceneActionTimer : public BGSSceneAction {
public:
  BGSSceneActionTimer() throw();
  char data[0x38 - 0x20];
};

class BGSSceneActionPlayerDialogue : public BGSSceneAction {
public:
  BGSSceneActionPlayerDialogue() throw();
  char data[0xe8 - 0x20];
};

class BGSSceneActionStartScene : public BGSSceneAction {
public:
  BGSSceneActionStartScene() throw();
  char data[0x48 - 0x20];
};

class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  BGSSceneActionConversationBase() throw();
  char data[0x90 - 0x20];
};

class BGSSceneActionNPCResponseDialogue : public BGSSceneActionConversationBase {
public:
  virtual ~BGSSceneActionNPCResponseDialogue() throw();
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
  BGSSceneActionRadio() throw()
      : pTopic(0), pSound(0), pOutputModel(0), pSubtypeKeyword(0),
        pTopicSound(0), fSoundDuration(-1.0f), uiSoundID(0xffffffff),
        bSoundDone(false), pCurrentTopic(0), fFailTimer(0.0f) {}
  virtual ~BGSSceneActionRadio() throw();
  TESTopic *pTopic;
  BGSSoundDescriptorForm *pSound;
  BGSSoundOutput *pOutputModel;
  BGSKeyword *pSubtypeKeyword;
  BGSSoundDescriptorForm *pTopicSound;
  float fSoundDuration;
  unsigned int uiSoundID;
  bool bSoundDone;
  TESTopic *pCurrentTopic;
  float fFailTimer;
};

// src: PC_PDB_2019 0x140597410
BGSSceneAction *BGSSceneAction::CreateAction(SCENE_ACTION_TYPE aeType) {
  ScopedMemoryContext context(107);
  BGSSceneAction *paction = 0;
  switch (aeType) {
  case SCENE_ACTION_DIALOGUE:
    paction = new BGSSceneActionDialogue;
    break;
  case SCENE_ACTION_PACKAGE:
    paction = new BGSSceneActionPackage;
    break;
  case SCENE_ACTION_TIMER:
    paction = new BGSSceneActionTimer;
    break;
  case SCENE_ACTION_PLAYER_DIALOGUE:
    paction = new BGSSceneActionPlayerDialogue;
    break;
  case SCENE_ACTION_START_SCENE:
    paction = new BGSSceneActionStartScene;
    break;
  case SCENE_ACTION_NPC_RESPONSE_DIALOGUE:
    paction = new BGSSceneActionNPCResponseDialogue;
    break;
  case SCENE_ACTION_RADIO:
    paction = new BGSSceneActionRadio;
    break;
  }
  return paction;
}
}   // namespace f4m_140597410

// @f4 0x1405975d0
// BGSSceneAction::Load   bgssceneaction.cpp:66
namespace f4m_1405975e0 {
enum ChunkID
{
    CHUNK_ENAM = 0x4D414E45,
    CHUNK_ALID = 0x44494C41,
    CHUNK_FNAM = 0x4D414E46,
    CHUNK_NAM0 = 0x304D414E,
    CHUNK_INAM = 0x4D414E49,
    CHUNK_SNAM = 0x4D414E53,
};

class TESFile
{
public:
    bool NextChunk();
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool TESFile_GetChunkData(void* buffer, uint32_t size);              // reads the current chunk
};

// src: RTTI (BGSSceneAction); field names reasoned from the chunks
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    uint32_t m_actorID;         // 08 ALID
    uint16_t m_startPhase;      // 0c SNAM
    uint16_t m_endPhase;        // 0e ENAM
    uint32_t m_flags;           // 10 FNAM
    uint32_t pad14;             // 14
    uint32_t m_index : 30;      // 18 INAM
    uint32_t m_status : 2;      // 18
};

// src: RTTI (vtable slot 1 of BGSSceneAction)
bool BGSSceneAction::Load(TESFile* file)
{
    bool result = true;
    bool done = false;
    while (!done && result) {
        file->NextChunk();
        switch (file->TESFile_GetTESChunk()) {
        case CHUNK_ENAM: {
            uint32_t phase;
            result = file->TESFile_GetChunkData(&phase, 4);
            m_endPhase = (uint16_t)phase;
            done = true;
            break;
        }
        case CHUNK_NAM0:
            break;
        case CHUNK_ALID: {
            uint32_t actorID;
            result = file->TESFile_GetChunkData(&actorID, 4);
            m_actorID = actorID;
            break;
        }
        case CHUNK_FNAM:
            file->TESFile_GetChunkData(&m_flags, 4);
            break;
        case CHUNK_INAM: {
            uint32_t index;
            result = file->TESFile_GetChunkData(&index, 4);
            m_index = index;
            break;
        }
        case CHUNK_SNAM: {
            uint32_t phase;
            result = file->TESFile_GetChunkData(&phase, 4);
            m_startPhase = (uint16_t)phase;
            break;
        }
        default:
            result = false;
            break;
        }
    }
    return result;
}
}   // namespace f4m_1405975e0

// @f4 0x140597700
// BGSSceneAction::InitItem   bgssceneaction.cpp:135
namespace f4m_140597710 {
struct IndexedHandle_140597710
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t index;
};

struct OwnerWithTable_140597710
{
    uint8_t unk00[0xa8];
    void* table;
};

void* TESQuest_GetAlias(void* table, uint32_t index);

void BGSSceneAction_InitItem(IndexedHandle_140597710* handle, OwnerWithTable_140597710* owner)
{
    uint32_t index = handle->index;
    void* entry = TESQuest_GetAlias(owner->table, index);
    uint32_t result = (entry != 0) ? index : 0xffffffff;
    handle->index = result;
}
}   // namespace f4m_140597710

// @f4 0x140597740
// BGSSceneAction::ClearData   bgssceneaction.cpp:156
namespace f4m_140597750 {
// BGSSceneAction virtual function slot 4.  src: RTTI (class key and vtable).
// Sets the action state word to zero.
class BGSSceneAction {
public:
    void BGSSceneAction_ClearData();

    uintptr_t unk00;
    uintptr_t unk08;
    uint32_t  state;   // offset 0x10
};

void BGSSceneAction::BGSSceneAction_ClearData() {
    state = 0;
}
}   // namespace f4m_140597750

// @f4 0x140597750
// BGSSceneAction::Copy   bgssceneaction.cpp:263
namespace f4m_140597760 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x8];
	unsigned int u8;
	unsigned short uc;
	unsigned short ue;
	unsigned int u10;
};

struct Object
{
	char pad00[0x8];
	unsigned int u8;
	unsigned short uc;
	unsigned short ue;
	unsigned int u10;
};



void BGSSceneAction_Copy(Object* apThis, Arg1* apArg1)
{
	apThis->u8 = apArg1->u8;
	apThis->uc = (unsigned short)apArg1->uc;
	apThis->ue = (unsigned short)apArg1->ue;
	unsigned int v0 = apArg1->u10;
	apThis->u10 = v0;
}
}   // namespace f4m_140597760

// @f4 0x140597780
// BGSSceneAction::QIsLooping   bgssceneaction.cpp:257
namespace f4m_140597790 {
class BGSSceneAction;

bool BGSSceneAction_QIsLooping(const BGSSceneAction*)
{
    return false;
}
}   // namespace f4m_140597790

// @f4 0x140597790
// BGSSceneAction::QFaceHeadTrackTarget   bgssceneaction.cpp:251
namespace f4m_1405977a0 {
class BGSSceneAction;

bool BGSSceneAction_QFaceHeadTrackTarget(const BGSSceneAction*)
{
    return true;
}
}   // namespace f4m_1405977a0

// @f4 0x1405977a0
// BGSSceneAction::IsPackageActive   bgssceneaction.cpp:230
namespace f4m_1405977b0 {
class BGSSceneAction;

bool BGSSceneAction_IsPackageActive(const BGSSceneAction*)
{
    return false;
}
}   // namespace f4m_1405977b0

// @f4 0x1405977b0
// BGSSceneAction::LoadGame   bgssceneaction.cpp:201
namespace f4m_1405977c0 {
struct Obj {
    uint8_t unk00[0x14];
    uint8_t bit0 : 1;
    uint8_t bit1 : 1;
};

extern void BGSLoadGameBuffer_LoadDataEndian(void* a3, uint8_t* out, uint32_t a, uint32_t b);

// src: reasoned from disassembly
void BGSSceneAction_LoadGame(Obj* obj, int unused, void* a3) {
    uint8_t v;
    BGSLoadGameBuffer_LoadDataEndian(a3, &v, 1, 1);
    obj->bit0 = v;
    BGSLoadGameBuffer_LoadDataEndian(a3, &v, 1, 1);
    obj->bit1 = v;
}
}   // namespace f4m_1405977c0

// @f4 0x140597820
// BGSSceneAction::SaveGame   bgssceneaction.cpp:212
namespace f4m_140597830 {
// src: PC_PDB_2019 0x140597830 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, slots, layouts, the save helpers' layering)

class BGSLoadFormBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

class BGSScene;

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 11, SaveGame in slot 12, members and bit fields; the size,
// 0x20)
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void LoadGame(BGSScene* apScene, BGSLoadFormBuffer* apLoadGameBuffer);
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

private:
    uint8_t unknown008[0xC];
    bool bActive : 1;
    bool bActionComplete : 1;
    uint8_t unknown015[0xB];
};

// Saves whether the action is active, then whether it is complete. The metadata argument is unused by these writes and
// the game's code shows no value for it: written 0.
void BGSSceneAction::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    bool btemp = bActive;
    apSaveGameBuffer->SaveData(&btemp, sizeof(btemp), 0);
    btemp = bActionComplete;
    apSaveGameBuffer->SaveData(&btemp, sizeof(btemp), 0);
}
}   // namespace f4m_140597830

// @f4 0x1405978c0
// BGSSceneAction::Revert   bgssceneaction.cpp:222
namespace f4m_1405978d0 {
// BGSSceneAction virtual slot 13: clears two flag bits. // src: RTTI (owner in pack.json)

void BGSSceneAction_Revert(void* self)
{
    *(unsigned char*)((char*)self + 0x14) &= 0xfc;
}
}   // namespace f4m_1405978d0

// @f4 0x1405978d0
// BGSSceneAction::InitLoadGame   bgssceneaction.cpp:236
namespace f4m_1405978e0 {
// src: RTTI .?AVBGSSceneAction@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneAction {
public:
    virtual bool BGSSceneAction_QIsLooping();  // vtable slot 6
    virtual bool BGSSceneAction_QFaceHeadTrackTarget();  // vtable slot 7
    virtual bool BGSSceneAction_IsPackageActive();  // vtable slot 10
    virtual void BGSSceneAction_InitLoadGame();  // vtable slot 14
    virtual void BGSSceneAction_CleanUpActionActor();  // vtable slot 20
    virtual void BGSSceneAction_UpdateAction();  // vtable slot 21
};

// Does nothing in this class.
void BGSSceneAction::BGSSceneAction_InitLoadGame()
{
}
}   // namespace f4m_1405978e0

// @f4 0x1405978e0
// BGSSceneAction::ResetActionData   bgssceneaction.cpp:189
namespace f4m_1405978f0 {
class Object;

class Object
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	char pad08[0xc];
	unsigned char u14;
};



void BGSSceneAction_ResetActionData(Object* apThis)
{
	apThis->u14 = apThis->u14 & 0xfc;
	apThis->V20();
}
}   // namespace f4m_1405978f0

// @f4 0x140597900
// BGSSceneAction::GetInPhaseRange   bgssceneaction.cpp:179
namespace f4m_140597910 {
// Two sixteen-bit bounds held inside a larger block; the fields ahead of them are not read here.
struct Bounds
{
    uint8_t earlier[0x0c];
    uint16_t lowest;
    uint16_t highest;
};

// BGSSceneAction_GetInPhaseRange  // src: unknown
//
// Whether a value lies between the two bounds, counting both ends. A value below the lower bound
// answers no without looking at the upper one.
bool BGSSceneAction_GetInPhaseRange(const Bounds* bounds, unsigned int value)
{
    bool inside = false;

    if (value >= bounds->lowest && value <= bounds->highest)
        inside = true;
    return inside;
}
}   // namespace f4m_140597910

// @f4 0x140597930
// BGSSceneAction::StartAction   bgssceneaction.cpp:164
namespace f4m_140597940 {
// BGSSceneAction virtual slot 18: sets a flag bit. // src: RTTI (owner in pack.json)

void BGSSceneAction_StartAction(void* self)
{
    *(unsigned char*)((char*)self + 0x14) |= 1;
}
}   // namespace f4m_140597940

// @f4 0x140597940
// BGSSceneAction::EndAction   bgssceneaction.cpp:170
namespace f4m_140597950 {
// Updates the action's flags: clears bit 0, and sets bit 1 unless the virtual at +0x30 says otherwise.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BGSSceneAction); virtual slots and the flags field are named by their offset
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual bool unknown030();

    void BGSSceneAction_EndAction();

    unsigned char unknown008[0xC];
    uint8_t unknown014;   // 014
};

void BGSSceneAction::BGSSceneAction_EndAction()
{
    unknown014 &= ~1;
    if (!unknown030())
        unknown014 |= 2;
}
}   // namespace f4m_140597950

// @f4 0x140597970
// BGSSceneAction::CleanUpActionActor   bgssceneaction.cpp:241
namespace f4m_140597980 {
// src: RTTI .?AVBGSSceneAction@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneAction {
public:
    virtual bool BGSSceneAction_QIsLooping();  // vtable slot 6
    virtual bool BGSSceneAction_QFaceHeadTrackTarget();  // vtable slot 7
    virtual bool BGSSceneAction_IsPackageActive();  // vtable slot 10
    virtual void BGSSceneAction_InitLoadGame();  // vtable slot 14
    virtual void BGSSceneAction_CleanUpActionActor();  // vtable slot 20
    virtual void BGSSceneAction_UpdateAction();  // vtable slot 21
};

// Does nothing in this class.
void BGSSceneAction::BGSSceneAction_CleanUpActionActor()
{
}
}   // namespace f4m_140597980

// @f4 0x140597980
// BGSSceneAction::UpdateAction   bgssceneaction.cpp:244
namespace f4m_140597990 {
// src: RTTI .?AVBGSSceneAction@@; the functions below are the slots of its vtable that this class implements trivially. Their real names
// are not known yet, and parameters the bodies do not use are left out.
class BGSSceneAction {
public:
    virtual bool BGSSceneAction_QIsLooping();  // vtable slot 6
    virtual bool BGSSceneAction_QFaceHeadTrackTarget();  // vtable slot 7
    virtual bool BGSSceneAction_IsPackageActive();  // vtable slot 10
    virtual void BGSSceneAction_InitLoadGame();  // vtable slot 14
    virtual void BGSSceneAction_CleanUpActionActor();  // vtable slot 20
    virtual void BGSSceneAction_UpdateAction();  // vtable slot 21
};

// Does nothing in this class.
void BGSSceneAction::BGSSceneAction_UpdateAction()
{
}
}   // namespace f4m_140597990

// @f4 0x140597990
// <lambda_38999ae0997f28f4a15e953ba18de78a>::operator()   bgsbasealias.h:166
namespace f4m_1405979a0 {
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
int lambda_38999ae0_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1405979a0

// @f4 0x1405979c0
// <lambda_38999ae0997f28f4a15e953ba18de78a>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1405979d0 {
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
int lambda_38999ae0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1405979d0

// @f4 0x140597a00
// <lambda_8aa6c39b83d61509a2ba0e281966004a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140597a10 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_8aa6c39b_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140597a10

// @f4 0x140597a80
// <lambda_c1d7e9cdbecbca9cc095f097233587e2>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140597a90 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c1d7e9cd_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140597a90

// @f4 0x140597b10
// <lambda_45f1d5bf77ec68b7cac4e4af4601b8b6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140597b20 {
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

bool lambda_45f1d5bf_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140597b20

// @f4 0x140597b60
// <lambda_45f1d5bf77ec68b7cac4e4af4601b8b6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140597b70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_45f1d5bf(ManagedObject* const& object)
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
}   // namespace f4m_140597b70

// @f4 0x140597be0
// <lambda_933c79b9f9d6bd18fcfcac0aa542cc0b>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140597bf0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_933c79b9_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140597bf0

// @f4 0x140597c00
// <lambda_933c79b9f9d6bd18fcfcac0aa542cc0b>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140597c10 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_933c79b9(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140597c10

// @f4 0x140597c30
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:606
namespace f4m_140597c40 {
// Bucket of a scatter table keyed by an 8-byte value.
struct ScatterTableEntry64 {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry64* next;
};

// Scatter table header; the entry storage is passed separately.
struct ScatterTable64 {
    uint32_t pad00;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t pad0C;
    ScatterTableEntry64* sentinel;
};

// src: reasoned name; BSTScatterTable-style remove: unlinks the entry with the key from its chain.
bool ScatterTable64_Remove_140597c40(ScatterTable64* table, ScatterTableEntry64* entries, uint32_t hash, const uint64_t* key)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry64* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry64* prev = 0;
            do {
                if (entry->key == *key) {
                    ScatterTableEntry64* next = entry->next;
                    removed = true;
                    if (next == table->sentinel) {
                        if (prev) {
                            prev->next = table->sentinel;
                        }
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(ScatterTableEntry64), next, sizeof(ScatterTableEntry64));
                        next->next = 0;
                    }
                    ++table->freeCount;
                } else {
                    prev = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140597c40

// @f4 0x140597d00
// BGSSceneActionDialogue::BGSSceneActionDialogue   bgssceneactiondialogue.h:57
namespace f4m_140597d10 {
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// Array of pointers built from its two out-of-line base constructors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    PointerArray() {
        BSTArrayHeapAllocator_ctor(&allocator);
        BSTArrayBase_ctor(&base);
    }
};

// Base of every scene action.  src: RTTI
class BGSSceneAction {
public:
    virtual void* DeleteThis(uint32_t flags);

    BGSSceneAction() : unk08(0xFFFFFFFF), unk0C(0), unk10(0) {
        unk14a = 0;
        unk14b = 0;
        unk18a = 0;
    }

    uint32_t unk08;     // +0x08
    uint32_t unk0C;  // +0x0C
    uint32_t unk10;    // +0x10
    uint8_t unk14a : 1;  // +0x14
    uint8_t unk14b : 1;
    uint8_t unk14c : 6;
    uint32_t unk18a : 30;  // +0x18
    uint32_t unk18b : 2;
};

// Dialogue scene action.  src: RTTI
class BGSSceneActionDialogue : public BGSSceneAction {
public:
    BGSSceneActionDialogue();

    void* unk20;               // +0x20
    float unk28;          // +0x28
    float unk2C;          // +0x2C
    PointerArray unk30;   // +0x30
    uint32_t unk48;     // +0x48
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    void* unk70;
};

BGSSceneActionDialogue::BGSSceneActionDialogue()
    : unk20(0), unk28(10.0f), unk2C(1.0f), unk48(0), unk50(0), unk58(0), unk60(0), unk68(0), unk70(0) {
}
}   // namespace f4m_140597d10

// @f4 0x140597d90
// BGSSceneActionNPCResponseDialogue::BGSSceneActionNPCResponseDialogue   bgssceneactionnpcresponsedialogue.h:23
namespace f4m_140597da0 {
extern char DAT_142cb7608;

struct VtableObject {
    void* vtable;
};

void BGSSceneActionConversationBase_ctor(VtableObject* object);

// Initializes the base part, then stores this type's vtable.
VtableObject* BGSSceneActionNPCResponseDialogue_ctor(VtableObject* object)
{
    BGSSceneActionConversationBase_ctor(object);
    object->vtable = &DAT_142cb7608;
    return object;
}
}   // namespace f4m_140597da0

// @f4 0x140597e80
// BGSSceneActionDialogue::~BGSSceneActionDialogue   bgssceneactiondialogue.h:60
namespace f4m_140597e90 {
// src: PC_PDB_2019 0x140597e90 (declaration types; members are read and written at byte offsets)

extern uint32_t DAT_143714984;
extern uint32_t DAT_143714988;
extern uint64_t DAT_143714990;
extern uint64_t DAT_1437149a0;
extern uint8_t DAT_142c6b658[];
extern uint8_t DAT_142cb7488[];
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_1438cce00[];
extern uint8_t* imp_memcpy_s;
uint32_t BSInputEnableLayer_DecRef(uint8_t*);
void MemoryManager_Deallocate(uint8_t*, uint8_t*, bool);
void MemoryManager_UpdateInitState(uint8_t*, uint8_t*);
void BSCRC32_GenerateCRC(uint8_t*, uint64_t, uint32_t);
void BSTArrayBase_dtor(uint8_t*);
void BSTArrayHeapAllocator_Deallocate(uint8_t*);
void BSTArrayHeapAllocator_dtor(uint8_t*);

void BGSSceneActionDialogue_dtor(uint8_t* a0)
{
    uint32_t h8;
    uint64_t v0;
    uint64_t v1;
    uint64_t v2;
    uint64_t v3;
    uint64_t v4;
    uint64_t v5;
    uint64_t v6;
    uint64_t v7;
    uint64_t t0;
    uint32_t t1;
    uint32_t t2;
    uint64_t t3;
    uint64_t t4;
    uint64_t t5;
    uint64_t t6;
    uint32_t r7;
    uint64_t t8;
    uint32_t r9;
    *(uint64_t*)(a0) = (uint64_t)DAT_142cb7488;
    BSCRC32_GenerateCRC((uint8_t*)&h8, (uint64_t)a0, 0);
    t0 = DAT_1437149a0;
    if ((t0 != (uint64_t)0)) {
        t1 = DAT_143714984;
        t2 = h8;
        if ((*(uint64_t*)(((uint8_t*)(uint8_t*)t0 + (((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2)) * 8) + 0x10) != (uint64_t)0)) {
            v0 = 0;
            v1 = (t0 + ((((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2)) * (uint64_t)8));
            t3 = DAT_143714990;
            do {
                t4 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                if ((*(uint64_t*)((uint8_t*)(uint8_t*)v1) == (uint64_t)a0)) {
                    t5 = *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10);
                    if ((t5 == t3)) {
                        if ((v0 != (uint64_t)0)) {
                            *(uint64_t*)((uint8_t*)(uint8_t*)v0 + 0x10) = t3;
                            v2 = v0;
                        } else {
                            v2 = (uint64_t)0;
                        }
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                    } else {
                        *(uint64_t*)((uint8_t*)(uint8_t*)v1 + 0x10) = (uint64_t)0;
                        ((void (*)(uint64_t, uint32_t, uint64_t, uint32_t))imp_memcpy_s)(v1, 0x18, t5, 0x18);
                        *(uint64_t*)((uint8_t*)(uint8_t*)t5 + 0x10) = (uint64_t)0;
                    }
                    DAT_143714988 = (DAT_143714988 + 1);
                    t6 = *(uint64_t*)(a0 + 0x68);
                    if ((t6 != (uint64_t)0)) {
                        r7 = BSInputEnableLayer_DecRef((uint8_t*)t6);
                        if ((r7 == 0)) {
                            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
                            }
                            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t6, false);
                        }
                        v3 = t6;
                    } else {
                        v3 = (uint64_t)0;
                    }
                    if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
                        BSTArrayHeapAllocator_Deallocate((a0 + 0x30));
                        *(uint32_t*)(a0 + 0x40) = 0;
                    }
                    BSTArrayBase_dtor((a0 + 0x40));
                    BSTArrayHeapAllocator_dtor((a0 + 0x30));
                    *(uint64_t*)(a0) = (uint64_t)DAT_142c6b658;
                    return;
                }
                v0 = v1;
                v1 = t4;
            } while ((v1 != t3));
            v4 = v0;
            v5 = t3;
        } else {
            v4 = (((uint64_t)(t1 - 1) & (uint64_t)t2) + (((uint64_t)(t1 - 1) & (uint64_t)t2) * (uint64_t)2));
            v5 = t0;
        }
        v6 = v5;
    } else {
        v6 = (uint64_t)0;
    }
    t8 = *(uint64_t*)(a0 + 0x68);
    if ((t8 != (uint64_t)0)) {
        r9 = BSInputEnableLayer_DecRef((uint8_t*)t8);
        if ((r9 == 0)) {
            if ((*(uint32_t*)DAT_1438cce00 != 2)) {
                MemoryManager_UpdateInitState(DAT_1438cc980, DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, (uint8_t*)t8, false);
        }
        v7 = t8;
    } else {
        v7 = (uint64_t)0;
    }
    if ((*(uint64_t*)(a0 + 0x30) != (uint64_t)0)) {
        BSTArrayHeapAllocator_Deallocate((a0 + 0x30));
        *(uint32_t*)(a0 + 0x40) = 0;
    }
    BSTArrayBase_dtor((a0 + 0x40));
    BSTArrayHeapAllocator_dtor((a0 + 0x30));
    *(uint64_t*)(a0) = (uint64_t)DAT_142c6b658;
}
}   // namespace f4m_140597e90

// @f4 0x140597fb0
// BGSSceneActionNPCResponseDialogue::~BGSSceneActionNPCResponseDialogue
namespace f4m_140597fc0 {
extern "C" void* DAT_142c6b658[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct _140597fc0_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _140597fc0_ExtraObj {
    void* vtbl;
    uint64_t pad08[12];
    _140597fc0_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_140597fc0_ExtraObj();
};

_140597fc0_ExtraObj::~_140597fc0_ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = DAT_142c6b658;
}
}   // namespace f4m_140597fc0

// @f4 0x140598000
// BGSSceneActionPackage::~BGSSceneActionPackage
namespace f4m_140598010 {
extern "C" void* DAT_142c6b658[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct _140598010_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _140598010_ExtraObj {
    void* vtbl;
    uint64_t pad08[4];
    _140598010_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_140598010_ExtraObj();
};

_140598010_ExtraObj::~_140598010_ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = DAT_142c6b658;
}
}   // namespace f4m_140598010

// @f4 0x140598070
// BSTScatterTableEntry<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140598080 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

struct LinkedObject
{
    void* dispatchTable;
    void* owner;
    void* link;

    LinkedObject* BSTScatterTableEntry_scalar_deleting_destructor(uint32_t deleteFlags);
};

LinkedObject* LinkedObject::BSTScatterTableEntry_scalar_deleting_destructor(uint32_t deleteFlags)
{
    link = 0;
    if (deleteFlags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140598080

// @f4 0x1405980c0
// BGSSceneActionDialogue::`scalar deleting destructor'
namespace f4m_1405980d0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSSceneActionDialogue_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSSceneActionDialogue_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSSceneActionDialogue_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1405980d0

// @f4 0x140598120
// BGSSceneActionNPCResponseDialogue::`scalar deleting destructor'
namespace f4m_140598130 {
// Unnamed engine helpers called by this routine.
extern "C" void BSTArrayBase_dtor(void*);
extern "C" void BSTArrayHeapAllocator_dtor(void*);
extern "C" void MemoryManager_UpdateInitState(void*, void*);
extern "C" void MemoryManager_Deallocate(void*, void*, int);

// Engine globals: the base-class vtable and the scene-action registration lists.
extern "C" {
extern void* DAT_142c6b658;   // src: RTTI, BGSSceneAction vtable
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
}

struct BGSSceneActionNPCResponseDialogue {
    void* vtable;                       // +0x00
    uint8_t reserved[0x60];             // +0x08
    BSTArrayHeapAllocator items;        // +0x68
    uint32_t count;                     // +0x78
};

void* BGSSceneActionNPCResponseDialogue_scalar_deleting_destructor(BGSSceneActionNPCResponseDialogue* self, uint32_t flags) {
    if (self->items.data) {
        self->items.Deallocate();
        self->count = 0;
    }
    BSTArrayBase_dtor(&self->count);
    BSTArrayHeapAllocator_dtor(&self->items);
    self->vtable = &DAT_142c6b658;
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, self, 0);
    }
    return self;
}
}   // namespace f4m_140598130

// @f4 0x1405981b0
// BGSSceneActionPackage::`scalar deleting destructor'
namespace f4m_1405981c0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x20];
    void* m28; // +0x28
    uint8_t pad30[0x8];
    int m38; // +0x38
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6b658[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BGSSceneActionPackage_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m28 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m28, apArg2);
        apArg1->m38 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m38);
    BSTArrayHeapAllocator_dtor(&apArg1->m28);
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
}   // namespace f4m_1405981c0

// @f4 0x140598240
// BGSSceneActionRadio::`scalar deleting destructor'
namespace f4m_140598250 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c6b658;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BGSSceneActionRadio_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c6b658;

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
}   // namespace f4m_140598250

// @f4 0x1405982c0
// BSTHashMapBase<BSTHashMapTraits<BGSSceneActionDialogue *,FOVDATA,BSTDefaultScatterTable<BGSSceneActionDialogue *,FOVDATA> > >::Remove   bsthashmap.h:238
namespace f4m_1405982d0 {
struct UnkTable_1405982d0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

struct UnkOwner_1405982d0
{
    uint64_t unk00;
    UnkTable_1405982d0 table;
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t seed);
void BSTScatterTableKernel_ConditionalRemoveAt(UnkTable_1405982d0* table, void* entries, uint32_t hash, uint64_t* key, bool* result);

void BSTHashMapBase_Remove(UnkOwner_1405982d0* owner, uint64_t* key)
{
    UnkTable_1405982d0* table = &owner->table;
    uint32_t hash;
    bool result;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    BSTScatterTableKernel_ConditionalRemoveAt(table, table->unk20, hash, key, &result);
}
}   // namespace f4m_1405982d0

// @f4 0x140598310
// BSTScatterTableKernel<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BST   bstscattertable.h:691
namespace f4m_140598320 {
uintptr_t BSTScatterTableKernel_ConditionalRemoveAt(void* self, void* a, void* b, void* c, void* scratch);

uintptr_t BSTScatterTableKernel_Remove(void* self, void* a, void* b, void* c)
{
    uintptr_t scratch[1];
    return BSTScatterTableKernel_ConditionalRemoveAt(self, a, b, c, scratch);
}
}   // namespace f4m_140598320

// @f4 0x140598330
// BSTScatterTableBase<BSTScatterTableTraits<BGSSceneActionDialogue *,FOVDATA,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BGSSceneActionDialogue *>,BSTScatterTableHeapAllocator<BSTSc   bstscattertable.h:1159
namespace f4m_140598340 {
struct HashMap_140598340
{
	uint64_t unk00;  // 00
	uint64_t unk08;  // 08
	uint64_t unk10;  // 10
	uint64_t unk18;  // 18
	void* entries;   // 20
};

void BSCRC32_GenerateCRC(uint32_t* a_hash, void* a_key, uint32_t a_seed);
bool BSTScatterTableKernel_ConditionalRemoveAt(HashMap_140598340* a_map, void* a_entries, uint32_t a_hash, void** a_key, bool* a_result);

bool BSTScatterTableBase_RemoveImpl(HashMap_140598340* a_map, void** a_key)
{
	uint32_t hash;
	bool result;
	BSCRC32_GenerateCRC(&hash, *a_key, 0);
	return BSTScatterTableKernel_ConditionalRemoveAt(a_map, a_map->entries, hash, a_key, &result);
}
}   // namespace f4m_140598340

// @f4 0x1429d4ea0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429d4eb0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429d4eb0

// @f4 0x1429d4eb0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429d4ec0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429d4ec0

// @f4 0x1429d4ec0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429d4ed0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429d4ed0

// @f4 0x142b6de30
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6de40 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b6de40

// @f4 0x142b6de40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6de50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b6de50
