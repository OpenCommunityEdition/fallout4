#include "f4_common.h"


// @f4 0x142a6d830
// `anonymous namespace'::`dynamic initializer for 'fPipboyRadioMaxFrequency''   bgsaudio.cpp:291
namespace f4m_142a6d840 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPipboyRadioMaxFrequency();
extern "C" uint8_t DAT_14374c6f8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a6d840() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14374c6f8);
    etMemContextS = prev;
    atexit_f(destroy_fPipboyRadioMaxFrequency);
}
}   // namespace f4m_142a6d840

// @f4 0x142a6d8a0
// `anonymous namespace'::`dynamic initializer for 'fPipboyRadioMinFrequency''   bgsaudio.cpp:290
namespace f4m_142a6d8b0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fPipboyRadioMinFrequency();
extern "C" uint8_t DAT_14374c6e0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a6d8b0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14374c6e0);
    etMemContextS = prev;
    atexit_f(destroy_fPipboyRadioMinFrequency);
}
}   // namespace f4m_142a6d8b0

// @f4 0x142a6d910
// `anonymous namespace'::`dynamic initializer for 'fRadioStationFuzzyRange''   bgsaudio.cpp:288
namespace f4m_142a6d920 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fRadioStationFuzzyRange();
extern "C" uint8_t DAT_14374c6b0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142a6d920() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14374c6b0);
    etMemContextS = prev;
    atexit_f(destroy_fRadioStationFuzzyRange);
}
}   // namespace f4m_142a6d920

// @f4 0x142a6d980
// `anonymous namespace'::`dynamic initializer for 'fSidechainAttackSecs''   bgsaudio.cpp:265
namespace f4m_142a6d990 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection_2;
extern uint8_t DAT_14374c638;

void SettingT_InitCollection_2();
void SettingDestructor_fSidechainAttackSecs_Audio();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fSidechainAttackSecs()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&DAT_14374c638);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fSidechainAttackSecs_Audio);
}
}   // namespace f4m_142a6d990

// @f4 0x142a6d9f0
// `anonymous namespace'::`dynamic initializer for 'fSidechainReleaseSecs''   bgsaudio.cpp:266
namespace f4m_142a6da00 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection_2;
extern uint8_t DAT_14374c650;

void SettingT_InitCollection_2();
void SettingDestructor_fSidechainReleaseSecs_Audio();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fSidechainReleaseSecs()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&DAT_14374c650);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fSidechainReleaseSecs_Audio);
}
}   // namespace f4m_142a6da00

// @f4 0x142a6da60
// `anonymous namespace'::`dynamic initializer for 'fSidechainThresholdMaxDB''   bgsaudio.cpp:268
namespace f4m_142a6da70 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection_2;
extern uint8_t DAT_14374c680;

void SettingT_InitCollection_2();
void SettingDestructor_fSidechainThresholdMaxDB_Audio();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fSidechainThresholdMaxDB()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&DAT_14374c680);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fSidechainThresholdMaxDB_Audio);
}
}   // namespace f4m_142a6da70

// @f4 0x142a6dad0
// `anonymous namespace'::`dynamic initializer for 'fSidechainThresholdMinDB''   bgsaudio.cpp:267
namespace f4m_142a6dae0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSidechainThresholdMinDB();
extern "C" uint8_t DAT_14374c668[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a6dae0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &DAT_14374c668);
    etMemContextS = prev;
    atexit_f(destroy_fSidechainThresholdMinDB);
}
}   // namespace f4m_142a6dae0
