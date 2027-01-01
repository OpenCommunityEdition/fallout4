#include "f4_common.h"
#include "Setting.h"

// @f4 0x142ac8f90
// `dynamic initializer for 'fPAEmergencyLightBlinkPercent''   hudmenu.cpp:94
namespace f4m_142ac8fa0 {
// src: PC_PDB_2019 0x142ac8fa0: fPAEmergencyLightBlinkPercent. One definition, two functions: its dynamic initializer 0x142ac8fa0 and its atexit
// destructor 0x142bf1f90.
SettingT<INISettingCollection> fPAEmergencyLightBlinkPercent("fPAEmergencyLightBlinkPercent:Interface", 0.15f);
}   // namespace f4m_142ac8fa0

// @f4 0x142ac9000
// `dynamic initializer for 'fPowerArmorCriticalDamagePercent''   hudmenu.cpp:246
namespace f4m_142ac9010 {
// src: PC_PDB_2019 0x142ac9010: fPowerArmorCriticalDamagePercent. One definition, two functions: its dynamic initializer 0x142ac9010 and its atexit
// destructor 0x142bf1fd0.
SettingT<INISettingCollection> fPowerArmorCriticalDamagePercent("fPowerArmorCriticalDamagePercent:Interface", 25.0f);
}   // namespace f4m_142ac9010

// @f4 0x142ac9070
// `dynamic initializer for 'fShadedBackgroundDimFactor''   hudmenu.cpp:108
namespace f4m_142ac9080 {
// src: PC_PDB_2019 0x142ac9080: fShadedBackgroundDimFactor. One definition, two functions: its dynamic initializer 0x142ac9080 and its atexit
// destructor 0x142bf2010.
SettingT<INISettingCollection> fShadedBackgroundDimFactor("fShadedBackgroundDimFactor:Interface", 4.5f);
}   // namespace f4m_142ac9080

// @f4 0x142ac9120
// `dynamic initializer for 'fUIPowerArmorGeometry_TranslateX16x10''   hudmenu.cpp:72
namespace f4m_142ac9130 {
// src: PC_PDB_2019 0x142ac9130: fUIPowerArmorGeometry_TranslateX16x10. One definition, two functions: its dynamic initializer 0x142ac9130 and its atexit
// destructor 0x142bf2050.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX16x10("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
}   // namespace f4m_142ac9130

// @f4 0x142ac9190
// `dynamic initializer for 'fUIPowerArmorGeometry_TranslateX''   hudmenu.cpp:69
namespace f4m_142ac91a0 {
// src: PC_PDB_2019 0x142ac91a0: fUIPowerArmorGeometry_TranslateX. One definition, two functions: its dynamic initializer 0x142ac91a0 and its atexit
// destructor 0x142bf2090.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateX("fUIPowerArmorGeometry_TranslateX:Interface", 0.0f);
}   // namespace f4m_142ac91a0

// @f4 0x142ac9200
// `dynamic initializer for 'fUIPowerArmorGeometry_TranslateY16x10''   hudmenu.cpp:73
namespace f4m_142ac9210 {
// src: PC_PDB_2019 0x142ac9210: fUIPowerArmorGeometry_TranslateY16x10. One definition, two functions: its dynamic initializer 0x142ac9210 and its atexit
// destructor 0x142bf20d0.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateY16x10("fUIPowerArmorGeometry_TranslateY:Interface", 385.0f);
}   // namespace f4m_142ac9210

// @f4 0x142ac92e0
// `dynamic initializer for 'fUIPowerArmorGeometry_TranslateZ16x10''   hudmenu.cpp:74
namespace f4m_142ac92f0 {
// src: PC_PDB_2019 0x142ac92f0: fUIPowerArmorGeometry_TranslateZ16x10. One definition, two functions: its dynamic initializer 0x142ac92f0 and its atexit
// destructor 0x142bf2150.
SettingT<INISettingCollection> fUIPowerArmorGeometry_TranslateZ16x10("fUIPowerArmorGeometry_TranslateZ:Interface", -6.5f);
}   // namespace f4m_142ac92f0

// @f4 0x142ac9350
// `dynamic initializer for 'fUIPowerArmorGeometry_TranslateZ''   hudmenu.cpp:71
namespace f4m_142ac9360 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl destroy_fUIPowerArmorGeometry_TranslateZ();
extern "C" uint8_t fUIPowerArmorGeometry_TranslateZ_f[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142ac9360() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &fUIPowerArmorGeometry_TranslateZ_f);
    etMemContextS = prev;
    atexit_f(destroy_fUIPowerArmorGeometry_TranslateZ);
}
}   // namespace f4m_142ac9360
