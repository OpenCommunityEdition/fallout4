#include "f4_common.h"
#include "Setting.h"

// @f4 0x142b4a500
// `dynamic initializer for 'BSFadeNode::fLODMultTrees''   bsfadenode.cpp:117
namespace f4m_142b4a510 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fLODMultTrees();
extern "C" uint8_t BSFadeNode_fLODMultTrees[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142b4a510() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSFadeNode_fLODMultTrees);
    etMemContextS = prev;
    atexit_f(destroy_fLODMultTrees);
}
}   // namespace f4m_142b4a510

// @f4 0x142b4a670
// `dynamic initializer for 'fInteriorMeshLODLevel1FadeDefault''   bsfadenode.cpp:60
namespace f4m_142b4a680 {
// src: PC_PDB_2019 0x142b4a680: fInteriorMeshLODLevel1FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a680 and its atexit
// destructor 0x142c08650.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel1FadeDefault("fInteriorMeshLODLevel1FadeDist:Display", 2600.0f);
}   // namespace f4m_142b4a680

// @f4 0x142b4a6e0
// `dynamic initializer for 'fInteriorMeshLODLevel2FadeDefault''   bsfadenode.cpp:61
namespace f4m_142b4a6f0 {
// src: PC_PDB_2019 0x142b4a6f0: fInteriorMeshLODLevel2FadeDefault. One definition, two functions: its dynamic initializer 0x142b4a6f0 and its atexit
// destructor 0x142c08690.
SettingT<INIPrefSettingCollection> fInteriorMeshLODLevel2FadeDefault("fInteriorMeshLODLevel2FadeDist:Display", 1950.0f);
}   // namespace f4m_142b4a6f0

// @f4 0x142b4a780
// `dynamic initializer for 'fMeshLODFadeBoundDefault''   bsfadenode.cpp:65
namespace f4m_142b4a790 {
// src: PC_PDB_2019 0x142b4a790: fMeshLODFadeBoundDefault. One definition, two functions: its dynamic initializer 0x142b4a790 and its atexit
// destructor 0x142c086d0.
SettingT<INIPrefSettingCollection> fMeshLODFadeBoundDefault("fMeshLODFadeBoundDefault:Display", 256.0f);
}   // namespace f4m_142b4a790

// @f4 0x142b4a7f0
// `dynamic initializer for 'fMeshLODFadePercentDefault''   bsfadenode.cpp:66
namespace f4m_142b4a800 {
// src: PC_PDB_2019 0x142b4a800: fMeshLODFadePercentDefault. One definition, two functions: its dynamic initializer 0x142b4a800 and its atexit
// destructor 0x142c08710.
SettingT<INIPrefSettingCollection> fMeshLODFadePercentDefault("fMeshLODFadePercentDefault:Display", 1.2f);
}   // namespace f4m_142b4a800

// @f4 0x142b4a860
// `dynamic initializer for 'fMeshLODFadeScalar''   bsfadenode.cpp:64
namespace f4m_142b4a870 {
// src: PC_PDB_2019 0x142b4a870: fMeshLODFadeScalar. One definition, two functions: its dynamic initializer 0x142b4a870 and its atexit
// destructor 0x142c08750.
SettingT<INIPrefSettingCollection> fMeshLODFadeScalar("fMeshLODFadeScalar:Display", 1.0f);
}   // namespace f4m_142b4a870

// @f4 0x142b4a8d0
// `dynamic initializer for 'fMeshLODFadeTimeDefault''   bsfadenode.cpp:67
namespace f4m_142b4a8e0 {
extern __declspec(thread) uint32_t etMemContextS;   // the thread's memory-context id

// Sets the thread's memory context for its lifetime and restores the previous one.
struct MemoryContextScope
{
	explicit MemoryContextScope(uint32_t context) : saved(etMemContextS) { etMemContextS = context; }
	~MemoryContextScope() { etMemContextS = saved; }
	uint32_t saved;
};

// src: RTTI (INISettingCollection); Add is slot 1
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(void* setting);
};

extern INISettingCollection* SettingT_pCollection;   // the singleton
extern unsigned char fMeshLODFadeTimeDefault_f[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void destroy_fMeshLODFadeTimeDefault();
int atexit_f(void (*function)());         // atexit

// src: STRING "fMeshLODFadeTime:Display" (the key of the setting at fMeshLODFadeTimeDefault_f)
void InitINISetting_fMeshLODFadeTime_Display()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(fMeshLODFadeTimeDefault_f);
	}
	atexit_f(destroy_fMeshLODFadeTimeDefault);
}
}   // namespace f4m_142b4a8e0

// @f4 0x142b4a940
// `dynamic initializer for 'fMeshLODLevel1FadeDist''   bsfadenode.cpp:52
namespace f4m_142b4a950 {
// src: PC_PDB_2019 0x142b4a950: fMeshLODLevel1FadeDist. One definition, two functions: its dynamic initializer 0x142b4a950 and its atexit
// destructor 0x142c087d0.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeDist("fMeshLODLevel1FadeDist:Display", 3500.0f);
}   // namespace f4m_142b4a950

// @f4 0x142b4a9b0
// `dynamic initializer for 'fMeshLODLevel1FadeTreeDefault''   bsfadenode.cpp:62
namespace f4m_142b4a9c0 {
// src: PC_PDB_2019 0x142b4a9c0: fMeshLODLevel1FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4a9c0 and its atexit
// destructor 0x142c08810.
SettingT<INIPrefSettingCollection> fMeshLODLevel1FadeTreeDefault("fMeshLODLevel1FadeTreeDistance:Display", 2844.0f);
}   // namespace f4m_142b4a9c0

// @f4 0x142b4aa20
// `dynamic initializer for 'fMeshLODLevel2FadeDist''   bsfadenode.cpp:53
namespace f4m_142b4aa30 {
// src: PC_PDB_2019 0x142b4aa30: fMeshLODLevel2FadeDist. One definition, two functions: its dynamic initializer 0x142b4aa30 and its atexit
// destructor 0x142c08850.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeDist("fMeshLODLevel2FadeDist:Display", 2000.0f);
}   // namespace f4m_142b4aa30

// @f4 0x142b4aa90
// `dynamic initializer for 'fMeshLODLevel2FadeTreeDefault''   bsfadenode.cpp:63
namespace f4m_142b4aaa0 {
// src: PC_PDB_2019 0x142b4aaa0: fMeshLODLevel2FadeTreeDefault. One definition, two functions: its dynamic initializer 0x142b4aaa0 and its atexit
// destructor 0x142c08890.
SettingT<INIPrefSettingCollection> fMeshLODLevel2FadeTreeDefault("fMeshLODLevel2FadeTreeDistance:Display", 2048.0f);
}   // namespace f4m_142b4aaa0

// @f4 0x142b4ab00
// `dynamic initializer for 'fSkyCellRefFadeDistance''   bsfadenode.cpp:68
namespace f4m_142b4ab10 {
// src: PC_PDB_2019 0x142b4ab10: fSkyCellRefFadeDistance. One definition, two functions: its dynamic initializer 0x142b4ab10 and its atexit
// destructor 0x142c088d0.
SettingT<INIPrefSettingCollection> fSkyCellRefFadeDistance("fSkyCellRefFadeDistance", 150000.0f);
}   // namespace f4m_142b4ab10
