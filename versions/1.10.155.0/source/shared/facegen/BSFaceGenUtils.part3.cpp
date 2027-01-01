#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a543e0
// BSFaceGenUtils::`dynamic initializer for 'fGeneticBlendFactorBodyMorphRegions''   bsfacegenutils.cpp:3187
namespace f4m_142a543f0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl BSFaceGenUtils_destroy_fGeneticBlendFactorBodyMorphRegions();
extern "C" uint8_t BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a543f0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSFaceGenUtils_fGeneticBlendFactorBodyMorphRegions);
    etMemContextS = prev;
    atexit_f(BSFaceGenUtils_destroy_fGeneticBlendFactorBodyMorphRegions);
}
}   // namespace f4m_142a543f0

// @f4 0x142a54450
// BSFaceGenUtils::`dynamic initializer for 'fGeneticBlendFactorFacialBoneRegions''   bsfacegenutils.cpp:3188
namespace f4m_142a54460 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions;

void SettingT_InitCollection();
void DestroyINISetting_fGeneticBlendFactorFacialBoneRegions_Facegen();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int BSFaceGenUtils_init_fGeneticBlendFactorFacialBoneRegions()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&BSFaceGenUtils_fGeneticBlendFactorFacialBoneRegions);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fGeneticBlendFactorFacialBoneRegions_Facegen);
}
}   // namespace f4m_142a54460

// @f4 0x142a544c0
// BSFaceGenUtils::`dynamic initializer for 'fGeneticBlendFactorMorphSliders''   bsfacegenutils.cpp:3189
namespace f4m_142a544d0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl BSFaceGenUtils_destroy_fGeneticBlendFactorMorphSliders();
extern "C" uint8_t BSFaceGenUtils_fGeneticBlendFactorMorphSliders[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a544d0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &BSFaceGenUtils_fGeneticBlendFactorMorphSliders);
    etMemContextS = prev;
    atexit_f(BSFaceGenUtils_destroy_fGeneticBlendFactorMorphSliders);
}
}   // namespace f4m_142a544d0

// @f4 0x142a54530
// BSFaceGenUtils::`dynamic initializer for 'fGeneticBlendFactorSkinTone''   bsfacegenutils.cpp:3185
namespace f4m_142a54540 {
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
extern unsigned char BSFaceGenUtils_fGeneticBlendFactorSkinTone[];         // the setting object
void SettingT_InitCollection();                          // creates the singleton on first use
void DestroyINISetting_fGeneticBlendFactorSkinTone_Facegen();
int atexit_f(void (*function)());         // atexit

// src: STRING "fGeneticBlendFactorSkinTone:Facegen" (the key of the setting at BSFaceGenUtils_fGeneticBlendFactorSkinTone)
void InitINISetting_fGeneticBlendFactorSkinTone_Facegen()
{
	{
		MemoryContextScope scope(0x63);
		SettingT_InitCollection();
		SettingT_pCollection->Add(BSFaceGenUtils_fGeneticBlendFactorSkinTone);
	}
	atexit_f(DestroyINISetting_fGeneticBlendFactorSkinTone_Facegen);
}
}   // namespace f4m_142a54540

// @f4 0x142a545a0
// BSFaceGenUtils::`dynamic initializer for 'fGeneticBlendFactorWeight''   bsfacegenutils.cpp:3186
namespace f4m_142a545b0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t BSFaceGenUtils_fGeneticBlendFactorWeight;

void SettingT_InitCollection();
void DestroyINISetting_fGeneticBlendFactorWeight_Facegen();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int BSFaceGenUtils_init_fGeneticBlendFactorWeight()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&BSFaceGenUtils_fGeneticBlendFactorWeight);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fGeneticBlendFactorWeight_Facegen);
}
}   // namespace f4m_142a545b0
