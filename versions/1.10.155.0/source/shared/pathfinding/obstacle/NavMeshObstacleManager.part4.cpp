#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a64f30
// `anonymous namespace'::`dynamic initializer for 'fObstacleManagerMinHeightS''   navmeshobstaclemanager.cpp:116
namespace f4m_142a64f40 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1437442f0;

void SettingT_InitCollection();
void DestroyINISetting_fObstacleManagerMinHeight_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fObstacleManagerMinHeightS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1437442f0);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fObstacleManagerMinHeight_Pathfinding);
}
}   // namespace f4m_142a64f40

// @f4 0x142a64fa0
// `anonymous namespace'::`dynamic initializer for 'fObstacleManagerMinWidthS''   navmeshobstaclemanager.cpp:117
namespace f4m_142a64fb0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fObstacleManagerMinWidthS();
extern "C" uint8_t DAT_143744308[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a64fb0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143744308);
    etMemContextS = prev;
    atexit_f(destroy_fObstacleManagerMinWidthS);
}
}   // namespace f4m_142a64fb0

// @f4 0x142a65010
// `dynamic initializer for 'fObstacleUpdateDeltaWhenMoving''   navmeshobstaclemanager.cpp:101
namespace f4m_142a65020 {
// src: PC_PDB_2019 0x142a65020: fObstacleUpdateDeltaWhenMoving. One definition, two functions: its dynamic initializer 0x142a65020 and its atexit
// destructor 0x142bbde30.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenMoving("fObstacleUpdateDeltaWhenMoving:Pathfinding", 1.0f);
}   // namespace f4m_142a65020

// @f4 0x142a65080
// `dynamic initializer for 'fObstacleUpdateDeltaWhenUnknown''   navmeshobstaclemanager.cpp:102
namespace f4m_142a65090 {
// src: PC_PDB_2019 0x142a65090: fObstacleUpdateDeltaWhenUnknown. One definition, two functions: its dynamic initializer 0x142a65090 and its atexit
// destructor 0x142bbde70.
SettingT<INISettingCollection> fObstacleUpdateDeltaWhenUnknown("fObstacleUpdateDeltaWhenUnknown:Pathfinding", 5.0f);
}   // namespace f4m_142a65090
