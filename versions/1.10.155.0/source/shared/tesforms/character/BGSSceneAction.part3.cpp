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
