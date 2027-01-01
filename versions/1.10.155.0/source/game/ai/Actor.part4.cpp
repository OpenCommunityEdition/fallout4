#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa59f0
// `anonymous namespace'::`dynamic initializer for 'fDecapInitialSpeed''   actor.cpp:35067
namespace f4m_142aa5a00 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fDecapInitialSpeed();
extern "C" uint8_t DAT_143792c08[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa5a00() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143792c08);
    etMemContextS = prev;
    atexit_f(destroy_fDecapInitialSpeed);
}
}   // namespace f4m_142aa5a00

// @f4 0x142aa5a90
// `dynamic initializer for 'fElevatorFadeStartTime''   actor.cpp:367
namespace f4m_142aa5aa0 {
// src: PC_PDB_2019 0x142aa5aa0: fElevatorFadeStartTime. One definition, two functions: its dynamic initializer 0x142aa5aa0 and its atexit
// destructor 0x142bdded0.
SettingT<INISettingCollection> fElevatorFadeStartTime("fElevatorFadeStartTime:General", 4.0f);
}   // namespace f4m_142aa5aa0

// @f4 0x142aa5b00
// `dynamic initializer for 'fFXPickMaxDistance''   actor.cpp:37603
namespace f4m_142aa5b10 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fFXPickMaxDistance();
extern "C" uint8_t fFXPickMaxDistance_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa5b10() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fFXPickMaxDistance_f);
    etMemContextS = prev;
    atexit_f(destroy_fFXPickMaxDistance);
}
}   // namespace f4m_142aa5b10

// @f4 0x142aa5b70
// `anonymous namespace'::`dynamic initializer for 'fFollowerTeleportOffsetFudgeSC''   actor.cpp:965
namespace f4m_142aa5b80 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143792b78;

void SettingT_InitCollection();
void DestroyINISetting_fFollowerTeleportOffsetFudge_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fFollowerTeleportOffsetFudgeSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143792b78);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fFollowerTeleportOffsetFudge_Pathfinding);
}
}   // namespace f4m_142aa5b80

// @f4 0x142aa5be0
// `dynamic initializer for 'fFootIKDistance''   actor.cpp:882
namespace f4m_142aa5bf0 {
// src: PC_PDB_2019 0x142aa5bf0: fFootIKDistance. One definition, two functions: its dynamic initializer 0x142aa5bf0 and its atexit
// destructor 0x142bddf90.
SettingT<INISettingCollection> fFootIKDistance("fFootIKDistance:GamePlay", 1024.0f);
}   // namespace f4m_142aa5bf0

// @f4 0x142aa5c50
// `dynamic initializer for 'fHardLandingDamageThreshold''   actor.cpp:906
namespace f4m_142aa5c60 {
// src: PC_PDB_2019 0x142aa5c60: fHardLandingDamageThreshold. One definition, two functions: its dynamic initializer 0x142aa5c60 and its atexit
// destructor 0x142bddfd0.
SettingT<INISettingCollection> fHardLandingDamageThreshold("fHardLandingDamageThreshold:Audio", 500.0f);
}   // namespace f4m_142aa5c60

// @f4 0x142aa5cc0
// `dynamic initializer for 'fHitEffectThresholdMod''   actor.cpp:889
namespace f4m_142aa5cd0 {
// src: PC_PDB_2019 0x142aa5cd0: fHitEffectThresholdMod. One definition, two functions: its dynamic initializer 0x142aa5cd0 and its atexit
// destructor 0x142bde010.
SettingT<INISettingCollection> fHitEffectThresholdMod("fHitEffectThresholdMod:Combat", 0.04f);
}   // namespace f4m_142aa5cd0

// @f4 0x142aa5d30
// `dynamic initializer for 'fHitEffectThresholdSevere''   actor.cpp:888
namespace f4m_142aa5d40 {
// src: PC_PDB_2019 0x142aa5d40: fHitEffectThresholdSevere. One definition, two functions: its dynamic initializer 0x142aa5d40 and its atexit
// destructor 0x142bde050.
SettingT<INISettingCollection> fHitEffectThresholdSevere("fHitEffectThresholdSevere:Combat", 0.043f);
}   // namespace f4m_142aa5d40

// @f4 0x142aa5da0
// `dynamic initializer for 'fHitVectorDelay''   actor.cpp:877
namespace f4m_142aa5db0 {
// src: PC_PDB_2019 0x142aa5db0: fHitVectorDelay. One definition, two functions: its dynamic initializer 0x142aa5db0 and its atexit
// destructor 0x142bde090.
SettingT<INISettingCollection> fHitVectorDelay("fHitVectorDelay:Combat", 0.4f);
}   // namespace f4m_142aa5db0

// @f4 0x142aa5e10
// `dynamic initializer for 'fJumpAnimDelay''   actor.cpp:880
namespace f4m_142aa5e20 {
// src: PC_PDB_2019 0x142aa5e20: fJumpAnimDelay. One definition, two functions: its dynamic initializer 0x142aa5e20 and its atexit
// destructor 0x142bde0d0.
SettingT<INISettingCollection> fJumpAnimDelay("fJumpAnimDelay:HAVOK", 0.75f);
}   // namespace f4m_142aa5e20

// @f4 0x142aa5e80
// `dynamic initializer for 'fLookAtPointZOffsetS''   actor.cpp:365
namespace f4m_142aa5e90 {
// src: PC_PDB_2019 0x142aa5e90: fLookAtPointZOffsetS. One definition, two functions: its dynamic initializer 0x142aa5e90 and its atexit
// destructor 0x142bde110.
SettingT<INISettingCollection> fLookAtPointZOffsetS("fLookAtPointZOffset:Pathfinding", 30.0f);
}   // namespace f4m_142aa5e90

// @f4 0x142aa5f30
// `dynamic initializer for 'fMaxFrameCounterDifferenceToConsiderVisibleS''   actor.cpp:949
namespace f4m_142aa5f40 {
// src: PC_PDB_2019 0x142aa5f40: fMaxFrameCounterDifferenceToConsiderVisibleS. One definition, two functions: its dynamic initializer 0x142aa5f40 and its atexit
// destructor 0x142bde150.
SettingT<INISettingCollection> fMaxFrameCounterDifferenceToConsiderVisibleS("fMaxFrameCounterDifferenceToConsiderVisible:Animation", 0.06666667f);
}   // namespace f4m_142aa5f40

// @f4 0x142aa5fa0
// `dynamic initializer for 'fMaxPathLookAtPointDistSC''   actor.cpp:903
namespace f4m_142aa5fb0 {
// src: PC_PDB_2019 0x142aa5fb0: fMaxPathLookAtPointDistSC. One definition, two functions: its dynamic initializer 0x142aa5fb0 and its atexit
// destructor 0x142bde190.
SettingT<INISettingCollection> fMaxPathLookAtPointDistSC("fMaxPathLookAtPointDist:HeadTracking", 512.0f);
}   // namespace f4m_142aa5fb0

// @f4 0x142aa6010
// `dynamic initializer for 'fMaxSpeedPercentageDifferenceToAttemptFootSyncS''   actor.cpp:366
namespace f4m_142aa6020 {
// src: PC_PDB_2019 0x142aa6020: fMaxSpeedPercentageDifferenceToAttemptFootSyncS. One definition, two functions: its dynamic initializer 0x142aa6020 and its atexit
// destructor 0x142bde1d0.
SettingT<INISettingCollection> fMaxSpeedPercentageDifferenceToAttemptFootSyncS("fMaxSpeedPercentageDifferenceToAttemptFootSync:Pathfinding", 0.05f);
}   // namespace f4m_142aa6020

// @f4 0x142aa6080
// `dynamic initializer for 'fMinBloodDamage''   actor.cpp:878
namespace f4m_142aa6090 {
// src: PC_PDB_2019 0x142aa6090: fMinBloodDamage. One definition, two functions: its dynamic initializer 0x142aa6090 and its atexit
// destructor 0x142bde210.
SettingT<INISettingCollection> fMinBloodDamage("fMinBloodDamage:Combat", 1.0f);
}   // namespace f4m_142aa6090

// @f4 0x142aa60f0
// `dynamic initializer for 'fMinPathLookAtPointDistSC''   actor.cpp:902
namespace f4m_142aa6100 {
// src: PC_PDB_2019 0x142aa6100: fMinPathLookAtPointDistSC. One definition, two functions: its dynamic initializer 0x142aa6100 and its atexit
// destructor 0x142bde250.
SettingT<INISettingCollection> fMinPathLookAtPointDistSC("fMinPathLookAtPointDist:HeadTracking", 128.0f);
}   // namespace f4m_142aa6100

// @f4 0x142aa6160
// NavMeshMovement::`dynamic initializer for 'fNotVisibleNavmeshMoveDist''   actor.cpp:16705
namespace f4m_142aa6170 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t NavMeshMovement_fNotVisibleNavmeshMoveDist;

void SettingT_InitCollection();
void DestroyINISetting_fNotVisibleNavmeshMoveDist_Actor();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int NavMeshMovement_init_fNotVisibleNavmeshMoveDist()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&NavMeshMovement_fNotVisibleNavmeshMoveDist);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fNotVisibleNavmeshMoveDist_Actor);
}
}   // namespace f4m_142aa6170

// @f4 0x142aa61d0
// `dynamic initializer for 'fPathLookAtPointTimeSC''   actor.cpp:904
namespace f4m_142aa61e0 {
// src: PC_PDB_2019 0x142aa61e0: fPathLookAtPointTimeSC. One definition, two functions: its dynamic initializer 0x142aa61e0 and its atexit
// destructor 0x142bde2d0.
SettingT<INISettingCollection> fPathLookAtPointTimeSC("fPathLookAtPointTime:HeadTracking", 2.0f);
}   // namespace f4m_142aa61e0

// @f4 0x142aa6240
// `dynamic initializer for 'fPlayerFlyingMountBaseTargetSpeed''   actor.cpp:672
namespace f4m_142aa6250 {
// src: PC_PDB_2019 0x142aa6250: fPlayerFlyingMountBaseTargetSpeed. One definition, two functions: its dynamic initializer 0x142aa6250 and its atexit
// destructor 0x142bde310.
SettingT<INISettingCollection> fPlayerFlyingMountBaseTargetSpeed("fPlayerFlyingMountBaseTargetSpeed:GENERAL", 700.0f);
}   // namespace f4m_142aa6250

// @f4 0x142aa62b0
// `dynamic initializer for 'fPlayerMaxLookDown''   actor.cpp:919
namespace f4m_142aa62c0 {
// src: PC_PDB_2019 0x142aa62c0: fPlayerMaxLookDown. One definition, two functions: its dynamic initializer 0x142aa62c0 and its atexit
// destructor 0x142bde350.
SettingT<INISettingCollection> fPlayerMaxLookDown("fPlayerMaxLookDown:Controls", -80.0f);
}   // namespace f4m_142aa62c0

// @f4 0x142aa6320
// `dynamic initializer for 'fPlayerMaxLookUp''   actor.cpp:918
namespace f4m_142aa6330 {
// src: PC_PDB_2019 0x142aa6330: fPlayerMaxLookUp. One definition, two functions: its dynamic initializer 0x142aa6330 and its atexit
// destructor 0x142bde390.
SettingT<INISettingCollection> fPlayerMaxLookUp("fPlayerMaxLookUp:Controls", 80.0f);
}   // namespace f4m_142aa6330

// @f4 0x142aa6390
// `dynamic initializer for 'fQuadrupedPitchMult''   actor.cpp:670
namespace f4m_142aa63a0 {
// src: PC_PDB_2019 0x142aa63a0: fQuadrupedPitchMult. One definition, two functions: its dynamic initializer 0x142aa63a0 and its atexit
// destructor 0x142bde3d0.
SettingT<INISettingCollection> fQuadrupedPitchMult("fQuadrupedPitchMult:HAVOK", 5.7f);
}   // namespace f4m_142aa63a0

// @f4 0x142aa6400
// `dynamic initializer for 'fRotSpeedCondScaleMinSC''   actor.cpp:925
namespace f4m_142aa6410 {
// src: PC_PDB_2019 0x142aa6410: fRotSpeedCondScaleMinSC. One definition, two functions: its dynamic initializer 0x142aa6410 and its atexit
// destructor 0x142bde410.
SettingT<INISettingCollection> fRotSpeedCondScaleMinSC("fRotSpeedCondScaleMin:Pathfinding", 0.5f);
}   // namespace f4m_142aa6410

// @f4 0x142aa64b0
// `dynamic initializer for 'fUpdateDelaySecondsMax''   actor.cpp:900
namespace f4m_142aa64c0 {
// src: PC_PDB_2019 0x142aa64c0: fUpdateDelaySecondsMax. One definition, two functions: its dynamic initializer 0x142aa64c0 and its atexit
// destructor 0x142bde450.
SettingT<INISettingCollection> fUpdateDelaySecondsMax("fUpdateDelaySecondsMax:HeadTracking", 1.5f);
}   // namespace f4m_142aa64c0

// @f4 0x142aa6520
// `dynamic initializer for 'fUpdateDelaySecondsMin''   actor.cpp:899
namespace f4m_142aa6530 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fUpdateDelaySecondsMin();
extern "C" uint8_t fUpdateDelaySecondsMin_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa6530() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fUpdateDelaySecondsMin_f);
    etMemContextS = prev;
    atexit_f(destroy_fUpdateDelaySecondsMin);
}
}   // namespace f4m_142aa6530

// @f4 0x142aa6590
// NavMeshMovement::`dynamic initializer for 'fVisibleNavmeshMoveDist''   actor.cpp:16706
namespace f4m_142aa65a0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl NavMeshMovement_destroy_fVisibleNavmeshMoveDist();
extern "C" uint8_t NavMeshMovement_fVisibleNavmeshMoveDist[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa65a0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &NavMeshMovement_fVisibleNavmeshMoveDist);
    etMemContextS = prev;
    atexit_f(NavMeshMovement_destroy_fVisibleNavmeshMoveDist);
}
}   // namespace f4m_142aa65a0
