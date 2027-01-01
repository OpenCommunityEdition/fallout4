#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include "MemoryManager.h"
#include <new>
#include <stdlib.h>
#include <cstdlib>
#include <string.h>
#include "Setting.h"

// @f4 0x140668030
// BSFaceGenAnimationData::ReleaseLipHandleIfFinished   bsfacegenanimationdata.cpp:389
namespace f4m_140668040 {
extern const float DAT_142c5fa44;
extern const float DAT_1437334b8;

class LipSynchAnim
{
public:
    float GetDuration() const { return frameCount * DAT_142c5fa44; }

private:
    unsigned int frameCount;
};

namespace LipSynchAnimDB
{
struct DBTraits;
}

namespace BSResource
{
struct EntryBase
{
    enum State
    {
        kStateMask = 0x70000000,
        kLoaded = 0x30000000,
        kInUse = 0x40000000
    };

    bool IsReady() const
    {
        unsigned int state = control & kStateMask;
        return state == kLoaded || state == kInUse;
    }

    unsigned char resourceID[0xC];
    unsigned int control;
    unsigned char cacheLinks[0x10];
};

struct EntryDBBaseUtil
{
    static bool ReleaseEntryAction(EntryBase*);
};

template <class Traits, class DB>
struct EntryDBTraits
{
    struct CArgs;
};

template <class Data, class Args>
class Entry : public EntryBase
{
public:
    Data data;
};

template <class EntryT>
class EntryQueue
{
public:
    void Push(EntryT*);

private:
    void* queueStorage[3];
};

template <class EntryT, unsigned int Buckets>
class EntryBucketQueue
{
public:
    void Push(EntryT* entry, unsigned int offset)
    {
        offset += currentBucket;
        queues[offset & (Buckets - 1)].Push(entry);
    }

private:
    EntryQueue<EntryT> queues[Buckets];
    volatile unsigned int currentBucket;
};

template <class Traits>
class EntryDB;

typedef EntryDB<LipSynchAnimDB::DBTraits> LipEntryDB;
typedef Entry<LipSynchAnim*, EntryDBTraits<LipSynchAnimDB::DBTraits, LipEntryDB>::CArgs> LipEntry;
extern LipEntryDB* DAT_1458d0790;

template <class Traits>
class EntryDB
{
public:
    static EntryDB* GetSingleton() { return DAT_1458d0790; }

    unsigned char resourceCache[0x2700];
    EntryBucketQueue<LipEntry, 2> releaseQueue;
};

template <class EntryT, class DB>
class RHandleType
{
public:
    bool IsReady() const { return entry && entry->IsReady(); }
    EntryT* entry;
};
}

class BSSoundHandle
{
public:
    BSSoundHandle() { Reset(); }

    void Reset()
    {
        soundID = -1;
        hasCachedState = false;
        playbackState = 0;
    }
    bool IsPlaying() const;

private:
    unsigned int soundID;
    bool hasCachedState;
    unsigned char playbackState;
};

extern "C" bool BSSoundHandle_IsValid(const BSSoundHandle*);

class BSFixedString
{
private:
    const char* data;
};

namespace FaceEmotionalIdles
{
struct InstanceData
{
    unsigned int handle;
    unsigned char instanceState[0x18];
};

enum TransitionRequestResult { kTransitionSucceeded };
TransitionRequestResult TransitionToState(const BSFixedString&, const InstanceData&, float);
}

class BSFaceGenAnimationData
{
protected:
    void ReleaseLipHandleIfFinished();

private:
    enum LipState
    {
        kDialogue = 1,
        kFadingOut,
        kIdle
    };

    typedef BSResource::RHandleType<BSResource::LipEntry, BSResource::LipEntryDB> LipHandle;
    unsigned char animationData[0x2A0];
    float lipTime;
    FaceEmotionalIdles::InstanceData emotionalIdle;
    LipHandle lipAnim;
    BSSoundHandle lipSound;
    BSFixedString emotionalExpression;
    unsigned char eyeTrackingState[8];
    LipState lipState;
};

// src: PC_PDB_2019 0x140668040
void BSFaceGenAnimationData::ReleaseLipHandleIfFinished()
{
    if (lipAnim.IsReady() && !lipSound.IsPlaying() && !BSSoundHandle_IsValid(&lipSound)) {
        if (!(lipAnim.entry->data->GetDuration() >= lipTime)) {
            BSResource::LipEntry* entry = lipAnim.entry;
            if (entry) {
                lipAnim.entry = 0;
                BSResource::LipEntryDB* db = BSResource::LipEntryDB::GetSingleton();
                if (BSResource::EntryDBBaseUtil::ReleaseEntryAction(entry)) {
                    db->releaseQueue.Push(entry, 1);
                }
            }
            lipSound.Reset();
            lipState = kFadingOut;
            FaceEmotionalIdles::TransitionToState(emotionalExpression, emotionalIdle, DAT_1437334b8);
        }
    }
}
}   // namespace f4m_140668040

// @f4 0x140668160
// BSFaceGenAnimationData::UpdateBlinking   bsfacegenanimationdata.cpp:299
namespace f4m_140668170 {
static float interpolate(float from, float to, float fraction) {
  return from + (to - from) * fraction;
}
static float clampedBlinkWeight(float value, float maxValue) {
  float limited = maxValue;
  if (value <= maxValue)
    limited = value;
  return limited > 0.0f ? limited : 0.0f;
}
struct FaceAnimationManager {
  char state[0x34f0];
  bool enabled;
};
extern FaceAnimationManager *DAT_1458d0880;
extern bool DAT_14373300c;
extern bool DAT_143733470;                 // bAllowBlinksDuringSpeech
extern float DAT_143733368, DAT_143733380; // fBlinkDownTime and fBlinkUpTime
extern float DAT_143733398, DAT_1437333b0; // fBlinkDelayMin and fBlinkDelayMax
extern float DAT_1437333e0;                // fFGBlinkClosedValue
extern float DAT_1459de790,
    DAT_1459de794; // inverse closing and opening durations
extern unsigned DAT_1437333f8,
    DAT_143733410; // left and right eye morph indices
extern float BSRandom_Float(float minimum, float maximum);
struct FaceDialogue {
  unsigned state[3];
  unsigned flags;
};
struct BSFaceGenAnimationData {
  char controller[0x18];
  float morphs[164];
  enum BlinkState { Waiting, Closing, Opening, Reset, Forced } blinkState;
  float blinkTimer, openValue;
  char state[12];
  FaceDialogue *dialogue;
  char modes[19];
  bool forceClosed;
  void setMorph(unsigned index, float weight) {
    morphs[index] = !(0.0f <= weight) ? 0.0f : weight;
  }
  void BSFaceGenAnimationData_BlinkEyes(float fraction);
};
// src: settings fBlinkDownTime, fBlinkUpTime, bAllowBlinksDuringSpeech
void BSFaceGenAnimationData_UpdateBlinking(BSFaceGenAnimationData *face, float delta) {
  if (delta > 0.0f && DAT_1458d0880->enabled && DAT_14373300c) {
    float timer = face->blinkTimer;
    switch (face->blinkState) {
    case BSFaceGenAnimationData::Waiting:
      if (face->dialogue) {
        unsigned state = face->dialogue->flags & 0x70000000;
        if ((state == 0x30000000 || state == 0x40000000) && !DAT_143733470)
          break;
      }
      if (timer > delta)
        timer -= delta;
      else {
        face->blinkState = BSFaceGenAnimationData::Closing;
        timer = DAT_143733368;
      }
      {
        float maxValue = DAT_1437333e0;
        float value = interpolate(face->openValue, maxValue, 0.0f);
        float weight = clampedBlinkWeight(value, maxValue);
        face->setMorph(DAT_1437333f8, weight);
        face->setMorph(DAT_143733410, weight);
      }
      break;
    case BSFaceGenAnimationData::Closing: {
      float amount = 1.0f;
      if (timer > delta) {
        timer -= delta;
        amount -= DAT_1459de790 * timer;
      } else {
        timer = DAT_143733380;
        face->blinkState = BSFaceGenAnimationData::Opening;
      }
      {
        float maxValue = DAT_1437333e0;
        float value = interpolate(face->openValue, maxValue, amount);
        float weight = clampedBlinkWeight(value, maxValue);
        face->setMorph(DAT_1437333f8, weight);
        face->setMorph(DAT_143733410, weight);
      }
      break;
    }
    case BSFaceGenAnimationData::Opening: {
      float amount = 0.0f;
      if (timer > delta) {
        timer -= delta;
        amount = DAT_1459de794 * timer;
      } else {
        timer = BSRandom_Float(DAT_143733398, DAT_1437333b0);
        face->blinkState = BSFaceGenAnimationData::Waiting;
      }
      face->BSFaceGenAnimationData_BlinkEyes(amount);
      break;
    }
    case BSFaceGenAnimationData::Reset:
      timer = BSRandom_Float(DAT_143733398, DAT_1437333b0);
      face->blinkState = BSFaceGenAnimationData::Waiting;
      break;
    case BSFaceGenAnimationData::Forced:
      if (face->forceClosed) {
        float amount = 1.0f;
        if (timer > delta) {
          timer -= delta;
          amount -= DAT_1459de790 * timer;
        }
        face->BSFaceGenAnimationData_BlinkEyes(amount);
      } else {
        timer = DAT_143733380;
        face->blinkState = BSFaceGenAnimationData::Opening;
      }
      break;
    }
    face->blinkTimer = timer;
  }
}
}   // namespace f4m_140668170

// @f4 0x1406688f0
// BSFaceGenAnimationData::TransitionToExpression   bsfacegenanimationdata.cpp:767
namespace f4m_140668900 {
extern void* DAT_1458e2a30;
extern float DAT_1437334b8;
extern float DAT_1437334a0;

int FaceEmotionalIdles_TransitionToState(void* arg, void* field, float tolerance);
void BSFixedString_op_assign(void* target, void* arg);

struct Owner_140668900
{
    uint8_t unk000[0x2a4];
    uint8_t field2a4;
    uint8_t unk2a5[0x2d0 - 0x2a5];
    uint8_t target2d0;
};

bool BSFaceGenAnimationData_TransitionToExpression(Owner_140668900* owner, void* arg)
{
    void* global = DAT_1458e2a30;
    float tolerance = DAT_1437334b8;
    if (*(int*)((uint8_t*)global + 0x40) != 0)
        tolerance = DAT_1437334a0;

    int result = FaceEmotionalIdles_TransitionToState(arg, &owner->field2a4, tolerance);
    if (result == -1)
        return true;
    if (result == 0)
        BSFixedString_op_assign(&owner->target2d0, arg);
    else
        return false;
    return true;
}
}   // namespace f4m_140668900

// @f4 0x140668e60
// BSFaceGenAnimationData::SetLipSynchAnimResource   bsfacegenanimationdata.cpp:588
namespace f4m_140668e70 {
extern "C" void BSResource_RHandleType_op_assign(void* self);
extern "C" void FaceEmotionalIdles_TransitionForDialogue(void* a, void* b, float c);
extern "C" void FaceEmotionalIdles_TransitionToState(void* a, void* b, float c);

struct Cls_140668e70 {
    uint8_t unk00[0x2a0];
    uint32_t unk2a0;
    uint8_t unk2a4[0x1c];
    void* unk2c0;
    uint8_t unk2c8[8];
    uint8_t unk2d0[0x10];
    uint32_t unk2e0;
};

extern "C" void BSFaceGenAnimationData_SetLipSynchAnimResource(Cls_140668e70* self)
{
    BSResource_RHandleType_op_assign(&self->unk2c0);
    void* p = self->unk2c0;
    if (p != nullptr) {
        uint32_t v = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(p) + 0xc);
        v &= 0x70000000U;
        std::atomic_signal_fence(std::memory_order_seq_cst);
        v += 0xd0000000U;
        if ((v & 0xefffffffU) == 0) {
            FaceEmotionalIdles_TransitionForDialogue(&self->unk2d0, &self->unk2a4, 0.5f);
            self->unk2e0 = 1;
            self->unk2a0 = 0;
            return;
        }
    }
    if (self->unk2e0 != 3U) {
        FaceEmotionalIdles_TransitionToState(&self->unk2d0, &self->unk2a4, 0.1f);
        self->unk2e0 = 2;
    }
}
}   // namespace f4m_140668e70

// @f4 0x140668f20
// BSFaceGenAnimationData::GetBlinkStateString   bsfacegenanimationdata.cpp:806
namespace f4m_140668f30 {
struct BlinkStateOwner_140668f30
{
    uint8_t unk000[0x2a8];
    int32_t blinkState;          
};

extern const char DAT_142cea470[];
extern const char DAT_142cea480[];
extern const char DAT_142cea490[];
extern const char DAT_142cea498[];
extern const char DAT_142cea4b0[];
extern const char DAT_142cea4c0[];

const char* BSFaceGenAnimationData_GetBlinkStateString(BlinkStateOwner_140668f30* owner)
{
    const char* names[6];
    names[0] = DAT_142cea470;
    names[1] = DAT_142cea480;
    names[2] = DAT_142cea490;
    names[3] = DAT_142cea498;
    names[4] = DAT_142cea4b0;
    names[5] = DAT_142cea4c0;
    return names[owner->blinkState];
}
}   // namespace f4m_140668f30

// @f4 0x140668f90
// BSFaceGenAnimationUtils::UpdateChannelsFromLipFile::UpdateChannelsFromLipFile   bsfacegenanimationdata.cpp:472
namespace f4m_140668fa0 {
extern float DAT_143733458;
extern float DAT_143733500;

struct Result
{
    uint64_t unknown000;
    uint64_t unknown008;
    uint64_t unknown010;
    uint64_t unknown018;
    uint32_t unknown020;
    float unknown024;
    float unknown028;
    float unknown02c;
    uint32_t unknown030;
};

Result* BSFaceGenAnimationUtils_UpdateChannelsFromLipFile_ctor(Result* object, uint64_t first, uint64_t second, uint64_t third, uint32_t value, float number)
{
    object->unknown000 = first;
    object->unknown008 = second;
    object->unknown010 = third;
    object->unknown018 = 0;
    object->unknown020 = value;
    object->unknown024 = number;
    object->unknown028 = DAT_143733458;
    object->unknown02c = DAT_143733500;
    object->unknown030 = 0;
    return object;
}
}   // namespace f4m_140668fa0

// @f4 0x140668fe0
// BSFaceGenAnimationUtils::UpdateChannelsFromLipFile::UpdateChannelsFromLipFile   bsfacegenanimationdata.cpp:486
namespace f4m_140668ff0 {
extern float DAT_143733458;
extern float DAT_143733500;

struct FUN_140668ff0_Result
{
    uint64_t field000;
    uint64_t field008;
    uint64_t field010;
    uint64_t field018;
    uint32_t field020;
    float field024;
    float field028;
    float field02c;
    uint32_t field030;
};

FUN_140668ff0_Result* BSFaceGenAnimationUtils_UpdateChannelsFromLipFile_ctor_2(FUN_140668ff0_Result* object, uint64_t value000, uint64_t value008, uint64_t value010, uint32_t value020, float value024, uint64_t value018, uint32_t value030)
{
    object->field000 = value000;
    object->field008 = value008;
    object->field010 = value010;
    object->field018 = value018;
    object->field020 = value020;
    object->field024 = value024;
    object->field028 = DAT_143733458;
    object->field02c = DAT_143733500;
    object->field030 = value030;
    return object;
}
}   // namespace f4m_140668ff0

// @f4 0x140669040
// BSFaceGenAnimationUtils::UpdateChannelsFromLip   bsfacegenanimationdata.cpp:496
namespace f4m_140669050 {
enum SEX { Male, Female };
class BSSoundHandle {
public:
  unsigned iSoundID;
  bool bAssumeSuccess;
  unsigned char eState;
  bool IsPlaying() const;
  unsigned GetPlaybackPosition() const;
};
extern unsigned char BSSoundHandle_IsValid(const BSSoundHandle *);
class LipSynchAnim {
public:
  unsigned iNumFrames;
  float Duration() const { return iNumFrames * (1.0f / 30.0f); }
  bool IsOldVersion() const;
  bool GetPhonemesForTime(float, float *, unsigned, SEX);
};
// src: PC_PDB_2019 bscore/bscoremath.h:141; Value is volatile unsigned int.
template<class T> class BSTAtomicValue {
public:
  operator T() const { return Value; }
  T Value;
};
struct LipResourceEntry {
  unsigned fileID[3];
  BSTAtomicValue<volatile unsigned> Ctrl; // src: PC_PDB_2019 BSResource::EntryBase +0xc
  void *pStream;
  LipResourceEntry *pNext;
  LipSynchAnim *Data;
};
struct LipResourceHandle {
  LipResourceEntry *entry;
  bool IsReady() const {
    if (!entry)
      return false;
    unsigned state = entry->Ctrl & 0x70000000;
    return state == 0x30000000 || state == 0x40000000;
  }
};
class BSFixedString;
namespace FaceEmotionalIdles {
struct InstanceData { unsigned uiInstanceHandle; };
extern const BSFixedString &GetCurrentExpression(const InstanceData &);
extern bool GetValuesForState(const BSFixedString &, float *);
}
extern float DAT_143733350, DAT_143733440, DAT_143733428;
extern bool DAT_143733338;
extern bool BlendOutLipFile(float, float, float *, unsigned);
extern void BlendInLipFile_f(float, float, float *, unsigned, bool);

namespace BSFaceGenAnimationUtils {
struct UpdateChannelsFromLipFile {
  const LipResourceHandle &hLip;
  BSSoundHandle hSound;
  float *pSpeechChannelData, *pEmotionalData;
  unsigned uiNumChannels;
  float fCurrentTime;
  const float fBlendInTime, fBlendOutTime;
  SEX eSex;
};
enum UpdateFromLipResult { Unavailable = -1, Playing, Finished };
// src: PC_PDB_2019 0x140669050
UpdateFromLipResult UpdateChannelsFromLip(UpdateChannelsFromLipFile &arData,
    float afDeltaTime, const FaceEmotionalIdles::InstanceData &arEmotionalData) {
  if (!arData.hLip.IsReady())
    return Unavailable;
  LipSynchAnim *lip = arData.hLip.entry->Data;
  float duration = lip ? lip->Duration() : 0.0f;
  float time = 0.0f, offset = 0.0f;
  if (!BSSoundHandle_IsValid(&arData.hSound)) {
    time = arData.fCurrentTime + afDeltaTime;
  } else if (arData.hSound.IsPlaying()) {
    offset = lip && lip->IsOldVersion() ? DAT_143733350 : 0.0f;
    time = arData.hSound.GetPlaybackPosition() * 0.001f + offset;
    if (arData.fCurrentTime >= time)
      time = arData.fCurrentTime + afDeltaTime;
  }
  float blendIn = lip && lip->IsOldVersion() ? DAT_143733440 : arData.fBlendInTime;
  UpdateFromLipResult result;
  if (lip && !(time >= duration - 1.0f / 30.0f)) {
    if (time > lip->Duration() - arData.fBlendOutTime &&
        lip->Duration() > arData.fBlendOutTime + blendIn) {
      lip->GetPhonemesForTime(time, arData.pSpeechChannelData, arData.uiNumChannels, arData.eSex);
      float elapsed = time - (lip->Duration() - arData.fBlendOutTime);
      bool active = BlendOutLipFile(arData.fBlendOutTime, elapsed, arData.pSpeechChannelData, arData.uiNumChannels);
      if (arData.pEmotionalData && DAT_143733338) {
        float stateData[54];
        if (!lip->IsOldVersion() && arEmotionalData.uiInstanceHandle != ~0u &&
            FaceEmotionalIdles::GetValuesForState(FaceEmotionalIdles::GetCurrentExpression(arEmotionalData), stateData))
          memcpy_s(arData.pEmotionalData, sizeof(stateData), stateData, sizeof(stateData));
        float weight = elapsed / arData.fBlendOutTime;
        for (unsigned i = 0; i < arData.uiNumChannels; ++i)
          arData.pEmotionalData[i] *= weight;
      }
      result = static_cast<unsigned char>(active) ? Playing : Finished;
    } else {
      unsigned active = lip->GetPhonemesForTime(time, arData.pSpeechChannelData, arData.uiNumChannels, arData.eSex);
      if (!(time >= blendIn + offset) && lip->Duration() > blendIn + arData.fBlendOutTime) {
        float elapsed = time - offset;
        float weight = elapsed / blendIn;
        float lips = elapsed / DAT_143733428;
        if (lips > 1.0f) lips = 1.0f;
        else if (!(lips >= 0.0f)) lips = 0.0f;
        BlendInLipFile_f(weight, lips, arData.pSpeechChannelData, arData.uiNumChannels, lip->IsOldVersion());
        if (arData.pEmotionalData && DAT_143733338) {
          float emotional = 1.0f - weight;
          for (unsigned i = 0; i < arData.uiNumChannels; ++i)
            arData.pEmotionalData[i] *= emotional;
        }
      } else if (arData.pEmotionalData && DAT_143733338)
        memset(arData.pEmotionalData, 0, arData.uiNumChannels * sizeof(float));
      result = static_cast<unsigned char>(active) ? Playing : Finished;
    }
  } else {
    memset(arData.pSpeechChannelData, 0, arData.uiNumChannels * sizeof(float));
    result = time - afDeltaTime > duration ? Finished : Playing;
  }
  arData.fCurrentTime = time;
  return result;
}
}
}   // namespace f4m_140669050

// @f4 0x142a51aa0
// `dynamic initializer for 'BSFaceGenAnimationData::ms_RTTI''   bsfacegenanimationdata.cpp:39
namespace f4m_142a51ab0 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

extern unsigned char BSFaceGenAnimationData_ms_RTTI[];
extern unsigned char NiExtraData_ms_RTTI[];
void NiRTTI_ctor(void*, const char*, void*);

void init_ms_RTTI()
{
    NiRTTI_ctor(BSFaceGenAnimationData_ms_RTTI, "BSFaceGenAnimationData", NiExtraData_ms_RTTI);
}
}   // namespace f4m_142a51ab0
