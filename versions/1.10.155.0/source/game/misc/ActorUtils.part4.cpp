#include "f4_common.h"


// @f4 0x142a9aef0
// `anonymous namespace'::`dynamic initializer for 'fVertibirdAvoidNodeSizeS''   actorutils.cpp:58
namespace f4m_142a9af00 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143788bb8;

void SettingT_InitCollection();
void SettingDestructor_fVertibirdAvoidNodeSize();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fVertibirdAvoidNodeSizeS()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143788bb8);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fVertibirdAvoidNodeSize);
}
}   // namespace f4m_142a9af00

// @f4 0x142a9af60
// `anonymous namespace'::`dynamic initializer for 'fVertibirdAvoidNodeSpacingS''   actorutils.cpp:59
namespace f4m_142a9af70 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fVertibirdAvoidNodeSpacingS();
extern "C" uint8_t DAT_143788bd0[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a9af70() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143788bd0);
    etMemContextS = prev;
    atexit_f(destroy_fVertibirdAvoidNodeSpacingS);
}
}   // namespace f4m_142a9af70
