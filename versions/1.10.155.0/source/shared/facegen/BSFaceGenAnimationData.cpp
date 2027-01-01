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

// @f4 0x140667ce0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140667cf0 {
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
}   // namespace f4m_140667cf0

// @f4 0x140667d30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140667d40 {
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
}   // namespace f4m_140667d40

// @f4 0x140667da0
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140667db0 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_140667db0

// @f4 0x140667e00
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140667e10 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140667e10;

class Checker_140667e10 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140667e10* a_item);  // 20
};

struct Callback_140667e10 {
    bool*              result;   // 00
    Checker_140667e10* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140667e10* a_item);
};

uint32_t Callback_140667e10::lambda_8070c6ed_op_call(void* a_key, Item_140667e10* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140667e10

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

// @f4 0x1406685e0
// BSFaceGenAnimationData::~BSFaceGenAnimationData   bsfacegenanimationdata.cpp:175
namespace f4m_1406685f0 {
// src: RTTI vtable ??_7BSFaceGenAnimationData@@6B@
extern const void* DAT_142ce9c58[];

struct FaceGenResource;

// Locked list of resources waiting to be released.
struct ResourceReleaseQueue
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

// The two release queues the resource manager alternates between.
struct ResourceReleaseQueues
{
    ResourceReleaseQueue queues[2];  // 00
    uint32_t current;                // 30
};

struct ResourceManager
{
    ResourceReleaseQueues& ReleaseQueues() { return *reinterpret_cast<ResourceReleaseQueues*>(reinterpret_cast<uint8_t*>(this) + 0x2700); }
};

extern ResourceManager* DAT_1458d0790;

bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(FaceGenResource* resource);
void BSResource_EntryQueue_Push(ResourceReleaseQueue* queue, FaceGenResource* resource);

struct AnimationHandle
{
    uint32_t id;
    void FaceEmotionalIdles_InstanceData_dtor();
};

struct StringHandle
{
    const char* data;
    void BSFixedString_dtor();
};

struct BSFaceGenAnimationData
{
    const void* const* vtable;

    AnimationHandle& Handle() { return *reinterpret_cast<AnimationHandle*>(reinterpret_cast<uint8_t*>(this) + 0x2a4); }
    FaceGenResource*& Resource() { return *reinterpret_cast<FaceGenResource**>(reinterpret_cast<uint8_t*>(this) + 0x2c0); }
    StringHandle& Name() { return *reinterpret_cast<StringHandle*>(reinterpret_cast<uint8_t*>(this) + 0x2d0); }

    void BSFaceGenAnimationData_dtor();
};

// Base class destructor.
void NiExtraData_dtor(BSFaceGenAnimationData* data);

// Destructor body: releases the name, hands the resource to the deferred release queue, frees the handle.
void BSFaceGenAnimationData::BSFaceGenAnimationData_dtor()
{
    vtable = DAT_142ce9c58;
    Name().BSFixedString_dtor();
    FaceGenResource* resource = Resource();
    if (resource)
    {
        ResourceManager* manager = DAT_1458d0790;
        if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(resource))
        {
            ResourceReleaseQueues& queues = manager->ReleaseQueues();
            uint32_t next = queues.current + 1;
            const uint32_t* nextIndex = &next;
            BSResource_EntryQueue_Push(&queues.queues[*nextIndex & 1], resource);
        }
    }
    Handle().FaceEmotionalIdles_InstanceData_dtor();
    NiExtraData_dtor(this);
}
}   // namespace f4m_1406685f0

// @f4 0x140668680
// BSFaceGenAnimationData::Tag   bsfacegenanimationdata.cpp:135
namespace f4m_140668690 {
extern int DAT_1459de7f8;
extern unsigned char tag_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void Tag_2_destroy_tag();

void* BSFaceGenAnimationData_Tag()
{
    if ((DAT_1459de7f8 & 1) == 0)
    {
        DAT_1459de7f8 = DAT_1459de7f8 | 1;
        BSFixedString_ctor(tag_f, "FAD");
        atexit_f(Tag_2_destroy_tag);
    }
    return tag_f;
}
}   // namespace f4m_140668690

// @f4 0x140668760
// BSFaceGenAnimationData::GetSpeechDelay   bsfacegenanimationdata.cpp:130
namespace f4m_140668770 {
extern float DAT_143733350;

float BSFaceGenAnimationData_GetSpeechDelay()
{
    return DAT_143733350;
}
}   // namespace f4m_140668770

// @f4 0x1406687f0
// BSFaceGenAnimationData::ResetCurrentMorphsForDeath   bsfacegenanimationdata.cpp:269
namespace f4m_140668800 {
struct Object;

struct Object
{
	char pad00[0x2a8];
	unsigned int u2a8;
	float f2ac;
};

unsigned __int64 BSFaceGenAnimationData_ResetCurrentMorphs();

void BSFaceGenAnimationData_ResetCurrentMorphsForDeath(Object* apThis, float afArg1)
{
	unsigned __int64 r0 = BSFaceGenAnimationData_ResetCurrentMorphs();
	unsigned __int64 v0 = r0;
	apThis->u2a8 = 5;
	apThis->f2ac = afArg1;
}
}   // namespace f4m_140668800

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

// @f4 0x140668970
// BSFaceGenAnimationData::GetEmotionalExpression   bsfacegenanimationdata.cpp:795
namespace f4m_140668980 {
struct Object;

struct Object
{
    uint8_t pad0[0x2a4];
    unsigned char m8; // +0x8
};

void FaceEmotionalIdles_GetCurrentExpression(void*);

void BSFaceGenAnimationData_GetEmotionalExpression(Object* apArg1)
{
    FaceEmotionalIdles_GetCurrentExpression(&apArg1->m8);
}
}   // namespace f4m_140668980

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

// @f4 0x140669480
// <lambda_5e1bb7e9ca8ff29354b6b9ad65e943ed>::operator()   aiprocess.h:1380
namespace f4m_140669490 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5e1bb7e9_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140669490

// @f4 0x1406694b0
// <lambda_7e4e145ab8f247faed83a370dea99c3a>::operator()   aiprocess.h:1395
namespace f4m_1406694c0 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7e4e145a_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_1406694c0

// @f4 0x140669650
// `anonymous namespace'::UpdateBlendInTimeRecip   bsfacegenanimationdata.cpp:226
namespace f4m_140669660 {
extern float DAT_143733008;   // the blend speed that goes with fBlendInTimeAtStartOfLine

// src: reasoned name (the handler BSFaceGenAnimationData::InitSDM installs for fBlendInTimeAtStartOfLine)
void OnBlendInTimeChanged(const Setting& setting)
{
    const float time = setting.Float();
    if (time > 0.001f)
        DAT_143733008 = 1.0f / time;
    else
        DAT_143733008 = 0.0f;
}
}   // namespace f4m_140669660

// @f4 0x140669690
// `anonymous namespace'::BlendInLipFile   bsfacegenanimationdata.cpp:412
namespace f4m_1406696a0 {
// BlendInLipFile_f: 287 bytes.
// Real name (PC_PDB_2019): `anonymous namespace'::BlendInLipFile
// Declaration: void `anonymous namespace'::BlendInLipFile(float afWeight, float afWeightLips, float* apModify, unsigned int auiNumValues, bool abGenerated)
// Original source file: Shared/FaceGen/BSFaceGenAnimationData.cpp
// Tag it: // src: PC_PDB_2019 0x1406696a0
// Read it with `python3 f4check.py --disasm 0x1406696a0` (from your own executable),
// write it below, then check with `python3 f4check.py starter.cpp --pack .`

// src: PC_PDB_2019 0x1406696a0

namespace {
typedef struct {
    unsigned char generated;
    unsigned char pad[15];
} LipEntry;
}

extern "C" const LipEntry DAT_145a00f08[];

namespace {
void BlendInLipFile(float afWeight, float afWeightLips, float* apModify,
                    unsigned int auiNumValues, bool abGenerated)
{
    unsigned int i = 0;
    for (; i < auiNumValues; ++i) {
        apModify[i] *= (abGenerated && !DAT_145a00f08[i].generated) ? afWeightLips : afWeight;
    }
}
}
}   // namespace f4m_1406696a0

// @f4 0x140669920
// <lambda_e76ed0ee821bcb9d5acc405e11ec5b10>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140669930 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_e76ed0ee_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140669930

// @f4 0x1406699a0
// <lambda_1000518a684ef816689a45d6c4570a7b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1406699b0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_1000518a_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1406699b0

// @f4 0x140669a50
// <lambda_b6d06c61ed5f42260e3486eea25ed725>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140669a60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_b6d06c61_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140669a60

// @f4 0x140669a70
// <lambda_b6d06c61ed5f42260e3486eea25ed725>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140669a80 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_b6d06c61(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140669a80

// @f4 0x140669ac0
// <lambda_10572e4a25216db142645e541ebe0939>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140669ad0 {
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

bool lambda_10572e4a_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_140669ad0

// @f4 0x140669b10
// <lambda_10572e4a25216db142645e541ebe0939>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140669b20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_10572e4a(ManagedObject* const& object)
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
}   // namespace f4m_140669b20

// @f4 0x140669b90
// <lambda_178738e0cee0e1d58cc66fef8ec8abd5>::operator()   aiprocess.h:1441
namespace f4m_140669ba0 {
class TESForm;
class FormEntryArray;

struct FormEntry140669ba0 {
    TESForm* form;
};

struct FormTypeCollector140669ba0 {
    const uint8_t* formType;
    FormEntryArray** output;
};

uint32_t BSTArray_Add(FormEntryArray* output, const FormEntry140669ba0* entry);

// src: reasoned name from comparing the form type before appending its entry.
int CollectMatchingFormType_140669ba0(FormTypeCollector140669ba0* collector, const FormEntry140669ba0& entry)
{
    const uint8_t wantedType = *collector->formType;
    const uint8_t entryType = reinterpret_cast<const uint8_t*>(entry.form)[0x1a];
    if (entryType == wantedType) {
        BSTArray_Add(*collector->output, &entry);
    }
    return 1;
}
}   // namespace f4m_140669ba0

// @f4 0x140669bd0
// <lambda_0aceac51fefa965c5441d62e0811dcb4>::operator()   aiprocess.h:1453
namespace f4m_140669be0 {
// The item appended by the shared array-append routine.
struct AppendedItem;

// Appends an item to a dynamic array; the second argument is the source item.
extern "C" void BSTArray_Add_2(void* array, const AppendedItem* item);

struct OwnerHolder {
    void* array;          // +0x00
};

struct OwnerRoot {
    OwnerHolder* holder;  // +0x00
};

// src: reasoned name -- forwards an item to the array held by a nested owner.
int AppendViaOwner(OwnerRoot* root, const AppendedItem* item) {
    BSTArray_Add_2(root->holder->array, item);
    return 1;
}
}   // namespace f4m_140669be0

// @f4 0x140669c10
// <lambda_3cef1b2899c3eb2bd3f668a474d02457>::operator()   aiprocess.h:1441
namespace f4m_140669c20 {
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
int lambda_3cef1b28_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140669c20

// @f4 0x140669c80
// BSFaceGenAnimationData::`scalar deleting destructor'
namespace f4m_140669c90 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BSFaceGenAnimationData_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BSFaceGenAnimationData_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BSFaceGenAnimationData_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140669c90

// @f4 0x140669ce0
// BSFaceGenAnimationData::GetRTTI   bsfacegenanimationdata.h:70
namespace f4m_140669cf0 {
struct NiRTTI;
extern const NiRTTI BSFaceGenAnimationData_ms_RTTI;

class BSFaceGenAnimationData {
public:
    virtual const NiRTTI* GetRTTI() const;
};

// src: RTTI identifies the class. Modding community identifies NiObject slot 2 as GetRTTI.
const NiRTTI* BSFaceGenAnimationData::GetRTTI() const
{
    return &BSFaceGenAnimationData_ms_RTTI;
}
}   // namespace f4m_140669cf0

// @f4 0x140669cf0
// FaceEmotionalIdles::InstanceData::IsValid   faceemotionalidles.h:36
namespace f4m_140669d00 {
bool FaceEmotionalIdles_InstanceData_IsValid(const int* value)
{
    return *value != -1;
}
}   // namespace f4m_140669d00

// @f4 0x140669d00
// BSFaceGenManager::QUseProceduralEyeBlinking   bsfacegenmanager.h:173
namespace f4m_140669d10 {
// src: reasoned name (a small helper whose real name is not known yet). Returns the byte member at offset 0x34F0.
uint8_t BSFaceGenManager_QUseProceduralEyeBlinking(void* object)
{
    return *reinterpret_cast<uint8_t*>(static_cast<char*>(object) + 0x34F0);
}
}   // namespace f4m_140669d10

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

// @f4 0x142a51ac0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a51ad0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a51ad0

// @f4 0x142a51ae0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a51af0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a51af0

// @f4 0x142a51b00
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a51b10 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a51b10

// @f4 0x142a51b10
// `anonymous namespace'::`dynamic initializer for 'bAllowBlinksDuringSpeech''   bsfacegenanimationdata.cpp:108
namespace f4m_142a51b20 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_pCollection;   // the GameSettingCollection singleton
extern Setting DAT_143733468;   // GameSetting "bAllowBlinksDuringSpeech"
void SettingT_InitCollection();   // creates the GameSettingCollection singleton on first use
void destroy_bAllowBlinksDuringSpeech();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "bAllowBlinksDuringSpeech": registers it with the GameSettingCollection.
// src: STRING "bAllowBlinksDuringSpeech" (the key of the setting at DAT_143733468)
void InitGameSetting_bAllowBlinksDuringSpeech()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143733468);
    etMemContextS = uiSaved;
    atexit_f(destroy_bAllowBlinksDuringSpeech);
}
}   // namespace f4m_142a51b20

// @f4 0x142a51c40
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a51c50 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a51c50

// @f4 0x142a52d70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a52d80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a52d80

// @f4 0x142a52d90
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a52da0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a52da0

// @f4 0x142a52f00
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a52f10 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a52f10

// @f4 0x142a52f20
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a52f30 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a52f30

// @f4 0x142a53090
// `anonymous namespace'::`dynamic initializer for 'sNeutralEmotionalState''   bsfacegenanimationdata.cpp:110
namespace f4m_142a530a0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_pCollection;   // the GameSettingCollection singleton
extern Setting DAT_143733480;   // GameSetting "sDefaultEmotionalState"
void SettingT_InitCollection();   // creates the GameSettingCollection singleton on first use
void destroy_sNeutralEmotionalState();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "sDefaultEmotionalState": registers it with the GameSettingCollection.
// src: STRING "sDefaultEmotionalState" (the key of the setting at DAT_143733480)
void InitGameSetting_sDefaultEmotionalState()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143733480);
    etMemContextS = uiSaved;
    atexit_f(destroy_sNeutralEmotionalState);
}
}   // namespace f4m_142a530a0

// @f4 0x142a530f0
// `anonymous namespace'::`dynamic initializer for 'uFGBlinkLeftEyeMorphIndex''   bsfacegenanimationdata.cpp:101
namespace f4m_142a53100 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_pCollection;   // the GameSettingCollection singleton
extern Setting DAT_1437333f0;   // GameSetting "uFGBlinkLeftEyeMorphIndex"
void SettingT_InitCollection();   // creates the GameSettingCollection singleton on first use
void destroy_uFGBlinkLeftEyeMorphIndex();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uFGBlinkLeftEyeMorphIndex": registers it with the GameSettingCollection.
// src: STRING "uFGBlinkLeftEyeMorphIndex" (the key of the setting at DAT_1437333f0)
void InitGameSetting_uFGBlinkLeftEyeMorphIndex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1437333f0);
    etMemContextS = uiSaved;
    atexit_f(destroy_uFGBlinkLeftEyeMorphIndex);
}
}   // namespace f4m_142a53100

// @f4 0x142a53150
// `anonymous namespace'::`dynamic initializer for 'uFGBlinkRightEyeMorphIndex''   bsfacegenanimationdata.cpp:102
namespace f4m_142a53160 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_pCollection;   // the GameSettingCollection singleton
extern Setting DAT_143733408;   // GameSetting "uFGBlinkRightEyeMorphIndex"
void SettingT_InitCollection();   // creates the GameSettingCollection singleton on first use
void destroy_uFGBlinkRightEyeMorphIndex();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uFGBlinkRightEyeMorphIndex": registers it with the GameSettingCollection.
// src: STRING "uFGBlinkRightEyeMorphIndex" (the key of the setting at DAT_143733408)
void InitGameSetting_uFGBlinkRightEyeMorphIndex()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_143733408);
    etMemContextS = uiSaved;
    atexit_f(destroy_uFGBlinkRightEyeMorphIndex);
}
}   // namespace f4m_142a53160

// @f4 0x142a531b0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a531c0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_1459de7e4;
extern float DAT_1459de7e8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_1459de7e4 = fBS2HkScaleSC_f;
	DAT_1459de7e8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a531c0

// @f4 0x142a531e0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a531f0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_1459de7d4;
extern float DAT_1459de7d8;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_1459de7d4 = fHk2BSScaleSC;
	DAT_1459de7d8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a531f0

// @f4 0x142bb61a0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bb61b0 {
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
void DestroyNiPtrArray_142bb61b0() {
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
}   // namespace f4m_142bb61b0

// @f4 0x142bb6240
// `anonymous namespace'::`dynamic atexit destructor for 'bAllowBlinksDuringSpeech''
namespace f4m_142bb6250 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "bAllowBlinksDuringSpeech".
extern SettingT<GameSettingCollection> DAT_143733468;

// Exit-time destructor of the game setting "bAllowBlinksDuringSpeech".  src: STRING "bAllowBlinksDuringSpeech" (the setting's key)
void DestroyGameSetting_bAllowBlinksDuringSpeech()
{
    DAT_143733468.~SettingT();
}
}   // namespace f4m_142bb6250

// @f4 0x142bb62c0
// `anonymous namespace'::`dynamic atexit destructor for 'fAllowedBlendLipMorphOutSpeedPerSecond''
namespace f4m_142bb62d0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fAllowedBlendLipMorphOutSpeedPerSecond".
extern SettingT<GameSettingCollection> DAT_1437334e0;

// Exit-time destructor of the game setting "fAllowedBlendLipMorphOutSpeedPerSecond".  src: STRING "fAllowedBlendLipMorphOutSpeedPerSecond" (the setting's key)
void DestroyGameSetting_fAllowedBlendLipMorphOutSpeedPerSecond()
{
    DAT_1437334e0.~SettingT();
}
}   // namespace f4m_142bb62d0

// @f4 0x142bb6300
// `anonymous namespace'::`dynamic atexit destructor for 'fBlendInTimeAtStartOfLine''
namespace f4m_142bb6310 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlendInTimeAtStartOfLine".
extern SettingT<GameSettingCollection> DAT_143733450;

// Exit-time destructor of the game setting "fBlendInTimeAtStartOfLine".  src: STRING "fBlendInTimeAtStartOfLine" (the setting's key)
void DestroyGameSetting_fBlendInTimeAtStartOfLine()
{
    DAT_143733450.~SettingT();
}
}   // namespace f4m_142bb6310

// @f4 0x142bb6340
// `anonymous namespace'::`dynamic atexit destructor for 'fBlendInTimeAtStartOfLineGenerated''
namespace f4m_142bb6350 {
struct GameSetting;

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

struct GameSetting
{
    const void* const* dispatchTable;
};

extern const void* const DAT_142c4a918[];
extern GameSetting DAT_143733438;
extern GameSettingCollection* SettingT_pCollection;

void SettingT_InitCollection();
void Setting_dtor(GameSetting* setting);

void destroy_fBlendInTimeAtStartOfLineGenerated()
{
    DAT_143733438.dispatchTable = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143733438);
    Setting_dtor(&DAT_143733438);
}
}   // namespace f4m_142bb6350

// @f4 0x142bb6380
// `anonymous namespace'::`dynamic atexit destructor for 'fBlendInTimeAtStartOfLineGeneratedLips''
namespace f4m_142bb6390 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlendInTimeAtStartOfLineGeneratedLips".
extern SettingT<GameSettingCollection> DAT_143733420;

// Exit-time destructor of the game setting "fBlendInTimeAtStartOfLineGeneratedLips".  src: STRING "fBlendInTimeAtStartOfLineGeneratedLips" (the setting's key)
void DestroyGameSetting_fBlendInTimeAtStartOfLineGeneratedLips()
{
    DAT_143733420.~SettingT();
}
}   // namespace f4m_142bb6390

// @f4 0x142bb63c0
// `anonymous namespace'::`dynamic atexit destructor for 'fBlendOutTimeAtEndOfLine''
namespace f4m_142bb63d0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlendOutTimeAtEndOfLine".
extern SettingT<GameSettingCollection> DAT_1437334f8;

// Exit-time destructor of the game setting "fBlendOutTimeAtEndOfLine".  src: STRING "fBlendOutTimeAtEndOfLine" (the setting's key)
void DestroyGameSetting_fBlendOutTimeAtEndOfLine()
{
    DAT_1437334f8.~SettingT();
}
}   // namespace f4m_142bb63d0

// @f4 0x142bb6400
// `anonymous namespace'::`dynamic atexit destructor for 'fBlinkDelayMax''
namespace f4m_142bb6410 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlinkDelayMax".
extern SettingT<GameSettingCollection> DAT_1437333a8;

// Exit-time destructor of the game setting "fBlinkDelayMax".  src: STRING "fBlinkDelayMax" (the setting's key)
void DestroyGameSetting_fBlinkDelayMax()
{
    DAT_1437333a8.~SettingT();
}
}   // namespace f4m_142bb6410

// @f4 0x142bb6440
// `anonymous namespace'::`dynamic atexit destructor for 'fBlinkDelayMin''
namespace f4m_142bb6450 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlinkDelayMin".
extern SettingT<GameSettingCollection> DAT_143733390;

// Exit-time destructor of the game setting "fBlinkDelayMin".  src: STRING "fBlinkDelayMin" (the setting's key)
void DestroyGameSetting_fBlinkDelayMin()
{
    DAT_143733390.~SettingT();
}
}   // namespace f4m_142bb6450

// @f4 0x142bb6480
// `anonymous namespace'::`dynamic atexit destructor for 'fBlinkDownTime''
namespace f4m_142bb6490 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlinkDownTime".
extern SettingT<GameSettingCollection> DAT_143733360;

// Exit-time destructor of the game setting "fBlinkDownTime".  src: STRING "fBlinkDownTime" (the setting's key)
void DestroyGameSetting_fBlinkDownTime()
{
    DAT_143733360.~SettingT();
}
}   // namespace f4m_142bb6490

// @f4 0x142bb64c0
// `anonymous namespace'::`dynamic atexit destructor for 'fBlinkUpTime''
namespace f4m_142bb64d0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fBlinkUpTime".
extern SettingT<GameSettingCollection> DAT_143733378;

// Exit-time destructor of the game setting "fBlinkUpTime".  src: STRING "fBlinkUpTime" (the setting's key)
void DestroyGameSetting_fBlinkUpTime()
{
    DAT_143733378.~SettingT();
}
}   // namespace f4m_142bb64d0

// @f4 0x142bb6500
// `anonymous namespace'::`dynamic atexit destructor for 'fDefaultDialogueEmotionTransitionTime''
namespace f4m_142bb6510 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fDefaultDialogueEmotionTransitionTime".
extern SettingT<GameSettingCollection> DAT_1437334c8;

// Exit-time destructor of the game setting "fDefaultDialogueEmotionTransitionTime".  src: STRING "fDefaultDialogueEmotionTransitionTime" (the setting's key)
void DestroyGameSetting_fDefaultDialogueEmotionTransitionTime()
{
    DAT_1437334c8.~SettingT();
}
}   // namespace f4m_142bb6510

// @f4 0x142bb6540
// `anonymous namespace'::`dynamic atexit destructor for 'fDefaultEmotionTransitionTime''
namespace f4m_142bb6550 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fDefaultEmotionTransitionTime".
extern SettingT<GameSettingCollection> DAT_1437334b0;

// Exit-time destructor of the game setting "fDefaultEmotionTransitionTime".  src: STRING "fDefaultEmotionTransitionTime" (the setting's key)
void DestroyGameSetting_fDefaultEmotionTransitionTime()
{
    DAT_1437334b0.~SettingT();
}
}   // namespace f4m_142bb6550

// @f4 0x142bb6c40
// `anonymous namespace'::`dynamic atexit destructor for 'fFGBlinkClosedValue''
namespace f4m_142bb6c50 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fFGBlinkClosedValue".
extern SettingT<GameSettingCollection> DAT_1437333d8;

// Exit-time destructor of the game setting "fFGBlinkClosedValue".  src: STRING "fFGBlinkClosedValue" (the setting's key)
void DestroyGameSetting_fFGBlinkClosedValue()
{
    DAT_1437333d8.~SettingT();
}
}   // namespace f4m_142bb6c50

// @f4 0x142bb6c80
// `anonymous namespace'::`dynamic atexit destructor for 'fLidsFollowingEyesScale''
namespace f4m_142bb6c90 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fLidsFollowingEyesScale".
extern SettingT<GameSettingCollection> DAT_1437333c0;

// Exit-time destructor of the game setting "fLidsFollowingEyesScale".  src: STRING "fLidsFollowingEyesScale" (the setting's key)
void DestroyGameSetting_fLidsFollowingEyesScale()
{
    DAT_1437333c0.~SettingT();
}
}   // namespace f4m_142bb6c90

// @f4 0x142bb6d40
// `dynamic atexit destructor for 'fMaxUpDownEyeMovementPerSecondTexCoords''
namespace f4m_142bb6d50 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fMaxUpDownEyeMovementPerSecondTexCoords".
extern SettingT<GameSettingCollection> fMaxUpDownEyeMovementPerSecondTexCoords_f;

// Exit-time destructor of the game setting "fMaxUpDownEyeMovementPerSecondTexCoords".  src: STRING "fMaxUpDownEyeMovementPerSecondTexCoords" (the setting's key)
void DestroyGameSetting_fMaxUpDownEyeMovementPerSecondTexCoords()
{
    fMaxUpDownEyeMovementPerSecondTexCoords_f.~SettingT();
}
}   // namespace f4m_142bb6d50

// @f4 0x142bb6d80
// `anonymous namespace'::`dynamic atexit destructor for 'fSpeechDelay''
namespace f4m_142bb6d90 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fSpeechDelay".
extern SettingT<GameSettingCollection> DAT_143733348;

// Exit-time destructor of the game setting "fSpeechDelay".  src: STRING "fSpeechDelay" (the setting's key)
void DestroyGameSetting_fSpeechDelay()
{
    DAT_143733348.~SettingT();
}
}   // namespace f4m_142bb6d90

// @f4 0x142bb6dc0
// `dynamic atexit destructor for 'fTimeBetweenHeadtrackSelectAndEyeMove''
namespace f4m_142bb6dd0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fTimeBetweenHeadtrackSelectAndEyeMove".
extern SettingT<GameSettingCollection> fTimeBetweenHeadtrackSelectAndEyeMove_f;

// Exit-time destructor of the game setting "fTimeBetweenHeadtrackSelectAndEyeMove".  src: STRING "fTimeBetweenHeadtrackSelectAndEyeMove" (the setting's key)
void DestroyGameSetting_fTimeBetweenHeadtrackSelectAndEyeMove()
{
    fTimeBetweenHeadtrackSelectAndEyeMove_f.~SettingT();
}
}   // namespace f4m_142bb6dd0

// @f4 0x142bb6e00
// `anonymous namespace'::`dynamic atexit destructor for 'fVATSEmotionTransitionTime''
namespace f4m_142bb6e10 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fVATSEmotionTransitionTime".
extern SettingT<GameSettingCollection> DAT_143733498;

// Exit-time destructor of the game setting "fVATSEmotionTransitionTime".  src: STRING "fVATSEmotionTransitionTime" (the setting's key)
void DestroyGameSetting_fVATSEmotionTransitionTime()
{
    DAT_143733498.~SettingT();
}
}   // namespace f4m_142bb6e10

// @f4 0x142bb6e40
// `anonymous namespace'::`dynamic atexit destructor for 'sNeutralEmotionalState''
namespace f4m_142bb6e50 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "sDefaultEmotionalState".
extern SettingT<GameSettingCollection> DAT_143733480;

// Exit-time destructor of the game setting "sDefaultEmotionalState".  src: STRING "sDefaultEmotionalState" (the setting's key)
void DestroyGameSetting_sDefaultEmotionalState()
{
    DAT_143733480.~SettingT();
}
}   // namespace f4m_142bb6e50

// @f4 0x142bb6e80
// `BSFaceGenAnimationData::Tag'::`2'::`dynamic atexit destructor for 'tag''
namespace f4m_142bb6e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tag_f;
void BSFixedString_dtor(void *object);

void Tag_2_destroy_tag() { BSFixedString_dtor(&tag_f); }
}   // namespace f4m_142bb6e90

// @f4 0x142bb6e90
// `anonymous namespace'::`dynamic atexit destructor for 'uFGBlinkLeftEyeMorphIndex''
namespace f4m_142bb6ea0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "uFGBlinkLeftEyeMorphIndex".
extern SettingT<GameSettingCollection> DAT_1437333f0;

// Exit-time destructor of the game setting "uFGBlinkLeftEyeMorphIndex".  src: STRING "uFGBlinkLeftEyeMorphIndex" (the setting's key)
void DestroyGameSetting_uFGBlinkLeftEyeMorphIndex()
{
    DAT_1437333f0.~SettingT();
}
}   // namespace f4m_142bb6ea0

// @f4 0x142bb6ed0
// `anonymous namespace'::`dynamic atexit destructor for 'uFGBlinkRightEyeMorphIndex''
namespace f4m_142bb6ee0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "uFGBlinkRightEyeMorphIndex".
extern SettingT<GameSettingCollection> DAT_143733408;

// Exit-time destructor of the game setting "uFGBlinkRightEyeMorphIndex".  src: STRING "uFGBlinkRightEyeMorphIndex" (the setting's key)
void DestroyGameSetting_uFGBlinkRightEyeMorphIndex()
{
    DAT_143733408.~SettingT();
}
}   // namespace f4m_142bb6ee0
