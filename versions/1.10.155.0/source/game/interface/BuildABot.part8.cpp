#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a75a50
// BuildABot::`dynamic initializer for 'fBuildABotMouseRotationScalar''   buildabot.cpp:1442
namespace f4m_142a75a60 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t BuildABot_fBuildABotMouseRotationScalar;

void SettingT_InitCollection();
void DestroyINISetting_fBuildABotMouseRotationScalar_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int BuildABot_init_fBuildABotMouseRotationScalar()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&BuildABot_fBuildABotMouseRotationScalar);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBuildABotMouseRotationScalar_Interface);
}
}   // namespace f4m_142a75a60
