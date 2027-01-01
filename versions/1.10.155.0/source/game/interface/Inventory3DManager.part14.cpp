#include "f4_common.h"
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiObject.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "NiPoint3.h"
#include <stddef.h>
#include <float.h>
#include <new>
#include "Setting.h"

// @f4 0x142ac9f30
// `dynamic initializer for 'bShowInventory3D''   inventory3dmanager.cpp:61
namespace f4m_142ac9f40 {
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
}   // namespace f4m_142ac9f40

// @f4 0x142ac9fb0
// `dynamic initializer for 'fInventory3DBoundRadiusMult''   inventory3dmanager.cpp:892
namespace f4m_142ac9fc0 {
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
}   // namespace f4m_142ac9fc0

// @f4 0x142aca020
// `dynamic initializer for 'fInventory3DBoundRadiusScale''   inventory3dmanager.cpp:94
namespace f4m_142aca030 {
// src: PC_PDB_2019 0x142aca030: fInventory3DBoundRadiusScale. One definition, two functions: its dynamic initializer 0x142aca030 and its atexit
// destructor 0x142bf26d0.
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);
}   // namespace f4m_142aca030

// @f4 0x142aca090
// `dynamic initializer for 'fInventory3DItemPosX''   inventory3dmanager.cpp:66
namespace f4m_142aca0a0 {
// src: PC_PDB_2019 0x142aca0a0: fInventory3DItemPosX. One definition, two functions: its dynamic initializer 0x142aca0a0 and its atexit
// destructor 0x142bf2710.
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);
}   // namespace f4m_142aca0a0

// @f4 0x142aca640
// `dynamic initializer for 'fInventory3DItemScreenPosY''   inventory3dmanager.cpp:83
namespace f4m_142aca650 {
// src: PC_PDB_2019 0x142aca650: fInventory3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142aca650 and its atexit
// destructor 0x142bf2a50.
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);
}   // namespace f4m_142aca650

// @f4 0x142aca6b0
// `dynamic initializer for 'fInventory3DItemZoomScale''   inventory3dmanager.cpp:89
namespace f4m_142aca6c0 {
// src: PC_PDB_2019 0x142aca6c0: fInventory3DItemZoomScale. One definition, two functions: its dynamic initializer 0x142aca6c0 and its atexit
// destructor 0x142bf2a90.
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);
}   // namespace f4m_142aca6c0

// @f4 0x142aca720
// `dynamic initializer for 'fInventory3DItemZoomSpeed''   inventory3dmanager.cpp:85
namespace f4m_142aca730 {
// src: PC_PDB_2019 0x142aca730: fInventory3DItemZoomSpeed. One definition, two functions: its dynamic initializer 0x142aca730 and its atexit
// destructor 0x142bf2ad0.
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);
}   // namespace f4m_142aca730

// @f4 0x142bf2640
// `dynamic atexit destructor for 'bShowInventory3D''
namespace f4m_142bf2650 {
// src: PC_PDB_2019 0x142ac9f40: bShowInventory3D. One definition, two functions: its dynamic initializer 0x142ac9f40 and its atexit
// destructor 0x142bf2650.
SettingT<INISettingCollection> bShowInventory3D("bShowInventory3D:Interface", true);
}   // namespace f4m_142bf2650

// @f4 0x142bf2680
// `dynamic atexit destructor for 'fInventory3DBoundRadiusMult''
namespace f4m_142bf2690 {
// src: PC_PDB_2019 0x142ac9fc0: fInventory3DBoundRadiusMult. One definition, two functions: its dynamic initializer 0x142ac9fc0 and its atexit
// destructor 0x142bf2690.
SettingT<INISettingCollection> fInventory3DBoundRadiusMult("fInventory3DBoundRadiusMult:Interface", 0.01f);
}   // namespace f4m_142bf2690

// @f4 0x142bf26c0
// `dynamic atexit destructor for 'fInventory3DBoundRadiusScale''
namespace f4m_142bf26d0 {
// src: PC_PDB_2019 0x142aca030: fInventory3DBoundRadiusScale. One definition, two functions: its dynamic initializer 0x142aca030 and its atexit
// destructor 0x142bf26d0.
SettingT<INISettingCollection> fInventory3DBoundRadiusScale("fInventory3DBoundRadiusScale:Interface", 12.5f);
}   // namespace f4m_142bf26d0

// @f4 0x142bf2700
// `dynamic atexit destructor for 'fInventory3DItemPosX''
namespace f4m_142bf2710 {
// src: PC_PDB_2019 0x142aca0a0: fInventory3DItemPosX. One definition, two functions: its dynamic initializer 0x142aca0a0 and its atexit
// destructor 0x142bf2710.
SettingT<INISettingCollection> fInventory3DItemPosX("fInventory3DItemPosX:Interface", 0.0f);
}   // namespace f4m_142bf2710

// @f4 0x142bf2740
// `dynamic atexit destructor for 'fInventory3DItemPosXWide''
namespace f4m_142bf2750 {
// src: PC_PDB_2019 0x142aca110: fInventory3DItemPosXWide. One definition, two functions: its dynamic initializer 0x142aca110 and its atexit
// destructor 0x142bf2750.
SettingT<INISettingCollection> fInventory3DItemPosXWide("fInventory3DItemPosXWide:Interface", 0.0f);
}   // namespace f4m_142bf2750

// @f4 0x142bf2780
// `dynamic atexit destructor for 'fInventory3DItemPosY''
namespace f4m_142bf2790 {
// src: PC_PDB_2019 0x142aca180: fInventory3DItemPosY. One definition, two functions: its dynamic initializer 0x142aca180 and its atexit
// destructor 0x142bf2790.
SettingT<INISettingCollection> fInventory3DItemPosY("fInventory3DItemPosY:Interface", 120.0f);
}   // namespace f4m_142bf2790

// @f4 0x142bf27c0
// `dynamic atexit destructor for 'fInventory3DItemPosYOffset''
namespace f4m_142bf27d0 {
// src: PC_PDB_2019 0x142aca1f0: fInventory3DItemPosYOffset. One definition, two functions: its dynamic initializer 0x142aca1f0 and its atexit
// destructor 0x142bf27d0.
SettingT<INISettingCollection> fInventory3DItemPosYOffset("fInventory3DItemPosYOffset:Interface", -40.0f);
}   // namespace f4m_142bf27d0

// @f4 0x142bf2800
// `dynamic atexit destructor for 'fInventory3DItemPosYWide''
namespace f4m_142bf2810 {
// src: PC_PDB_2019 0x142aca260: fInventory3DItemPosYWide. One definition, two functions: its dynamic initializer 0x142aca260 and its atexit
// destructor 0x142bf2810.
SettingT<INISettingCollection> fInventory3DItemPosYWide("fInventory3DItemPosYWide:Interface", 45.0f);
}   // namespace f4m_142bf2810

// @f4 0x142bf2840
// `dynamic atexit destructor for 'fInventory3DItemPosZ''
namespace f4m_142bf2850 {
// src: PC_PDB_2019 0x142aca2d0: fInventory3DItemPosZ. One definition, two functions: its dynamic initializer 0x142aca2d0 and its atexit
// destructor 0x142bf2850.
SettingT<INISettingCollection> fInventory3DItemPosZ("fInventory3DItemPosZ:Interface", 0.0f);
}   // namespace f4m_142bf2850

// @f4 0x142bf2880
// `dynamic atexit destructor for 'fInventory3DItemPosZOffset''
namespace f4m_142bf2890 {
// src: PC_PDB_2019 0x142aca340: fInventory3DItemPosZOffset. One definition, two functions: its dynamic initializer 0x142aca340 and its atexit
// destructor 0x142bf2890.
SettingT<INISettingCollection> fInventory3DItemPosZOffset("fInventory3DItemPosZOffset:Interface", 40.0f);
}   // namespace f4m_142bf2890

// @f4 0x142bf28c0
// `dynamic atexit destructor for 'fInventory3DItemPosZWide''
namespace f4m_142bf28d0 {
// src: PC_PDB_2019 0x142aca3b0: fInventory3DItemPosZWide. One definition, two functions: its dynamic initializer 0x142aca3b0 and its atexit
// destructor 0x142bf28d0.
SettingT<INISettingCollection> fInventory3DItemPosZWide("fInventory3DItemPosZWide:Interface", 0.0f);
}   // namespace f4m_142bf28d0

// @f4 0x142bf2900
// `dynamic atexit destructor for 'fInventory3DItemRotMouseSpeed''
namespace f4m_142bf2910 {
// src: PC_PDB_2019 0x142aca420: fInventory3DItemRotMouseSpeed. One definition, two functions: its dynamic initializer 0x142aca420 and its atexit
// destructor 0x142bf2910.
SettingT<INISettingCollection> fInventory3DItemRotMouseSpeed("fInventory3DItemRotMouseSpeed:Interface", 5.0f);
}   // namespace f4m_142bf2910

// @f4 0x142bf2940
// `dynamic atexit destructor for 'fInventory3DItemRotSpeed''
namespace f4m_142bf2950 {
// src: PC_PDB_2019 0x142aca490: fInventory3DItemRotSpeed. One definition, two functions: its dynamic initializer 0x142aca490 and its atexit
// destructor 0x142bf2950.
SettingT<INISettingCollection> fInventory3DItemRotSpeed("fInventory3DItemRotSpeed:Interface", 1.5f);
}   // namespace f4m_142bf2950

// @f4 0x142bf2980
// `dynamic atexit destructor for 'fInventory3DItemScale''
namespace f4m_142bf2990 {
// src: PC_PDB_2019 0x142aca500: fInventory3DItemScale. One definition, two functions: its dynamic initializer 0x142aca500 and its atexit
// destructor 0x142bf2990.
SettingT<INISettingCollection> fInventory3DItemScale("fInventory3DItemPosScale:Interface", 1.87f);
}   // namespace f4m_142bf2990

// @f4 0x142bf29c0
// `dynamic atexit destructor for 'fInventory3DItemScaleWide''
namespace f4m_142bf29d0 {
// src: PC_PDB_2019 0x142aca570: fInventory3DItemScaleWide. One definition, two functions: its dynamic initializer 0x142aca570 and its atexit
// destructor 0x142bf29d0.
SettingT<INISettingCollection> fInventory3DItemScaleWide("fInventory3DItemPosScaleWide:Interface", 1.5f);
}   // namespace f4m_142bf29d0

// @f4 0x142bf2a00
// `dynamic atexit destructor for 'fInventory3DItemScreenPosX''
namespace f4m_142bf2a10 {
// src: PC_PDB_2019 0x142aca5e0: fInventory3DItemScreenPosX. One definition, two functions: its dynamic initializer 0x142aca5e0 and its atexit
// destructor 0x142bf2a10.
SettingT<INISettingCollection> fInventory3DItemScreenPosX("fInventory3DItemScreenPosX:Interface", 0.5f);
}   // namespace f4m_142bf2a10

// @f4 0x142bf2a40
// `dynamic atexit destructor for 'fInventory3DItemScreenPosY''
namespace f4m_142bf2a50 {
// src: PC_PDB_2019 0x142aca650: fInventory3DItemScreenPosY. One definition, two functions: its dynamic initializer 0x142aca650 and its atexit
// destructor 0x142bf2a50.
SettingT<INISettingCollection> fInventory3DItemScreenPosY("fInventory3DItemScreenPosY:Interface", 0.5f);
}   // namespace f4m_142bf2a50

// @f4 0x142bf2a80
// `dynamic atexit destructor for 'fInventory3DItemZoomScale''
namespace f4m_142bf2a90 {
// src: PC_PDB_2019 0x142aca6c0: fInventory3DItemZoomScale. One definition, two functions: its dynamic initializer 0x142aca6c0 and its atexit
// destructor 0x142bf2a90.
SettingT<INISettingCollection> fInventory3DItemZoomScale("fInventory3DItemZoomScale:Interface", 2.25f);
}   // namespace f4m_142bf2a90

// @f4 0x142bf2ac0
// `dynamic atexit destructor for 'fInventory3DItemZoomSpeed''
namespace f4m_142bf2ad0 {
// src: PC_PDB_2019 0x142aca730: fInventory3DItemZoomSpeed. One definition, two functions: its dynamic initializer 0x142aca730 and its atexit
// destructor 0x142bf2ad0.
SettingT<INISettingCollection> fInventory3DItemZoomSpeed("fInventory3DItemZoomSpeed:Interface", 1.5f);
}   // namespace f4m_142bf2ad0

// @f4 0x142bf2b00
// `dynamic atexit destructor for 'fInventory3DItemZoomX''
namespace f4m_142bf2b10 {
// src: PC_PDB_2019 0x142aca7a0: fInventory3DItemZoomX. One definition, two functions: its dynamic initializer 0x142aca7a0 and its atexit
// destructor 0x142bf2b10.
SettingT<INISettingCollection> fInventory3DItemZoomX("fInventory3DItemZoomX:Interface", 0.0f);
}   // namespace f4m_142bf2b10

// @f4 0x142bf2b40
// `dynamic atexit destructor for 'fInventory3DItemZoomY''
namespace f4m_142bf2b50 {
// src: PC_PDB_2019 0x142aca810: fInventory3DItemZoomY. One definition, two functions: its dynamic initializer 0x142aca810 and its atexit
// destructor 0x142bf2b50.
SettingT<INISettingCollection> fInventory3DItemZoomY("fInventory3DItemZoomY:Interface", -500.0f);
}   // namespace f4m_142bf2b50

// @f4 0x142bf2b80
// `dynamic atexit destructor for 'fInventory3DItemZoomZ''
namespace f4m_142bf2b90 {
// src: PC_PDB_2019 0x142aca880: fInventory3DItemZoomZ. One definition, two functions: its dynamic initializer 0x142aca880 and its atexit
// destructor 0x142bf2b90.
SettingT<INISettingCollection> fInventory3DItemZoomZ("fInventory3DItemZoomZ:Interface", 0.0f);
}   // namespace f4m_142bf2b90

// @f4 0x142bf2bc0
// `dynamic atexit destructor for 'fInventory3DMaxScreenThreshold''
namespace f4m_142bf2bd0 {
// src: PC_PDB_2019 0x142aca8f0: fInventory3DMaxScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca8f0 and its atexit
// destructor 0x142bf2bd0.
SettingT<INISettingCollection> fInventory3DMaxScreenThreshold("fInventory3DMaxScreenThreshold:Interface", 0.7f);
}   // namespace f4m_142bf2bd0

// @f4 0x142bf2c00
// `dynamic atexit destructor for 'fInventory3DMinScreenThreshold''
namespace f4m_142bf2c10 {
// src: PC_PDB_2019 0x142aca960: fInventory3DMinScreenThreshold. One definition, two functions: its dynamic initializer 0x142aca960 and its atexit
// destructor 0x142bf2c10.
SettingT<INISettingCollection> fInventory3DMinScreenThreshold("fInventory3DMinScreenThreshold:Interface", 0.25f);
}   // namespace f4m_142bf2c10

// @f4 0x142bf2c40
// `dynamic atexit destructor for 'fInventory3DTransitionTime''
namespace f4m_142bf2c50 {
// src: PC_PDB_2019 0x142aca9d0: fInventory3DTransitionTime. One definition, two functions: its dynamic initializer 0x142aca9d0 and its atexit
// destructor 0x142bf2c50.
SettingT<INISettingCollection> fInventory3DTransitionTime("fInventory3DTransitionTime:Interface", 0.0f);
}   // namespace f4m_142bf2c50

// @f4 0x142bf2c80
// `dynamic atexit destructor for 'fInventoryLight2DiffuseColorB''
namespace f4m_142bf2c90 {
// src: PC_PDB_2019 0x142acaa40: fInventoryLight2DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaa40 and its atexit
// destructor 0x142bf2c90.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorB("fInventoryLight2DiffuseColorB:Interface", 1.0f);
}   // namespace f4m_142bf2c90

// @f4 0x142bf2cc0
// `dynamic atexit destructor for 'fInventoryLight2DiffuseColorG''
namespace f4m_142bf2cd0 {
// src: PC_PDB_2019 0x142acaab0: fInventoryLight2DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaab0 and its atexit
// destructor 0x142bf2cd0.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorG("fInventoryLight2DiffuseColorG:Interface", 1.0f);
}   // namespace f4m_142bf2cd0

// @f4 0x142bf2d00
// `dynamic atexit destructor for 'fInventoryLight2DiffuseColorR''
namespace f4m_142bf2d10 {
// src: PC_PDB_2019 0x142acab20: fInventoryLight2DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acab20 and its atexit
// destructor 0x142bf2d10.
SettingT<INISettingCollection> fInventoryLight2DiffuseColorR("fInventoryLight2DiffuseColorR:Interface", 1.0f);
}   // namespace f4m_142bf2d10

// @f4 0x142bf2d40
// `dynamic atexit destructor for 'fInventoryLight2DimmerValue''
namespace f4m_142bf2d50 {
// src: PC_PDB_2019 0x142acab90: fInventoryLight2DimmerValue. One definition, two functions: its dynamic initializer 0x142acab90 and its atexit
// destructor 0x142bf2d50.
SettingT<INISettingCollection> fInventoryLight2DimmerValue("fInventoryLight2DimmerValue:Interface", 2.25f);
}   // namespace f4m_142bf2d50

// @f4 0x142bf2d80
// `dynamic atexit destructor for 'fInventoryLight2Radius''
namespace f4m_142bf2d90 {
// src: PC_PDB_2019 0x142acac00: fInventoryLight2Radius. One definition, two functions: its dynamic initializer 0x142acac00 and its atexit
// destructor 0x142bf2d90.
SettingT<INISettingCollection> fInventoryLight2Radius("fInventoryLight2Radius:Interface", 2000.0f);
}   // namespace f4m_142bf2d90

// @f4 0x142bf2dc0
// `dynamic atexit destructor for 'fInventoryLight3DiffuseColorB''
namespace f4m_142bf2dd0 {
// src: PC_PDB_2019 0x142acac70: fInventoryLight3DiffuseColorB. One definition, two functions: its dynamic initializer 0x142acac70 and its atexit
// destructor 0x142bf2dd0.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorB("fInventoryLight3DiffuseColorB:Interface", 0.63f);
}   // namespace f4m_142bf2dd0

// @f4 0x142bf2e00
// `dynamic atexit destructor for 'fInventoryLight3DiffuseColorG''
namespace f4m_142bf2e10 {
// src: PC_PDB_2019 0x142acace0: fInventoryLight3DiffuseColorG. One definition, two functions: its dynamic initializer 0x142acace0 and its atexit
// destructor 0x142bf2e10.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorG("fInventoryLight3DiffuseColorG:Interface", 0.67f);
}   // namespace f4m_142bf2e10

// @f4 0x142bf2e40
// `dynamic atexit destructor for 'fInventoryLight3DiffuseColorR''
namespace f4m_142bf2e50 {
// src: PC_PDB_2019 0x142acad50: fInventoryLight3DiffuseColorR. One definition, two functions: its dynamic initializer 0x142acad50 and its atexit
// destructor 0x142bf2e50.
SettingT<INISettingCollection> fInventoryLight3DiffuseColorR("fInventoryLight3DiffuseColorR:Interface", 0.71f);
}   // namespace f4m_142bf2e50

// @f4 0x142bf2e80
// `dynamic atexit destructor for 'fInventoryLight3DimmerValue''
namespace f4m_142bf2e90 {
// src: PC_PDB_2019 0x142acadc0: fInventoryLight3DimmerValue. One definition, two functions: its dynamic initializer 0x142acadc0 and its atexit
// destructor 0x142bf2e90.
SettingT<INISettingCollection> fInventoryLight3DimmerValue("fInventoryLight3DimmerValue:Interface", 2.5f);
}   // namespace f4m_142bf2e90

// @f4 0x142bf2ec0
// `dynamic atexit destructor for 'fInventoryLight3Radius''
namespace f4m_142bf2ed0 {
// src: PC_PDB_2019 0x142acae30: fInventoryLight3Radius. One definition, two functions: its dynamic initializer 0x142acae30 and its atexit
// destructor 0x142bf2ed0.
SettingT<INISettingCollection> fInventoryLight3Radius("fInventoryLight3Radius:Interface", 1800.0f);
}   // namespace f4m_142bf2ed0

// @f4 0x142bf2f00
// `dynamic atexit destructor for 'fInventoryLightDiffuseColorB''
namespace f4m_142bf2f10 {
// src: PC_PDB_2019 0x142acaea0: fInventoryLightDiffuseColorB. One definition, two functions: its dynamic initializer 0x142acaea0 and its atexit
// destructor 0x142bf2f10.
SettingT<INISettingCollection> fInventoryLightDiffuseColorB("fInventoryLightDiffuseColorB:Interface", 0.785f);
}   // namespace f4m_142bf2f10

// @f4 0x142bf2f40
// `dynamic atexit destructor for 'fInventoryLightDiffuseColorG''
namespace f4m_142bf2f50 {
// src: PC_PDB_2019 0x142acaf10: fInventoryLightDiffuseColorG. One definition, two functions: its dynamic initializer 0x142acaf10 and its atexit
// destructor 0x142bf2f50.
SettingT<INISettingCollection> fInventoryLightDiffuseColorG("fInventoryLightDiffuseColorG:Interface", 0.758f);
}   // namespace f4m_142bf2f50

// @f4 0x142bf2f80
// `dynamic atexit destructor for 'fInventoryLightDiffuseColorR''
namespace f4m_142bf2f90 {
// src: PC_PDB_2019 0x142acaf80: fInventoryLightDiffuseColorR. One definition, two functions: its dynamic initializer 0x142acaf80 and its atexit
// destructor 0x142bf2f90.
SettingT<INISettingCollection> fInventoryLightDiffuseColorR("fInventoryLightDiffuseColorR:Interface", 0.641f);
}   // namespace f4m_142bf2f90

// @f4 0x142bf2fc0
// `dynamic atexit destructor for 'fInventoryLightDimmerValue''
namespace f4m_142bf2fd0 {
// src: PC_PDB_2019 0x142acaff0: fInventoryLightDimmerValue. One definition, two functions: its dynamic initializer 0x142acaff0 and its atexit
// destructor 0x142bf2fd0.
SettingT<INISettingCollection> fInventoryLightDimmerValue("fInventoryLightDimmerValue:Interface", 7.0f);
}   // namespace f4m_142bf2fd0

// @f4 0x142bf3000
// `dynamic atexit destructor for 'fInventoryLightRadius''
namespace f4m_142bf3010 {
// src: PC_PDB_2019 0x142acb060: fInventoryLightRadius. One definition, two functions: its dynamic initializer 0x142acb060 and its atexit
// destructor 0x142bf3010.
SettingT<INISettingCollection> fInventoryLightRadius("fInventoryLightRadius:Interface", 2400.0f);
}   // namespace f4m_142bf3010

// @f4 0x142bf3040
// `dynamic atexit destructor for 'fInventoryMenuLight2X''
namespace f4m_142bf3050 {
// src: PC_PDB_2019 0x142acb0d0: fInventoryMenuLight2X. One definition, two functions: its dynamic initializer 0x142acb0d0 and its atexit
// destructor 0x142bf3050.
SettingT<INISettingCollection> fInventoryMenuLight2X("fInventoryMenuLight2X:Interface", 500.0f);
}   // namespace f4m_142bf3050

// @f4 0x142bf3080
// `dynamic atexit destructor for 'fInventoryMenuLight2Y''
namespace f4m_142bf3090 {
// src: PC_PDB_2019 0x142acb140: fInventoryMenuLight2Y. One definition, two functions: its dynamic initializer 0x142acb140 and its atexit
// destructor 0x142bf3090.
SettingT<INISettingCollection> fInventoryMenuLight2Y("fInventoryMenuLight2Y:Interface", -250.0f);
}   // namespace f4m_142bf3090

// @f4 0x142bf30c0
// `dynamic atexit destructor for 'fInventoryMenuLight2Z''
namespace f4m_142bf30d0 {
// src: PC_PDB_2019 0x142acb1b0: fInventoryMenuLight2Z. One definition, two functions: its dynamic initializer 0x142acb1b0 and its atexit
// destructor 0x142bf30d0.
SettingT<INISettingCollection> fInventoryMenuLight2Z("fInventoryMenuLight2Z:Interface", 400.0f);
}   // namespace f4m_142bf30d0

// @f4 0x142bf3100
// `dynamic atexit destructor for 'fInventoryMenuLight3X''
namespace f4m_142bf3110 {
// src: PC_PDB_2019 0x142acb220: fInventoryMenuLight3X. One definition, two functions: its dynamic initializer 0x142acb220 and its atexit
// destructor 0x142bf3110.
SettingT<INISettingCollection> fInventoryMenuLight3X("fInventoryMenuLight3X:Interface", -650.0f);
}   // namespace f4m_142bf3110

// @f4 0x142bf3140
// `dynamic atexit destructor for 'fInventoryMenuLight3Y''
namespace f4m_142bf3150 {
// src: PC_PDB_2019 0x142acb290: fInventoryMenuLight3Y. One definition, two functions: its dynamic initializer 0x142acb290 and its atexit
// destructor 0x142bf3150.
SettingT<INISettingCollection> fInventoryMenuLight3Y("fInventoryMenuLight3Y:Interface", -512.0f);
}   // namespace f4m_142bf3150

// @f4 0x142bf3180
// `dynamic atexit destructor for 'fInventoryMenuLight3Z''
namespace f4m_142bf3190 {
// src: PC_PDB_2019 0x142acb300: fInventoryMenuLight3Z. One definition, two functions: its dynamic initializer 0x142acb300 and its atexit
// destructor 0x142bf3190.
SettingT<INISettingCollection> fInventoryMenuLight3Z("fInventoryMenuLight3Z:Interface", -300.0f);
}   // namespace f4m_142bf3190

// @f4 0x142bf31c0
// `dynamic atexit destructor for 'fInventoryMenuLightX''
namespace f4m_142bf31d0 {
// src: PC_PDB_2019 0x142acb370: fInventoryMenuLightX. One definition, two functions: its dynamic initializer 0x142acb370 and its atexit
// destructor 0x142bf31d0.
SettingT<INISettingCollection> fInventoryMenuLightX("fInventoryMenuLightX:Interface", -300.0f);
}   // namespace f4m_142bf31d0

// @f4 0x142bf3200
// `dynamic atexit destructor for 'fInventoryMenuLightY''
namespace f4m_142bf3210 {
// src: PC_PDB_2019 0x142acb3e0: fInventoryMenuLightY. One definition, two functions: its dynamic initializer 0x142acb3e0 and its atexit
// destructor 0x142bf3210.
SettingT<INISettingCollection> fInventoryMenuLightY("fInventoryMenuLightY:Interface", 600.0f);
}   // namespace f4m_142bf3210

// @f4 0x142bf3240
// `dynamic atexit destructor for 'fInventoryMenuLightZ''
namespace f4m_142bf3250 {
// src: PC_PDB_2019 0x142acb450: fInventoryMenuLightZ. One definition, two functions: its dynamic initializer 0x142acb450 and its atexit
// destructor 0x142bf3250.
SettingT<INISettingCollection> fInventoryMenuLightZ("fInventoryMenuLightZ:Interface", 460.0f);
}   // namespace f4m_142bf3250

// @f4 0x142bf3280
// `dynamic atexit destructor for 'fModOffset''
namespace f4m_142bf3290 {
// src: PC_PDB_2019 0x142acb4e0: fModOffset. One definition, two functions: its dynamic initializer 0x142acb4e0 and its atexit
// destructor 0x142bf3290.
SettingT<INISettingCollection> fModOffset("fModOffset:Interface", 5.0f);
}   // namespace f4m_142bf3290

// @f4 0x142bf32c0
// `dynamic atexit destructor for 'fModZoom''
namespace f4m_142bf32d0 {
// src: PC_PDB_2019 0x142acb550: fModZoom. One definition, two functions: its dynamic initializer 0x142acb550 and its atexit
// destructor 0x142bf32d0.
SettingT<INISettingCollection> fModZoom("fModZoom:Interface", 0.8f);
}   // namespace f4m_142bf32d0
