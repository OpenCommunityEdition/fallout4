#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4ac70
// `dynamic initializer for 'BSTreeNode::fLeafAnimDampenDistEnd''   bstreenode.cpp:24
namespace f4m_142b4ac80 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t BSTreeNode_fLeafAnimDampenDistEnd;

void SettingT_InitCollection();
void DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fLeafAnimDampenDistEnd()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&BSTreeNode_fLeafAnimDampenDistEnd);
	etMemContextS = saved;
	return atexit_f(DestroyINIPrefSetting_fLeafAnimDampenDistEnd_Display);
}
}   // namespace f4m_142b4ac80

// @f4 0x142b4ace0
// `dynamic initializer for 'BSTreeNode::fLeafAnimDampenDistStart''   bstreenode.cpp:23
namespace f4m_142b4acf0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fLeafAnimDampenDistStart();
extern "C" uint8_t BSTreeNode_fLeafAnimDampenDistStart[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INIPrefSetting entry.
// src: reasoned name
void RegisterINIPrefSetting_142b4acf0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSTreeNode_fLeafAnimDampenDistStart);
    etMemContextS = prev;
    atexit_f(destroy_fLeafAnimDampenDistStart);
}
}   // namespace f4m_142b4acf0
