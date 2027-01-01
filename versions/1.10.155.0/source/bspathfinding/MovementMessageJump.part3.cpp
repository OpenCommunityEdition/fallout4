#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3c7e0
// `anonymous namespace'::`dynamic initializer for 'fDropDownLedgeMaxXYJumpDistance''   movementmessagejump.cpp:30
namespace f4m_142b3c7f0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a8d98;

void SettingT_InitCollection();
void DestroyINISetting_fDropDownLedgeMaxXYJumpDistance_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDropDownLedgeMaxXYJumpDistance()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a8d98);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fDropDownLedgeMaxXYJumpDistance_Pathfinding);
}
}   // namespace f4m_142b3c7f0
