#include "f4_common.h"


// @f4 0x142ab4d90
// `dynamic initializer for 'fDebrisDecalTimer''   explosion.cpp:132
namespace f4m_142ab4da0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fDebrisDecalTimer();
extern "C" uint8_t fDebrisDecalTimer_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ab4da0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fDebrisDecalTimer_f);
    etMemContextS = prev;
    atexit_f(destroy_fDebrisDecalTimer);
}
}   // namespace f4m_142ab4da0

// @f4 0x142ab4e40
// `anonymous namespace'::`dynamic initializer for 'fMaxLinearSpeedAfterExplosion''   explosion.cpp:1699
namespace f4m_142ab4e50 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1437b2bc0;

void SettingT_InitCollection();
void DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxLinearSpeedAfterExplosion()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1437b2bc0);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fMaxLinearSpeedAfterExplosion_Explosion);
}
}   // namespace f4m_142ab4e50
