#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "BSFixedString.h"

// @f4 0x141aca3c0
// BSAudioManager::GetSoundHandleByFile   bsaudiomanager.cpp:3627
namespace f4m_141aca3d0 {
struct BSSoundHandle {
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

namespace BSResource {
struct ID;
}

class NiAVObject;
class NiPoint3;
class BSSoundMessage;
struct RenderCommand;

enum SOUND_MSG {
    SOUND_MSG_PLAY_FILE = 0x16
};

class BSGameSound_141aca3d0 {
public:
    uint8_t unk00[0x90];
    uint32_t uiID;
    uint32_t uiUsageFlags;
    uint8_t unk98[0x26];
    uint8_t ucPriority;
};

class SoundFactory_141aca3d0 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual BSGameSound_141aca3d0* Create(const BSResource::ID& arFile);
};

class RenderCommandList {
public:
    void PushBack(RenderCommand* msg);
};

class BSAudioManager {
public:
    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    RenderCommandList* pMessages[2];
    uint8_t unk18[0x40];
    uint8_t SoundStateMap[0x30];
    uint8_t unk88[0x184];
    uint32_t uiStateFlags;

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, uint32_t auiID, int64_t alData, void* apData, NiAVObject* apObj, const NiPoint3& arPos);
public:
    void GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, uint32_t auiUsageFlags, uint8_t aucPriority, const char* apDebugString);
};

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" volatile long DAT_145b0d218;
extern "C" SoundFactory_141aca3d0* DAT_145b0d210;
extern "C" uint8_t DAT_145b0d280[];
extern "C" BSSpinLock DAT_145b0d300;
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" void SetInitialMapEntry(uint32_t id, uint32_t flags, void* a, void* b);

struct AutoMemContext_141aca3d0 {
    explicit AutoMemContext_141aca3d0(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext_141aca3d0() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x141aca3d0
void BSAudioManager::GetSoundHandleByFile(BSSoundHandle& arHandle, const BSResource::ID& arFile, uint32_t auiUsageFlags, uint8_t aucPriority, const char* apDebugString) {
    AutoMemContext_141aca3d0 ctx(0x2f);
    arHandle.uiSoundID = 0xffffffffu;
    arHandle.bAssumeSuccess = false;
    arHandle.uiState = 0;
    uint32_t id = static_cast<uint32_t>(_InterlockedExchangeAdd(&DAT_145b0d218, 1) + 1);
    BSGameSound_141aca3d0* sound = DAT_145b0d210->Create(arFile);
    sound->ucPriority = aucPriority;
    sound->uiUsageFlags = auiUsageFlags;
    sound->uiID = id;
    BSSoundHandle tmp;
    tmp.uiSoundID = id;
    tmp.bAssumeSuccess = false;
    tmp.uiState = 0;
    arHandle = tmp;
    SetInitialMapEntry(id, auiUsageFlags, DAT_145b0d280, SoundStateMap);
    uint32_t soundID = sound->uiID;
    if (uiStateFlags & 1) {
        DAT_145b0d300.Lock();
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_PLAY_FILE, soundID, 0, sound, 0, NiPoint3_ZERO);
        pMessages[iMessageListIndex]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141aca3d0

// @f4 0x141aca850
// BSAudioManager::GetSyncedPlaybackSoundHandle   bsaudiomanager.cpp:3732
namespace f4m_141aca860 {
struct BSSoundHandle {
    uint32_t uiSoundID;
    bool bAssumeSuccess;
    uint8_t uiState;
};

namespace BSResource {
struct ID;
}

class NiAVObject;
class NiPoint3;
class BSSoundMessage;
struct RenderCommand;

enum SOUND_MSG {
    SOUND_MSG_SYNCED = 0x17
};

class BSGameSound_141aca860 {
public:
    uint8_t unk00[0x90];
    uint32_t uiID;
    uint32_t uiUsageFlags;
};

class SoundFactory_141aca860 {
public:
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual BSGameSound_141aca860* Create(const BSResource::ID& arFile);
};

class RenderCommandList {
public:
    void PushBack(RenderCommand* msg);
};

class BSAudioManager {
public:
    int32_t iMessageListIndex;
    int32_t iMessageProcessingListIndex;
    RenderCommandList* pMessages[2];
    uint8_t unk18[0x40];
    uint8_t SoundStateMap[0x30];
    uint8_t unk88[0x184];
    uint32_t uiStateFlags;

protected:
    BSSoundMessage* AcquireMessage(SOUND_MSG aeMsg, uint32_t auiID, int64_t alData, void* apData, NiAVObject* apObj, const NiPoint3& arPos);
public:
    void GetSyncedPlaybackSoundHandle(BSSoundHandle& arOutHandle, const BSSoundHandle& arSourceHandle, uint32_t auiUsageFlags);
};

extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" volatile long DAT_145b0d218;
extern "C" SoundFactory_141aca860* DAT_145b0d210;
extern "C" BSResource::ID DAT_145b0d248;
extern "C" uint8_t DAT_145b0d280[];
extern "C" BSSpinLock DAT_145b0d300;
extern "C" NiPoint3 NiPoint3_ZERO;
extern "C" void SetInitialMapEntry(uint32_t id, uint32_t flags, void* a, void* b);

struct AutoMemContext_141aca860 {
    explicit AutoMemContext_141aca860(uint32_t id) : prev(etMemContextS) {
        etMemContextS = id;
    }
    ~AutoMemContext_141aca860() {
        etMemContextS = prev;
    }
    uint32_t prev;
};

// src: PC_PDB_2019 0x141aca860
void BSAudioManager::GetSyncedPlaybackSoundHandle(BSSoundHandle& arOutHandle, const BSSoundHandle& arSourceHandle, uint32_t auiUsageFlags) {
    AutoMemContext_141aca860 ctx(0x2f);
    arOutHandle.uiSoundID = 0xffffffffu;
    arOutHandle.bAssumeSuccess = false;
    arOutHandle.uiState = 0;
    uint32_t id = static_cast<uint32_t>(_InterlockedExchangeAdd(&DAT_145b0d218, 1) + 1);
    BSGameSound_141aca860* sound = DAT_145b0d210->Create(DAT_145b0d248);
    sound->uiUsageFlags = auiUsageFlags;
    sound->uiID = id;
    BSSoundHandle tmp;
    tmp.uiSoundID = id;
    tmp.bAssumeSuccess = false;
    tmp.uiState = 0;
    arOutHandle = tmp;
    SetInitialMapEntry(id, auiUsageFlags, DAT_145b0d280, SoundStateMap);
    uint32_t srcID = arSourceHandle.uiSoundID;
    if (uiStateFlags & 1) {
        DAT_145b0d300.Lock();
        BSSoundMessage* msg = AcquireMessage(SOUND_MSG_SYNCED, srcID, 0, sound, 0, NiPoint3_ZERO);
        pMessages[iMessageListIndex]->PushBack(reinterpret_cast<RenderCommand*>(msg));
        DAT_145b0d300.Unlock();
    }
}
}   // namespace f4m_141aca860
