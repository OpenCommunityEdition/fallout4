#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

// @f4 0x1402c6f50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c6f60 {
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
}   // namespace f4m_1402c6f60

// @f4 0x1402c6fa0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c6fb0 {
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
}   // namespace f4m_1402c6fb0

// @f4 0x1402c6ff0
// BGSSceneActionRadio::Load   bgssceneactionradio.cpp:38
namespace f4m_1402c7000 {
// BGSSceneActionRadio::Load - chunk loader (virtual slot 1). src: PDB 1.10.155
struct TESFile;
class BGSSceneActionRadio;

extern "C" {
bool BGSSceneAction_Load(void* self, TESFile* file);
void TESFile_NextChunk(TESFile* file);
int TESFile_GetTESChunk(TESFile* file);
bool TESFile_GetChunkData(TESFile* file, void* buffer, unsigned int size);
}

static bool hasMore(bool ok, BGSSceneActionRadio* self)
{
	return ok && (self == self);
}

class BGSSceneActionRadio
{
public:
	bool BGSSceneActionRadio_Load(TESFile* file);

	void* vtable;
	unsigned int unk08;
	unsigned int unk0C;
	unsigned long long unk10;
	unsigned long long unk18;
	unsigned long long pTopic;
	unsigned long long pSound;
	unsigned long long pOutputModel;
	unsigned long long pSubtypeKeyword;
};

bool BGSSceneActionRadio::BGSSceneActionRadio_Load(TESFile* file)
{
	bool ok = BGSSceneAction_Load(this, file);
	unsigned int sharedValue;
	unsigned int soundValue;
	unsigned int outputValue;
	while (hasMore(ok, this))
	{
		TESFile_NextChunk(file);
		switch (TESFile_GetTESChunk(file))
		{
		case 'ATAD':
			sharedValue = 0;
			ok = TESFile_GetChunkData(file, &sharedValue, 4);
			pTopic = sharedValue;
			break;
		case 'CNEV':
			sharedValue = 0;
			TESFile_GetChunkData(file, &sharedValue, 4);
			pSubtypeKeyword = sharedValue;
			break;
		case 'DITH':
			ok = TESFile_GetChunkData(file, &soundValue, 4);
			pSound = soundValue;
			break;
		case 'MANA':
			goto done;
		case 'XAMD':
			ok = TESFile_GetChunkData(file, &outputValue, 4);
			pOutputModel = outputValue;
			break;
		default:
			break;
		}
	}
done:
	return ok;
}
}   // namespace f4m_1402c7000

// @f4 0x1402c7100
// BGSSceneActionRadio::InitItem   bgssceneactionradio.cpp:90
namespace f4m_1402c7110 {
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

class BGSSoundOutput : public TESForm
{
};

class BGSSoundDescriptorForm : public TESForm
{
};

template <class T>
__forceinline bool FixupForm(T*& form, BGSScene* scene, uint32_t& formID)
{
    formID = (uint32_t)(uintptr_t)form;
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

    void BGSSceneAction_InitItem(BGSScene* scene);                          // BGSSceneAction::InitItem (slot 2), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionRadio)
class BGSSceneActionRadio : public BGSSceneAction
{
public:
    virtual void InitItem(BGSScene* scene);                       // slot 2

    TESTopic* m_topic;                      // 20 DATA
    BGSSoundDescriptorForm* m_sound;        // 28 HTID
    BGSSoundOutput* m_soundOutput;          // 30 DMAX
    BGSKeyword* m_keyword;                  // 38 VENC
};

// src: RTTI (vtable slot 2 of BGSSceneActionRadio)
void BGSSceneActionRadio::InitItem(BGSScene* scene)
{
    uint32_t topicID;
    uint32_t soundID;
    uint32_t outputID;
    uint32_t keywordID;
    BGSSceneAction_InitItem(scene);
    if (FixupForm(m_topic, scene, topicID) && m_topic) {
        m_topic->m_ownerQuest = scene->m_parentQuest;
        m_topic->TESTopic_SetSceneforTopic(scene);
    }
    FixupForm(m_sound, scene, soundID);
    FixupForm(m_soundOutput, scene, outputID);
    FixupForm(m_keyword, scene, keywordID);
}
}   // namespace f4m_1402c7110

// @f4 0x1402c7290
// BGSSceneActionRadio::Copy   bgssceneactionradio.cpp:438
namespace f4m_1402c72a0 {
class TESTopic;
class BGSSoundDescriptorForm;
class BGSSoundOutput;
class BGSKeyword;

class BGSSceneAction {
public:
    virtual ~BGSSceneAction();
    void BGSSceneAction_Copy(const BGSSceneAction& source);

    uint32_t actorID;
    uint16_t startPhase;
    uint16_t endPhase;
    uint32_t flags;
    uint8_t status;
    uint32_t uniqueID;
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
    void BGSSceneActionRadio_Copy(const BGSSceneActionRadio& source);

    TESTopic* topic;
    BGSSoundDescriptorForm* sound;
    BGSSoundOutput* outputModel;
    BGSKeyword* subtypeKeyword;
};

// RTTI: BGSSceneActionRadio, slot 5 (Copy).
void BGSSceneActionRadio::BGSSceneActionRadio_Copy(const BGSSceneActionRadio& source)
{
    BGSSceneAction::BGSSceneAction_Copy(source);
    topic = source.topic;
    sound = source.sound;
    outputModel = source.outputModel;
    subtypeKeyword = source.subtypeKeyword;
}
}   // namespace f4m_1402c72a0

// @f4 0x1402c72e0
// BGSSceneActionRadio::GetActionType   bgssceneactionradio.cpp:432
namespace f4m_1402c72f0 {
class BGSSceneActionRadio;

unsigned int BGSSceneActionRadio_GetActionType(const BGSSceneActionRadio*)
{
    return 0x6u;
}
}   // namespace f4m_1402c72f0

// @f4 0x1402c72f0
// BGSSceneActionRadio::StartAction   bgssceneactionradio.cpp:130
namespace f4m_1402c7300 {
class Actor;
class BGSKeyword;
class BGSSoundDescriptorForm;
class BGSScene;
class BGSSoundOutput;
class ExtraDataList;
class PlayerCharacter;
class TESObjectREFR;
class TESQuest;
class TESTopic;

template <unsigned Bits, unsigned AgeBits> class BSUntypedPointerHandle {
public:
  unsigned value;
};
template <class T, class Base> class BSPointerHandle : public Base {
public:
  BSPointerHandle(const BSPointerHandle &other) { this->value = other.value; }
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>>
    ObjectHandle;

class TESQuest {
public:
  ObjectHandle GetAliasedRef(unsigned) const throw();
};
class BSHandleRefObject : public NiRefObject {
public:
    void release() {
        if (!(_InterlockedDecrement(reinterpret_cast<long*>(&m_uiRefCount)) & 1023))
            DeleteThis();
    }
};
struct RefMethods {
    void* preceding[192];
    bool (*IsDead)(TESObjectREFR*, bool);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {
public:
  char refData[0x100 - 0x30];
  ExtraDataList *spExtraList;
  bool IsDead(bool check) { return (*reinterpret_cast<RefMethods **>(this))->IsDead(this, check); }
  bool TestFormFlag(unsigned bit) const { return (iFormFlags >> bit) & 1; }
};
class BGSScene : public TESForm {
public:
  char sceneData[0xa8 - 0x20];
  TESQuest *pParentQuest;
  BGSScene *pTemplateScene;
  unsigned uiFlags;
};
template <class T> class NiPointer {
public:
  T *ptr;
  explicit NiPointer(ObjectHandle &h) throw();
  void Set(T *value) throw() {
    T *old = ptr;
    if (value != old) {
      if (value)
        value->IncRefCount();
      ptr = value;
      if (old)
        old->release();
    }
  }
  ~NiPointer() throw() {
    if (ptr)
      ptr->release();
  }
};

struct HandleEntry {
  unsigned state;
  BSHandleRefObject *object;
};
extern HandleEntry BSPointerHandleManager_HandleEntries[];
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5>> H;
  static bool GetSmartPointer(H &h, NiPointer<T> &out) throw() {
    if (h.value) {
      unsigned index = h.value & 0x1fffff;
      unsigned age = h.value & 0x3e00000;
      HandleEntry &entry = BSPointerHandleManager_HandleEntries[index];
      out.Set(static_cast<T *>(entry.object));
      if (!(entry.state & 0x4000000) || (entry.state & 0x3e00000) != age ||
          (static_cast<unsigned>(out.ptr->m_uiRefCount) >> 11) != index)
        out.Set(0);
    } else
      out.Set(0);
    return out.ptr != 0;
  }
};

template <class T> NiPointer<T>::NiPointer(ObjectHandle &h) throw() : ptr(0) {
  BSPointerHandleManagerInterface<T, HandleManager>::GetSmartPointer(h, *this);
}
class BGSSceneAction {
public:
  bool TestFlag(unsigned bit) const { return ((iFlags >> bit) & 1) != 0; }
  virtual ~BGSSceneAction();
  virtual bool Load(class TESFile *);
  virtual void InitItem(BGSScene *);
  virtual void OnDelete();
  virtual void ClearData();
  virtual void Copy(BGSSceneAction *);
  virtual bool QIsLooping() const;
  virtual bool QFaceHeadTrackTarget(const BGSScene *) const;
  virtual int GetActionType() const;
  virtual bool QActionCanEnd() const;
  virtual bool IsPackageActive(BGSScene *, class TESPackage *, Actor *) const;
  virtual void LoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void SaveGame(class BGSSaveFormBuffer *);
  virtual void Revert(class BGSLoadFormBuffer *);
  virtual void InitLoadGame(BGSScene *, class BGSLoadFormBuffer *);
  virtual void ResetActionData(BGSScene *);
  virtual void SetInput();
  virtual float GetActionPercentDone(const BGSScene *);
  virtual void StartAction(BGSScene *);
  virtual void EndAction(BGSScene *) throw();
  unsigned iActorID;
  unsigned short iStartPhase, iEndPhase;
  unsigned iFlags;
  unsigned char bActive : 1;
  unsigned char bActionComplete : 1;
  unsigned iUniqueID : 30;
};

class BGSSceneActionRadio : public BGSSceneAction {
public:
  TESTopic *pTopic;
  BGSSoundDescriptorForm *pSound;
  BGSSoundOutput *pOutputModel;
  BGSKeyword *pSubtypeKeyword;
  BGSSoundDescriptorForm *pTopicSound;
  float fSoundDuration;
  unsigned uiSoundID;
  bool bSoundDone;
  TESTopic *pCurrentTopic;
  float fFailTimer;
  virtual void StartAction(BGSScene *) throw(); // Q14: nonthrowing radio action override
};

class Actor : public TESObjectREFR {};
class PlayerCharacter : public Actor {};
class BGSStoryTeller;
class TESTopicInfo : public TESForm { public: TESTopic* pParentTopic; };
class BSSoundHandle {
public:
    BSSoundHandle() : iSoundID(~0u), bAssumeSuccess(false), eState(0) {}
    unsigned iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};
class DialogueItem {
public:
    struct Responses : BSTArrayHeapAllocator, BSTArrayBase {} lResponses;
    TESTopicInfo* pInfo;
    TESTopic* pTopic;
    TESQuest* pQuest;
    TESObjectREFR* pSpeaker;
    unsigned CurrentResponse;
    bool bEndResponse, bCanSkip, bSubtitle;
    DialogueItem();
    ~DialogueItem();
};
extern unsigned hPlayer;
extern TESObjectREFR* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer;
extern BGSStoryTeller* DAT_1458d0778;
extern bool RadioManager_GetIsAnyoneListening(class TESObjectREFR & arTransmitterRef);
extern class TESTopicInfo * BGSStoryTeller_GetRunningQuestTopicInfo(BGSStoryTeller *self, int aeType, int aeSubtype, class TESObjectREFR * apActor, class TESObjectREFR * apTarget, class TESTopic * apPrevTopic, class BGSDialogueBranch * apBranch, class BGSKeyword * apKeyword);
extern bool TESTopic_InitDialogueItem(TESTopic *self, class DialogueItem & arOutItem, class TESObjectREFR * apSpeaker, class TESObjectREFR * apTarget, class TESTopicInfo * apInfo, class TESTopic * apPreviousTopic, void * apConversationList);
extern void DialogueItem_RunResult(DialogueItem *self, int aeScript, bool abMenuWaiting);
extern void DialogueItem_RunStartSceneOnEndResult(DialogueItem *self);
extern class BGSSoundOutput const * BGSAudio_QPipboyHolotapeOutputModel();
extern class BGSSoundCategory * BGSAudio_QHolotapeSoundCategory();
extern void TESObjectREFR_StopCurrentDialogue(TESObjectREFR *self, bool aForce);
extern bool TESObjectREFR_VoiceSoundFunction(TESObjectREFR *self, class BSSoundHandle & arOutHandle, class TESTopic * apTopic, class Actor * apTarget, class BGSSoundOutput const * apOutputModel, class BGSSoundCategory const * apCategory);
extern void PlayerCharacter_StartHolotapeSoundfile(PlayerCharacter *self, class BGSSoundDescriptorForm & apSound, class BGSSoundOutput const * apOutputModel, class BGSSoundCategory const * apCategory);
extern unsigned int RadioManager_RadioSound(unsigned int auiSceneID, class TESObjectREFR & arTransmitterRef, class BGSSoundDescriptorForm & arSound, float afDurationRemaining);
extern void ExtraDataList_SetExtraSayToTopicSoundID(ExtraDataList *self, unsigned int aSoundID);
// src: PC_PDB_2019 0x1402c7300
void BGSSceneActionRadio::StartAction(BGSScene* apParentScene) throw() {
    bActive = true;
    iFlags &= ~0x4000u;
    fFailTimer = 0.0f;
    ObjectHandle hquestRef = apParentScene->pParentQuest->GetAliasedRef(iActorID);
    NiPointer<TESObjectREFR> spref(hquestRef);
    TESObjectREFR* ref = spref.ptr;
    bool listening = hquestRef.value == hPlayer || (ref && RadioManager_GetIsAnyoneListening(*ref));
    if (listening) apParentScene->uiFlags |= 128;
    else apParentScene->uiFlags &= ~128u;
    TESTopic* topic = pTopic;
    TESTopicInfo* info = 0;
    if (TestFlag(10)) {
        info = BGSStoryTeller_GetRunningQuestTopicInfo(DAT_1458d0778, 0, pSubtypeKeyword ? 0 : 2, ref, pPlayer, 0, 0, pSubtypeKeyword);
        topic = info ? info->pParentTopic : 0;
        bSoundDone = true;
    }
    pCurrentTopic = topic;
    if (!listening) {
        if (topic && ref) {
            DialogueItem item;
            if (TESTopic_InitDialogueItem(topic, item, ref, pPlayer, info, 0, 0)) {
                DialogueItem_RunResult(&item, 0, false);
                DialogueItem_RunStartSceneOnEndResult(&item);
                DialogueItem_RunResult(&item, 1, false);
            }
        }
        bSoundDone = true;
        EndAction(apParentScene);
        return;
    }
    const BGSSoundOutput* output = pOutputModel ? pOutputModel : BGSAudio_QPipboyHolotapeOutputModel();
    BGSSoundCategory* category = BGSAudio_QHolotapeSoundCategory();
    if (ref) {
        if (!ref->IsDead(true) && !ref->TestFormFlag(11) && !ref->TestFormFlag(5)) {
            TESObjectREFR_StopCurrentDialogue(ref, false);
            if (topic) {
                bSoundDone = true;
                if (ref == TESObjectREFR_pPlayerRefr) {
                    BSSoundHandle handle;
                    if (TESObjectREFR_VoiceSoundFunction(pPlayer, handle, topic, pPlayer, output, category))
                        iFlags |= 0x4000;
                    else EndAction(apParentScene);
                } else if (RadioManager_GetIsAnyoneListening(*ref)) {
                    BSSoundHandle hunused;
                    if (!TESObjectREFR_VoiceSoundFunction(ref, hunused, topic, pPlayer, pOutputModel, 0))
                        EndAction(apParentScene);
                }
            }
            if (pSound) {
                bSoundDone = false;
                if (ref == TESObjectREFR_pPlayerRefr)
                    PlayerCharacter_StartHolotapeSoundfile(pPlayer, *pSound, output, category);
                else
                    uiSoundID = RadioManager_RadioSound(apParentScene->iFormID, *ref, *pSound, 0.0f);
                ExtraDataList_SetExtraSayToTopicSoundID(ref->spExtraList, uiSoundID);
            }
            if (!pSound && !pTopic) EndAction(apParentScene);
        } else {
            if (topic) {
                DialogueItem item;
                if (TESTopic_InitDialogueItem(topic, item, ref, pPlayer, info, 0, 0)) {
                    DialogueItem_RunResult(&item, 0, false);
                    DialogueItem_RunStartSceneOnEndResult(&item);
                    DialogueItem_RunResult(&item, 1, false);
                }
            }
            bSoundDone = true;
            EndAction(apParentScene);
        }
    } else {
        EndAction(apParentScene);
    }
}
}   // namespace f4m_1402c7300

// @f4 0x1402c7ac0
// BGSSceneActionRadio::LoadGame   bgssceneactionradio.cpp:373
namespace f4m_1402c7ad0 {
// src: RTTI
class BGSSoundDescriptorForm : public TESForm
{
public:
    virtual ~BGSSoundDescriptorForm();
};

// src: RTTI
class TESTopic : public TESForm
{
public:
    virtual ~TESTopic();
};

struct File_1402c7ad0
{
    bool BGSLoadGameBuffer_LoadFormID(uint32_t* value) throw();
};

TESForm* TESForm_GetFormByNumericID(uint32_t formId) throw();
void BGSLoadGameBuffer_LoadDataEndian(File_1402c7ad0* file, void* data, uint32_t size, uint32_t count) throw();

static inline TESForm* ReadForm_1402c7ad0(File_1402c7ad0* file)
{
    uint32_t formId = 0;
    file->BGSLoadGameBuffer_LoadFormID(&formId);
    return TESForm_GetFormByNumericID(formId);
}

class SceneActionRadio_1402c7ad0
{
public:
    void BGSSceneActionRadio_LoadGame(void* arg, File_1402c7ad0* file);
    void BGSSceneAction_LoadGame(void* arg, File_1402c7ad0* file);

    char pad[0x40];
    BGSSoundDescriptorForm* sound;  // 0x40
    uint32_t value48;               // 0x48
    uint32_t value4c;               // 0x4c
    uint8_t value50;                // 0x50
    TESTopic* topic;                // 0x58
};

void SceneActionRadio_1402c7ad0::BGSSceneActionRadio_LoadGame(void* arg, File_1402c7ad0* file)
{
    sound = dynamic_cast<BGSSoundDescriptorForm*>(ReadForm_1402c7ad0(file));
    BGSLoadGameBuffer_LoadDataEndian(file, &value48, 4, 4);
    BGSLoadGameBuffer_LoadDataEndian(file, &value50, 1, 1);
    BGSLoadGameBuffer_LoadDataEndian(file, &value4c, 4, 4);
    topic = dynamic_cast<TESTopic*>(ReadForm_1402c7ad0(file));
    BGSSceneAction_LoadGame(arg, file);
}
}   // namespace f4m_1402c7ad0

// @f4 0x1402c7bc0
// BGSSceneActionRadio::SaveGame   bgssceneactionradio.cpp:384
namespace f4m_1402c7bd0 {
class TESForm;
class TESTopic;
class BGSSoundDescriptorForm;

// stand-in: BGSSaveFormBuffer (the save game write buffer)
class BGSSaveFormBuffer
{
public:
    virtual ~BGSSaveFormBuffer();

    void BGSSaveGameBuffer_SaveFormID(const TESForm* form, uint32_t flags);      // writes a form ID
    void BGSSaveGameBuffer_ExpandBuffer(uint32_t size);                            // grows the buffer to size bytes

    template <class T>
    void Write(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            BGSSaveGameBuffer_ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

class BGSSceneAction
{
public:
    virtual ~BGSSceneAction();

    void BGSSceneAction_SaveGame(BGSSaveFormBuffer* buffer);                // BGSSceneAction::SaveGame (slot 12), called directly

    uint8_t pad08[0x20 - 0x08];
};

// src: RTTI (BGSSceneActionRadio)
class BGSSceneActionRadio : public BGSSceneAction
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* buffer);             // slot 12

    uint8_t pad20[0x40 - 0x20];
    BGSSoundDescriptorForm* m_sound;    // 40
    float m_volume;                     // 48
    uint32_t m_soundID;                 // 4c
    bool m_playing;                     // 50
    TESTopic* m_currentTopic;           // 58
};

// src: reasoned name (vtable slot 12 of BGSSceneActionRadio: writes the running radio state to the save game)
void BGSSceneActionRadio::SaveGame(BGSSaveFormBuffer* buffer)
{
    buffer->BGSSaveGameBuffer_SaveFormID((const TESForm*)m_sound, 0);
    buffer->Write(m_volume);
    buffer->Write(m_playing);
    buffer->Write(m_soundID);
    buffer->BGSSaveGameBuffer_SaveFormID((const TESForm*)m_currentTopic, 0);
    BGSSceneAction_SaveGame(buffer);
}
}   // namespace f4m_1402c7bd0

// @f4 0x1402c7ca0
// BGSSceneActionRadio::Revert   bgssceneactionradio.cpp:396
namespace f4m_1402c7cb0 {
// src: reasoned name
struct Tracker {
    char unknown000[0x10];
    uint32_t flags;
    char unknown014[0x2c];
    void* target;
    float distance;
    int32_t index;
    bool active;
    char unknown051[7];
    void* other;
    uint32_t count;

    void BGSSceneActionRadio_Revert();
};

void BGSSceneAction_Revert(Tracker* tracker);

// Forgets the target, then finishes the reset.
void Tracker::BGSSceneActionRadio_Revert()
{
    flags &= ~0x4000u;
    active = false;
    target = 0;
    other = 0;
    count = 0;
    distance = -1.0f;
    index = -1;
    BGSSceneAction_Revert(this);
}
}   // namespace f4m_1402c7cb0

// @f4 0x1402c7d60
// <lambda_cd7182c13e0abe90823283501414c028>::operator()   bgsbasealias.h:166
namespace f4m_1402c7d70 {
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
int lambda_cd7182c1_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_1402c7d70

// @f4 0x1402c7d90
// <lambda_cd7182c13e0abe90823283501414c028>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_1402c7da0 {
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
int lambda_cd7182c1(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_1402c7da0

// @f4 0x1402c7dd0
// <lambda_600c10f8094301bb240d0811f702dac4>::operator()   aiprocess.h:1380
namespace f4m_1402c7de0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_600c10f8_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1402c7de0

// @f4 0x1402c7e00
// <lambda_0609236e356c135dc9a16d4e3ebc7e5c>::operator()   aiprocess.h:1395
namespace f4m_1402c7e10 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_0609236e_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1402c7e10

// @f4 0x1402c7e30
// <lambda_6f150bf75c0b157566bb492afab4b235>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c7e40 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_6f150bf7_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c7e40

// @f4 0x1402c7eb0
// <lambda_ff1885d8563a48052b617110e75f8bc5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402c7ec0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_ff1885d8_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402c7ec0

// @f4 0x1402c7f40
// <lambda_f43d2f02321d29c7b8d80412f6bb42d2>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c7f50 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f43d2f02_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1402c7f50

// @f4 0x1402c7f90
// <lambda_f43d2f02321d29c7b8d80412f6bb42d2>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402c7fa0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_f43d2f02(ManagedObject* const& object)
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
}   // namespace f4m_1402c7fa0

// @f4 0x1402c8010
// <lambda_05d56d57b8306129c4eb032a3812b8ba>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1402c8020 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_05d56d57_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1402c8020

// @f4 0x1402c8030
// <lambda_05d56d57b8306129c4eb032a3812b8ba>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402c8040 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_05d56d57(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_1402c8040

// @f4 0x1402c80a0
// <lambda_1b512eef82345d219109da83875f9edc>::operator()   aiprocess.h:1441
namespace f4m_1402c80b0 {
class TESForm;
class FormEntryArray;

struct FormEntry1402c80b0 {
    TESForm* form;
};

struct FormTypeCollector1402c80b0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry1402c80b0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_1402c80b0(FormTypeCollector1402c80b0* collector, const FormEntry1402c80b0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_1402c80b0

// @f4 0x1402c80e0
// <lambda_9caa8441ec3874ea48919a1df954f9a1>::operator()   aiprocess.h:1453
namespace f4m_1402c80f0 {
void BSTArray_Add_2(void* apArg1);

int lambda_9caa8441_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_1402c80f0

// @f4 0x1402c8120
// <lambda_f0e7c03e250338e18ec8c22207d577fe>::operator()   aiprocess.h:1441
namespace f4m_1402c8130 {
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
int lambda_f0e7c03e_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_1402c8130

// @f4 0x1402c8160
// TESForm::InitItemTT<BGSSoundDescriptorForm,TESForm::DefaultFormIDResolver<BGSSoundDescriptorForm> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED")
namespace f4m_1402c8170 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED
#define F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED
class BGSSoundDescriptorForm : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<BGSSoundDescriptorForm>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<BGSSoundDescriptorForm*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_1402c8170
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_BGSSoundDescriptorForm_DEFINED")

// @f4 0x1402c81e0
// BGSLoadGameBuffer::LoadFormID<BGSSoundDescriptorForm>   bgsloadgamebuffer.h:123
namespace f4m_1402c81f0 {
// src: RTTI
class BGSSoundDescriptorForm : public TESForm {
};

struct Reader;
bool BGSLoadGameBuffer_LoadFormID(Reader* reader, uint32_t* formID);
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Reads a form id and resolves it to a BGSSoundDescriptorForm; returns whether the read worked.
bool BGSLoadGameBuffer_LoadFormID_2(Reader* reader, BGSSoundDescriptorForm** out)
{
    uint32_t formID = 0;
    bool result = BGSLoadGameBuffer_LoadFormID(reader, &formID);
    *out = dynamic_cast<BGSSoundDescriptorForm*>(TESForm_GetFormByNumericID(formID));
    return result;
}
}   // namespace f4m_1402c81f0

// @f4 0x1402c8240
// TESForm::DefaultFormIDResolver<BGSSoundDescriptorForm>::operator()   tesform.h:1147
namespace f4m_1402c8250 {
// src: RTTI
class BGSSoundDescriptorForm : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a BGSSoundDescriptorForm.
BGSSoundDescriptorForm* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<BGSSoundDescriptorForm*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_1402c8250

// @f4 0x1429c0450
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c0460 {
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
}   // namespace f4m_1429c0460

// @f4 0x1429c0480
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c0490 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c0490

// @f4 0x1429c0490
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c04a0 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c04a0

// @f4 0x1429c04a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c04b0 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c04b0

// @f4 0x1429c04b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c04c0 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c04c0

// @f4 0x1429c04c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c04d0 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c04d0

// @f4 0x1429c04d0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c04e0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c04e0

// @f4 0x1429c04f0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c0500 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c0500

// @f4 0x1429c0510
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c0520 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c0520

// @f4 0x1429c0520
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_1429c0530 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_1429c0530

// @f4 0x1429c0540
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c0550 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c0550

// @f4 0x1429c0560
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_1429c0570 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_1429c0570

// @f4 0x1429c0580
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c0590 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c0590

// @f4 0x1429c05a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c05b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c05b0

// @f4 0x1429c05c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_1429c05d0 {
extern "C" float fBS2HkScaleSC_f;
extern "C" float vBS2HkScaleSC_f;
extern "C" float DAT_1458e2b84;
extern "C" float DAT_1458e2b88;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vBS2HkScaleSC()
{
    float v = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = v;
    DAT_1458e2b84 = v;
    DAT_1458e2b88 = v;
}
}   // namespace f4m_1429c05d0

// @f4 0x1429c05f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_1429c0600 {
extern "C" float fHk2BSScaleSC;
extern "C" float vHk2BSScaleSC_f;
extern "C" float DAT_1458e2b74;
extern "C" float DAT_1458e2b78;

// src: reasoned name - copies the source float into the three component globals.
void bhkConvert_init_vHk2BSScaleSC()
{
    float v = fHk2BSScaleSC;
    vHk2BSScaleSC_f = v;
    DAT_1458e2b74 = v;
    DAT_1458e2b78 = v;
}
}   // namespace f4m_1429c0600

// @f4 0x142b622b0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b622c0 {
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
void DestroyNiPtrArray_142b622c0() {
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
}   // namespace f4m_142b622c0

// @f4 0x142b62310
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b62320 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b62320

// @f4 0x142b62320
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b62330 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b62330

// @f4 0x142b62330
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b62340 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b62340

// @f4 0x142b62340
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b62350 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b62350
