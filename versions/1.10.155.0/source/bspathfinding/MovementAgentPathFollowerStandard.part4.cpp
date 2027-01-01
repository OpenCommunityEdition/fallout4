#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3b010
// `anonymous namespace'::`dynamic initializer for 'fAvoidanceDistanceRadiusMultS''   movementagentpathfollowerstandard.cpp:72
namespace f4m_142b3b020 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a60d0;

void SettingT_InitCollection();
void DestroyINISetting_fAvoidanceDistanceRadiusMult_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAvoidanceDistanceRadiusMultS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a60d0);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fAvoidanceDistanceRadiusMult_Pathfinding);
}
}   // namespace f4m_142b3b020

// @f4 0x142b3b110
// `anonymous namespace'::`dynamic initializer for 'fPathEndIdlePickLocationDistanceMultS''   movementagentpathfollowerstandard.cpp:73
namespace f4m_142b3b120 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a60e8;

void SettingT_InitCollection();
void DestroyINISetting_fPathEndIdlePickLocationDistanceMult_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fPathEndIdlePickLocationDistanceMultS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a60e8);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fPathEndIdlePickLocationDistanceMult_Pathfinding);
}
}   // namespace f4m_142b3b120

// @f4 0x142b3b2a0
// `dynamic initializer for 'fTeleportNodeAngleToleranceSC''   movementagentpathfollowerstandard.cpp:66
namespace f4m_142b3b2b0 {
// src: PC_PDB_2019 0x142b3b2b0: fTeleportNodeAngleToleranceSC. One definition, two functions: its dynamic initializer 0x142b3b2b0 and its atexit
// destructor 0x142c02a10.
SettingT<INISettingCollection> fTeleportNodeAngleToleranceSC("fTeleportNodeAngleTolerance:Pathfinding", 5.0f);
}   // namespace f4m_142b3b2b0
