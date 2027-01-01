#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aaa670
// `dynamic initializer for 'fDialogueCameraCollisionCheckDist''   playercharacter.cpp:11573
namespace f4m_142aaa680 {
// src: PC_PDB_2019 0x142aaa680: fDialogueCameraCollisionCheckDist. One definition, two functions: its dynamic initializer 0x142aaa680 and its atexit
// destructor 0x142be2ce0.
SettingT<INISettingCollection> fDialogueCameraCollisionCheckDist("fDialogueCameraCollisionCheckDist:Interface", 128.0f);
}   // namespace f4m_142aaa680

// @f4 0x142aaa6e0
// `dynamic initializer for 'fDialogueCameraResumeTime''   playercharacter.cpp:507
namespace f4m_142aaa6f0 {
// src: PC_PDB_2019 0x142aaa6f0: fDialogueCameraResumeTime. One definition, two functions: its dynamic initializer 0x142aaa6f0 and its atexit
// destructor 0x142be2d20.
SettingT<INISettingCollection> fDialogueCameraResumeTime("fDialogueCameraResumeTime:Dialogue", 1.0f);
}   // namespace f4m_142aaa6f0

// @f4 0x142aaa750
// `dynamic initializer for 'fDialogueRotationPitchOffset''   playercharacter.cpp:376
namespace f4m_142aaa760 {
// src: PC_PDB_2019 0x142aaa760: fDialogueRotationPitchOffset. One definition, two functions: its dynamic initializer 0x142aaa760 and its atexit
// destructor 0x142be2d60.
SettingT<INISettingCollection> fDialogueRotationPitchOffset("fDialogueRotationPitchOffset:Dialogue", 0.2f);
}   // namespace f4m_142aaa760

// @f4 0x142aaa7c0
// `dynamic initializer for 'fDialogueRotationPitchOffsetFurniture''   playercharacter.cpp:377
namespace f4m_142aaa7d0 {
// src: PC_PDB_2019 0x142aaa7d0: fDialogueRotationPitchOffsetFurniture. One definition, two functions: its dynamic initializer 0x142aaa7d0 and its atexit
// destructor 0x142be2da0.
SettingT<INISettingCollection> fDialogueRotationPitchOffsetFurniture("fDialogueRotationPitchOffsetFurniture:Dialogue", 0.2f);
}   // namespace f4m_142aaa7d0

// @f4 0x142aaa830
// `dynamic initializer for 'fDialogueRotationSecs''   playercharacter.cpp:375
namespace f4m_142aaa840 {
// src: PC_PDB_2019 0x142aaa840: fDialogueRotationSecs. One definition, two functions: its dynamic initializer 0x142aaa840 and its atexit
// destructor 0x142be2de0.
SettingT<INISettingCollection> fDialogueRotationSecs("fDialogueRotationSecs:Dialogue", 1.85f);
}   // namespace f4m_142aaa840

// @f4 0x142aaa8a0
// `dynamic initializer for 'fEncumberedReminderTimer''   playercharacter.cpp:15191
namespace f4m_142aaa8b0 {
// src: PC_PDB_2019 0x142aaa8b0: fEncumberedReminderTimer. One definition, two functions: its dynamic initializer 0x142aaa8b0 and its atexit
// destructor 0x142be2e20.
SettingT<INISettingCollection> fEncumberedReminderTimer("fEncumberedReminderTimer:General", 30.0f);
}   // namespace f4m_142aaa8b0

// @f4 0x142aaa910
// `anonymous namespace'::`dynamic initializer for 'fFirstPersonLookAtVertOffset''   playercharacter.cpp:661
namespace f4m_142aaa920 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143796098;

void SettingT_InitCollection();
void DestroyGameSetting_fFirstPersonLookAtVertOffset();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fFirstPersonLookAtVertOffset()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143796098);
	etMemContextS = saved;
	return atexit_f(DestroyGameSetting_fFirstPersonLookAtVertOffset);
}
}   // namespace f4m_142aaa920

// @f4 0x142aaa980
// `dynamic initializer for 'fHorseClampAngle''   playercharacter.cpp:618
namespace f4m_142aaa990 {
// src: PC_PDB_2019 0x142aaa990: fHorseClampAngle. One definition, two functions: its dynamic initializer 0x142aaa990 and its atexit
// destructor 0x142be2ea0.
SettingT<INISettingCollection> fHorseClampAngle("fHorseClampAngle:Controls", 10.0f);
}   // namespace f4m_142aaa990

// @f4 0x142aaa9f0
// `dynamic initializer for 'fIronSightsFOVRotateMult''   playercharacter.cpp:615
namespace f4m_142aaaa00 {
// src: PC_PDB_2019 0x142aaaa00: fIronSightsFOVRotateMult. One definition, two functions: its dynamic initializer 0x142aaaa00 and its atexit
// destructor 0x142be2ee0.
SettingT<INISettingCollection> fIronSightsFOVRotateMult("fIronSightsFOVRotateMult", 1.0f);
}   // namespace f4m_142aaaa00

// @f4 0x142aaaa60
// `dynamic initializer for 'fIronSightsPitchSpeedRatio''   playercharacter.cpp:613
namespace f4m_142aaaa70 {
// src: PC_PDB_2019 0x142aaaa70: fIronSightsPitchSpeedRatio. One definition, two functions: its dynamic initializer 0x142aaaa70 and its atexit
// destructor 0x142be2f20.
SettingT<INISettingCollection> fIronSightsPitchSpeedRatio("fIronSightsPitchSpeedRatio:Controls", 0.8f);
}   // namespace f4m_142aaaa70

// @f4 0x142aaab40
// `anonymous namespace'::`dynamic initializer for 'fLowHealthIModStrengthMax''   playercharacter.cpp:11980
namespace f4m_142aaab50 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fLowHealthIModStrengthMax();
extern "C" uint8_t DAT_1437961a8[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aaab50() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &DAT_1437961a8);
    etMemContextS = prev;
    atexit_f(destroy_fLowHealthIModStrengthMax);
}
}   // namespace f4m_142aaab50

// @f4 0x142aaabb0
// `anonymous namespace'::`dynamic initializer for 'fLowHealthIModStrengthMin''   playercharacter.cpp:11979
namespace f4m_142aaabc0 {
// dynamic initializer for 'fLowHealthIModStrengthMin'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_pCollection_2;                // INISettingCollection instance
extern unsigned char DAT_143796190[];                 // fLowHealthIModStrengthMin setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_InitCollection_2();                    // initialize the INI settings collection
__int64 atexit_f(__int64);          // register an atexit callback
void destroy_fLowHealthIModStrengthMin();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_fLowHealthIModStrengthMin()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection_2();

    void* collection = (void*)SettingT_pCollection_2;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_143796190);

    etMemContextS = savedGuard;

    return atexit_f((__int64)destroy_fLowHealthIModStrengthMin);
}
}   // namespace f4m_142aaabc0

// @f4 0x142aaac20
// `dynamic initializer for 'fMapMarkerUpdateTime''   playercharacter.cpp:348
namespace f4m_142aaac30 {
// src: PC_PDB_2019 0x142aaac30: fMapMarkerUpdateTime. One definition, two functions: its dynamic initializer 0x142aaac30 and its atexit
// destructor 0x142be3020.
SettingT<INISettingCollection> fMapMarkerUpdateTime("fMapMarkerUpdateTime:GamePlay", 0.05f);
}   // namespace f4m_142aaac30

// @f4 0x142aaacb0
// `dynamic initializer for 'fMaxCommandTravelShiftMult''   playercharacter.cpp:14891
namespace f4m_142aaacc0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection_2;
extern uint8_t fMaxCommandTravelShiftMult_f;

void SettingT_InitCollection_2();
void DestroyINISetting_fMaxCommandTravelShiftMult_Pathing();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxCommandTravelShiftMult()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&fMaxCommandTravelShiftMult_f);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fMaxCommandTravelShiftMult_Pathing);
}
}   // namespace f4m_142aaacc0

// @f4 0x142aaad40
// `anonymous namespace'::`dynamic initializer for 'fMaxDistanceToPathToFurnitureS''   playercharacter.cpp:502
namespace f4m_142aaad50 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMaxDistanceToPathToFurnitureS();
extern "C" uint8_t DAT_143795f18[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aaad50() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &DAT_143795f18);
    etMemContextS = prev;
    atexit_f(destroy_fMaxDistanceToPathToFurnitureS);
}
}   // namespace f4m_142aaad50

// @f4 0x142aaadb0
// `dynamic initializer for 'fPipboyEffectColorSaturationMesh''   playercharacter.cpp:15932
namespace f4m_142aaadc0 {
// src: PC_PDB_2019 0x142aaadc0: fPipboyEffectColorSaturationMesh. One definition, two functions: its dynamic initializer 0x142aaadc0 and its atexit
// destructor 0x142be30e0.
SettingT<INISettingCollection> fPipboyEffectColorSaturationMesh("fPipboyEffectColorSaturationMesh:Pipboy", 0.65f);
}   // namespace f4m_142aaadc0

// @f4 0x142aaae90
// `dynamic initializer for 'fPipboyLightShadowDepthBias''   playercharacter.cpp:623
namespace f4m_142aaaea0 {
// src: PC_PDB_2019 0x142aaaea0: fPipboyLightShadowDepthBias. One definition, two functions: its dynamic initializer 0x142aaaea0 and its atexit
// destructor 0x142be3160.
SettingT<INISettingCollection> fPipboyLightShadowDepthBias("fPipboyLightShadowDepthBias", 8.0f);
}   // namespace f4m_142aaaea0

// @f4 0x142aaaf00
// `dynamic initializer for 'fPitchSpeedRatioSC''   playercharacter.cpp:612
namespace f4m_142aaaf10 {
// src: PC_PDB_2019 0x142aaaf10: fPitchSpeedRatioSC. One definition, two functions: its dynamic initializer 0x142aaaf10 and its atexit
// destructor 0x142be31a0.
SettingT<INISettingCollection> fPitchSpeedRatioSC("fPitchSpeedRatio:Controls", 0.5625f);
}   // namespace f4m_142aaaf10

// @f4 0x142aaaf70
// `dynamic initializer for 'fPlayerAutoReloadDelaySec''   playercharacter.cpp:626
namespace f4m_142aaaf80 {
// src: PC_PDB_2019 0x142aaaf80: fPlayerAutoReloadDelaySec. One definition, two functions: its dynamic initializer 0x142aaaf80 and its atexit
// destructor 0x142be31e0.
SettingT<INISettingCollection> fPlayerAutoReloadDelaySec("fPlayerAutoReloadDelaySec:Controls", 0.66f);
}   // namespace f4m_142aaaf80

// @f4 0x142aaafe0
// `dynamic initializer for 'fPlayerCharacterDrawSheatheTimeoutG''   playercharacter.cpp:364
namespace f4m_142aaaff0 {
// src: PC_PDB_2019 0x142aaaff0: fPlayerCharacterDrawSheatheTimeoutG. One definition, two functions: its dynamic initializer 0x142aaaff0 and its atexit
// destructor 0x142be3220.
SettingT<INISettingCollection> fPlayerCharacterDrawSheatheTimeoutG("fPlayerCharacterDrawSheatheTimeout:Animation", 3.0f);
}   // namespace f4m_142aaaff0

// @f4 0x142aab050
// `dynamic initializer for 'fPlayerDisableSprintingLoadingCellDistance''   playercharacter.cpp:373
namespace f4m_142aab060 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPlayerDisableSprintingLoadingCellDistance();
extern "C" uint8_t fPlayerDisableSprintingLoadingCellDistance_f[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab060() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &fPlayerDisableSprintingLoadingCellDistance_f);
    etMemContextS = prev;
    atexit_f(destroy_fPlayerDisableSprintingLoadingCellDistance);
}
}   // namespace f4m_142aab060

// @f4 0x142aab0c0
// `anonymous namespace'::`dynamic initializer for 'fPlayerFirstAccelerationDampenTimeS''   playercharacter.cpp:494
namespace f4m_142aab0d0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPlayerFirstAccelerationDampenTimeS();
extern "C" uint8_t DAT_143795ea0[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab0d0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &DAT_143795ea0);
    etMemContextS = prev;
    atexit_f(destroy_fPlayerFirstAccelerationDampenTimeS);
}
}   // namespace f4m_142aab0d0

// @f4 0x142aab130
// `anonymous namespace'::`dynamic initializer for 'fPlayerFirstDecelerationDampenTimeS''   playercharacter.cpp:495
namespace f4m_142aab140 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPlayerFirstDecelerationDampenTimeS();
extern "C" uint8_t DAT_143795eb8[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab140() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &DAT_143795eb8);
    etMemContextS = prev;
    atexit_f(destroy_fPlayerFirstDecelerationDampenTimeS);
}
}   // namespace f4m_142aab140

// @f4 0x142aab1a0
// `anonymous namespace'::`dynamic initializer for 'fPlayerFirstPowerArmorAccelerationDampenTimeS''   playercharacter.cpp:496
namespace f4m_142aab1b0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPlayerFirstPowerArmorAccelerationDampenTimeS();
extern "C" uint8_t DAT_143795ed0[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab1b0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &DAT_143795ed0);
    etMemContextS = prev;
    atexit_f(destroy_fPlayerFirstPowerArmorAccelerationDampenTimeS);
}
}   // namespace f4m_142aab1b0

// @f4 0x142aab360
// `anonymous namespace'::`dynamic initializer for 'fPlayerGrabThrowStrengthMult''   playercharacter.cpp:9562
namespace f4m_142aab370 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection_2;
extern uint8_t DAT_143796100;

void SettingT_InitCollection_2();
void DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPlayerGrabThrowStrengthMult()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&DAT_143796100);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fPlayerGrabThrowStrengthMult_Gameplay);
}
}   // namespace f4m_142aab370

// @f4 0x142aab4b0
// `anonymous namespace'::`dynamic initializer for 'fPlayerThirdDecelerationDampenTimeS''   playercharacter.cpp:491
namespace f4m_142aab4c0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPlayerThirdDecelerationDampenTimeS();
extern "C" uint8_t DAT_143795e58[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aab4c0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &DAT_143795e58);
    etMemContextS = prev;
    atexit_f(destroy_fPlayerThirdDecelerationDampenTimeS);
}
}   // namespace f4m_142aab4c0

// @f4 0x142aab520
// `anonymous namespace'::`dynamic initializer for 'fPlayerThirdPowerArmorAccelerationDampenTimeS''   playercharacter.cpp:492
namespace f4m_142aab530 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection_2;
extern uint8_t DAT_143795e70;

void SettingT_InitCollection_2();
void DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPlayerThirdPowerArmorAccelerationDampenTimeS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&DAT_143795e70);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fPlayerThirdPowerArmorAccelerationDampenTime_Controls);
}
}   // namespace f4m_142aab530

// @f4 0x142aab590
// `anonymous namespace'::`dynamic initializer for 'fPlayerThirdPowerArmorDecelerationDampenTimeS''   playercharacter.cpp:493
namespace f4m_142aab5a0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection_2;
extern uint8_t DAT_143795e88;

void SettingT_InitCollection_2();
void DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPlayerThirdPowerArmorDecelerationDampenTimeS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&DAT_143795e88);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fPlayerThirdPowerArmorDecelerationDampenTime_Controls);
}
}   // namespace f4m_142aab5a0

// @f4 0x142aab600
// `dynamic initializer for 'fPlayerVelocityCacheTime''   playercharacter.cpp:367
namespace f4m_142aab610 {
// src: PC_PDB_2019 0x142aab610: fPlayerVelocityCacheTime. One definition, two functions: its dynamic initializer 0x142aab610 and its atexit
// destructor 0x142be35a0.
SettingT<GameSettingCollection> fPlayerVelocityCacheTime("fPlayerVelocityCacheTime", 0.05f);
}   // namespace f4m_142aab610

// @f4 0x142aab670
// `dynamic initializer for 'fPlayerVelocitySampleInterval''   playercharacter.cpp:366
namespace f4m_142aab680 {
// src: PC_PDB_2019 0x142aab680: fPlayerVelocitySampleInterval. One definition, two functions: its dynamic initializer 0x142aab680 and its atexit
// destructor 0x142be35e0.
SettingT<GameSettingCollection> fPlayerVelocitySampleInterval("fPlayerVelocitySampleInterval", 0.05f);
}   // namespace f4m_142aab680

// @f4 0x142aab750
// `dynamic initializer for 'fSecondsToBlendOut1stPersonRotationOffset''   playercharacter.cpp:621
namespace f4m_142aab760 {
// src: PC_PDB_2019 0x142aab760: fSecondsToBlendOut1stPersonRotationOffset. One definition, two functions: its dynamic initializer 0x142aab760 and its atexit
// destructor 0x142be3660.
SettingT<INISettingCollection> fSecondsToBlendOut1stPersonRotationOffset("fSecondsToBlendOut1stPersonRotationOffset", 0.6f);
}   // namespace f4m_142aab760

// @f4 0x142aab800
// `dynamic initializer for 'fSprintStopDirectionThresholdDegrees_G''   playercharacter.cpp:504
namespace f4m_142aab810 {
// src: PC_PDB_2019 0x142aab810: fSprintStopDirectionThresholdDegrees_G. One definition, two functions: its dynamic initializer 0x142aab810 and its atexit
// destructor 0x142be36a0.
SettingT<INISettingCollection> fSprintStopDirectionThresholdDegrees_G("fSprintStopDirectionThresholdDegrees:Controls", 33.0f);
}   // namespace f4m_142aab810

// @f4 0x142aab870
// `dynamic initializer for 'fSprintStopSpeedPercentageThreshold_G''   playercharacter.cpp:505
namespace f4m_142aab880 {
// src: PC_PDB_2019 0x142aab880: fSprintStopSpeedPercentageThreshold_G. One definition, two functions: its dynamic initializer 0x142aab880 and its atexit
// destructor 0x142be36e0.
SettingT<INISettingCollection> fSprintStopSpeedPercentageThreshold_G("fSprintStopSpeedPercentageThreshold:Controls", 0.5f);
}   // namespace f4m_142aab880

// @f4 0x142aab8e0
// `dynamic initializer for 'fTeleportPreloadDistance''   playercharacter.cpp:351
namespace f4m_142aab8f0 {
// src: PC_PDB_2019 0x142aab8f0: fTeleportPreloadDistance. One definition, two functions: its dynamic initializer 0x142aab8f0 and its atexit
// destructor 0x142be3720.
SettingT<INISettingCollection> fTeleportPreloadDistance("fTeleportPreloadDistance:General", 4096.0f);
}   // namespace f4m_142aab8f0

// @f4 0x142aab950
// `dynamic initializer for 'fTooCloseToBorderDistance''   playercharacter.cpp:383
namespace f4m_142aab960 {
// src: PC_PDB_2019 0x142aab960: fTooCloseToBorderDistance. One definition, two functions: its dynamic initializer 0x142aab960 and its atexit
// destructor 0x142be3760.
SettingT<INISettingCollection> fTooCloseToBorderDistance("fTooCloseToBorderDistance:General", 1024.0f);
}   // namespace f4m_142aab960
