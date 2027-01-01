#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aafb20
// `anonymous namespace'::`dynamic initializer for 'fMinFailureDistanceSC''   movementplanneragentwarp.cpp:55
namespace f4m_142aafb30 {
// InitINISetting_fMinFailureDistance_Pathfinding: start-up: registers the INI setting fMinFailureDistance_Pathfinding with its collection and queues its exit handler.
// src: reasoned (its exit handler is the registry's DestroyINISetting_fMinFailureDistance_Pathfinding; the registry names its siblings InitINISetting_*)

struct Setting_142aafb30;

struct SettingCollection_142aafb30
{
	virtual void Unk00();
	virtual void AddSetting(Setting_142aafb30* a_setting);  // 08
};

extern __declspec(thread) uint32_t etMemContextS;  // per-thread memory context id
extern SettingCollection_142aafb30* SettingT_pCollection;  // the setting collection
extern Setting_142aafb30 DAT_143799f10;          // the setting

void SettingT_InitCollection();
int atexit_f(void (*a_func)());  // atexit
void DestroyINISetting_fMinFailureDistance_Pathfinding();

void InitINISetting_fMinFailureDistance_Pathfinding()
{
	uint32_t saved = etMemContextS;
	etMemContextS = 0x63;
	SettingT_InitCollection();
	SettingT_pCollection->AddSetting(&DAT_143799f10);
	etMemContextS = saved;
	atexit_f(DestroyINISetting_fMinFailureDistance_Pathfinding);
}
}   // namespace f4m_142aafb30

// @f4 0x142aafbd0
// `anonymous namespace'::`dynamic initializer for 'fWarpMaxTimeSC''   movementplanneragentwarp.cpp:54
namespace f4m_142aafbe0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fWarpMaxTimeSC();
extern "C" uint8_t DAT_143799ef8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aafbe0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143799ef8);
    etMemContextS = prev;
    atexit_f(destroy_fWarpMaxTimeSC);
}
}   // namespace f4m_142aafbe0

// @f4 0x142aafc40
// `anonymous namespace'::`dynamic initializer for 'fWarpPathOffsetSC''   movementplanneragentwarp.cpp:53
namespace f4m_142aafc50 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fWarpPathOffsetSC();
extern "C" uint8_t DAT_143799ee0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aafc50() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143799ee0);
    etMemContextS = prev;
    atexit_f(destroy_fWarpPathOffsetSC);
}
}   // namespace f4m_142aafc50

// @f4 0x142aafcb0
// `anonymous namespace'::`dynamic initializer for 'fWarpRequestActorRadiusSC''   movementplanneragentwarp.cpp:52
namespace f4m_142aafcc0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fWarpRequestActorRadiusSC();
extern "C" uint8_t DAT_143799ec8[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aafcc0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143799ec8);
    etMemContextS = prev;
    atexit_f(destroy_fWarpRequestActorRadiusSC);
}
}   // namespace f4m_142aafcc0
