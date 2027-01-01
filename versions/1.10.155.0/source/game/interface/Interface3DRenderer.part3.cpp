#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a82080
// `dynamic initializer for 'fLongRangeUICameraFarDistance''   interface3drenderer.cpp:61
namespace f4m_142a82090 {
// src: PC_PDB_2019 0x142a82090: fLongRangeUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82090 and its atexit
// destructor 0x142bcb5b0.
SettingT<INISettingCollection> fLongRangeUICameraFarDistance("fLongRangeUICameraFarDistance:Interface", 25000.0f);
}   // namespace f4m_142a82090

// @f4 0x142a820f0
// `dynamic initializer for 'fLongRangeUICameraNearDistance''   interface3drenderer.cpp:60
namespace f4m_142a82100 {
// src: PC_PDB_2019 0x142a82100: fLongRangeUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a82100 and its atexit
// destructor 0x142bcb5f0.
SettingT<INISettingCollection> fLongRangeUICameraNearDistance("fLongRangeUICameraNearDistance:Interface", 100.0f);
}   // namespace f4m_142a82100

// @f4 0x142a82160
// `dynamic initializer for 'fUICameraFarDistance''   interface3drenderer.cpp:59
namespace f4m_142a82170 {
// src: PC_PDB_2019 0x142a82170: fUICameraFarDistance. One definition, two functions: its dynamic initializer 0x142a82170 and its atexit
// destructor 0x142bcb630.
SettingT<INISettingCollection> fUICameraFarDistance("fUICameraFarDistance:Interface", 15000.0f);
}   // namespace f4m_142a82170

// @f4 0x142a821d0
// `dynamic initializer for 'fUICameraNearDistance''   interface3drenderer.cpp:58
namespace f4m_142a821e0 {
// src: PC_PDB_2019 0x142a821e0: fUICameraNearDistance. One definition, two functions: its dynamic initializer 0x142a821e0 and its atexit
// destructor 0x142bcb670.
SettingT<INISettingCollection> fUICameraNearDistance("fUICameraNearDistance:Interface", 15.0f);
}   // namespace f4m_142a821e0

// @f4 0x142a82240
// Interface3D::`anonymous namespace'::`dynamic initializer for 'fUIMaskRectEdgeSharpness''   interface3drenderer.cpp:77
namespace f4m_142a82250 {
extern "C" __declspec(thread) uint32_t etMemContextS;
extern "C" void SettingT_InitCollection();
extern "C" int atexit_f(void (*fn)());
extern "C" void __cdecl Interface3D_destroy_fUIMaskRectEdgeSharpness();
extern "C" uint8_t DAT_14377c760[];
extern "C" void** SettingT_pCollection;

// Initializes and registers the static INISetting entry.
// src: reasoned name
void RegisterINISetting_142a82250() {
    uint32_t prev = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    ((void (__fastcall *)(void*, void*))((void**)SettingT_pCollection[0])[1])(SettingT_pCollection, &DAT_14377c760);
    etMemContextS = prev;
    atexit_f(Interface3D_destroy_fUIMaskRectEdgeSharpness);
}
}   // namespace f4m_142a82250
