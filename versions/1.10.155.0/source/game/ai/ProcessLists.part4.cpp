#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aad790
// `anonymous namespace'::`dynamic initializer for 'fClothLODDistanceSqr''   processlists.cpp:1802
namespace f4m_142aad7a0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fClothLODDistanceSqr();
extern "C" uint8_t DAT_143797b08[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aad7a0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_143797b08);
    etMemContextS = prev;
    atexit_f(destroy_fClothLODDistanceSqr);
}
}   // namespace f4m_142aad7a0

// @f4 0x142aad800
// `anonymous namespace'::`dynamic initializer for 'fClothTimingBudget''   processlists.cpp:1808
namespace f4m_142aad810 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_143797b20;

void SettingT_InitCollection();
void DestroyINISetting_fClothTimingBudget_Cloth();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fClothTimingBudget()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_143797b20);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fClothTimingBudget_Cloth);
}
}   // namespace f4m_142aad810

// @f4 0x142aad8b0
// `dynamic initializer for 'fProcessListsUpdateHighFrameRate''   processlists.cpp:155
namespace f4m_142aad8c0 {
// src: PC_PDB_2019 0x142aad8c0: fProcessListsUpdateHighFrameRate. One definition, two functions: its dynamic initializer 0x142aad8c0 and its atexit
// destructor 0x142be4a30.
SettingT<INISettingCollection> fProcessListsUpdateHighFrameRate("fProcessListsUpdateHighFrameRate:General", 30.0f);
}   // namespace f4m_142aad8c0

// @f4 0x142aad920
// `dynamic initializer for 'fProcessListsUpdateLowFrameRate''   processlists.cpp:153
namespace f4m_142aad930 {
// src: PC_PDB_2019 0x142aad930: fProcessListsUpdateLowFrameRate. One definition, two functions: its dynamic initializer 0x142aad930 and its atexit
// destructor 0x142be4a70.
SettingT<INISettingCollection> fProcessListsUpdateLowFrameRate("fProcessListsUpdateLowFrameRate:General", 20.0f);
}   // namespace f4m_142aad930

// @f4 0x142aad990
// `dynamic initializer for 'fProcessListsUpdateTimeMax''   processlists.cpp:148
namespace f4m_142aad9a0 {
// src: PC_PDB_2019 0x142aad9a0: fProcessListsUpdateTimeMax. One definition, two functions: its dynamic initializer 0x142aad9a0 and its atexit
// destructor 0x142be4ab0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMax("fProcessListsUpdateTimeMax:General", 2.0f);
}   // namespace f4m_142aad9a0

// @f4 0x142aada00
// `dynamic initializer for 'fProcessListsUpdateTimeMin''   processlists.cpp:150
namespace f4m_142aada10 {
// src: PC_PDB_2019 0x142aada10: fProcessListsUpdateTimeMin. One definition, two functions: its dynamic initializer 0x142aada10 and its atexit
// destructor 0x142be4af0.
SettingT<INISettingCollection> fProcessListsUpdateTimeMin("fProcessListsUpdateTimeMin:General", 0.5f);
}   // namespace f4m_142aada10
