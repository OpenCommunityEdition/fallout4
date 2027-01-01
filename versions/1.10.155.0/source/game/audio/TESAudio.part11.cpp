#include "f4_common.h"


// @f4 0x142a99be0
// `anonymous namespace'::`dynamic initializer for 'fASFadeOutTime''   tesaudio.cpp:80
namespace f4m_142a99bf0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143787d50;

void SettingT_InitCollection();
void SettingDestructor_fASFadeOutTime_Audio();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fASFadeOutTime()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143787d50);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fASFadeOutTime_Audio);
}
}   // namespace f4m_142a99bf0

// @f4 0x142a99c50
// `anonymous namespace'::`dynamic initializer for 'fASWeatherFadeInSecs''   tesaudio.cpp:82
namespace f4m_142a99c60 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fASWeatherFadeInSecs();
extern "C" uint8_t DAT_143787d80[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99c60() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143787d80);
    etMemContextS = prev;
    atexit_f(destroy_fASWeatherFadeInSecs);
}
}   // namespace f4m_142a99c60

// @f4 0x142a99cc0
// `anonymous namespace'::`dynamic initializer for 'fASWeatherFadeOutSecs''   tesaudio.cpp:81
namespace f4m_142a99cd0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fASWeatherFadeOutSecs();
extern "C" uint8_t DAT_143787d68[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99cd0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143787d68);
    etMemContextS = prev;
    atexit_f(destroy_fASWeatherFadeOutSecs);
}
}   // namespace f4m_142a99cd0

// @f4 0x142a99d30
// TESAudio::`dynamic initializer for 'fAudioMasterVolume''   tesaudio.cpp:926
namespace f4m_142a99d40 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection_2;
extern uint8_t TESAudio_fAudioMasterVolume;

void SettingT_InitCollection_2();
void SettingDestructor_fAudioMasterVolume_AudioMenu();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int TESAudio_init_fAudioMasterVolume()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&TESAudio_fAudioMasterVolume);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fAudioMasterVolume_AudioMenu);
}
}   // namespace f4m_142a99d40

// @f4 0x142a99dc0
// TESAudio::VoiceCategoryMgmt::`dynamic initializer for 'fDialogueDuckingCooldownSecs''   tesaudio.cpp:2172
namespace f4m_142a99dd0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs;

void SettingT_InitCollection();
void SettingDestructor_fDialogueDuckingCooldownSecs_Audio();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int TESAudio_VoiceCategoryMgmt_init_fDialogueDuckingCooldownSecs()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&TESAudio_VoiceCategoryMgmt_fDialogueDuckingCooldownSecs);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fDialogueDuckingCooldownSecs_Audio);
}
}   // namespace f4m_142a99dd0

// @f4 0x142a99e30
// TESAudio::VoiceCategoryMgmt::`dynamic initializer for 'fInterestingDuckingCooldownSecs''   tesaudio.cpp:2173
namespace f4m_142a99e40 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl TESAudio_VoiceCategoryMgmt_destroy_fInterestingDuckingCooldownSecs();
extern "C" uint8_t TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99e40() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &TESAudio_VoiceCategoryMgmt_fInterestingDuckingCooldownSecs);
    etMemContextS = prev;
    atexit_f(TESAudio_VoiceCategoryMgmt_destroy_fInterestingDuckingCooldownSecs);
}
}   // namespace f4m_142a99e40

// @f4 0x142a99ea0
// TESAudio::VoiceCategoryMgmt::`dynamic initializer for 'fInterestingHighlightRadius''   tesaudio.cpp:2169
namespace f4m_142a99eb0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl TESAudio_VoiceCategoryMgmt_destroy_fInterestingHighlightRadius();
extern "C" uint8_t TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99eb0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &TESAudio_VoiceCategoryMgmt_fInterestingHighlightRadius);
    etMemContextS = prev;
    atexit_f(TESAudio_VoiceCategoryMgmt_destroy_fInterestingHighlightRadius);
}
}   // namespace f4m_142a99eb0

// @f4 0x142a99f30
// `anonymous namespace'::`dynamic initializer for 'fMenuModeFadeInTime''   tesaudio.cpp:98
namespace f4m_142a99f40 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMenuModeFadeInTime();
extern "C" uint8_t DAT_143787e10[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99f40() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143787e10);
    etMemContextS = prev;
    atexit_f(destroy_fMenuModeFadeInTime);
}
}   // namespace f4m_142a99f40

// @f4 0x142a99fa0
// `anonymous namespace'::`dynamic initializer for 'fMenuModeFadeOutTime''   tesaudio.cpp:97
namespace f4m_142a99fb0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMenuModeFadeOutTime();
extern "C" uint8_t DAT_143787df8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a99fb0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143787df8);
    etMemContextS = prev;
    atexit_f(destroy_fMenuModeFadeOutTime);
}
}   // namespace f4m_142a99fb0

// @f4 0x142a9a010
// TESAudio::VoiceCategoryMgmt::`dynamic initializer for 'fNearbyDuckingCooldownSecs''   tesaudio.cpp:2174
namespace f4m_142a9a020 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl TESAudio_VoiceCategoryMgmt_destroy_fNearbyDuckingCooldownSecs();
extern "C" uint8_t TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9a020() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &TESAudio_VoiceCategoryMgmt_fNearbyDuckingCooldownSecs);
    etMemContextS = prev;
    atexit_f(TESAudio_VoiceCategoryMgmt_destroy_fNearbyDuckingCooldownSecs);
}
}   // namespace f4m_142a9a020

// @f4 0x142a9a080
// TESAudio::VoiceCategoryMgmt::`dynamic initializer for 'fNearbyHighlightRadius''   tesaudio.cpp:2170
namespace f4m_142a9a090 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl TESAudio_VoiceCategoryMgmt_destroy_fNearbyHighlightRadius();
extern "C" uint8_t TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9a090() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &TESAudio_VoiceCategoryMgmt_fNearbyHighlightRadius);
    etMemContextS = prev;
    atexit_f(TESAudio_VoiceCategoryMgmt_destroy_fNearbyHighlightRadius);
}
}   // namespace f4m_142a9a090

// @f4 0x142a9a0f0
// TESAudio::DuckingMgmt::`dynamic initializer for 'fNonDialogVoiceDuckingFadeIn''   tesaudio.cpp:2364
namespace f4m_142a9a100 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl TESAudio_DuckingMgmt_destroy_fNonDialogVoiceDuckingFadeIn();
extern "C" uint8_t TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9a100() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeIn);
    etMemContextS = prev;
    atexit_f(TESAudio_DuckingMgmt_destroy_fNonDialogVoiceDuckingFadeIn);
}
}   // namespace f4m_142a9a100

// @f4 0x142a9a160
// TESAudio::DuckingMgmt::`dynamic initializer for 'fNonDialogVoiceDuckingFadeOut''   tesaudio.cpp:2363
namespace f4m_142a9a170 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl TESAudio_DuckingMgmt_destroy_fNonDialogVoiceDuckingFadeOut();
extern "C" uint8_t TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9a170() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &TESAudio_DuckingMgmt_fNonDialogVoiceDuckingFadeOut);
    etMemContextS = prev;
    atexit_f(TESAudio_DuckingMgmt_destroy_fNonDialogVoiceDuckingFadeOut);
}
}   // namespace f4m_142a9a170

// @f4 0x142a9a2b0
// `anonymous namespace'::`dynamic initializer for 'fRegionSoundPlacementBase''   tesaudio.cpp:73
namespace f4m_142a9a2c0 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_pCollection;   // the singleton
extern unsigned char DAT_143787cd8[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void SettingDestructor_fRegionRandomSoundPlacementBase_Audio();
int atexit_f(void (*function)());         // atexit

// src: STRING "fRegionRandomSoundPlacementBase:Audio" (the key of the setting at DAT_143787cd8)
void InitINISetting_fRegionRandomSoundPlacementBase_Audio()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(DAT_143787cd8);
	}
	atexit_f(SettingDestructor_fRegionRandomSoundPlacementBase_Audio);
}
}   // namespace f4m_142a9a2c0

// @f4 0x142a9a320
// `anonymous namespace'::`dynamic initializer for 'fRegionSoundPlacementRandomOffset''   tesaudio.cpp:74
namespace f4m_142a9a330 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_pCollection;   // the singleton
extern unsigned char DAT_143787cf0[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void SettingDestructor_fRegionSoundPlacementRandomOffset_Audio();
int atexit_f(void (*function)());         // atexit

// src: STRING "fRegionSoundPlacementRandomOffset:Audio" (the key of the setting at DAT_143787cf0)
void InitINISetting_fRegionSoundPlacementRandomOffset_Audio()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(DAT_143787cf0);
	}
	atexit_f(SettingDestructor_fRegionSoundPlacementRandomOffset_Audio);
}
}   // namespace f4m_142a9a330

// @f4 0x142a9a390
// `anonymous namespace'::`dynamic initializer for 'fRegionSoundPlacementZOffset''   tesaudio.cpp:75
namespace f4m_142a9a3a0 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_pCollection;   // the singleton
extern unsigned char DAT_143787d08[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void SettingDestructor_fRegionSoundPlacementZOffset_Audio();
int atexit_f(void (*function)());         // atexit

// src: STRING "fRegionSoundPlacementZOffset:Audio" (the key of the setting at DAT_143787d08)
void InitINISetting_fRegionSoundPlacementZOffset_Audio()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(DAT_143787d08);
	}
	atexit_f(SettingDestructor_fRegionSoundPlacementZOffset_Audio);
}
}   // namespace f4m_142a9a3a0

// @f4 0x142a9a420
// `anonymous namespace'::`dynamic initializer for 'fReverbTransitionTime''   tesaudio.cpp:94
namespace f4m_142a9a430 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_pCollection;   // the singleton
extern unsigned char DAT_143787de0[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void SettingDestructor_fReverbTransitionTime_Audio();
int atexit_f(void (*function)());         // atexit

// src: STRING "fReverbTransitionTime:Audio" (the key of the setting at DAT_143787de0)
void InitINISetting_fReverbTransitionTime_Audio()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(DAT_143787de0);
	}
	atexit_f(SettingDestructor_fReverbTransitionTime_Audio);
}
}   // namespace f4m_142a9a430

// @f4 0x142a9a4d0
// TESAudio::`anonymous namespace'::`dynamic initializer for 'fSnapshotTransitionSecsDefault''   tesaudio.cpp:1815
namespace f4m_142a9a4e0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143787fe0;

void SettingT_InitCollection();
void SettingDestructor_fSnapshotTransitionSecsDefault_Audio();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int TESAudio_init_fSnapshotTransitionSecsDefault()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143787fe0);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fSnapshotTransitionSecsDefault_Audio);
}
}   // namespace f4m_142a9a4e0
