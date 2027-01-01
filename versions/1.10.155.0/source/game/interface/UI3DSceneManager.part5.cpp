#include "f4_common.h"


// @f4 0x142acf870
// `dynamic initializer for 'UI3DSceneManager::fBookLightDiffuseColorB''   ui3dscenemanager.cpp:38
namespace f4m_142acf880 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t UI3DSceneManager_fBookLightDiffuseColorB;

void SettingT_InitCollection();
void DestroyINISetting_fBookLightDiffuseColorB_Interface();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fBookLightDiffuseColorB()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&UI3DSceneManager_fBookLightDiffuseColorB);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fBookLightDiffuseColorB_Interface);
}
}   // namespace f4m_142acf880
