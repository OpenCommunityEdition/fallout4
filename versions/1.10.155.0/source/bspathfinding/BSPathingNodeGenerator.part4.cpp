#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b40040
// `anonymous namespace'::`dynamic initializer for 'fMaxDistanceFromNavmeshMultSC''   bspathingnodegenerator.cpp:27
namespace f4m_142b40050 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438ad190;

void SettingT_InitCollection();
void DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fMaxDistanceFromNavmeshMultSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438ad190);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fMaxDistanceFromNavmeshMult_Pathfinding);
}
}   // namespace f4m_142b40050

// @f4 0x142b400f0
// `anonymous namespace'::`dynamic initializer for 'fSmoothingStepHeight''   bspathingnodegenerator.cpp:28
namespace f4m_142b40100 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fSmoothingStepHeight();
extern "C" uint8_t DAT_1438ad1a8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b40100() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438ad1a8);
    etMemContextS = prev;
    atexit_f(destroy_fSmoothingStepHeight);
}
}   // namespace f4m_142b40100
