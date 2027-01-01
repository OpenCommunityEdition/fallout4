#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3e9b0
// `anonymous namespace'::`dynamic initializer for 'fNavmeshBoundsActorRadiusMultiplierSC''   movementplanneragentnavmeshbounds.cpp:44
namespace f4m_142b3e9c0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438ab420;

void SettingT_InitCollection();
void DestroyINISetting_fNavmeshBoundsActorRadiusMultiplier_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fNavmeshBoundsActorRadiusMultiplierSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438ab420);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fNavmeshBoundsActorRadiusMultiplier_Pathfinding);
}
}   // namespace f4m_142b3e9c0

// @f4 0x142b3ea20
// `dynamic initializer for 'fNavmeshBoundsMinTimeOfImpactSC''   movementplanneragentnavmeshbounds.cpp:37
namespace f4m_142b3ea30 {
// src: PC_PDB_2019 0x142b3ea30: fNavmeshBoundsMinTimeOfImpactSC. One definition, two functions: its dynamic initializer 0x142b3ea30 and its atexit
// destructor 0x142c03ab0.
SettingT<INISettingCollection> fNavmeshBoundsMinTimeOfImpactSC("fNavmeshBoundsMinTimeOfImpact:Pathfinding", 0.0333f);
}   // namespace f4m_142b3ea30
