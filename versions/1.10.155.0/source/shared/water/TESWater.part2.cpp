#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a68ec0
// `dynamic initializer for 'TESWaterSystem::fCubeMapRefreshRate''   teswater.cpp:137
namespace f4m_142a68ed0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fCubeMapRefreshRate();
extern "C" uint8_t TESWaterSystem_fCubeMapRefreshRate[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a68ed0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &TESWaterSystem_fCubeMapRefreshRate);
    etMemContextS = prev;
    atexit_f(destroy_fCubeMapRefreshRate);
}
}   // namespace f4m_142a68ed0

// @f4 0x142a68f30
// `dynamic initializer for 'TESWaterSystem::fExteriorWaterReflectionThreshold''   teswater.cpp:149
namespace f4m_142a68f40 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t TESWaterSystem_fExteriorWaterReflectionThreshold;

void SettingT_InitCollection();
void DestroyINISetting_fExteriorWaterReflectionThreshold_Water();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fExteriorWaterReflectionThreshold()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&TESWaterSystem_fExteriorWaterReflectionThreshold);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fExteriorWaterReflectionThreshold_Water);
}
}   // namespace f4m_142a68f40

// @f4 0x142a68fa0
// `dynamic initializer for 'TESWaterSystem::fInteriorWaterReflectionThreshold''   teswater.cpp:150
namespace f4m_142a68fb0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fInteriorWaterReflectionThreshold();
extern "C" uint8_t TESWaterSystem_fInteriorWaterReflectionThreshold[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a68fb0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &TESWaterSystem_fInteriorWaterReflectionThreshold);
    etMemContextS = prev;
    atexit_f(destroy_fInteriorWaterReflectionThreshold);
}
}   // namespace f4m_142a68fb0

// @f4 0x142a69010
// `dynamic initializer for 'TESWaterSystem::fSurfaceTileSize''   teswater.cpp:115
namespace f4m_142a69020 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t TESWaterSystem_fSurfaceTileSize;

void SettingT_InitCollection();
void DestroyINISetting_fSurfaceTileSize_Water();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fSurfaceTileSize()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&TESWaterSystem_fSurfaceTileSize);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fSurfaceTileSize_Water);
}
}   // namespace f4m_142a69020

// @f4 0x142a69080
// `dynamic initializer for 'TESWaterSystem::fTileTextureDivisor''   teswater.cpp:116
namespace f4m_142a69090 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t TESWaterSystem_fTileTextureDivisor;

void SettingT_InitCollection();
void DestroyINISetting_fTileTextureDivisor_Water();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fTileTextureDivisor()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&TESWaterSystem_fTileTextureDivisor);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fTileTextureDivisor_Water);
}
}   // namespace f4m_142a69090

// @f4 0x142a690f0
// `dynamic initializer for 'TESWaterSystem::fWadingWaterQuadSize''   teswater.cpp:143
namespace f4m_142a69100 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fWadingWaterQuadSize();
extern "C" uint8_t TESWaterSystem_fWadingWaterQuadSize[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a69100() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &TESWaterSystem_fWadingWaterQuadSize);
    etMemContextS = prev;
    atexit_f(destroy_fWadingWaterQuadSize);
}
}   // namespace f4m_142a69100

// @f4 0x142a69160
// `dynamic initializer for 'TESWaterSystem::fWadingWaterTextureRes''   teswater.cpp:144
namespace f4m_142a69170 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t TESWaterSystem_fWadingWaterTextureRes;

void SettingT_InitCollection();
void DestroyINISetting_fWadingWaterTextureRes_Water();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fWadingWaterTextureRes()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&TESWaterSystem_fWadingWaterTextureRes);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fWadingWaterTextureRes_Water);
}
}   // namespace f4m_142a69170

// @f4 0x142a691d0
// `dynamic initializer for 'TESWaterSystem::fWaterGroupHeightRange''   teswater.cpp:146
namespace f4m_142a691e0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t TESWaterSystem_fWaterGroupHeightRange;

void SettingT_InitCollection();
void DestroyINISetting_fWaterGroupHeightRange_Water();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fWaterGroupHeightRange()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&TESWaterSystem_fWaterGroupHeightRange);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fWaterGroupHeightRange_Water);
}
}   // namespace f4m_142a691e0

// @f4 0x142a694a0
// `dynamic initializer for 'fRefractionWaterPlaneBias''   teswater.cpp:179
namespace f4m_142a694b0 {
// src: PC_PDB_2019 0x142a694b0: fRefractionWaterPlaneBias. One definition, two functions: its dynamic initializer 0x142a694b0 and its atexit
// destructor 0x142bc0040.
SettingT<INISettingCollection> fRefractionWaterPlaneBias("fRefractionWaterPlaneBias:Water", 3.0f);
}   // namespace f4m_142a694b0
