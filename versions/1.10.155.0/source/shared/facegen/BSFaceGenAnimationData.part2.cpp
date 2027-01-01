#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a51bd0
// `anonymous namespace'::`dynamic initializer for 'fAllowedBlendLipMorphOutSpeedPerSecond''   bsfacegenanimationdata.cpp:402
namespace f4m_142a51be0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fAllowedBlendLipMorphOutSpeedPerSecond();
extern "C" uint8_t DAT_1437334e0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51be0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1437334e0);
    etMemContextS = prev;
    atexit_f(destroy_fAllowedBlendLipMorphOutSpeedPerSecond);
}
}   // namespace f4m_142a51be0

// @f4 0x142a51c60
// `anonymous namespace'::`dynamic initializer for 'fBlendInTimeAtStartOfLine''   bsfacegenanimationdata.cpp:106
namespace f4m_142a51c70 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBlendInTimeAtStartOfLine();
extern "C" uint8_t DAT_143733450[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51c70() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143733450);
    etMemContextS = prev;
    atexit_f(destroy_fBlendInTimeAtStartOfLine);
}
}   // namespace f4m_142a51c70

// @f4 0x142a51cd0
// `anonymous namespace'::`dynamic initializer for 'fBlendInTimeAtStartOfLineGenerated''   bsfacegenanimationdata.cpp:105
namespace f4m_142a51ce0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBlendInTimeAtStartOfLineGenerated();
extern "C" uint8_t DAT_143733438[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51ce0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143733438);
    etMemContextS = prev;
    atexit_f(destroy_fBlendInTimeAtStartOfLineGenerated);
}
}   // namespace f4m_142a51ce0

// @f4 0x142a51d40
// `anonymous namespace'::`dynamic initializer for 'fBlendInTimeAtStartOfLineGeneratedLips''   bsfacegenanimationdata.cpp:104
namespace f4m_142a51d50 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143733420;

void SettingT_InitCollection();
void DestroyGameSetting_fBlendInTimeAtStartOfLineGeneratedLips();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBlendInTimeAtStartOfLineGeneratedLips()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143733420);
	etMemContextS = saved;
	return atexit_f(DestroyGameSetting_fBlendInTimeAtStartOfLineGeneratedLips);
}
}   // namespace f4m_142a51d50

// @f4 0x142a51db0
// `anonymous namespace'::`dynamic initializer for 'fBlendOutTimeAtEndOfLine''   bsfacegenanimationdata.cpp:403
namespace f4m_142a51dc0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1437334f8;

void SettingT_InitCollection();
void DestroyGameSetting_fBlendOutTimeAtEndOfLine();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBlendOutTimeAtEndOfLine()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1437334f8);
	etMemContextS = saved;
	return atexit_f(DestroyGameSetting_fBlendOutTimeAtEndOfLine);
}
}   // namespace f4m_142a51dc0

// @f4 0x142a51e20
// `anonymous namespace'::`dynamic initializer for 'fBlinkDelayMax''   bsfacegenanimationdata.cpp:97
namespace f4m_142a51e30 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBlinkDelayMax();
extern "C" uint8_t DAT_1437333a8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51e30() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1437333a8);
    etMemContextS = prev;
    atexit_f(destroy_fBlinkDelayMax);
}
}   // namespace f4m_142a51e30

// @f4 0x142a51e90
// `anonymous namespace'::`dynamic initializer for 'fBlinkDelayMin''   bsfacegenanimationdata.cpp:96
namespace f4m_142a51ea0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBlinkDelayMin();
extern "C" uint8_t DAT_143733390[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51ea0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143733390);
    etMemContextS = prev;
    atexit_f(destroy_fBlinkDelayMin);
}
}   // namespace f4m_142a51ea0

// @f4 0x142a51f00
// `anonymous namespace'::`dynamic initializer for 'fBlinkDownTime''   bsfacegenanimationdata.cpp:94
namespace f4m_142a51f10 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBlinkDownTime();
extern "C" uint8_t DAT_143733360[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51f10() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143733360);
    etMemContextS = prev;
    atexit_f(destroy_fBlinkDownTime);
}
}   // namespace f4m_142a51f10

// @f4 0x142a51f70
// `anonymous namespace'::`dynamic initializer for 'fBlinkUpTime''   bsfacegenanimationdata.cpp:95
namespace f4m_142a51f80 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fBlinkUpTime();
extern "C" uint8_t DAT_143733378[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51f80() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143733378);
    etMemContextS = prev;
    atexit_f(destroy_fBlinkUpTime);
}
}   // namespace f4m_142a51f80

// @f4 0x142a51fe0
// `anonymous namespace'::`dynamic initializer for 'fDefaultDialogueEmotionTransitionTime''   bsfacegenanimationdata.cpp:113
namespace f4m_142a51ff0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fDefaultDialogueEmotionTransitionTime();
extern "C" uint8_t DAT_1437334c8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a51ff0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1437334c8);
    etMemContextS = prev;
    atexit_f(destroy_fDefaultDialogueEmotionTransitionTime);
}
}   // namespace f4m_142a51ff0

// @f4 0x142a52050
// `anonymous namespace'::`dynamic initializer for 'fDefaultEmotionTransitionTime''   bsfacegenanimationdata.cpp:112
namespace f4m_142a52060 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (GameSettingCollection); Add is slot 1
class GameSettingCollection
{
public:
	virtual ~GameSettingCollection();
	virtual void Add(void* setting);
};

extern GameSettingCollection* SettingT_pCollection;   // the singleton
extern unsigned char DAT_1437334b0[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void DestroyGameSetting_fDefaultEmotionTransitionTime();
int atexit_f(void (*function)());         // atexit

// src: STRING "fDefaultEmotionTransitionTime" (the key of the setting at DAT_1437334b0)
void InitGameSetting_fDefaultEmotionTransitionTime()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(DAT_1437334b0);
	}
	atexit_f(DestroyGameSetting_fDefaultEmotionTransitionTime);
}
}   // namespace f4m_142a52060

// @f4 0x142a520c0
// `dynamic initializer for 'fEyeAnimDownMaxTexCoordOffset''   bsfacegenanimationdata.cpp:74
namespace f4m_142a520d0 {
// src: PC_PDB_2019 0x142a520d0: fEyeAnimDownMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a520d0 and its atexit
// destructor 0x142bb6590.
SettingT<GameSettingCollection> fEyeAnimDownMaxTexCoordOffset("fEyeAnimDownMaxTexCoordOffset", -0.1f);
}   // namespace f4m_142a520d0

// @f4 0x142a52130
// `dynamic initializer for 'fEyeAnimLeftRightMaxTexCoordOffset''   bsfacegenanimationdata.cpp:75
namespace f4m_142a52140 {
// src: PC_PDB_2019 0x142a52140: fEyeAnimLeftRightMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52140 and its atexit
// destructor 0x142bb65d0.
SettingT<GameSettingCollection> fEyeAnimLeftRightMaxTexCoordOffset("fEyeAnimLeftRightMaxTexCoordOffset", 0.2f);
}   // namespace f4m_142a52140

// @f4 0x142a521a0
// `dynamic initializer for 'fEyeAnimUpMaxTexCoordOffset''   bsfacegenanimationdata.cpp:73
namespace f4m_142a521b0 {
// src: PC_PDB_2019 0x142a521b0: fEyeAnimUpMaxTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a521b0 and its atexit
// destructor 0x142bb6610.
SettingT<GameSettingCollection> fEyeAnimUpMaxTexCoordOffset("fEyeAnimUpMaxTexCoordOffset", 0.1f);
}   // namespace f4m_142a521b0

// @f4 0x142a52210
// `dynamic initializer for 'fEyeDownMaximumAngleDegrees''   bsfacegenanimationdata.cpp:50
namespace f4m_142a52220 {
// src: PC_PDB_2019 0x142a52220: fEyeDownMaximumAngleDegrees. One definition, two functions: its dynamic initializer 0x142a52220 and its atexit
// destructor 0x142bb6650.
SettingT<GameSettingCollection> fEyeDownMaximumAngleDegrees("fEyeDownMaximumAngleDegrees", -24.0f);
}   // namespace f4m_142a52220

// @f4 0x142a52280
// `dynamic initializer for 'fEyeDownMaximumSaccadeCoordOffset''   bsfacegenanimationdata.cpp:62
namespace f4m_142a52290 {
// src: PC_PDB_2019 0x142a52290: fEyeDownMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52290 and its atexit
// destructor 0x142bb6690.
SettingT<GameSettingCollection> fEyeDownMaximumSaccadeCoordOffset("fEyeDownMaximumSaccadeCoordOffset", -0.03f);
}   // namespace f4m_142a52290

// @f4 0x142a522f0
// `dynamic initializer for 'fEyeDownMaximumTexCoordOffset''   bsfacegenanimationdata.cpp:47
namespace f4m_142a52300 {
// src: PC_PDB_2019 0x142a52300: fEyeDownMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52300 and its atexit
// destructor 0x142bb66d0.
SettingT<GameSettingCollection> fEyeDownMaximumTexCoordOffset("fEyeDownMaximumTexCoordOffset", -0.1f);
}   // namespace f4m_142a52300

// @f4 0x142a52360
// `dynamic initializer for 'fEyeDownReleaseOnExtents''   bsfacegenanimationdata.cpp:65
namespace f4m_142a52370 {
// src: PC_PDB_2019 0x142a52370: fEyeDownReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52370 and its atexit
// destructor 0x142bb6710.
SettingT<GameSettingCollection> fEyeDownReleaseOnExtents("fEyeDownReleaseOnExtents", -0.08f);
}   // namespace f4m_142a52370

// @f4 0x142a523d0
// `dynamic initializer for 'fEyeForceBlinkMaxTime''   bsfacegenanimationdata.cpp:76
namespace f4m_142a523e0 {
// src: PC_PDB_2019 0x142a523e0: fEyeForceBlinkMaxTime. One definition, two functions: its dynamic initializer 0x142a523e0 and its atexit
// destructor 0x142bb6750.
SettingT<GameSettingCollection> fEyeForceBlinkMaxTime("fEyeForceBlinkMaxTime", 6.0f);
}   // namespace f4m_142a523e0

// @f4 0x142a52440
// `dynamic initializer for 'fEyeForceBlinkMinTexCoordOffset''   bsfacegenanimationdata.cpp:77
namespace f4m_142a52450 {
// src: PC_PDB_2019 0x142a52450: fEyeForceBlinkMinTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52450 and its atexit
// destructor 0x142bb6790.
SettingT<GameSettingCollection> fEyeForceBlinkMinTexCoordOffset("fEyeForceBlinkMinTexCoordOffset", 0.04f);
}   // namespace f4m_142a52450

// @f4 0x142a524b0
// `dynamic initializer for 'fEyeHoldTimeDuringSpeaking''   bsfacegenanimationdata.cpp:71
namespace f4m_142a524c0 {
// src: PC_PDB_2019 0x142a524c0: fEyeHoldTimeDuringSpeaking. One definition, two functions: its dynamic initializer 0x142a524c0 and its atexit
// destructor 0x142bb67d0.
SettingT<GameSettingCollection> fEyeHoldTimeDuringSpeaking("fEyeHoldTimeDuringSpeaking", 3.5f);
}   // namespace f4m_142a524c0

// @f4 0x142a52590
// `dynamic initializer for 'fEyeLeftRightMaximumSaccadeCoordOffset''   bsfacegenanimationdata.cpp:63
namespace f4m_142a525a0 {
// src: PC_PDB_2019 0x142a525a0: fEyeLeftRightMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a525a0 and its atexit
// destructor 0x142bb6850.
SettingT<GameSettingCollection> fEyeLeftRightMaximumSaccadeCoordOffset("fEyeLeftRightMaximumSaccadeCoordOffset", 0.07f);
}   // namespace f4m_142a525a0

// @f4 0x142a52600
// `dynamic initializer for 'fEyeLeftRightMaximumTexCoordOffset''   bsfacegenanimationdata.cpp:48
namespace f4m_142a52610 {
// src: PC_PDB_2019 0x142a52610: fEyeLeftRightMaximumTexCoordOffset. One definition, two functions: its dynamic initializer 0x142a52610 and its atexit
// destructor 0x142bb6890.
SettingT<GameSettingCollection> fEyeLeftRightMaximumTexCoordOffset("fEyeLeftRightMaximumTexCoordOffset", 0.2f);
}   // namespace f4m_142a52610

// @f4 0x142a52670
// `dynamic initializer for 'fEyeLeftRightReleaseOnExtents''   bsfacegenanimationdata.cpp:66
namespace f4m_142a52680 {
// src: PC_PDB_2019 0x142a52680: fEyeLeftRightReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52680 and its atexit
// destructor 0x142bb68d0.
SettingT<GameSettingCollection> fEyeLeftRightReleaseOnExtents("fEyeLeftRightReleaseOnExtents", 0.16f);
}   // namespace f4m_142a52680

// @f4 0x142a526e0
// `dynamic initializer for 'fEyeMaxTimeOnSaccadeBeforeTransition''   bsfacegenanimationdata.cpp:60
namespace f4m_142a526f0 {
// src: PC_PDB_2019 0x142a526f0: fEyeMaxTimeOnSaccadeBeforeTransition. One definition, two functions: its dynamic initializer 0x142a526f0 and its atexit
// destructor 0x142bb6910.
SettingT<GameSettingCollection> fEyeMaxTimeOnSaccadeBeforeTransition("fEyeMaxTimeOnSaccadeBeforeTransition", 0.9f);
}   // namespace f4m_142a526f0

// @f4 0x142a52830
// `dynamic initializer for 'fEyeMinTimeOnTargetBeforeSaccade''   bsfacegenanimationdata.cpp:57
namespace f4m_142a52840 {
// src: PC_PDB_2019 0x142a52840: fEyeMinTimeOnTargetBeforeSaccade. One definition, two functions: its dynamic initializer 0x142a52840 and its atexit
// destructor 0x142bb69d0.
SettingT<GameSettingCollection> fEyeMinTimeOnTargetBeforeSaccade("fEyeMinTimeOnTargetBeforeSaccade", 1.2f);
}   // namespace f4m_142a52840

// @f4 0x142a52910
// `dynamic initializer for 'fEyeProjectionMult''   bsfacegenanimationdata.cpp:53
namespace f4m_142a52920 {
// src: PC_PDB_2019 0x142a52920: fEyeProjectionMult. One definition, two functions: its dynamic initializer 0x142a52920 and its atexit
// destructor 0x142bb6a50.
SettingT<GameSettingCollection> fEyeProjectionMult("fEyeProjectionMult", 0.25f);
}   // namespace f4m_142a52920

// @f4 0x142a52980
// `dynamic initializer for 'fEyeTrackTimeToDiscomfort''   bsfacegenanimationdata.cpp:67
namespace f4m_142a52990 {
// src: PC_PDB_2019 0x142a52990: fEyeTrackTimeToDiscomfort. One definition, two functions: its dynamic initializer 0x142a52990 and its atexit
// destructor 0x142bb6a90.
SettingT<GameSettingCollection> fEyeTrackTimeToDiscomfort("fEyeTrackTimeToDiscomfort", 0.25f);
}   // namespace f4m_142a52990

// @f4 0x142a529f0
// `dynamic initializer for 'fEyeTrackTimeToRestAfterDiscomfort''   bsfacegenanimationdata.cpp:68
namespace f4m_142a52a00 {
// src: PC_PDB_2019 0x142a52a00: fEyeTrackTimeToRestAfterDiscomfort. One definition, two functions: its dynamic initializer 0x142a52a00 and its atexit
// destructor 0x142bb6ad0.
SettingT<GameSettingCollection> fEyeTrackTimeToRestAfterDiscomfort("fEyeTrackTimeToRestAfterDiscomfort", 0.5f);
}   // namespace f4m_142a52a00

// @f4 0x142a52b40
// `dynamic initializer for 'fEyeUpMaximumSaccadeCoordOffset''   bsfacegenanimationdata.cpp:61
namespace f4m_142a52b50 {
// src: PC_PDB_2019 0x142a52b50: fEyeUpMaximumSaccadeCoordOffset. One definition, two functions: its dynamic initializer 0x142a52b50 and its atexit
// destructor 0x142bb6b90.
SettingT<GameSettingCollection> fEyeUpMaximumSaccadeCoordOffset("fEyeUpMaximumSaccadeCoordOffset", 0.0f);
}   // namespace f4m_142a52b50

// @f4 0x142a52c20
// `dynamic initializer for 'fEyeUpReleaseOnExtents''   bsfacegenanimationdata.cpp:64
namespace f4m_142a52c30 {
// src: PC_PDB_2019 0x142a52c30: fEyeUpReleaseOnExtents. One definition, two functions: its dynamic initializer 0x142a52c30 and its atexit
// destructor 0x142bb6c10.
SettingT<GameSettingCollection> fEyeUpReleaseOnExtents("fEyeUpReleaseOnExtents", 0.07f);
}   // namespace f4m_142a52c30

// @f4 0x142a52c90
// `anonymous namespace'::`dynamic initializer for 'fFGBlinkClosedValue''   bsfacegenanimationdata.cpp:100
namespace f4m_142a52ca0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fFGBlinkClosedValue();
extern "C" uint8_t DAT_1437333d8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52ca0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1437333d8);
    etMemContextS = prev;
    atexit_f(destroy_fFGBlinkClosedValue);
}
}   // namespace f4m_142a52ca0

// @f4 0x142a52d00
// `anonymous namespace'::`dynamic initializer for 'fLidsFollowingEyesScale''   bsfacegenanimationdata.cpp:98
namespace f4m_142a52d10 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fLidsFollowingEyesScale();
extern "C" uint8_t DAT_1437333c0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52d10() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1437333c0);
    etMemContextS = prev;
    atexit_f(destroy_fLidsFollowingEyesScale);
}
}   // namespace f4m_142a52d10

// @f4 0x142a52db0
// `dynamic initializer for 'fMaxEyeSaccadePerSecondTexCoords''   bsfacegenanimationdata.cpp:56
namespace f4m_142a52dc0 {
// src: PC_PDB_2019 0x142a52dc0: fMaxEyeSaccadePerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52dc0 and its atexit
// destructor 0x142bb6cd0.
SettingT<GameSettingCollection> fMaxEyeSaccadePerSecondTexCoords("fMaxEyeSaccadePerSecondTexCoords", 1.6f);
}   // namespace f4m_142a52dc0

// @f4 0x142a52e20
// `dynamic initializer for 'fMaxLeftRightEyeMovementPerSecondTexCoords''   bsfacegenanimationdata.cpp:54
namespace f4m_142a52e30 {
// src: PC_PDB_2019 0x142a52e30: fMaxLeftRightEyeMovementPerSecondTexCoords. One definition, two functions: its dynamic initializer 0x142a52e30 and its atexit
// destructor 0x142bb6d10.
SettingT<GameSettingCollection> fMaxLeftRightEyeMovementPerSecondTexCoords("fMaxLeftRightEyeMovementPerSecondTexCoords", 2.0f);
}   // namespace f4m_142a52e30

// @f4 0x142a52e90
// `dynamic initializer for 'fMaxUpDownEyeMovementPerSecondTexCoords''   bsfacegenanimationdata.cpp:55
namespace f4m_142a52ea0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMaxUpDownEyeMovementPerSecondTexCoords();
extern "C" uint8_t fMaxUpDownEyeMovementPerSecondTexCoords_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52ea0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fMaxUpDownEyeMovementPerSecondTexCoords_f);
    etMemContextS = prev;
    atexit_f(destroy_fMaxUpDownEyeMovementPerSecondTexCoords);
}
}   // namespace f4m_142a52ea0

// @f4 0x142a52f40
// `anonymous namespace'::`dynamic initializer for 'fSpeechDelay''   bsfacegenanimationdata.cpp:93
namespace f4m_142a52f50 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSpeechDelay();
extern "C" uint8_t DAT_143733348[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52f50() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143733348);
    etMemContextS = prev;
    atexit_f(destroy_fSpeechDelay);
}
}   // namespace f4m_142a52f50

// @f4 0x142a52fb0
// `dynamic initializer for 'fTimeBetweenHeadtrackSelectAndEyeMove''   bsfacegenanimationdata.cpp:70
namespace f4m_142a52fc0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fTimeBetweenHeadtrackSelectAndEyeMove();
extern "C" uint8_t fTimeBetweenHeadtrackSelectAndEyeMove_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a52fc0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fTimeBetweenHeadtrackSelectAndEyeMove_f);
    etMemContextS = prev;
    atexit_f(destroy_fTimeBetweenHeadtrackSelectAndEyeMove);
}
}   // namespace f4m_142a52fc0

// @f4 0x142a53020
// `anonymous namespace'::`dynamic initializer for 'fVATSEmotionTransitionTime''   bsfacegenanimationdata.cpp:111
namespace f4m_142a53030 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fVATSEmotionTransitionTime();
extern "C" uint8_t DAT_143733498[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a53030() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143733498);
    etMemContextS = prev;
    atexit_f(destroy_fVATSEmotionTransitionTime);
}
}   // namespace f4m_142a53030
