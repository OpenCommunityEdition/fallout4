#include "f4_common.h"
#include "BSTArray.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "TESObjectREFR.h"
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>

// @f4 0x1402c40c0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c40d0 {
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
}   // namespace f4m_1402c40d0

// @f4 0x1402c4110
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c4120 {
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
}   // namespace f4m_1402c4120

// @f4 0x1402c4160
// BGSSceneActionPlayerDialogue::BGSSceneActionPlayerDialogue   bgssceneactionplayerdialogue.cpp:60
namespace f4m_1402c4170 {
struct Object
{
	void** pVtable;
	char pad08[0x88];
	volatile unsigned int u90;
	char pad94[0x4];
	volatile unsigned __int64 u98;
	volatile unsigned __int64 ua0;
	volatile unsigned __int64 ua8;
	volatile unsigned __int64 ub0;
	volatile unsigned __int64 ub8;
	volatile unsigned __int64 uc0;
	volatile unsigned __int64 uc8;
	volatile unsigned __int64 ud0;
	volatile unsigned __int64 ud8;
	volatile unsigned int ue0;
};
void BGSSceneActionConversationBase_ctor(Object* apThis);
extern void* DAT_142c6ba68[];

Object* BGSSceneActionPlayerDialogue_ctor(Object* apThis)
{
	BGSSceneActionConversationBase_ctor(apThis);
	apThis->u90 = 0xffffffff;
	apThis->ue0 = 4;
	apThis->pVtable = DAT_142c6ba68;
	apThis->ud8 = 0;
	apThis->u98 = 0;
	apThis->ub8 = 0;
	apThis->ua0 = 0;
	apThis->uc0 = 0;
	apThis->ua8 = 0;
	apThis->uc8 = 0;
	apThis->ub0 = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace f4m_1402c4170

// @f4 0x1402c41e0
// BGSSceneActionPlayerDialogue::Load   bgssceneactionplayerdialogue.cpp:75
namespace f4m_1402c41f0 {
enum ChunkID
{
    CHUNK_ANAM = 0x4D414E41,
    CHUNK_DTID = 0x44495444,
    CHUNK_DTGT = 0x54475444,
};

class TESFile
{
public:
    bool NextChunk();
    ChunkID TESFile_GetTESChunk();                                      // type of the current chunk
    bool TESFile_GetChunkData(void* buffer, uint32_t size);              // reads the current chunk

    uint8_t pad000[0x2b0];
    uint16_t m_formVersion; // 2b0
};

extern const uint32_t pNPCResponseTopicChunksA[4];                           // player topic chunks (NPOT NNGT NNUT NQUT)
extern const uint32_t pNPCResponseSubtypeChunksA[4];                           // shared topic chunks (NPOS NNGS NNUS NQUS)

class TESTopic;

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);                             // slot 1

    bool BGSSceneAction_Load(TESFile* file);                            // BGSSceneAction::Load (slot 1), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    bool BGSSceneActionConversationBase_LoadChunk(TESFile* file);                            // loads the chunks shared by the conversation actions

    uint8_t pad20[0x90 - 0x20];
};

// src: RTTI (BGSSceneActionPlayerDialogue)
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    virtual bool Load(TESFile* file);                             // slot 1

    uint32_t m_dialogueTarget;      // 90 DTGT (DTID before form version 0x42)
    TESTopic* m_playerTopics[4];    // 98
    TESTopic* m_sharedTopics[4];    // b8
};

// src: RTTI (vtable slot 1 of BGSSceneActionPlayerDialogue)
bool BGSSceneActionPlayerDialogue::Load(TESFile* file)
{
    bool result = BGSSceneAction_Load(file);
    bool done = false;
    while (!done && result) {
        file->NextChunk();
        bool handled = false;
        const ChunkID chunk = file->TESFile_GetTESChunk();
        for (uint32_t i = 0; !handled && i < 4; ++i) {
            if (chunk == pNPCResponseTopicChunksA[i]) {
                uint32_t formID = 0;
                file->TESFile_GetChunkData(&formID, 4);
                m_playerTopics[i] = (TESTopic*)(uintptr_t)formID;
                handled = true;
            } else if (chunk == pNPCResponseSubtypeChunksA[i]) {
                uint32_t formID = 0;
                file->TESFile_GetChunkData(&formID, 4);
                m_sharedTopics[i] = (TESTopic*)(uintptr_t)formID;
                handled = true;
            }
        }
        if (!handled && !BGSSceneActionConversationBase_LoadChunk(file)) {
            switch (chunk) {
            case CHUNK_DTID:
                if (file->m_formVersion < 0x42) {
                    uint32_t target;
                    result = file->TESFile_GetChunkData(&target, 4);
                    m_dialogueTarget = target;
                }
                break;
            case CHUNK_DTGT: {
                uint32_t target;
                result = file->TESFile_GetChunkData(&target, 4);
                m_dialogueTarget = target;
                break;
            }
            case CHUNK_ANAM:
                done = true;
                break;
            default:
                done = true;
                break;
            }
        }
    }
    return result;
}
}   // namespace f4m_1402c41f0

// @f4 0x1402c4370
// BGSSceneActionPlayerDialogue::InitItem   bgssceneactionplayerdialogue.cpp:140
namespace f4m_1402c4380 {
class TESFile;
class TESQuest;

class TESForm
{
public:
    virtual ~TESForm();

    TESFile* GetFile(int32_t index);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    uint8_t pad08[0x20 - 0x08];
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);                          // looks a form up by its form ID

class BGSScene : public TESForm
{
public:
    uint8_t pad20[0xa8 - 0x20];
    TESQuest* m_parentQuest;    // a8
};

class TESTopic : public TESForm
{
public:
    void TESTopic_SetSceneforTopic(BGSScene* scene);                          // registers the scene with the topic

    uint8_t pad20[0x40 - 0x20];
    TESQuest* m_ownerQuest;     // 40
};

class BGSKeyword : public TESForm
{
};

template <class T>
inline bool FixupForm(T*& form, BGSScene* scene)
{
    uint32_t formID = (uint32_t)(uintptr_t)form;
    if (formID && scene) {
        TESForm::AddCompileIndex(formID, scene->GetFile(-1));
        form = dynamic_cast<T*>(TESForm_GetFormByNumericID(formID));
        return form != 0;
    }
    return true;
}
class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();
    virtual bool Load(TESFile* file);
    virtual void InitItem(BGSScene* scene);                       // slot 2

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionConversationBase)
class BGSSceneActionConversationBase : public BGSSceneAction
{
public:
    void BGSSceneActionConversationBase_InitItem(BGSScene* scene);                          // BGSSceneActionConversationBase::InitItem (slot 2), called directly

    uint8_t pad20[0x90 - 0x20];
};

// src: RTTI (BGSSceneActionPlayerDialogue)
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    uint32_t m_dialogueTarget;      // 90
    TESTopic* m_playerTopics[4];    // 98
    BGSKeyword* m_playerKeywords[4]; // b8
};

// src: RTTI (vtable slot 2 of BGSSceneActionPlayerDialogue)
void BGSSceneActionPlayerDialogue::InitItem(BGSScene* scene)
{
    BGSSceneActionConversationBase_InitItem(scene);
    for (uint32_t i = 0; i < 4; ++i) {
        if (FixupForm(m_playerTopics[i], scene) && m_playerTopics[i]) {
            m_playerTopics[i]->m_ownerQuest = scene->m_parentQuest;
            m_playerTopics[i]->TESTopic_SetSceneforTopic(scene);
        }
        FixupForm(m_playerKeywords[i], scene);
    }
}
}   // namespace f4m_1402c4380

// @f4 0x1402c4490
// BGSSceneActionPlayerDialogue::Copy   bgssceneactionplayerdialogue.cpp:912
namespace f4m_1402c44a0 {
struct Arg1;
struct Object;

struct Arg1
{
	char pad00[0x90];
	unsigned int u90;
	char pad94[0x4];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};

struct Object
{
	char pad00[0x90];
	unsigned int u90;
	char pad94[0x4];
	unsigned __int64 u98;
	unsigned __int64 ua0;
	unsigned __int64 ua8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned __int64 uc0;
	unsigned __int64 uc8;
	unsigned __int64 ud0;
};

void BGSSceneActionConversationBase_Copy();

void BGSSceneActionPlayerDialogue_Copy(Object* apThis, Arg1* apArg1)
{
	BGSSceneActionConversationBase_Copy();
	apThis->u90 = apArg1->u90;
	apThis->u98 = apArg1->u98;
	apThis->ub8 = apArg1->ub8;
	apThis->ua0 = apArg1->ua0;
	apThis->uc0 = apArg1->uc0;
	apThis->ua8 = apArg1->ua8;
	apThis->uc8 = apArg1->uc8;
	apThis->ub0 = apArg1->ub0;
	unsigned __int64 v0 = apArg1->ud0;
	apThis->ud0 = v0;
}
}   // namespace f4m_1402c44a0

// @f4 0x1402c4650
// BGSSceneActionPlayerDialogue::GetActionType   bgssceneactionplayerdialogue.cpp:906
namespace f4m_1402c4660 {
class BGSSceneActionPlayerDialogue;

unsigned int BGSSceneActionPlayerDialogue_GetActionType(const BGSSceneActionPlayerDialogue*)
{
    return 0x3u;
}
}   // namespace f4m_1402c4660

// @f4 0x1402c4660
// BGSSceneActionPlayerDialogue::SetInput   bgssceneactionplayerdialogue.cpp:897
namespace f4m_1402c4670 {
struct Type_145aa4388;
struct Object;

struct Type_145aa4388
{
	char pad00[0xd3c];
	unsigned int ud3c;
};

struct Object
{
	char pad00[0xe0];
	unsigned int ue0;
};

extern Type_145aa4388* pPlayer;

void BGSSceneActionPlayerDialogue_SetInput(Object* apThis)
{
	Type_145aa4388* v0 = pPlayer;
	apThis->ue0 = pPlayer->ud3c;
}
}   // namespace f4m_1402c4670

// @f4 0x1402c5cb0
// BGSSceneActionPlayerDialogue::ResetSpeechChallengeInfo   bgssceneactionplayerdialogue.cpp:1060
namespace f4m_1402c5cc0 {
void TESTopic_ResetChallengeInfos(__int64);

struct Object
{
    uint8_t pad[0x20]; // +0x0
    void* topics[4]; // +0x20
};

static inline bool HasMore(uint32_t index, uint32_t count)
{
    return index < count && index <= count;
}

void BGSSceneActionPlayerDialogue_ResetSpeechChallengeInfo(Object* obj)
{
    uint32_t count = 4;
    uint32_t index = 0;
    while (HasMore(index, count))
    {
        void* topic = obj->topics[index];
        if (topic != 0)
        {
            TESTopic_ResetChallengeInfos((__int64)topic);
        }
        ++index;
    }
}
}   // namespace f4m_1402c5cc0

// @f4 0x1402c5cf0
// BGSSceneActionPlayerDialogue::LoadGame   bgssceneactionplayerdialogue.cpp:854
namespace f4m_1402c5d00 {
// src: RTTI
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

struct Reader;

void BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* value);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void BGSSceneAction_LoadGame(void* first, void* second, void* third);

extern uint8_t DAT_1436d1468;
extern uint8_t DAT_1436cb140;

struct TopicLoadData_1402c5d00
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    TESTopic* topic;
};

TESTopic* ReadTopic_1402c5d00(Reader* reader)
{
    uint32_t formID = 0;
    BGSLoadGameBuffer_LoadFormID(reader, &formID);
    return dynamic_cast<TESTopic*>(TESForm_GetFormByNumericID(formID));
}

void BGSSceneActionPlayerDialogue_LoadGame(TopicLoadData_1402c5d00* data, void* second, Reader* reader)
{
    data->topic = ReadTopic_1402c5d00(reader);
    return BGSSceneAction_LoadGame(data, second, reader);
}
}   // namespace f4m_1402c5d00

// @f4 0x1402c5d70
// BGSSceneActionPlayerDialogue::SaveGame   bgssceneactionplayerdialogue.cpp:861
namespace f4m_1402c5d80 {
struct Object;

struct Object
{
	char pad00[0xd8];
	unsigned __int64 ud8;
};

void BGSSaveGameBuffer_SaveFormID(unsigned __int64, unsigned __int64, unsigned int);
void BGSSceneAction_SaveGame(Object*, unsigned __int64);

void BGSSceneActionPlayerDialogue_SaveGame(Object* apThis, unsigned __int64 auiArg1)
{
	BGSSaveGameBuffer_SaveFormID(auiArg1, apThis->ud8, 0);
	BGSSceneAction_SaveGame(apThis, auiArg1);
}
}   // namespace f4m_1402c5d80

// @f4 0x1402c5db0
// BGSSceneActionPlayerDialogue::Revert   bgssceneactionplayerdialogue.cpp:869
namespace f4m_1402c5dc0 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x74];
	unsigned __int64 u88;
	char pad90[0x48];
	unsigned __int64 ud8;
	unsigned int ue0;
};

unsigned __int64 BGSSceneAction_Revert();

void BGSSceneActionPlayerDialogue_Revert(Object* apThis)
{
	apThis->u10 = apThis->u10 & 0xfdffbfff;
	apThis->ud8 = 0;
	unsigned __int64 r0 = BGSSceneAction_Revert();
	unsigned __int64 v0 = r0;
	apThis->ue0 = 4;
	apThis->u88 = 0;
}
}   // namespace f4m_1402c5dc0

// @f4 0x1402c5e90
// BGSSceneActionPlayerDialogue::DisplaySpeechChallenge   bgssceneactionplayerdialogue.cpp:1001
namespace f4m_1402c5ea0 {
extern unsigned BSUntypedPointerHandle_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5>>
class BSPointerHandle : public H {};

template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const { return pObject; }
  T *operator->() const { return pObject; }
};

template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager
    : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5>> {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry
    BSPointerHandleManager_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle,
                              NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(
    const BSPointerHandle<T> &aHandle,
    NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5>>::Entry &rEntry =
        BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) ||
        (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->m_uiRefCount) >>
         11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}

template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle,
                                                                       *this);
  }
};
class TESTopicInfo;
class MenuTopicManager {
public:
  char data[0x14];
  BSPointerHandle<TESObjectREFR> hSpeaker;
};
class TESQuest {
public:
  BSPointerHandle<TESObjectREFR> GetAliasedRef(unsigned int aiAliasID) const throw();
};
class BGSScene {
public:
  char header[0xa8];
  TESQuest *pParentQuest;
};
enum SCENE_ACTION_PLAYER_RESPONSE_TYPE {};
extern TESObjectREFR *pPlayer;
extern TESObjectREFR *TESObjectREFR_pPlayerRefr;
extern MenuTopicManager *DAT_1458ceb30;
void EvaluateSpeechChallengeText(TESTopicInfo *apInfo, unsigned char byActionType,
                                 TESTopicInfo *apResponse, TESQuest *apParentQuest) throw();
class BGSSceneAction {
public:
  virtual ~BGSSceneAction();
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID;
};
class BGSSceneActionConversationBase : public BGSSceneAction {
public:
  char conversationData[0x90 - 0x20];
};
class BGSSceneActionPlayerDialogue : public BGSSceneActionConversationBase {
public:
  TESTopicInfo *GetCurrentTopicInfo(BGSScene *apParentScene, TESObjectREFR *apTarget,
                                    SCENE_ACTION_PLAYER_RESPONSE_TYPE aeType) const throw();
  void DisplaySpeechChallenge(BGSScene *apParentScene);
  unsigned iDialogueTarget;
  void *pNPCResponseTopicsA[4];
  void *pNPCResponseSubtypeKeywordsA[4];
  void *pTopic;
  SCENE_ACTION_PLAYER_RESPONSE_TYPE ePlayerInput;
};
// src: PC_PDB_2019 0x1402c5ea0
void BGSSceneActionPlayerDialogue::DisplaySpeechChallenge(BGSScene *apParentScene) {
  TESQuest *pquest = apParentScene->pParentQuest;
  BSPointerHandleSmartPointer<TESObjectREFR> spref(pquest->GetAliasedRef(iActorID));
  for (unsigned char i = 0; i < 4; ++i) {
    TESTopicInfo *pinfo;
    TESTopicInfo *presponse;
    if (spref == TESObjectREFR_pPlayerRefr) {
      BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(DAT_1458ceb30->hSpeaker);
      pinfo = GetCurrentTopicInfo(apParentScene, spspeaker, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
      presponse = GetCurrentTopicInfo(apParentScene, spref, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
    } else {
      pinfo = GetCurrentTopicInfo(apParentScene, spref, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
      presponse = GetCurrentTopicInfo(apParentScene, pPlayer, static_cast<SCENE_ACTION_PLAYER_RESPONSE_TYPE>(i));
    }
    EvaluateSpeechChallengeText(pinfo, i, presponse, pquest);
  }
}
}   // namespace f4m_1402c5ea0

// @f4 0x1402c6040
// BGSSceneActionPlayerDialogue::GetCurrentTopic   bgssceneactionplayerdialogue.cpp:761
#pragma push_macro("BGSDialogueBranch_1402c6050")
#pragma push_macro("BGSKeyword_1402c6050")
#pragma push_macro("BGSSceneActionPlayerDialogue_1402c6050")
#pragma push_macro("BGSScene_1402c6050")
#pragma push_macro("BGSStoryTeller_1402c6050")
#pragma push_macro("BSHandleRefObject_1402c6050")
#pragma push_macro("BGSSceneActionPlayerDialogue_GetCurrentTopic")
#pragma push_macro("SmartPtr_14000ac90_1402c6050")
#pragma push_macro("TESObjectREFR_1402c6050")
#pragma push_macro("TESQuest_1402c6050")
#pragma push_macro("TESTopicInfo_1402c6050")
#pragma push_macro("TESTopic_1402c6050")
namespace f4m_1402c6050 {
// addr: 0x1402c6050
// src: Fallout 4 PC_PDB_2019 0x1402c6050

#define SmartPtr_14000ac90_1402c6050 SmartPtr_14000ac90
#define BSHandleRefObject_1402c6050 BSHandleRefObject
#define TESObjectREFR_1402c6050 TESObjectREFR
#define TESQuest_1402c6050 TESQuest
#define BGSScene_1402c6050 BGSScene
#define TESTopic_1402c6050 TESTopic
#define TESTopicInfo_1402c6050 TESTopicInfo
#define BGSKeyword_1402c6050 BGSKeyword
#define BGSDialogueBranch_1402c6050 BGSDialogueBranch
#define BGSStoryTeller_1402c6050 BGSStoryTeller
#define BGSSceneActionPlayerDialogue_1402c6050 BGSSceneActionPlayerDialogue

struct TESTopic_1402c6050;
struct BGSKeyword_1402c6050;
struct BGSDialogueBranch_1402c6050;
struct BGSStoryTeller_1402c6050;

#define BGSSceneActionPlayerDialogue_GetCurrentTopic ReleaseHandleRef
struct BSHandleRefObject_1402c6050
{
    void** vtable;
    volatile long refCount;
    void BGSSceneActionPlayerDialogue_GetCurrentTopic()
    {
        if (((_InterlockedExchangeAdd(&refCount, -1) - 1) & 0x3ff) == 0)
            ((void(__stdcall*)(BSHandleRefObject_1402c6050*))vtable[1])(this);
    }
};
#undef BGSSceneActionPlayerDialogue_GetCurrentTopic

struct TESObjectREFR_1402c6050
{
    char pad00[0x20];
    BSHandleRefObject_1402c6050 handleRef;
};

struct SmartPtr_14000ac90_1402c6050
{
    TESObjectREFR_1402c6050* ptr;
};

struct ObjectRefHandle_1402c6050
{
    unsigned int value;
};

unsigned __int64 TESQuest_GetAliasedRef(void* quest, unsigned int* out, unsigned int alias);
bool ResolveHandle_14000ac90(const unsigned int* handle, SmartPtr_14000ac90_1402c6050& out);

struct TESQuest_1402c6050
{
    char pad00[0xa8];
};

struct BGSScene_1402c6050
{
    char pad00[0xa8];
    TESQuest_1402c6050* quest;
};

struct TESTopicInfo_1402c6050
{
    char pad00[0x20];
    TESTopic_1402c6050* topic;
};

TESTopicInfo_1402c6050* BGSStoryTeller_GetRunningQuestTopicInfo(void* storyTeller, int type, int subtype,
    TESObjectREFR_1402c6050* speaker, TESObjectREFR_1402c6050* target,
    TESTopic_1402c6050* topic, BGSDialogueBranch_1402c6050* branch, BGSKeyword_1402c6050* keyword);

extern void* pPlayer;
extern unsigned int BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[];
extern void* DAT_1458d0778;

struct BGSSceneActionPlayerDialogue_1402c6050
{
    char pad00[8];
    unsigned int alias;
    unsigned int pad0c;
    unsigned int flags;
    char pad14[0x20 - 0x14];
    TESTopic_1402c6050* topics20[4];
    BGSKeyword_1402c6050* keywords40[4];
    char pad60[0x98 - 0x60];
    TESTopic_1402c6050* topics98[4];
    BGSKeyword_1402c6050* keywordsB8[4];
    char padD8[8];
    int responseType;
};

TESTopic_1402c6050* BGSSceneActionPlayerDialogue_GetCurrentTopic(const BGSSceneActionPlayerDialogue_1402c6050* self,
    const BGSScene_1402c6050* scene, TESObjectREFR_1402c6050* target)
{
    TESTopic_1402c6050* result = 0;
    unsigned int handle;
    unsigned __int64 handleValue = TESQuest_GetAliasedRef(scene->quest, &handle, self->alias);
    SmartPtr_14000ac90_1402c6050 smart;
    smart.ptr = 0;
    ResolveHandle_14000ac90((const unsigned int*)handleValue, smart);

    int response = self->responseType;
    if (response != 4)
    {
        if (target != (TESObjectREFR_1402c6050*)pPlayer)
        {
            if ((self->flags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[response]) != 0)
            {
                BGSKeyword_1402c6050* keyword = self->keywords40[response];
                int subtype = keyword ? 0 : 2;
                TESTopicInfo_1402c6050* info = BGSStoryTeller_GetRunningQuestTopicInfo(DAT_1458d0778, 0, subtype,
                    (TESObjectREFR_1402c6050*)pPlayer, target, 0, 0, keyword);
                if (info)
                    result = info->topic;
            }
            else
                result = self->topics20[response];
        }
        else
        {
            if ((self->flags & BGSSceneActionConversationBase_pResponseUsesSubtypeFlagA[response + 4]) != 0)
            {
                int subtype = self->keywordsB8[response] ? 0 : 2;
                TESTopicInfo_1402c6050* info = BGSStoryTeller_GetRunningQuestTopicInfo(DAT_1458d0778, 0, subtype,
                    (TESObjectREFR_1402c6050*)pPlayer, target, 0, 0, 0);
                if (info)
                    result = info->topic;
            }
            else
                result = self->topics98[response];
        }
    }
    if (smart.ptr)
        smart.ptr->handleRef.ReleaseHandleRef();
    return result;
}
}   // namespace f4m_1402c6050
#pragma pop_macro("BGSDialogueBranch_1402c6050")
#pragma pop_macro("BGSKeyword_1402c6050")
#pragma pop_macro("BGSSceneActionPlayerDialogue_1402c6050")
#pragma pop_macro("BGSScene_1402c6050")
#pragma pop_macro("BGSStoryTeller_1402c6050")
#pragma pop_macro("BSHandleRefObject_1402c6050")
#pragma pop_macro("BGSSceneActionPlayerDialogue_GetCurrentTopic")
#pragma pop_macro("SmartPtr_14000ac90_1402c6050")
#pragma pop_macro("TESObjectREFR_1402c6050")
#pragma pop_macro("TESQuest_1402c6050")
#pragma pop_macro("TESTopicInfo_1402c6050")
#pragma pop_macro("TESTopic_1402c6050")

// @f4 0x1402c63b0
// BGSSceneActionPlayerDialogue::GetActionPercentDone   bgssceneactionplayerdialogue.cpp:1030
namespace f4m_1402c63c0 {
// src: PC_PDB_2019 0x1402c63c0 (declaration types; members are read and written at byte offsets)

extern float DAT_142c4b7a8;
extern uint64_t pPlayer;
bool DialogueItem_HasNextResponse(uint8_t*);
float Actor_GetPercentVoiceDone(uint8_t*);
uint8_t* AIProcess_GetGreetingInfo(uint8_t*);

float BGSSceneActionPlayerDialogue_GetActionPercentDone(uint8_t* self, uint8_t* a1)
{
    uint64_t t0;
    uint64_t t1;
    uint8_t* r2;
    bool r3;
    uint64_t t4;
    if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0xe) & (uint8_t)0x1) == (uint8_t)0x0)) {
        if (((uint8_t)((uint8_t)(*(uint32_t*)(self + 0x10) >> (uint8_t)0x19) & (uint8_t)0x1) != (uint8_t)0x0)) {
            t0 = pPlayer;
            t1 = *(uint64_t*)((uint8_t*)(uint8_t*)t0 + 0x300);
            r2 = AIProcess_GetGreetingInfo((uint8_t*)t1);
            if (((uint64_t)r2 != (uint64_t)0)) {
                r3 = DialogueItem_HasNextResponse(r2);
                if (((uint8_t)r3 == (uint8_t)0x0)) {
                    t4 = pPlayer;
                    return Actor_GetPercentVoiceDone((uint8_t*)t4);
                } else {
                    return 0.0f;
                }
            } else {
                return DAT_142c4b7a8;
            }
        } else {
            return 0.0f;
        }
    } else {
        return DAT_142c4b7a8;
    }
}
}   // namespace f4m_1402c63c0

// @f4 0x1402c6420
// BGSSceneActionPlayerDialogue::ResetSpeechChallengeTopicInfosFunctor::operator()   bgssceneactionplayerdialogue.cpp:1070
namespace f4m_1402c6430 {
void TESTopic_ResetChallengeInfos(void*, void*);

int BGSSceneActionPlayerDialogue_ResetSpeechChallengeTopicInfosFunctor_op_call(void* apArg1, void* apArg2)
{
    if (apArg2 != 0)
    {
        TESTopic_ResetChallengeInfos(apArg2, apArg2);
    }
    return 1;
}
}   // namespace f4m_1402c6430

// @f4 0x1402c6450
// <lambda_c0e7b689126d1fa81b31bf018336ad22>::operator()   bgsbasealias.h:166
namespace f4m_1402c6460 {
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
int lambda_c0e7b689_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1402c6460

// @f4 0x1402c6480
// <lambda_c0e7b689126d1fa81b31bf018336ad22>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1402c6490 {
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
int lambda_c0e7b689(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1402c6490

// @f4 0x1402c64c0
// <lambda_28c40d9a9f36fd9d08b070e23b575902>::operator()   aiprocess.h:1380
namespace f4m_1402c64d0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_28c40d9a_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1402c64d0

// @f4 0x1402c64f0
// <lambda_c43562b3331aeb73bf1434bab047d1c6>::operator()   aiprocess.h:1395
namespace f4m_1402c6500 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_c43562b3_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1402c6500

// @f4 0x1402c6510
// EvaluateSpeechChallengeText   bgssceneactionplayerdialogue.cpp:928
namespace f4m_1402c6520 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;
extern unsigned DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence) throw();
extern void MemoryManager_Deallocate(MemoryManager *self, void *apMem, bool abAlignmentRequired) throw();

class DynamicMemoryManagementPol {};
template <class Char, int Max, class Policy> class BSStringT : public Policy {
public:
  BSStringT() throw() : pString(0), sLen(0), sMaxLen(0) {}
  ~BSStringT() throw() {
    Char *mem = pString;
    if (mem) {
      if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(reinterpret_cast<char *>(&DAT_1438cc980), &DAT_1438cce00);
      MemoryManager_Deallocate(&DAT_1438cc980, mem, false);
    }
  }
  Char *pString;
  unsigned short sLen, sMaxLen;
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;
extern bool BSStringT_Set(BSString *self, char const *apString, unsigned __int64 auiMaxLen) throw();

extern unsigned BSUntypedPointerHandle_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other) throw() : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> > class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  virtual void DeleteThis();
  long uiRefCount;
  void IncRefCount() throw() { _InterlockedIncrement(&uiRefCount); }
  void DecRefCount() throw() {
    if (!(_InterlockedDecrement(&uiRefCount) & 0x3ff))
      DeleteThis();
  }
};
template <class T> class NiPointer {
public:
  T *pObject;
  NiPointer() throw() : pObject(0) {}
  ~NiPointer() throw() {
    if (pObject)
      pObject->DecRefCount();
  }
  NiPointer &operator=(T *apObject) throw() {
    T *pold = pObject;
    if (pold != apObject) {
      if (apObject)
        apObject->IncRefCount();
      pObject = apObject;
      if (pold)
        pold->DecRefCount();
    }
    return *this;
  }
  operator T *() const throw() { return pObject; }
  T *operator->() const throw() { return pObject; }
};

class TESObjectREFR;
template <class Handle> class BSPointerHandleManager {
public:
  struct Entry {
    unsigned int iHandleEntryBits;
    NiPointer<BSHandleRefObject> spPointer;
  };
};
class HandleManager : public BSPointerHandleManager<BSUntypedPointerHandle<21, 5> > {};
extern BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry BSPointerHandleManager_HandleEntries[];
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static bool GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw();
};
template <class T, class Manager>
bool BSPointerHandleManagerInterface<T, Manager>::GetSmartPointer(const BSPointerHandle<T> &aHandle, NiPointer<T> &spSmartPointerOut) throw() {
  const unsigned int iBits = aHandle.uiHandle;
  if (iBits) {
    const unsigned int iIndex = iBits & 0x1fffff;
    const unsigned int iAge = iBits & 0x3e00000;
    BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry &rEntry = BSPointerHandleManager_HandleEntries[iIndex];
    spSmartPointerOut = static_cast<T *>(rEntry.spPointer.pObject);
    if (!(rEntry.iHandleEntryBits & 0x4000000) || (rEntry.iHandleEntryBits & 0x3e00000) != iAge ||
        (static_cast<unsigned int>(spSmartPointerOut.pObject->uiRefCount) >> 11) != iIndex) {
      spSmartPointerOut = 0;
    }
  } else {
    spSmartPointerOut = 0;
  }
  return spSmartPointerOut.pObject != 0;
}
template <class T> class BSPointerHandleSmartPointer : public NiPointer<T> {
public:
  BSPointerHandleSmartPointer(BSPointerHandle<T> aHandle) throw() {
    BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(aHandle, *this);
  }
};

class TESForm {
public:
  virtual ~TESForm();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
};
class ExtraDataList;
class AIProcess;
class DialogueItem {
public:
  char data[0x18];
  class TESTopicInfo *pInfo;
};
class Actor;
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  virtual void Refr0();
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  Actor *AsActor() throw() { return formType == 0x41 ? reinterpret_cast<Actor *>(this) : 0; }
};
class Actor : public TESObjectREFR {
public:
  char actorData[0x300 - 0x108];
  AIProcess *pCurrentProcess;
};
class MenuTopicManager {
public:
  char data[0x14];
  BSPointerHandle<TESObjectREFR> hSpeaker;
};
extern MenuTopicManager *DAT_1458ceb30;

class TESTopicInfo : public TESForm {
public:
  char infoData[0x44 - 0x20];
  unsigned short wFlags;
  bool GetSaid() const throw() { return (wFlags >> 14) & 1; }
};
class TESQuest : public TESForm {
public:
  char questData[0x50 - 0x20];
  unsigned uiInstanceID;
};

extern bool TESTopicInfo_HasPrompt(TESTopicInfo const *self) throw();
extern char const *TESTopicInfo_GetPrompt(TESTopicInfo const *self) throw();
extern int TESTopicInfo_GetSuccessLevel(TESTopicInfo const *self) throw();
extern int TESTopicInfo_GetChallengeLevel(TESTopicInfo const *self) throw();
extern DialogueItem *AIProcess_GetGreetingInfo(AIProcess *self) throw();
extern DialogueItem *ExtraDataList_GetExtraSayToTopicDialogueItem(ExtraDataList *self) throw();
extern void BGSQuestInstanceText_ParseString(BSString &aInOutText, TESQuest const *apQuest, unsigned int auiInstanceID) throw();
extern void DialogueMenuUtils_SetButtonText(unsigned char byButtonID, BSString &astrButtonText, unsigned char abyChallengeValue, bool abAlreadySaid) throw();

extern Setting sDialogResponsePositive, sDialogResponseNegative, sDialogResponseNeutral, sDialogResponseQuestion;

// src: PC_PDB_2019 0x1402c6520
void EvaluateSpeechChallengeText(TESTopicInfo *apInfo, unsigned char byActionType, TESTopicInfo *apResponse, TESQuest *apParentQuest) {
  BSString strInfoText;
  unsigned int challenge = 0;
  if (apInfo) {
    if (TESTopicInfo_HasPrompt(apInfo)) {
      BSStringT_Set(&strInfoText, TESTopicInfo_GetPrompt(apInfo), 0);
    } else {
      switch (byActionType) {
      case 0:
        BSStringT_Set(&strInfoText, sDialogResponsePositive.uValue.str, 0);
        break;
      case 1:
        BSStringT_Set(&strInfoText, sDialogResponseNegative.uValue.str, 0);
        break;
      case 2:
        BSStringT_Set(&strInfoText, sDialogResponseNeutral.uValue.str, 0);
        break;
      case 3:
        BSStringT_Set(&strInfoText, sDialogResponseQuestion.uValue.str, 0);
        break;
      }
    }
    if (TESTopicInfo_GetSuccessLevel(apInfo) == -1)
      challenge = TESTopicInfo_GetChallengeLevel(apInfo);
  }
  bool said = false;
  if (apInfo)
    said = apInfo->GetSaid();
  if (apResponse && said)
    said = apResponse->GetSaid();
  if (!said) {
    BSPointerHandleSmartPointer<TESObjectREFR> spspeaker(DAT_1458ceb30->hSpeaker);
    if (spspeaker) {
      Actor *actor = spspeaker->AsActor();
      DialogueItem *item = actor ? AIProcess_GetGreetingInfo(actor->pCurrentProcess) : ExtraDataList_GetExtraSayToTopicDialogueItem(spspeaker->spExtraList);
      if (item && item->pInfo == apResponse)
        said = true;
    }
  }
  if (apParentQuest)
    BGSQuestInstanceText_ParseString(strInfoText, apParentQuest, apParentQuest->uiInstanceID);
  DialogueMenuUtils_SetButtonText(byActionType, strInfoText, challenge, said);
}
}   // namespace f4m_1402c6520

// @f4 0x1402c6710
// <lambda_72a3dd98310aa839a38c757960aac6bf>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c6720 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_72a3dd98_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c6720

// @f4 0x1402c6790
// <lambda_28e909818ec69cb4ea64ed466c7b775d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c67a0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_28e90981_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c67a0

// @f4 0x1402c6820
// <lambda_f17d5035e16777416118d3753f5227ce>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c6830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f17d5035_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c6830

// @f4 0x1402c6870
// <lambda_f17d5035e16777416118d3753f5227ce>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402c6880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f17d5035(ManagedObject* const& object)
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
}   // namespace f4m_1402c6880

// @f4 0x1402c68f0
// <lambda_eb1c0c0aecc5e7de88cdcf5ef6f5e039>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c6900 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_eb1c0c0a_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402c6900

// @f4 0x1402c6910
// <lambda_eb1c0c0aecc5e7de88cdcf5ef6f5e039>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402c6920 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_eb1c0c0a(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402c6920

// @f4 0x1402c6980
// <lambda_4978c533ffb9abc28dfa5f66bfaf521b>::operator()   aiprocess.h:1441
namespace f4m_1402c6990 {
class TESForm;
class FormEntryArray;

struct FormEntry1402c6990 {
    TESForm* form;
};

struct FormTypeCollector1402c6990 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1402c6990* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402c6990(FormTypeCollector1402c6990* collector, const FormEntry1402c6990& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1402c6990

// @f4 0x1402c69c0
// <lambda_80353a6a77cf0ee70ae5d6778af6d646>::operator()   aiprocess.h:1453
namespace f4m_1402c69d0 {
void BSTArray_Add_2(void* apArg1);

int lambda_80353a6a_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1402c69d0

// @f4 0x1402c6a00
// <lambda_77e06a6f763f25730e4163ffe0446d16>::operator()   aiprocess.h:1441
namespace f4m_1402c6a10 {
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
int lambda_77e06a6f_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1402c6a10

// @f4 0x1402c6a30
// BGSSceneActionConversationBase::ForEachResponseTopic<BGSSceneActionPlayerDialogue::ResetSpeechChallengeTopicInfosFunctor>   bgssceneactionconversationbase.h:100
namespace f4m_1402c6a40 {
void TESTopic_ResetChallengeInfos(void* obj);

struct Owner_1402c6a40
{
    char pad[0x20];
    void* items[4];     // 0x20

    int BGSSceneActionConversationBase_ForEachResponseTopic();
};

int Owner_1402c6a40::BGSSceneActionConversationBase_ForEachResponseTopic()
{
    uint32_t i = 0;
    bool done = false;
    while (!done)
    {
        if (i >= 4)
            done = true;
        else
        {
            if (items[i])
                TESTopic_ResetChallengeInfos(items[i]);
            ++i;
        }
    }
    return 1;
}
}   // namespace f4m_1402c6a40

// @f4 0x1402c6a80
// BGSSceneActionPlayerDialogue::~BGSSceneActionPlayerDialogue
namespace f4m_1402c6a90 {
extern "C" void* DAT_142c6b658[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct _1402c6a90_Arr {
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

struct _1402c6a90_ExtraObj {
    void* vtbl;
    uint64_t pad08[12];
    _1402c6a90_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_1402c6a90_ExtraObj();
};

_1402c6a90_ExtraObj::~_1402c6a90_ExtraObj() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = DAT_142c6b658;
}
}   // namespace f4m_1402c6a90

// @f4 0x1402c6ad0
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR,HandleManager> >::operator=
namespace f4m_1402c6ae0 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& BSPointerHandleSmartPointer_op_assign(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_1402c6ae0

// @f4 0x1402c6b20
// BGSSceneActionPlayerDialogue::`scalar deleting destructor'
namespace f4m_1402c6b30 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x60];
    void* m68; // +0x68
    uint8_t pad70[0x8];
    int m78; // +0x78
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c6b658[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* BGSSceneActionPlayerDialogue_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m68 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m68, apArg2);
        apArg1->m78 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m78);
    BSTArrayHeapAllocator_dtor(&apArg1->m68);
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
}   // namespace f4m_1402c6b30

// @f4 0x1402c6bd0
// ActorValue::QCHARISMA   actorvalue.h:208
namespace f4m_1402c6be0 {
// ActorValue_QCHARISMA: the pointer at +0x88 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_1402c6be0 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    void*    value;  // 88
};

Inner_1402c6be0* BSTSingletonImplicit_QInstance();

void* ActorValue_QCHARISMA()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_1402c6be0

// @f4 0x1429c0230
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c0240 {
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
}   // namespace f4m_1429c0240

// @f4 0x1429c0260
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c0270 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c0270

// @f4 0x1429c0270
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_1429c0280 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_1429c0280()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_1429c0280

// @f4 0x1429c02c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c02d0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c02d0

// @f4 0x1429c02d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c02e0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c02e0

// @f4 0x1429c02e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c02f0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c02f0

// @f4 0x1429c02f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c0300 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c0300

// @f4 0x1429c0300
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c0310 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c0310

// @f4 0x1429c0320
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c0330 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c0330

// @f4 0x1429c0340
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c0350 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c0350

// @f4 0x1429c0350
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c0360 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c0360

// @f4 0x1429c0370
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c0380 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c0380

// @f4 0x1429c0390
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c03a0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c03a0

// @f4 0x1429c03b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c03c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c03c0

// @f4 0x1429c03d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c03e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c03e0

// @f4 0x1429c03f0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c0400 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e2b24;
extern "C" float DAT_1458e2b28;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e2b24 = v;
    DAT_1458e2b28 = v;
}
}   // namespace f4m_1429c0400

// @f4 0x1429c0420
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c0430 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e2b14;
extern "C" float DAT_1458e2b18;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e2b14 = v;
    DAT_1458e2b18 = v;
}
}   // namespace f4m_1429c0430

// @f4 0x142b62210
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b62220 {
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
void DestroyNiPtrArray_142b62220() {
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
}   // namespace f4m_142b62220

// @f4 0x142b62270
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b62280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b62280

// @f4 0x142b62280
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b62290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b62290

// @f4 0x142b62290
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b622a0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b622a0

// @f4 0x142b622a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b622b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b622b0
