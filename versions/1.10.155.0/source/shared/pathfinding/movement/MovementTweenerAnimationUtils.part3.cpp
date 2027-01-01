#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x140285a80
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140285a90 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140285a90

// @f4 0x140285aa0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140285ab0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_140285ab0

// @f4 0x140285ae0
// MovementTweenerAnimationUtils::GetAnimationMovementData   movementtweeneranimationutils.cpp:143
namespace f4m_140285af0 {
extern "C" float DAT_1438a52f8;

struct TESObjectREFR;
namespace AnimationSystemUtils
{
	struct UtilsClipData;
}
template <typename T>
struct BSScrapArray;

struct NiPoint3A
{
	float x;
	float y;
	float z;
	float pad;
};

struct IdleMovementData
{
	NiPoint3A Translation;
	NiPoint3A Rotation;
	NiPoint3A StartVelocity;
	NiPoint3A EndVelocity;
	NiPoint3A StartRotSpeed;
	NiPoint3A EndRotSpeed;
	NiPoint3A AverageRotSpeed;
	NiPoint3A TranslationUntilAllowRotation;
	NiPoint3A VelocityAtAllowRotation;
	NiPoint3A RotSpeedAtAllowRotation;
	float fDuration;
	float fTweenStart;
	float fTweenEnd;
	float fRotationTweenStart;
	float fRotationTweenEnd;
	float SyncAnimTimes[4];
	bool bUsesAllowRotation;
};

extern "C" float TESObjectREFR_GetScale(TESObjectREFR const* object);
extern "C" bool AnimationSystemUtils_GetAnimationEndpoint(float scale, BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	NiPoint3A* translation, NiPoint3A* rotation, float* endTime,
	NiPoint3A* startVelocity, NiPoint3A* endVelocity,
	NiPoint3A* startRotSpeed, NiPoint3A* endRotSpeed);
extern "C" bool GetAnimationAverageRotationSpeed(BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	NiPoint3A* rotation, float endTime, NiPoint3A* averageRotSpeed);
extern "C" void GetSplitAnimationTweenerData_f(BSScrapArray<AnimationSystemUtils::UtilsClipData> const* clips,
	float endTime, float* tweenStart, float* tweenEnd, float* rotationTweenStart,
	float* rotationTweenEnd, float (*syncAnimTimes)[4], bool* usesAllowRotation,
	NiPoint3A* translationUntilAllowRotation, NiPoint3A* velocityAtAllowRotation,
	NiPoint3A* rotSpeedAtAllowRotation);

namespace MovementTweenerAnimationUtils
{

bool GetAnimationMovementData(TESObjectREFR const& object,
	BSScrapArray<AnimationSystemUtils::UtilsClipData> const& clips,
	IdleMovementData& out, bool requireTweenability) // src: PC_PDB_2019 0x140285af0
{
	float* endTime = &out.fDuration;

	bool ok = AnimationSystemUtils_GetAnimationEndpoint(TESObjectREFR_GetScale(&object), clips, &out.Translation, &out.Rotation,
		endTime, &out.StartVelocity, &out.EndVelocity,
		&out.StartRotSpeed, &out.EndRotSpeed)
		&& GetAnimationAverageRotationSpeed(clips, &out.Rotation, *endTime, &out.AverageRotSpeed)
		&& !(requireTweenability && DAT_1438a52f8 >= *endTime);
	if (ok)
	{
		GetSplitAnimationTweenerData_f(&clips, *endTime, &out.fTweenStart, &out.fTweenEnd,
			&out.fRotationTweenStart, &out.fRotationTweenEnd,
			&out.SyncAnimTimes, &out.bUsesAllowRotation,
			&out.TranslationUntilAllowRotation, &out.VelocityAtAllowRotation,
			&out.RotSpeedAtAllowRotation);
	}
	return ok;
}

} // namespace MovementTweenerAnimationUtils
}   // namespace f4m_140285af0

// @f4 0x140285c20
// MovementTweenerAnimationUtils::GetAnimationMovementData   movementtweeneranimationutils.cpp:178
namespace f4m_140285c30 {
struct Arg4;

struct Memberd0_Arg4
{
	char data[0x8];
};

struct Arg4
{
	char pad00[0xd0];
	Memberd0_Arg4 kd0;
	unsigned int ud8;
};

void BSFixedString_op_assign(void*, unsigned __int64);
void MovementTweenerAnimationUtils_GetAnimationMovementData(unsigned __int64, unsigned __int64, Arg4*, unsigned int);

void MovementTweenerAnimationUtils_GetAnimationMovementData_2(unsigned __int64 auiArg0, unsigned int auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3, Arg4* apArg4, unsigned char auiArg5)
{
	apArg4->ud8 = (unsigned int)auiArg1;
	BSFixedString_op_assign(&apArg4->kd0, auiArg2);
	MovementTweenerAnimationUtils_GetAnimationMovementData(auiArg0, auiArg3, apArg4, (unsigned char)auiArg5);
}
}   // namespace f4m_140285c30

// @f4 0x140286010
// `anonymous namespace'::GetSplitAnimationTweenerData   movementtweeneranimationutils.cpp:93
namespace f4m_140286020 {
struct UnkValueReader_140286020;
// A value name: one pointer-sized handle.
struct UnkValueKey_140286020
{
    const char* name;                  // 00
};
struct UnkScaledValue_140286020;

// The object whose embedded key names the scale value.
struct UnkScaleSource_140286020
{
    uint64_t unk00;                    // 00
    UnkValueKey_140286020 key;         // 08
};

extern UnkValueKey_140286020 FixedStrings_strTweenStartEvent;
extern UnkValueKey_140286020 FixedStrings_strTweenEndEvent;
extern UnkValueKey_140286020 FixedStrings_strTweenRotateStartEvent;
extern UnkValueKey_140286020 FixedStrings_strTweenRotateEndEvent;
extern UnkValueKey_140286020 FixedStrings_strSyncFootLeftEvent;
extern UnkValueKey_140286020 FixedStrings_strSyncFootRightEvent;
extern UnkValueKey_140286020 FixedStrings_strSecondSyncFootLeftEvent;
extern UnkValueKey_140286020 FixedStrings_strSecondSyncFootRightEvent;
extern const float DAT_1438a52f8;

bool AnimationSystemUtils_GetEventTimeFromClipData(UnkValueReader_140286020* reader, UnkValueKey_140286020* key, void* value, int32_t flags);
UnkScaleSource_140286020* AnimationSystemUtils_QAllowRotationEvent();
void AnimationSystemUtils_GetTranslationFromClipData(UnkValueReader_140286020* reader, float scale, UnkScaledValue_140286020* value);
void AnimationSystemUtils_GetVelocityFromClipData(UnkValueReader_140286020* reader, float scale, UnkScaledValue_140286020* value);
void AnimationSystemUtils_GetRotSpeedFromClipData(UnkValueReader_140286020* reader, float scale, UnkScaledValue_140286020* value);

void GetSplitAnimationTweenerData_f(UnkValueReader_140286020* reader, float base, float* low, float* high, float* altLow, float* altHigh,
                   float* limits, bool* hasScale, UnkScaledValue_140286020* first, UnkScaledValue_140286020* second,
                   UnkScaledValue_140286020* third)
{
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strTweenStartEvent, low, 0))
    {
        *low = 0.0f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strTweenEndEvent, high, 0))
    {
        float value = base - DAT_1438a52f8;
        *high = value > 0.0f ? value : 0.0f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strTweenRotateStartEvent, altLow, 0))
    {
        *altLow = *low;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strTweenRotateEndEvent, altHigh, 0))
    {
        *altHigh = *high;
    }

    float scale = 0.0f;
    bool found = AnimationSystemUtils_GetEventTimeFromClipData(reader, &AnimationSystemUtils_QAllowRotationEvent()->key, &scale, 0);
    *hasScale = found;
    if (found)
    {
        AnimationSystemUtils_GetTranslationFromClipData(reader, scale, first);
        AnimationSystemUtils_GetVelocityFromClipData(reader, scale, second);
        AnimationSystemUtils_GetRotSpeedFromClipData(reader, scale, third);
    }

    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strSyncFootLeftEvent, &limits[0], 0))
    {
        limits[0] = -3.402823466e+38f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strSyncFootRightEvent, &limits[1], 0))
    {
        limits[1] = -3.402823466e+38f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strSecondSyncFootLeftEvent, &limits[2], 0))
    {
        limits[2] = -3.402823466e+38f;
    }
    if (!AnimationSystemUtils_GetEventTimeFromClipData(reader, &FixedStrings_strSecondSyncFootRightEvent, &limits[3], 0))
    {
        limits[3] = -3.402823466e+38f;
    }

    if (*low >= *high)
    {
        *low = 0.0f;
        float value = base - DAT_1438a52f8;
        *high = value;
        if (!(value > 0.0f))
        {
            *high = base;
        }
    }
}
}   // namespace f4m_140286020

// @f4 0x140286230
// <lambda_1dd11a5b277faf396036247ede4ee417>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140286240 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_1dd11a5b_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140286240

// @f4 0x1402862b0
// <lambda_667fdee4b7b0681da0c9803da64c0a5c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1402862c0 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_667fdee4_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1402862c0

// @f4 0x140286340
// <lambda_7706e9ac33aaa3368d6abdee855089f3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140286350 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7706e9ac_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140286350

// @f4 0x140286390
// <lambda_7706e9ac33aaa3368d6abdee855089f3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1402863a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7706e9ac(ManagedObject* const& object)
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
}   // namespace f4m_1402863a0

// @f4 0x140286410
// <lambda_7941a3f18a045b274647ba1cb3d5460c>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140286420 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_7941a3f1_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140286420

// @f4 0x140286430
// <lambda_7941a3f18a045b274647ba1cb3d5460c>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140286440 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_7941a3f1(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140286440

// @f4 0x1429bf150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429bf160 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429bf160

// @f4 0x1429bf160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429bf170 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429bf170

// @f4 0x1429bf170
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429bf180 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429bf180

// @f4 0x1429bf190
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429bf1a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429bf1a0

// @f4 0x1429bf1b0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429bf1c0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429bf1c0

// @f4 0x1429bf1c0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429bf1d0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429bf1d0

// @f4 0x1429bf1e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429bf1f0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429bf1f0

// @f4 0x1429bf200
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429bf210 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429bf210

// @f4 0x142b61af0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b61b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142b61b00

// @f4 0x142b61b00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b61b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142b61b10
