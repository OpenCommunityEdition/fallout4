#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"
#include <stdint.h>
#include "BSTArray.h"
#include "NiRefObject.h"
#include "TESForm.h"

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
