#include "f4_common.h"


// @f4 0x142a9bde0
// `anonymous namespace'::`dynamic initializer for 'fRadioMinSignalLevel''   radiomanager.cpp:342
namespace f4m_142a9bdf0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143789588;

void SettingT_InitCollection();
void SettingDestructor_fRadioMinSignalLevel_General();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fRadioMinSignalLevel()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143789588);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fRadioMinSignalLevel_General);
}
}   // namespace f4m_142a9bdf0

// @f4 0x142a9be50
// `anonymous namespace'::`dynamic initializer for 'fRadioPathSearchFailTimeMult''   radiomanager.cpp:344
namespace f4m_142a9be60 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fRadioPathSearchFailTimeMult();
extern "C" uint8_t DAT_1437895b8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9be60() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1437895b8);
    etMemContextS = prev;
    atexit_f(destroy_fRadioPathSearchFailTimeMult);
}
}   // namespace f4m_142a9be60

// @f4 0x142a9bec0
// `anonymous namespace'::`dynamic initializer for 'fRadioPathSearchInterval''   radiomanager.cpp:339
namespace f4m_142a9bed0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143789540;

void SettingT_InitCollection();
void SettingDestructor_fRadioPathSearchInterval_General();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fRadioPathSearchInterval()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143789540);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fRadioPathSearchInterval_General);
}
}   // namespace f4m_142a9bed0

// @f4 0x142a9bf30
// `anonymous namespace'::`dynamic initializer for 'fRadioRadiusCheckInterval''   radiomanager.cpp:340
namespace f4m_142a9bf40 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fRadioRadiusCheckInterval();
extern "C" uint8_t DAT_143789558[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9bf40() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143789558);
    etMemContextS = prev;
    atexit_f(destroy_fRadioRadiusCheckInterval);
}
}   // namespace f4m_142a9bf40

// @f4 0x142a9bfa0
// `anonymous namespace'::`dynamic initializer for 'fRadioStaleLocInterval''   radiomanager.cpp:341
namespace f4m_142a9bfb0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fRadioStaleLocInterval();
extern "C" uint8_t DAT_143789570[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9bfb0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143789570);
    etMemContextS = prev;
    atexit_f(destroy_fRadioStaleLocInterval);
}
}   // namespace f4m_142a9bfb0
