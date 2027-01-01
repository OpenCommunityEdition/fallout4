#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa0bb0
// `anonymous namespace'::`dynamic initializer for 'fAudioRumblePowerAttackAdj''   main.cpp:979
namespace f4m_142aa0bc0 {
extern __declspec(thread) int32_t etMemContextS;  // allocation context

class SettingCollection
{
public:
	virtual void Unk00();
	virtual void Register(void* a_setting);  // 08
};

extern SettingCollection* SettingT_pCollection;
extern uint8_t DAT_14378e5e0;

void SettingT_InitCollection();
void DestroyINISetting_fAudioRumblePowerAttackAdj_audio();  // src: symbol name
int atexit_f(void (*a_func)());

// src: reasoned - static initializer: registers the setting under allocation context 99 and schedules its destructor.
int init_fAudioRumblePowerAttackAdj()
{
	int32_t saved = etMemContextS;
	etMemContextS = 99;
	SettingT_InitCollection();
	SettingT_pCollection->Register(&DAT_14378e5e0);
	etMemContextS = saved;
	return atexit_f(DestroyINISetting_fAudioRumblePowerAttackAdj_audio);
}
}   // namespace f4m_142aa0bc0

// @f4 0x142aa0c40
// `dynamic initializer for 'fDefaultMasterVolume''   main.cpp:1535
namespace f4m_142aa0c50 {
// src: PC_PDB_2019 0x142aa0c50: fDefaultMasterVolume. One definition, two functions: its dynamic initializer 0x142aa0c50 and its atexit
// destructor 0x142bda830.
SettingT<INISettingCollection> fDefaultMasterVolume("fDefaultMasterVolume:Audio", 1.0f);
}   // namespace f4m_142aa0c50

// @f4 0x142aa0cb0
// `dynamic initializer for 'fHavokTauRatio''   main.cpp:1698
namespace f4m_142aa0cc0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection_2();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fHavokTauRatio();
extern "C" uint8_t fHavokTauRatio_f[];
extern "C" void** SettingT_pCollection_2;

// Initializes and registers the static GameSetting entry.
// src: reasoned name
void RegisterGameSetting_142aa0cc0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection_2();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection_2[0])[1])(SettingT_pCollection_2, &fHavokTauRatio_f);
    etMemContextS = prev;
    atexit_f(destroy_fHavokTauRatio);
}
}   // namespace f4m_142aa0cc0

// @f4 0x142aa0d20
// `dynamic initializer for 'fLODFadeOutActorMultCity''   main.cpp:1584
namespace f4m_142aa0d30 {
// src: PC_PDB_2019 0x142aa0d30: fLODFadeOutActorMultCity. One definition, two functions: its dynamic initializer 0x142aa0d30 and its atexit
// destructor 0x142bda8b0.
SettingT<INISettingCollection> fLODFadeOutActorMultCity("fLODFadeOutActorMultCity:LOD", 1.0f);
}   // namespace f4m_142aa0d30

// @f4 0x142aa0d90
// `dynamic initializer for 'fLODFadeOutActorMultComplex''   main.cpp:1580
namespace f4m_142aa0da0 {
// src: PC_PDB_2019 0x142aa0da0: fLODFadeOutActorMultComplex. One definition, two functions: its dynamic initializer 0x142aa0da0 and its atexit
// destructor 0x142bda8f0.
SettingT<INISettingCollection> fLODFadeOutActorMultComplex("fLODFadeOutActorMultComplex:LOD", 1.0f);
}   // namespace f4m_142aa0da0

// @f4 0x142aa0e00
// `dynamic initializer for 'fLODFadeOutActorMultInterior''   main.cpp:1588
namespace f4m_142aa0e10 {
// src: PC_PDB_2019 0x142aa0e10: fLODFadeOutActorMultInterior. One definition, two functions: its dynamic initializer 0x142aa0e10 and its atexit
// destructor 0x142bda930.
SettingT<INISettingCollection> fLODFadeOutActorMultInterior("fLODFadeOutActorMultInterior:LOD", 1.0f);
}   // namespace f4m_142aa0e10

// @f4 0x142aa0e70
// `dynamic initializer for 'fLODFadeOutItemMultCity''   main.cpp:1583
namespace f4m_142aa0e80 {
// src: PC_PDB_2019 0x142aa0e80: fLODFadeOutItemMultCity. One definition, two functions: its dynamic initializer 0x142aa0e80 and its atexit
// destructor 0x142bda970.
SettingT<INISettingCollection> fLODFadeOutItemMultCity("fLODFadeOutItemMultCity:LOD", 1.0f);
}   // namespace f4m_142aa0e80

// @f4 0x142aa0ee0
// `dynamic initializer for 'fLODFadeOutItemMultComplex''   main.cpp:1579
namespace f4m_142aa0ef0 {
// src: PC_PDB_2019 0x142aa0ef0: fLODFadeOutItemMultComplex. One definition, two functions: its dynamic initializer 0x142aa0ef0 and its atexit
// destructor 0x142bda9b0.
SettingT<INISettingCollection> fLODFadeOutItemMultComplex("fLODFadeOutItemMultComplex:LOD", 1.0f);
}   // namespace f4m_142aa0ef0

// @f4 0x142aa0f50
// `dynamic initializer for 'fLODFadeOutItemMultInterior''   main.cpp:1587
namespace f4m_142aa0f60 {
// src: PC_PDB_2019 0x142aa0f60: fLODFadeOutItemMultInterior. One definition, two functions: its dynamic initializer 0x142aa0f60 and its atexit
// destructor 0x142bda9f0.
SettingT<INISettingCollection> fLODFadeOutItemMultInterior("fLODFadeOutItemMultInterior:LOD", 1.0f);
}   // namespace f4m_142aa0f60

// @f4 0x142aa0fc0
// `dynamic initializer for 'fLODFadeOutObjectMultCity''   main.cpp:1582
namespace f4m_142aa0fd0 {
// src: PC_PDB_2019 0x142aa0fd0: fLODFadeOutObjectMultCity. One definition, two functions: its dynamic initializer 0x142aa0fd0 and its atexit
// destructor 0x142bdaa30.
SettingT<INISettingCollection> fLODFadeOutObjectMultCity("fLODFadeOutObjectMultCity:LOD", 1.0f);
}   // namespace f4m_142aa0fd0

// @f4 0x142aa1030
// `dynamic initializer for 'fLODFadeOutObjectMultComplex''   main.cpp:1578
namespace f4m_142aa1040 {
// src: PC_PDB_2019 0x142aa1040: fLODFadeOutObjectMultComplex. One definition, two functions: its dynamic initializer 0x142aa1040 and its atexit
// destructor 0x142bdaa70.
SettingT<INISettingCollection> fLODFadeOutObjectMultComplex("fLODFadeOutObjectMultComplex:LOD", 1.0f);
}   // namespace f4m_142aa1040

// @f4 0x142aa10a0
// `dynamic initializer for 'fLODFadeOutObjectMultInterior''   main.cpp:1586
namespace f4m_142aa10b0 {
// src: PC_PDB_2019 0x142aa10b0: fLODFadeOutObjectMultInterior. One definition, two functions: its dynamic initializer 0x142aa10b0 and its atexit
// destructor 0x142bdaab0.
SettingT<INISettingCollection> fLODFadeOutObjectMultInterior("fLODFadeOutObjectMultInterior:LOD", 1.0f);
}   // namespace f4m_142aa10b0

// @f4 0x142aa1110
// `dynamic initializer for 'fLODLandDropAmount''   main.cpp:1576
namespace f4m_142aa1120 {
// src: PC_PDB_2019 0x142aa1120: fLODLandDropAmount. One definition, two functions: its dynamic initializer 0x142aa1120 and its atexit
// destructor 0x142bdaaf0.
SettingT<INISettingCollection> fLODLandDropAmount("fLODLandDropAmount:LOD", 230.0f);
}   // namespace f4m_142aa1120

// @f4 0x142aa1180
// `dynamic initializer for 'fLODLandVerticalBias''   main.cpp:1567
namespace f4m_142aa1190 {
// src: PC_PDB_2019 0x142aa1190: fLODLandVerticalBias. One definition, two functions: its dynamic initializer 0x142aa1190 and its atexit
// destructor 0x142bdab30.
SettingT<INISettingCollection> fLODLandVerticalBias("fLODLandVerticalBias:LOD", 0.0f);
}   // namespace f4m_142aa1190

// @f4 0x142aa11f0
// `dynamic initializer for 'fLODTreeMipMapLODBiasINI''   main.cpp:1574
namespace f4m_142aa1200 {
// src: PC_PDB_2019 0x142aa1200: fLODTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1200 and its atexit
// destructor 0x142bdab70.
SettingT<INISettingCollection> fLODTreeMipMapLODBiasINI("fLODTreeMipMapLODBias:SpeedTree", -0.75f);
}   // namespace f4m_142aa1200

// @f4 0x142aa1260
// `dynamic initializer for 'fLocalTreeMipMapLODBiasINI''   main.cpp:1573
namespace f4m_142aa1270 {
// src: PC_PDB_2019 0x142aa1270: fLocalTreeMipMapLODBiasINI. One definition, two functions: its dynamic initializer 0x142aa1270 and its atexit
// destructor 0x142bdabb0.
SettingT<INISettingCollection> fLocalTreeMipMapLODBiasINI("fLocalTreeMipMapLODBias:SpeedTree", -0.25f);
}   // namespace f4m_142aa1270

// @f4 0x142aa12d0
// `dynamic initializer for 'fMaxActorVegetationCollisionDistance''   main.cpp:494
namespace f4m_142aa12e0 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fMaxActorVegetationCollisionDistance();
extern "C" uint8_t fMaxActorVegetationCollisionDistance_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142aa12e0() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fMaxActorVegetationCollisionDistance_f);
    etMemContextS = prev;
    atexit_f(destroy_fMaxActorVegetationCollisionDistance);
}
}   // namespace f4m_142aa12e0

// @f4 0x142aa1380
// `dynamic initializer for 'fMaxFocusShadowMapDistance''   main.cpp:1629
namespace f4m_142aa1390 {
// src: PC_PDB_2019 0x142aa1390: fMaxFocusShadowMapDistance. One definition, two functions: its dynamic initializer 0x142aa1390 and its atexit
// destructor 0x142bdac30.
SettingT<INIPrefSettingCollection> fMaxFocusShadowMapDistance("fMaxFocusShadowMapDistance:Display", 450.0f);
}   // namespace f4m_142aa1390

// @f4 0x142aa13f0
// `dynamic initializer for 'fPlayerFlyMountCellUpdateCustomGridCenterSpeed''   main.cpp:1672
namespace f4m_142aa1400 {
// src: PC_PDB_2019 0x142aa1400: fPlayerFlyMountCellUpdateCustomGridCenterSpeed. One definition, two functions: its dynamic initializer 0x142aa1400 and its atexit
// destructor 0x142bdac70.
SettingT<INISettingCollection> fPlayerFlyMountCellUpdateCustomGridCenterSpeed("fPlayerFlyMountCellUpdateCustomGridCenterSpeed:General", 600.0f);
}   // namespace f4m_142aa1400

// @f4 0x142aa1460
// `dynamic initializer for 'fPlayerFlyMountMinSpeed''   main.cpp:1678
namespace f4m_142aa1470 {
// src: PC_PDB_2019 0x142aa1470: fPlayerFlyMountMinSpeed. One definition, two functions: its dynamic initializer 0x142aa1470 and its atexit
// destructor 0x142bdacb0.
SettingT<INISettingCollection> fPlayerFlyMountMinSpeed("fPlayerFlyMountMinSpeed:General", 0.4f);
}   // namespace f4m_142aa1470

// @f4 0x142aa14d0
// `dynamic initializer for 'fScopeScissorAmount''   main.cpp:1695
namespace f4m_142aa14e0 {
// src: PC_PDB_2019 0x142aa14e0: fScopeScissorAmount. One definition, two functions: its dynamic initializer 0x142aa14e0 and its atexit
// destructor 0x142bdacf0.
SettingT<INISettingCollection> fScopeScissorAmount("fScopeScissorAmount:Display", 0.3f);
}   // namespace f4m_142aa14e0

// @f4 0x142aa1580
// `dynamic initializer for 'fTaskQueueBudgetMS''   main.cpp:530
namespace f4m_142aa1590 {
// src: PC_PDB_2019 0x142aa1590: fTaskQueueBudgetMS. One definition, two functions: its dynamic initializer 0x142aa1590 and its atexit
// destructor 0x142bdad30.
SettingT<INISettingCollection> fTaskQueueBudgetMS("fTaskQueueBudgetMS:General", 5.0f);
}   // namespace f4m_142aa1590

// @f4 0x142aa15f0
// `dynamic initializer for 'fVegetationCollisionActorBaseInfluence''   main.cpp:503
namespace f4m_142aa1600 {
// src: PC_PDB_2019 0x142aa1600: fVegetationCollisionActorBaseInfluence. One definition, two functions: its dynamic initializer 0x142aa1600 and its atexit
// destructor 0x142bdad70.
SettingT<INISettingCollection> fVegetationCollisionActorBaseInfluence("fVegetationCollisionActorBaseInfluence:General", 1.5f);
}   // namespace f4m_142aa1600

// @f4 0x142aa1660
// `dynamic initializer for 'fVegetationCollisionPAMultiplier''   main.cpp:500
namespace f4m_142aa1670 {
// src: PC_PDB_2019 0x142aa1670: fVegetationCollisionPAMultiplier. One definition, two functions: its dynamic initializer 0x142aa1670 and its atexit
// destructor 0x142bdadb0.
SettingT<INISettingCollection> fVegetationCollisionPAMultiplier("fVegetationCollisionPAMultiplier:General", 0.5f);
}   // namespace f4m_142aa1670

// @f4 0x142aa16d0
// `dynamic initializer for 'fVegetationCollisionRunningAttenuation''   main.cpp:497
namespace f4m_142aa16e0 {
// src: PC_PDB_2019 0x142aa16e0: fVegetationCollisionRunningAttenuation. One definition, two functions: its dynamic initializer 0x142aa16e0 and its atexit
// destructor 0x142bdadf0.
SettingT<INISettingCollection> fVegetationCollisionRunningAttenuation("fVegetationCollisionRunningAttenuation:General", 0.2f);
}   // namespace f4m_142aa16e0
