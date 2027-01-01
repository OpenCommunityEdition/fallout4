#include "f4_common.h"


// @f4 0x142ae03a0
// `anonymous namespace'::`dynamic initializer for 'fAnimInterpFarDistS''   bshkbanimationgraph.cpp:159
namespace f4m_142ae03b0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14382b528;

void SettingT_InitCollection();
void DestroyINISetting_fAnimInterpFarDist_Animation();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAnimInterpFarDistS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14382b528);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fAnimInterpFarDist_Animation);
}
}   // namespace f4m_142ae03b0

// @f4 0x142ae0410
// `anonymous namespace'::`dynamic initializer for 'fAnimInterpMaxTimeS''   bshkbanimationgraph.cpp:151
namespace f4m_142ae0420 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fAnimInterpMaxTimeS();
extern "C" uint8_t DAT_14382b4f8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ae0420() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14382b4f8);
    etMemContextS = prev;
    atexit_f(destroy_fAnimInterpMaxTimeS);
}
}   // namespace f4m_142ae0420

// @f4 0x142ae0480
// `anonymous namespace'::`dynamic initializer for 'fAnimInterpMinTimeS''   bshkbanimationgraph.cpp:147
namespace f4m_142ae0490 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fAnimInterpMinTimeS();
extern "C" uint8_t DAT_14382b4e0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ae0490() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14382b4e0);
    etMemContextS = prev;
    atexit_f(destroy_fAnimInterpMinTimeS);
}
}   // namespace f4m_142ae0490

// @f4 0x142ae04f0
// `anonymous namespace'::`dynamic initializer for 'fAnimInterpNearDistS''   bshkbanimationgraph.cpp:158
namespace f4m_142ae0500 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fAnimInterpNearDistS();
extern "C" uint8_t DAT_14382b510[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ae0500() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14382b510);
    etMemContextS = prev;
    atexit_f(destroy_fAnimInterpNearDistS);
}
}   // namespace f4m_142ae0500

// @f4 0x142ae0560
// `anonymous namespace'::`dynamic initializer for 'fAnimInterpSlopS''   bshkbanimationgraph.cpp:164
namespace f4m_142ae0570 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14382b540;

void SettingT_InitCollection();
void DestroyINISetting_fAnimInterpSlop_Animation();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAnimInterpSlopS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14382b540);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fAnimInterpSlop_Animation);
}
}   // namespace f4m_142ae0570

// @f4 0x142ae05f0
// `anonymous namespace'::`dynamic initializer for 'fBoneLODDistanceScaleS''   bshkbanimationgraph.cpp:141
namespace f4m_142ae0600 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14382b4c8;

void SettingT_InitCollection();
void destroy_fBoneLODDistanceScaleS();
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBoneLODDistanceScaleS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14382b4c8);
	etMemContextS = saved;
	return atexit_f(destroy_fBoneLODDistanceScaleS);
}
}   // namespace f4m_142ae0600
