#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a67910
// `dynamic initializer for 'fBlockLevel0Distance''   bgsterrainnode.cpp:43
namespace f4m_142a67920 {
// src: PC_PDB_2019 0x142a67920: fBlockLevel0Distance. One definition, two functions: its dynamic initializer 0x142a67920 and its atexit
// destructor 0x142bbef70.
SettingT<INIPrefSettingCollection> fBlockLevel0Distance("fBlockLevel0Distance:TerrainManager", 14336.0f);
}   // namespace f4m_142a67920

// @f4 0x142a67980
// `dynamic initializer for 'fBlockLevel1Distance''   bgsterrainnode.cpp:44
namespace f4m_142a67990 {
// src: PC_PDB_2019 0x142a67990: fBlockLevel1Distance. One definition, two functions: its dynamic initializer 0x142a67990 and its atexit
// destructor 0x142bbefb0.
SettingT<INIPrefSettingCollection> fBlockLevel1Distance("fBlockLevel1Distance:TerrainManager", 27876.0f);
}   // namespace f4m_142a67990

// @f4 0x142a679f0
// `dynamic initializer for 'fBlockLevel2Distance''   bgsterrainnode.cpp:45
namespace f4m_142a67a00 {
// src: PC_PDB_2019 0x142a67a00: fBlockLevel2Distance. One definition, two functions: its dynamic initializer 0x142a67a00 and its atexit
// destructor 0x142bbeff0.
SettingT<INIPrefSettingCollection> fBlockLevel2Distance("fBlockLevel2Distance:TerrainManager", 83232.0f);
}   // namespace f4m_142a67a00

// @f4 0x142a67a60
// `dynamic initializer for 'fBlockMaximumDistance''   bgsterrainnode.cpp:46
namespace f4m_142a67a70 {
// src: PC_PDB_2019 0x142a67a70: fBlockMaximumDistance. One definition, two functions: its dynamic initializer 0x142a67a70 and its atexit
// destructor 0x142bbf030.
SettingT<INIPrefSettingCollection> fBlockMaximumDistance("fBlockMaximumDistance:TerrainManager", 161232.0f);
}   // namespace f4m_142a67a70

// @f4 0x142a67ad0
// `dynamic initializer for 'fFadeSeconds''   bgsterrainnode.cpp:64
namespace f4m_142a67ae0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fFadeSeconds();
extern "C" uint8_t fFadeSeconds_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a67ae0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fFadeSeconds_f);
    etMemContextS = prev;
    atexit_f(destroy_fFadeSeconds);
}
}   // namespace f4m_142a67ae0

// @f4 0x142a67b40
// `dynamic initializer for 'fSplitDistanceMult''   bgsterrainnode.cpp:40
namespace f4m_142a67b50 {
// src: PC_PDB_2019 0x142a67b50: fSplitDistanceMult. One definition, two functions: its dynamic initializer 0x142a67b50 and its atexit
// destructor 0x142bbf0b0.
SettingT<INIPrefSettingCollection> fSplitDistanceMult("fSplitDistanceMult:TerrainManager", 0.75f);
}   // namespace f4m_142a67b50

// @f4 0x142a67bb0
// `dynamic initializer for 'fTreeLoadDistance''   bgsterrainnode.cpp:49
namespace f4m_142a67bc0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection_2;
extern uint8_t fTreeLoadDistance_f;

void SettingT_InitCollection_2();
void SettingDestructor_fTreeLoadDistance_TerrainManager();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fTreeLoadDistance()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection_2();
	SettingT_pCollection_2->Register(&fTreeLoadDistance_f);
	etMemContextS = saved;
	return atexit_f(SettingDestructor_fTreeLoadDistance_TerrainManager);
}
}   // namespace f4m_142a67bc0
