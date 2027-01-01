#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8b580
// `dynamic initializer for 'fHUDOpacity''   startmenu_settings.cpp:57
namespace f4m_142a8b590 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t fHUDOpacity_f;

void SettingT_InitCollection();
void SettingDestructor_fHUDOpacity();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fHUDOpacity()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&fHUDOpacity_f);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fHUDOpacity);
}
}   // namespace f4m_142a8b590
