#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b40400
// `anonymous namespace'::`dynamic initializer for 'fDefaultPreferredFactorC''   bspathingsearchparameters.cpp:24
namespace f4m_142b40410 {
// InitINISetting_fDefaultPreferredFactor_Pathfinding: start-up: registers the INI setting fDefaultPreferredFactor_Pathfinding with its collection and queues its exit handler.
// src: reasoned (its exit handler is the registry's DestroyINISetting_fDefaultPreferredFactor_Pathfinding; the registry names its siblings InitINISetting_*)

struct Setting_142b40410;

struct SettingCollection_142b40410
{
	virtual void Unk00();
	virtual void AddSetting(Setting_142b40410* a_setting);  // 08
};

extern __declspec(thread) uint32_t etMemContextS;  // per-thread memory context id
extern SettingCollection_142b40410* SettingT_pCollection;  // the setting collection
extern Setting_142b40410 DAT_1438ad440;          // the setting

void SettingT_InitCollection();
int atexit_f(void (*a_func)());  // atexit
void DestroyINISetting_fDefaultPreferredFactor_Pathfinding();

void InitINISetting_fDefaultPreferredFactor_Pathfinding()
{
	uint32_t saved = etMemContextS;
	etMemContextS = 0x63;
	SettingT_InitCollection();
	SettingT_pCollection->AddSetting(&DAT_1438ad440);
	etMemContextS = saved;
	atexit_f(DestroyINISetting_fDefaultPreferredFactor_Pathfinding);
}
}   // namespace f4m_142b40410

// @f4 0x142b40470
// `dynamic initializer for 'fDefaultTangentSmoothingFactorC''   bspathingsearchparameters.cpp:28
namespace f4m_142b40480 {
// src: PC_PDB_2019 0x142b40480: fDefaultTangentSmoothingFactorC. One definition, two functions: its dynamic initializer 0x142b40480 and its atexit
// destructor 0x142c04040.
SettingT<INISettingCollection> fDefaultTangentSmoothingFactorC("fDefaultTangentSmoothingFactor:Pathfinding", 1.0f);
}   // namespace f4m_142b40480
