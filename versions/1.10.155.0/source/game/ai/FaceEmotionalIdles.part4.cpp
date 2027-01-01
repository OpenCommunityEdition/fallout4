#include "f4_common.h"
#include <string.h>
#include "BSFixedString.h"
#include <atomic>
#include <math.h>
#include <xmmintrin.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include <cstdint>

// @f4 0x1409c1020
// FaceEmotionalIdles::InstanceData::InstanceData   faceemotionalidles.cpp:628
namespace f4m_1409c1030 {
struct Object_1409c1030
{
    Object_1409c1030* FaceEmotionalIdles_InstanceData_ctor();

    uint32_t value; // 0x00
};

// Constructor: sets the field at 0x0 to 0xffffffff.
Object_1409c1030* Object_1409c1030::FaceEmotionalIdles_InstanceData_ctor()
{
    value = 0xffffffff;
    return this;
}
}   // namespace f4m_1409c1030

// @f4 0x1409c1030
// FaceEmotionalIdles::InstanceData::~InstanceData   faceemotionalidles.cpp:630
namespace f4m_1409c1040 {
void ReleaseInternalHandle_f(int index);

void FaceEmotionalIdles_InstanceData_dtor(unsigned* value)
{
    ReleaseInternalHandle_f(*value);
}
}   // namespace f4m_1409c1040

// @f4 0x1409c1040
// FaceEmotionalIdles::InstanceData::InstanceData   faceemotionalidles.cpp:636
namespace f4m_1409c1050 {
// src: reasoned name. The fields this function touches.
struct Record_1409c1050 {
    uint32_t value;  // 0
};

// src: reasoned name. Takes the other's value and leaves -1 behind (a move constructor, written out).
Record_1409c1050* FaceEmotionalIdles_InstanceData_ctor_2(Record_1409c1050* record, Record_1409c1050* other)
{
    record->value = other->value;
    other->value = 0xFFFFFFFF;
    return record;
}
}   // namespace f4m_1409c1050

// @f4 0x1409c1060
// FaceEmotionalIdles::InstanceData::operator=   faceemotionalidles.cpp:642
namespace f4m_1409c1070 {
void ReleaseInternalHandle_f(uint32_t handle);  // releases a handle

// src: reasoned name. A held handle (-1 when none).
struct HeldHandle {
    uint32_t handle;
};

// src: reasoned name (a move assignment, written out). Releases the current handle, takes the other's and leaves
// -1 behind; returns this one.
HeldHandle* FaceEmotionalIdles_InstanceData_op_assign(HeldHandle* held, HeldHandle* other)
{
    ReleaseInternalHandle_f(held->handle);
    held->handle = other->handle;
    other->handle = 0xFFFFFFFF;
    return held;
}
}   // namespace f4m_1409c1070

// @f4 0x1409c10a0
// FaceEmotionalIdles::RequestInstanceHandle   faceemotionalidles.cpp:657
namespace f4m_1409c10b0 {
void ReleaseInternalHandle_f(uint32_t id);  // releases the old id
uint32_t RetrieveInternalHandle_f();         // takes a new id

// src: reasoned name. Replaces the id with a fresh one; 0 on success, -1 when none was available.
int32_t FaceEmotionalIdles_RequestInstanceHandle(uint32_t* id)
{
    ReleaseInternalHandle_f(*id);
    uint32_t fresh = RetrieveInternalHandle_f();
    *id = fresh;
    return (fresh != 0xffffffff) - 1;
}
}   // namespace f4m_1409c10b0

// @f4 0x1409c10d0
// FaceEmotionalIdles::TransitionToState   faceemotionalidles.cpp:682
namespace f4m_1409c10e0 {
struct GraphState {
  unsigned active;
  unsigned stateData[8];
};
struct GraphKey {
  const void *identity;
};
struct Transition {
  unsigned target;
  int operation;
  unsigned flags;
  unsigned arguments[1];
};
struct Scratch {
  void *data;
};
extern GraphState DAT_145a5dc80[];
struct GraphTransitions {
  unsigned stride, count;
  const void **names;
  void *nameStorage;
  unsigned *offsets;
  char *records;
};
extern GraphTransitions DAT_145a5e350;
typedef void (*TransitionFn)(unsigned, const void *, GraphState *);
extern TransitionFn DAT_143757e60[8];
extern void MemoryManager_AutoScrapBuffer_ctor(Scratch *, size_t, size_t);
extern void MemoryManager_AutoScrapBuffer_dtor(Scratch *);
int FaceEmotionalIdles_TransitionToState(const GraphKey &key, const unsigned &stateIndex,
                  float duration) {
  GraphTransitions &table = DAT_145a5e350;
  int result = -1;
  if (stateIndex != ~0u) {
    GraphState &state = DAT_145a5dc80[stateIndex];
    result = -3;
    for (unsigned i = 0; i < table.count; ++i) {
      if (table.names[i] == key.identity) {
        unsigned target = i;
        i = table.count;
        unsigned active = state.active;
        if (active != target) {
          char *begin;
          if (active == ~0u)
            begin = table.records;
          else
            begin = table.records + table.offsets[active] * table.stride;
          char *end;
          if (state.active == ~0u)
            end = table.records + table.offsets[0] * table.stride;
          else
            end = table.records + table.offsets[active + 1] * table.stride;
          for (char *cursor = begin; cursor < end; cursor += table.stride) {
            Transition *transition = reinterpret_cast<Transition *>(cursor);
            if (transition->target == target &&
                static_cast<unsigned>(transition->operation) <= 7) {
              DAT_143757e60[transition->operation](
                  target, transition->arguments, &state);
              cursor = end;
              result = 0;
            }
          }
          if (result) {
            Scratch scratch;
            MemoryManager_AutoScrapBuffer_ctor(&scratch, table.stride, 8);
            *static_cast<float *>(scratch.data) =
                duration > 0.0f ? 1.0f / duration : 60.0f;
            DAT_143757e60[0](target, scratch.data, &state);
            result = 0;
            MemoryManager_AutoScrapBuffer_dtor(&scratch);
          }
        } else
          result = 0;
      }
    }
  }
  return result;
}
}   // namespace f4m_1409c10e0

// @f4 0x1409c1320
// FaceEmotionalIdles::GetValuesForState   faceemotionalidles.cpp:871
namespace f4m_1409c1330 {
struct Record_1409c1330 {
    uint32_t words[0x36];
};

extern uint32_t DAT_145a5e354;
extern uint64_t* DAT_145a5e358;
extern uint32_t* DAT_145a5e360;

bool FaceEmotionalIdles_GetValuesForState(uint64_t* key, Record_1409c1330* out)
{
    bool found = false;
    if (out) {
        for (uint32_t index = 0; index < DAT_145a5e354; ++index) {
            if (DAT_145a5e358[index] == *key) {
                found = true;
                memcpy_s(out, sizeof(Record_1409c1330), DAT_145a5e360 + index * 0x36, sizeof(Record_1409c1330));
            }
        }
    }
    return found;
}
}   // namespace f4m_1409c1330

// @f4 0x1409c13f0
// FaceEmotionalIdles::TransitionForDialogue   faceemotionalidles.cpp:740
namespace f4m_1409c1400 {
namespace BSStringPool
{
    struct Entry;
}

namespace MemoryManager
{
    // src: PC_PDB_2019 0x141b0ecc0
    class AutoScrapBuffer
    {
    public:
        void* data; // src: reasoned from the buffer passed to the transition
    };
}

namespace FaceEmotionalIdles
{
    // src: PC_PDB_2019 0x1409c1400
    struct InstanceData
    {
        unsigned int uiInstanceHandle;
    };

    // src: PC_PDB_2019 0x1409c1400; enumerators named for their return conditions
    enum TransitionRequestResult
    {
        kTransitionStarted = 0,
        kInvalidInstance = -1,
        kDialogueTransitionMissing = -2,
        kSourceStateMissing = -3
    };

    // src: reasoned from the fixed-size runtime storage selected by the instance handle
    typedef uint32_t InternalData[9];

    // src: reasoned from the two fields read before dispatching an action
    struct StateAction
    {
        unsigned int id;
        unsigned int kind;
    };

    // src: reasoned from the action kind selected for dialogue transitions
    enum { kDialogueAction = 3 };

    // src: reasoned from the adjacent action table pointers
    struct StateTable
    {
        unsigned int actionSize;
        unsigned int stateCount;
        BSFixedString* stateNames;
        const void* stateData;
        unsigned int* offsets;
        unsigned char* actions;
    };

    extern "C"
    {
        void MemoryManager_AutoScrapBuffer_ctor(MemoryManager::AutoScrapBuffer* buffer, size_t size, size_t alignment);
        void MemoryManager_AutoScrapBuffer_dtor(MemoryManager::AutoScrapBuffer* buffer);
        extern InternalData DAT_145a5dc80[];
        extern StateTable DAT_145a5e350;
        extern const float DAT_142c4b1c0;
        extern void (*DAT_143757e78)(unsigned int actionID, void* parameters, InternalData* instance);
    }

    // src: PC_PDB_2019 0x1409c1400
    TransitionRequestResult TransitionForDialogue(const BSFixedString& arFromState, const InstanceData& arData,
                                                  float afTransitionTime)
    {
        TransitionRequestResult result = kInvalidInstance;
        if (arData.uiInstanceHandle != static_cast<unsigned int>(-1))
        {
            InternalData* instance = &DAT_145a5dc80[arData.uiInstanceHandle];
            result = kSourceStateMissing;
            unsigned int state = 0;
            if (state < DAT_145a5e350.stateCount)
            {
                const float immediateRate = DAT_142c4b1c0;
                do
                {
                    if (DAT_145a5e350.stateNames[state].pData == arFromState.pData)
                    {
                        unsigned int first = DAT_145a5e350.offsets[state];
                        unsigned int next = DAT_145a5e350.offsets[state + 1];
                        result = kDialogueTransitionMissing;
                        unsigned char* action = DAT_145a5e350.actions + first * DAT_145a5e350.actionSize;
                        unsigned char* end = DAT_145a5e350.actions + next * DAT_145a5e350.actionSize;
                        for (; action < end && result != kTransitionStarted; action += DAT_145a5e350.actionSize)
                        {
                            const StateAction& entry = *reinterpret_cast<const StateAction*>(action);
                            unsigned int actionID = entry.id;
                            if (entry.kind == kDialogueAction)
                            {
                                MemoryManager::AutoScrapBuffer buffer;
                                MemoryManager_AutoScrapBuffer_ctor(&buffer, DAT_145a5e350.actionSize, 8);
                                *static_cast<float*>(buffer.data) =
                                    afTransitionTime > 0.0f ? 1.0f / afTransitionTime : immediateRate;
                                DAT_143757e78(actionID, buffer.data, instance);
                                result = kTransitionStarted;
                                MemoryManager_AutoScrapBuffer_dtor(&buffer);
                            }
                        }
                        state = DAT_145a5e350.stateCount;
                    }
                } while (++state < DAT_145a5e350.stateCount);
            }
        }
        return result;
    }
}
}   // namespace f4m_1409c1400

// @f4 0x1409c15b0
// FaceEmotionalIdles::UpdateInstance   faceemotionalidles.cpp:666
namespace f4m_1409c15c0 {
namespace FaceEmotionalIdles
{
    struct InstanceData
    {
        unsigned int uiInstanceHandle;
    };

    struct Instance
    {
        unsigned int uiHandle;
        unsigned int uiState;
        unsigned int uiData[7];
    };

    typedef int (*StateUpdateFunc)(float* apCurrentValues, Instance& arInstance, float afDeltaTimeInSeconds);

    void UpdateInstance(float* apCurrentValues, InstanceData const& arData, float afDeltaTimeInSeconds);
}

extern FaceEmotionalIdles::Instance DAT_145a5dc80[];
extern FaceEmotionalIdles::StateUpdateFunc DAT_143757ea0[8];
void PickNewTransition_f(FaceEmotionalIdles::Instance& arInstance);

// src: PC_PDB_2019 0x1409c15c0
void FaceEmotionalIdles::UpdateInstance(float* apCurrentValues, InstanceData const& arData, float afDeltaTimeInSeconds)
{
    unsigned int uiIndex = arData.uiInstanceHandle;
    if (uiIndex != 0xFFFFFFFFu)
    {
        Instance& rInstance = DAT_145a5dc80[uiIndex];
        unsigned int uiState = rInstance.uiState;
        if (uiState < 8)
        {
            if (DAT_143757ea0[uiState](apCurrentValues, rInstance, afDeltaTimeInSeconds) == 1)
            {
                PickNewTransition_f(rInstance);
            }
        }
    }
}
}   // namespace f4m_1409c15c0

// @f4 0x1409c1630
// FaceEmotionalIdles::InitSDM   faceemotionalidles.cpp:781
namespace f4m_1409c1640 {
// src: reasoned name. One 0x24-byte slot of a fixed table: its id first.
struct NumberedSlot {
    uint32_t id;  // 00
    char unk04[0x20];
};

extern NumberedSlot DAT_145a5dc80[47];  // the table
extern int32_t DAT_145a5e31c;           // the selected slot (-1 for none)
extern uint32_t DAT_145a5e340;          // the used count

// src: reasoned name. Numbers the slots from one and clears the selection.
void FaceEmotionalIdles_InitSDM()
{
    for (uint32_t i = 0; i < 47; ++i) {
        DAT_145a5dc80[i].id = i + 1;
    }
    DAT_145a5e31c = -1;
    DAT_145a5e340 = 0;
}
}   // namespace f4m_1409c1640

// @f4 0x1409c1670
// FaceEmotionalIdles::KillSDM   faceemotionalidles.cpp:859
namespace f4m_1409c1680 {
void FreeRawData_f();

void FaceEmotionalIdles_KillSDM(void)
{
    FreeRawData_f();
    return;
}
}   // namespace f4m_1409c1680

// @f4 0x1409c1680
// FaceEmotionalIdles::GetCurrentExpression   faceemotionalidles.cpp:885
namespace f4m_1409c1690 {
// One slot of the shared face-morph pool: the row index the slot currently
// names, the slot kind, and the rest of the per-slot state.
struct MorphSlot {
    uint32_t nameIndex;
    uint32_t kind;
    uint32_t unk08;
    uint32_t unk0C;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1C;
    uint32_t unk20;
};

extern MorphSlot DAT_145a5dc80[];
extern uint32_t DAT_145a5e354;
extern BSFixedString* DAT_145a5e358;

// The shared empty name, and the flag that records that it has been built.
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern const char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor(BSFixedString* self, const char* name);
int atexit_f(void (*destructor)());
BSFixedString* BSFixedString_QEmptyString();

// Resolves a pool slot index to the name the slot currently holds.
BSFixedString* FaceEmotionalIdles_GetCurrentExpression(uint32_t* slotIndex)
{
    if (*slotIndex != 0xFFFFFFFF) {
        uint32_t nameIndex = DAT_145a5dc80[*slotIndex].nameIndex;
        if (nameIndex < DAT_145a5e354)
            return &DAT_145a5e358[nameIndex];
        return BSFixedString_QEmptyString();
    }

    // The empty name is built once, the first time a slot has no index.
    uint32_t init = DAT_1458d4178;
    if ((init & 1) == 0) {
        DAT_1458d4178 = init | 1;
        BSFixedString_ctor(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(&QEmptyString_2_destroy_empty);
    }
    return &DAT_1458d4170;
}
}   // namespace f4m_1409c1690

// @f4 0x1409c1710
// `anonymous namespace'::PickNewTransition   faceemotionalidles.cpp:461
namespace f4m_1409c1720 {
// src: PC_PDB_2019 0x1409c1720
struct InternalInstanceData
{
    uint32_t state;
};

extern uint32_t DAT_145a5e350;
extern uint32_t* DAT_145a5e368;
extern uint8_t* DAT_145a5e370;
typedef void (*EnterState)(int, uint8_t*, InternalInstanceData&);
extern EnterState DAT_143757e60[8];
namespace BSRandom { float Float0To1(); }

template <class T> static T Read(uint8_t*& cursor)
{
    T value = *reinterpret_cast<T*>(cursor);
    cursor += sizeof(T);
    return value;
}

// src: PC_PDB_2019 0x1409c1720
void PickNewTransition(InternalInstanceData& arData)
{
    uint8_t* end = DAT_145a5e370 + DAT_145a5e368[arData.state + 1] * DAT_145a5e350;
    float choice = BSRandom::Float0To1();
    for (uint8_t* transition = DAT_145a5e370 + DAT_145a5e368[arData.state] * DAT_145a5e350;
         transition < end; transition += DAT_145a5e350)
    {
        uint8_t* cursor = transition;
        int state = Read<int>(cursor);
        int handler = Read<int>(cursor);
        float threshold = Read<float>(cursor);
        if (threshold >= choice || transition + DAT_145a5e350 >= end)
        {
            if (static_cast<unsigned>(handler) <= 7)
            {
                DAT_143757e60[handler](state, cursor, arData);
                transition = end;
            }
        }
    }
}
}   // namespace f4m_1409c1720

// @f4 0x1409c17f0
// `anonymous namespace'::StartBlendInState   faceemotionalidles.cpp:93
namespace f4m_1409c1800 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void StartBlendInState_f(uint32_t val, uint32_t* ptr, TargetStruct* self)
{
    self->unk04 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = val;
    self->unk0c = 0;
    self->unk10 = *ptr;
}
}   // namespace f4m_1409c1800

// @f4 0x1409c1a10
// `anonymous namespace'::BlendIn   faceemotionalidles.cpp:163
namespace f4m_1409c1a20 {
namespace
{
    enum StateTransitionResult
    {
        STATE_TRANSITION_NOT_DONE = 0,
        STATE_TRANSITION_DONE = 1
    };

    struct InternalInstanceData
    {
        unsigned int uiCurrentState;
        unsigned int uiCurrentTactic;
        unsigned char pTransitionData[28];
    };

    StateTransitionResult BlendInHelper(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afCurrentTime,
        float afTotalTimeInv,
        unsigned int auiTargetState,
        float afUpdateTime);

    // src: PC_PDB_2019 0x1409c1a20
    StateTransitionResult BlendIn(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afUpdateTime)
    {
        // Q14: sequential cursor over pTransitionData matches the game's r8d allocation for uiTargetState
        unsigned char* pCursor = arData.pTransitionData;
        const unsigned int uiTargetState = *reinterpret_cast<unsigned int*>(pCursor);
        pCursor += sizeof(unsigned int);
        float& rfCurrentTime = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);
        const float fTotalTimeInv = *reinterpret_cast<float*>(pCursor);

        const float fCurrentTime = rfCurrentTime;
        rfCurrentTime += afUpdateTime;
        return BlendInHelper(
            apCurrentValues,
            arData,
            fCurrentTime,
            fTotalTimeInv,
            uiTargetState,
            afUpdateTime);
    }
}
}   // namespace f4m_1409c1a20

// @f4 0x1409c1a50
// `anonymous namespace'::StartSinusoidState   faceemotionalidles.cpp:175
namespace f4m_1409c1a60 {
namespace BSRandom { unsigned int UnsignedInt(); }
struct SinusoidState { unsigned int id; unsigned int elapsed; unsigned int frequency; float amplitude; };
struct InternalInstanceData { unsigned int unknown; unsigned int active; SinusoidState state; };
namespace
{
// src: PC_PDB_2019 0x1409c1a60
void StartSinusoidState(unsigned int auiState, void* apSourceTransitionData, InternalInstanceData& arData)
{
    arData.active = 1;
    unsigned int* p = &arData.state.id;
    *p++ = auiState;
    *p++ = 0;
    *p = *reinterpret_cast<unsigned int*>(apSourceTransitionData);
    float signedAmplitude = reinterpret_cast<float*>(apSourceTransitionData)[1];
    if (BSRandom::UnsignedInt() & 1)
        signedAmplitude = -signedAmplitude;
    reinterpret_cast<float*>(p)[1] = signedAmplitude;
}
}
}   // namespace f4m_1409c1a60

// @f4 0x1409c1ab0
// `anonymous namespace'::Sinusoid   faceemotionalidles.cpp:189
namespace f4m_1409c1ac0 {
extern float* DAT_145a5e360;
extern const float TWOPI_f; // TWOPI

namespace
{
    enum StateTransitionResult
    {
        STATE_TRANSITION_NOT_DONE = 0,
        STATE_TRANSITION_DONE = 1
    };

    struct InternalInstanceData
    {
        unsigned int uiCurrentState;
        unsigned int uiCurrentTactic;
        unsigned char pTransitionData[28];
    };

    // src: PC_PDB_2019 0x1409c1ac0
    StateTransitionResult Sinusoid(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afUpdateTime)
    {
        // Q14: sequential cursor over pTransitionData reading fCurrentTime by value while retaining its write pointer
        // preserves movss/addss operand order, xmm6 for fTotalTime, and the callee-saved register layout
        unsigned char* pCursor = arData.pTransitionData;
        const unsigned int uiTargetState = *reinterpret_cast<unsigned int*>(pCursor);
        pCursor += sizeof(unsigned int);
        float* const pfCurrentTime = reinterpret_cast<float*>(pCursor);
        const float fCurrentTime = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);
        const float fTotalTime = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);
        const float& rfAmplitude = *reinterpret_cast<float*>(pCursor);

        const float fNewTime = fCurrentTime + afUpdateTime;
        const float fSin = sinf((fNewTime / fTotalTime) * TWOPI_f);
        const float fBlend = fSin * rfAmplitude;
        *pfCurrentTime = fNewTime;
        const float* const pStateValues = &DAT_145a5e360[54 * uiTargetState];
        const StateTransitionResult eResult =
            fNewTime > fTotalTime ? STATE_TRANSITION_DONE : STATE_TRANSITION_NOT_DONE;

        float newvalues[54];
        if (eResult == STATE_TRANSITION_DONE)
        {
            arData.uiCurrentState = uiTargetState;
            memcpy_s(apCurrentValues, sizeof(newvalues), pStateValues, sizeof(newvalues));
        }
        else
        {
            for (int i = 0; i < 54; ++i)
            {
                // Q14: separate multiply and add prevents /fp:fast from factoring into pStateValues[i] * (fBlend + 1.0f)
                const float fDelta = pStateValues[i] * fBlend;
                const float fValue = fDelta + pStateValues[i];
                newvalues[i] = fValue > 1.0f ? 1.0f : (fValue > 0.0f ? fValue : 0.0f);
            }
            memcpy_s(apCurrentValues, sizeof(newvalues), newvalues, sizeof(newvalues));
        }

        return eResult;
    }
}
}   // namespace f4m_1409c1ac0

// @f4 0x1409c1cc0
// `anonymous namespace'::StartMaintainState   faceemotionalidles.cpp:228
namespace f4m_1409c1cd0 {
// Fills a message record: kind 2, the given id, no flags, and the value read from the pointer.
// src: reasoned name unknown; kept as the placeholder.

struct Message1409c1cd0 {
    uint32_t unk00;
    uint32_t kind;
    uint32_t id;
    uint32_t flags;
    uint32_t value;
};

void StartMaintainState_f(uint32_t id, const uint32_t* value, Message1409c1cd0* message)
{
    message->kind = 2;
    message->id = id;
    message->flags = 0;
    message->value = *value;
}
}   // namespace f4m_1409c1cd0

// @f4 0x1409c1cf0
// `anonymous namespace'::Maintain   faceemotionalidles.cpp:237
namespace f4m_1409c1d00 {
extern "C" __declspec(dllimport) int __cdecl memcpy_s(void* dst, size_t dstSize, const void* src, size_t count);

extern unsigned __int64 DAT_145a5e360;

namespace
{
    // src: PDB 1.10.155 (FaceEmotionalIdles.obj)
    struct InternalInstanceData {
        uint8_t pTransitionData[0x14]; // +0x00
    };
}

// `anonymous namespace'::Maintain  // src: PC_PDB_2019 0x1409c1d00
unsigned __int64 Maintain_f(void* apCurrentValues, InternalInstanceData& arData, float afUpdateTime)
{
    const int* pIndex = reinterpret_cast<const int*>(&arData.pTransitionData[8]);
    const float* pLimit = reinterpret_cast<const float*>(&arData.pTransitionData[0x10]);
    float* pCurrent = reinterpret_cast<float*>(&arData.pTransitionData[0xc]);
    int transitionIndex = 54 * *pIndex;
    float timeLimit = *pLimit;
    float updated = afUpdateTime + *pCurrent;
    *pCurrent = updated;
    const uint32_t* states = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(DAT_145a5e360));
    memcpy_s(apCurrentValues, 0xd8, states + (unsigned __int64)(unsigned int)transitionIndex, 0xd8);
    return updated > timeLimit;
}
}   // namespace f4m_1409c1d00

// @f4 0x1409c1d50
// `anonymous namespace'::StartDialogueState   faceemotionalidles.cpp:252
namespace f4m_1409c1d60 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
};

extern "C" void StartDialogueState_f(uint32_t val, uint32_t* ptr, TargetStruct* self)
{
    self->unk04 = 0;
    std::atomic_signal_fence(std::memory_order_seq_cst);
    self->unk08 = val;
    self->unk0c = 0;
    self->unk10 = *ptr;
    self->unk04 = 3;
}
}   // namespace f4m_1409c1d60

// @f4 0x1409c1d80
// `anonymous namespace'::StartMaintainThenBlendState   faceemotionalidles.cpp:259
namespace f4m_1409c1d90 {
extern "C" float DAT_142c48d60;

struct FUN_1409c1d90_Struct {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    float unk14;
};

extern "C" void StartMaintainThenBlendState_f(uint32_t ecx, uint32_t* rdx, FUN_1409c1d90_Struct* r8)
{
    r8->unk04 = 4;
    r8->unk08 = ecx;
    r8->unk0c = 0;
    r8->unk10 = rdx[0];
    float v = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(rdx) + 4);
    if (v >= 0.0f) {
        r8->unk14 = DAT_142c48d60 / v;
    } else {
        r8->unk14 = 60.0f;
    }
}
}   // namespace f4m_1409c1d90

// @f4 0x1409c1dd0
// `anonymous namespace'::MaintainThenBlend   faceemotionalidles.cpp:274
namespace f4m_1409c1de0 {
namespace
{
    enum StateTransitionResult
    {
        STATE_TRANSITION_NOT_DONE = 0,
        STATE_TRANSITION_DONE = 1
    };

    struct InternalInstanceData
    {
        unsigned int uiCurrentState;
        unsigned int uiCurrentTactic;
        unsigned char pTransitionData[28];
    };

    StateTransitionResult BlendInHelper(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afCurrentTime,
        float afTotalTimeInv,
        unsigned int auiTargetState,
        float afUpdateTime);

    // src: PC_PDB_2019 0x1409c1de0
    StateTransitionResult MaintainThenBlend(
        float* apCurrentValues,
        InternalInstanceData& arData,
        float afUpdateTime)
    {
        // Q14: sequential cursor over pTransitionData matches the game's r8d state temp and lea rbx, [rdx+0xc]
        unsigned char* pCursor = arData.pTransitionData;
        const unsigned int uiTargetState = *reinterpret_cast<unsigned int*>(pCursor);
        pCursor += sizeof(unsigned int);
        float& rfCurrentTime = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);
        const float fMaintainTime = *reinterpret_cast<float*>(pCursor);
        pCursor += sizeof(float);

        const float fCurrentTime = rfCurrentTime;
        const float fNewTime = fCurrentTime + afUpdateTime;
        if (fCurrentTime > fMaintainTime)
        {
            const float fTotalTimeInv = *reinterpret_cast<float*>(pCursor);
            const StateTransitionResult eResult = BlendInHelper(
                apCurrentValues,
                arData,
                fCurrentTime - fMaintainTime,
                fTotalTimeInv,
                uiTargetState,
                afUpdateTime);
            rfCurrentTime = fNewTime;
            return eResult;
        }

        rfCurrentTime = fNewTime;
        return STATE_TRANSITION_NOT_DONE;
    }
}
}   // namespace f4m_1409c1de0

// @f4 0x1409c1e40
// `anonymous namespace'::EnterCatmullRomSplineStart   faceemotionalidles.cpp:297
namespace f4m_1409c1e50 {
// src: PC_PDB_2019 0x1409c1e50

namespace A0xe76c1dd7
{
    // Per-instance state of an emotional-idle animation instance. The whole
    // record is rewritten here one field at a time, so each field is pinned
    // where it lands.
    struct InternalInstanceData
    {
        unsigned int volatile uiState;        // 0x00
        int volatile iType;                   // 0x04
        float fValue;                         // 0x08
        int volatile iIndex;                  // 0x0c
        int volatile iAnimId;                 // 0x10
        int volatile iHandle;                 // 0x14
        unsigned int volatile uiPrevState;    // 0x18
        int volatile iLast;                   // 0x1c
    };
}

namespace
{
    // Transition data handed in for a Catmull-Rom spline start.
    struct CatmullRomSplineStartData
    {
        float fValue;   // 0x00
        int iAnimId;    // 0x04
        int iLast;      // 0x08
    };

    void EnterCatmullRomSplineStart(unsigned int auiState, void* apSourceTransitionData,
                                    A0xe76c1dd7::InternalInstanceData& arData)
    {
        CatmullRomSplineStartData* pStart = (CatmullRomSplineStartData*)apSourceTransitionData;

        arData.iType = 5;
        // The spline value is copied as a single scalar float.
        _mm_store_ss(&arData.fValue, _mm_load_ss(&pStart->fValue));
        arData.iIndex = 0;
        arData.iAnimId = pStart->iAnimId;
        arData.iHandle = -1;
        arData.uiPrevState = arData.uiState;
        arData.iLast = pStart->iLast;
        arData.uiState = auiState;
    }
}
}   // namespace f4m_1409c1e50

// @f4 0x1409c1e90
// `anonymous namespace'::EnterCatmullRomSplineContinue   faceemotionalidles.cpp:315
namespace f4m_1409c1ea0 {
struct Src
{
    float    m_f0;
    uint32_t m_u4;
    uint32_t m_u8;
};

struct Dst
{
    volatile uint32_t m_u0;
    uint32_t m_u4;
    uint32_t m_u8;
    uint32_t m_uc;
    float    m_f10;
    uint32_t m_u14;
    uint32_t m_u18;
    uint32_t m_u1c;
};

void EnterCatmullRomSplineContinue_f(uint32_t a1, Src* src, Dst* dst)
{
    dst->m_u4 = 6;
    dst->m_uc = 0;
    _mm_store_ss(&dst->m_f10, _mm_load_ss(&src->m_f0));
    dst->m_u14 = src->m_u4;
    dst->m_u18 = dst->m_u0;
    dst->m_u1c = src->m_u8;
    dst->m_u0 = a1;
}
}   // namespace f4m_1409c1ea0

// @f4 0x1409c1ed0
// `anonymous namespace'::EnterCatmullRomSplineEnd   faceemotionalidles.cpp:332
namespace f4m_1409c1ee0 {
// src: PDB 1.10.155
struct InternalInstanceData
{
    unsigned int uiCurrentState;
    unsigned int uiCurrentTactic;
    unsigned __int8 pTransitionData[28];
};

// Enters the end of a Catmull-Rom spline segment: records the transition that
// brought the instance here and sets the new current state.
void EnterCatmullRomSplineEnd(unsigned int auiState, unsigned int *apSourceTransitionData,
                              InternalInstanceData *arData)  // src: PDB 1.10.155
{
    arData->uiCurrentTactic = 7;
    *(unsigned int *)&arData->pTransitionData[4] = 0;
    *(unsigned int *)&arData->pTransitionData[8] = apSourceTransitionData[0];
    *(unsigned int *)&arData->pTransitionData[12] = apSourceTransitionData[1];
    int iPreviousState = arData->uiCurrentState;
    *(unsigned int *)&arData->pTransitionData[16] = iPreviousState;
    memset(&arData->pTransitionData[20], 0xFF, sizeof(unsigned int));
    arData->uiCurrentState = auiState;
}
}   // namespace f4m_1409c1ee0

// @f4 0x1409c1f10
// `anonymous namespace'::CatmullRomInterpolate   faceemotionalidles.cpp:351
namespace f4m_1409c1f20 {
union ChannelValue {
    float scalar;
    unsigned frame;
};
extern float *DAT_145a5e360;

void CatmullRomInterpolate_f(ChannelValue *channel, unsigned end, float delta, float *result) {
    const ChannelValue &tension = *channel++;
    const float s = tension.scalar;
    ChannelValue &clock = *channel++;
    const float time = clock.scalar;
    const float duration = (channel++)->scalar;
    unsigned previous = (channel++)->frame;
    unsigned start = (channel++)->frame;
    unsigned next = channel->frame;
 
    const float negative = -s;
    const float t = (time + delta) / duration;
    const float t2 = t * t;
    const float twice = 2.0f * s;
    const float tangent = tension.scalar * t;
    const float t3 = t2 * t;
    float w0 = negative * t3 + twice * t2 - tangent;
    float w1 = (2.0f - s) * t3 + (s - 3.0f) * t2 + 1.0f;
    float w2 = (s - 2.0f) * t3 + (3.0f - twice) * t2 + tangent;
    float w3 = tension.scalar * t3 - tension.scalar * t2;
 
    if (previous == ~0u) {
        previous = end;
        w0 = -w0;
    } else if (next == ~0u) {
        next = start;
        w3 = -w3;
    }
 
    const float *frames = DAT_145a5e360;
    const float *a = frames + 54 * previous;
    const float *b = frames + 54 * start;
    const float *c = frames + 54 * end;
    const float *d = frames + 54 * next;
    for (unsigned i = 0; i < 54; ++i)
        *result++ = w0 * *a++ + w1 * *b++ + w2 * *c++ + w3 * *d++;
    clock.scalar = time + delta;
}
}   // namespace f4m_1409c1f20

// @f4 0x1409c2330
// `anonymous namespace'::CatmullRomSplineEnd   faceemotionalidles.cpp:411
namespace f4m_1409c2340 {
// src: reasoned name. A tracked value: an id, a part at +8, the value at +0xc and a limit at +0x10.
struct LimitedValue {
    uint32_t id;    // 00
    char unk04[4];
    char part[4];   // 08
    float value;    // 0C
    float limit;    // 10
};

void CatmullRomInterpolate_f(void* part, uint32_t id, float delta, void* owner);  // applies the change

// src: reasoned name. Applies the delta when it stays within the limit (0); otherwise 1.
uint32_t CatmullRomSplineEnd_f(void* owner, LimitedValue* tracked, float delta)
{
    if (tracked->limit - (delta + tracked->value) >= 0.0f) {
        CatmullRomInterpolate_f(tracked->part, tracked->id, delta, owner);
        return 0;
    }
    return 1;
}
}   // namespace f4m_1409c2340

// @f4 0x1409c2380
// `anonymous namespace'::CatmullRomSplineStartOrContinue   faceemotionalidles.cpp:424
namespace f4m_1409c2390 {
enum StateTransitionResult {
    STATE_TRANSITION_CONTINUE = 0,
    STATE_TRANSITION_COMPLETE = 1
};

struct SplineData {
    uint32_t f00;
    float fCurrentTime;
    float fDuration;
};

struct InternalInstanceData {
    int iNumValues;
    int eState;
    SplineData Spline;
};

extern void PickNewTransition_f(InternalInstanceData& arData);
extern void CatmullRomInterpolate_f(SplineData& arSpline, int aiNumValues, float afUpdateTime, float* apCurrentValues);

static StateTransitionResult CatmullRomSplineEnd(
    float* apCurrentValues,
    InternalInstanceData& arData,
    float afUpdateTime)
{
    StateTransitionResult eResult = STATE_TRANSITION_CONTINUE;
    if (arData.Spline.fDuration - (afUpdateTime + arData.Spline.fCurrentTime) >= 0.0f) {
        CatmullRomInterpolate_f(arData.Spline, arData.iNumValues, afUpdateTime, apCurrentValues);
    } else {
        eResult = STATE_TRANSITION_COMPLETE;
    }
    return eResult;
}

// src: PC_PDB_2019 0x1409c2390
StateTransitionResult CatmullRomSplineStartOrContinue(
    float* apCurrentValues,
    InternalInstanceData& arData,
    float afUpdateTime)
{
    StateTransitionResult eResult = STATE_TRANSITION_CONTINUE;
    float fRemainingTime = arData.Spline.fDuration - (afUpdateTime + arData.Spline.fCurrentTime);
    if (fRemainingTime >= 0.0f) {
        CatmullRomInterpolate_f(arData.Spline, arData.iNumValues, afUpdateTime, apCurrentValues);
    } else {
        PickNewTransition_f(arData);
        switch (arData.eState) {
        case 6:
            eResult = CatmullRomSplineStartOrContinue(apCurrentValues, arData, -fRemainingTime);
            break;
        case 7:
            eResult = CatmullRomSplineEnd(apCurrentValues, arData, -fRemainingTime);
            break;
        default:
            eResult = STATE_TRANSITION_COMPLETE;
            break;
        }
    }
    return eResult;
}
}   // namespace f4m_1409c2390

// @f4 0x1409c24b0
// `anonymous namespace'::RetrieveInternalHandle   faceemotionalidles.cpp:507
namespace f4m_1409c24c0 {
extern BSSpinLock DAT_145a5e378;

void BSSpinLock_Lock(BSSpinLock* lock, const char* name) throw();     // BSSpinLock::Lock

#pragma pack(push,4)
struct PoolEntry_1409c24c0
{
    int64_t head;                     // 0x00
    char pad08[0x24 - 8];
};
#pragma pack(pop)

extern uint32_t DAT_145a5e340;
extern PoolEntry_1409c24c0 DAT_145a5dc80[0x30];

struct GlobalLock_1409c24c0
{
    GlobalLock_1409c24c0() throw() { BSSpinLock_Lock(&DAT_145a5e378, 0); }
    ~GlobalLock_1409c24c0() throw()
    {
        uint32_t expected = DAT_145a5e378.lockCount;
        uint32_t count = expected - 1;
        if (count == 0)
        {
            DAT_145a5e378.owningThread = 0;
            _mm_mfence();
            _InterlockedCompareExchange((long*)&DAT_145a5e378.lockCount, count, expected);
        }
        else
        {
            _InterlockedDecrement((long*)&DAT_145a5e378.lockCount);
        }
    }
};

uint32_t RetrieveInternalHandle_f()
{
    uint32_t index = 0xffffffff;
    {
        GlobalLock_1409c24c0 guard;
        uint32_t head = DAT_145a5e340;
        if (head < 0x30)
        {
            index = head;
            DAT_145a5e340 = (uint32_t)DAT_145a5dc80[head].head;
        }
    }
    if (index != 0xffffffff)
        DAT_145a5dc80[index].head = -1;
    return index;
}
}   // namespace f4m_1409c24c0

// @f4 0x1409c2540
// `anonymous namespace'::ReleaseInternalHandle   faceemotionalidles.cpp:539
namespace f4m_1409c2550 {
struct Slot {
    uint32_t f[9];
};

extern "C" {
    extern BSSpinLock DAT_145a5e378;
    extern uint32_t DAT_145a5e340;
    extern Slot DAT_145a5dc80[];
}

void __fastcall ReleaseInternalHandle_f(uint32_t idx) {
    if (idx >= 0x30) {
        return;
    }
    DAT_145a5e378.Lock();
    DAT_145a5dc80[idx].f[0] = DAT_145a5e340;
    DAT_145a5e340 = idx;
    DAT_145a5e378.Unlock();
}
}   // namespace f4m_1409c2550

// @f4 0x1409c27d0
// `anonymous namespace'::FreeRawData   faceemotionalidles.cpp:612
namespace f4m_1409c27e0 {
extern "C" void MemoryManager_UpdateInitState(void* lock, void* arg);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" void BSFixedString_dtor(void* self);

extern "C" void* DAT_145a5e348;
extern "C" void* DAT_145a5e358;
extern "C" uint32_t DAT_145a5e354;
extern "C" void* DAT_145a5e360;
extern "C" void* DAT_145a5e368;
extern "C" void* DAT_145a5e370;
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

extern "C" void FreeRawData_f()
{
    void* rbx = DAT_145a5e348;
    if (rbx == nullptr) {
        return;
    }
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, rbx, false);
    void* rcx = DAT_145a5e358;
    DAT_145a5e348 = nullptr;
    if (rcx != nullptr) {
        int32_t rdi = *reinterpret_cast<int32_t*>(reinterpret_cast<uint8_t*>(rcx) - 8);
        uint8_t* rsi = reinterpret_cast<uint8_t*>(rcx) - 8;
        uint8_t* rbx2 = reinterpret_cast<uint8_t*>(rcx) + static_cast<int64_t>(rdi) * 8;
        --rdi;
        if (rdi >= 0) {
            do {
                rbx2 -= 8;
                BSFixedString_dtor(rbx2);
                --rdi;
            } while (rdi >= 0);
        }
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, rsi, false);
    }
    DAT_145a5e354 = 0;
    DAT_145a5e358 = nullptr;
    DAT_145a5e360 = nullptr;
    DAT_145a5e368 = nullptr;
    DAT_145a5e370 = nullptr;
}
}   // namespace f4m_1409c27e0

// @f4 0x1409c28d0
// FaceEmotionalIdles::ReplaceStateValues   faceemotionalidles.cpp:788
namespace f4m_1409c28e0 {
extern unsigned int DAT_145a5e354;   // state count
extern BSFixedString *DAT_145a5e358; // state names
extern float *DAT_145a5e360;         // state data, 54 floats per state

namespace FaceEmotionalIdles {
void ReplaceStateValues(const char *apStateName, float *afValues);
}

// src: PC_PDB_2019 0x1409c28e0
void FaceEmotionalIdles::ReplaceStateValues(const char *apStateName, float *afValues) {
  for (unsigned int i = 0; i < DAT_145a5e354; ++i) {
    const BSFixedString *pName = &DAT_145a5e358[i];
    if (!strcmp(apStateName, pName->QString())) {
      memcpy(&DAT_145a5e360[i * 54], afValues, 54 * sizeof(float));
      return;
    }
  }
}
}   // namespace f4m_1409c28e0

// @f4 0x1409c2a30
// FaceEmotionalIdles::FillPhonemesAndModifiersFromStates   faceemotionalidles.cpp:800
namespace f4m_1409c2a40 {
enum SEX { SEX_MALE = 0, SEX_FEMALE = 1, SEX_COUNT = 2 };

extern void LipSynchUtility_UpdateOldPhoneme(unsigned int auiPhoneme, const float *apData,
                          SEX aeSex); // LipSynchUtility::UpdateOldPhoneme
extern void LipSynchUtility_UpdateOldModifier(unsigned int auiModifier, const float *apData,
                          SEX aeSex); // LipSynchUtility::UpdateOldModifier

extern unsigned int DAT_145a5e354;   // state count
extern BSFixedString *DAT_145a5e358; // state names
extern float *DAT_145a5e360;         // state data, 54 floats per state
extern const char *LIP_SYNC_pFXPhonemeNames[SEX_COUNT][43]; // phoneme names
extern const char *LIP_SYNC_pFaceGenModifierText[SEX_COUNT][17]; // modifier names

namespace FaceEmotionalIdles {
void FillPhonemesAndModifiersFromStates();
}

// src: PC_PDB_2019 0x1409c2a40
void FaceEmotionalIdles::FillPhonemesAndModifiersFromStates() {
  for (unsigned int i = 0; i < DAT_145a5e354; ++i) {
    bool bFound = false;
    for (int iSex = 0; !bFound && iSex < SEX_COUNT; ++iSex) {
      for (unsigned int j = 0; !bFound && j < 43; ++j) {
        if (!strcmp(LIP_SYNC_pFXPhonemeNames[iSex][j], DAT_145a5e358[i].QString())) {
          LipSynchUtility_UpdateOldPhoneme(j, &DAT_145a5e360[i * 54], (SEX)iSex);
          bFound = true;
        }
      }
      for (unsigned int j = 0; !bFound && j < 17; ++j) {
        if (!strcmp(LIP_SYNC_pFaceGenModifierText[iSex][j], DAT_145a5e358[i].QString())) {
          LipSynchUtility_UpdateOldModifier(j, &DAT_145a5e360[i * 54], (SEX)iSex);
          bFound = true;
        }
      }
    }
  }
}
}   // namespace f4m_1409c2a40

// @f4 0x1409c2d80
// BSFixedString::`vector deleting destructor'
namespace f4m_1409c2d90 {
struct StringEntry;
struct FixedString
{
    StringEntry* entry;

    void* BSFixedString_vector_deleting_destructor(uint32_t flags);
};

struct StringArrayHeader
{
    int32_t count;
    uint32_t reserved;
};

struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void BSFixedString_dtor(FixedString* string);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

inline void FreeStringStorage(void* allocation)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, allocation, false);
}

void* FixedString::BSFixedString_vector_deleting_destructor(uint32_t flags)
{
    if (flags & 2)
    {
        StringArrayHeader* header = reinterpret_cast<StringArrayHeader*>(this) - 1;
        int32_t count = header->count;
        FixedString* end = this + count;
        while (--count >= 0)
        {
            BSFixedString_dtor(--end);
        }
        if (flags & 1)
        {
            FreeStringStorage(header);
        }
        return header;
    }

    BSFixedString_dtor(this);
    if (flags & 1)
    {
        FreeStringStorage(this);
    }
    return this;
}
}   // namespace f4m_1409c2d90

// @f4 0x142a73bc0
// `anonymous namespace'::`dynamic initializer for 'ProtectInternalDataLock''   faceemotionalidles.cpp:487
namespace f4m_142a73bd0 {
extern int DAT_145a5e37c;

void init_ProtectInternalDataLock()
{
    DAT_145a5e37c = 0;
}
}   // namespace f4m_142a73bd0
