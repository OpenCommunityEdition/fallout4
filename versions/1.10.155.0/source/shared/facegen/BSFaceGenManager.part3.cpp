#include "f4_common.h"


// @f4 0x142a53670
// `dynamic initializer for 'BSFaceGenManager::fLodDistance''   bsfacegenmanager.cpp:74
namespace f4m_142a53680 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t BSFaceGenManager_fLodDistance;

void SettingT_InitCollection();
void DestroyINISetting_fLodDistance_LOD();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fLodDistance()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&BSFaceGenManager_fLodDistance);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fLodDistance_LOD);
}
}   // namespace f4m_142a53680

// @f4 0x142a536e0
// `dynamic initializer for 'BSFaceGenManager::fTalkingDistance''   bsfacegenmanager.cpp:75
namespace f4m_142a536f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fTalkingDistance();
extern "C" uint8_t BSFaceGenManager_fTalkingDistance[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a536f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSFaceGenManager_fTalkingDistance);
    etMemContextS = prev;
    atexit_f(destroy_fTalkingDistance);
}
}   // namespace f4m_142a536f0
