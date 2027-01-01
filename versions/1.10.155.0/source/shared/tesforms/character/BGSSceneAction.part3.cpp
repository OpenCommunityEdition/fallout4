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
