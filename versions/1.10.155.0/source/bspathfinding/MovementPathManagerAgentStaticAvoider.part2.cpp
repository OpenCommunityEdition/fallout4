#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b3be20
// `anonymous namespace'::`dynamic initializer for 'fAcceptableErrorRatioC''   movementpathmanageragentstaticavoider.cpp:47
namespace f4m_142b3be30 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fAcceptableErrorRatioC();
extern "C" uint8_t DAT_1438a6f00[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b3be30() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_1438a6f00);
    etMemContextS = prev;
    atexit_f(destroy_fAcceptableErrorRatioC);
}
}   // namespace f4m_142b3be30

// @f4 0x142b3be90
// `anonymous namespace'::`dynamic initializer for 'fDefaultAvoidNodeCostC''   movementpathmanageragentstaticavoider.cpp:48
namespace f4m_142b3bea0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a6f18;

void SettingT_InitCollection();
void DestroyINISetting_fDefaultAvoidNodeCost_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDefaultAvoidNodeCostC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a6f18);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fDefaultAvoidNodeCost_Pathfinding);
}
}   // namespace f4m_142b3bea0

// @f4 0x142b3bf00
// `anonymous namespace'::`dynamic initializer for 'fDefaultStaticAvoidNodeRadiusSC''   movementpathmanageragentstaticavoider.cpp:49
namespace f4m_142b3bf10 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a6f30;

void SettingT_InitCollection();
void DestroyINISetting_fDefaultStaticAvoidNodeRadius_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fDefaultStaticAvoidNodeRadiusSC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a6f30);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fDefaultStaticAvoidNodeRadius_Pathfinding);
}
}   // namespace f4m_142b3bf10

// @f4 0x142b3bfd0
// `anonymous namespace'::`dynamic initializer for 'fTotalDisplacementThresholdRadiusMultC''   movementpathmanageragentstaticavoider.cpp:46
namespace f4m_142b3bfe0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_1438a6ee8;

void SettingT_InitCollection();
void DestroyINISetting_fTotalDisplacementThresholdRadiusMult_Pathfinding();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fTotalDisplacementThresholdRadiusMultC()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_1438a6ee8);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fTotalDisplacementThresholdRadiusMult_Pathfinding);
}
}   // namespace f4m_142b3bfe0
