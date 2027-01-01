#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142bfeff0
// NVHBAO::`dynamic atexit destructor for 'fBlurSharpnessProfileBackgroundViewDepth''
namespace f4m_142bff000 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpnessProfileBackgroundViewDepth;

void NVHBAO_destroy_fBlurSharpnessProfileBackgroundViewDepth()
{
    NVHBAO_fBlurSharpnessProfileBackgroundViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff000

// @f4 0x142bff040
// NVHBAO::`dynamic atexit destructor for 'fBlurSharpnessProfileForegroundSharpnessScale''
namespace f4m_142bff050 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale;

void NVHBAO_destroy_fBlurSharpnessProfileForegroundSharpnessScale()
{
    NVHBAO_fBlurSharpnessProfileForegroundSharpnessScale.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff050

// @f4 0x142bff090
// NVHBAO::`dynamic atexit destructor for 'fBlurSharpnessProfileForegroundViewDepth''
namespace f4m_142bff0a0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpnessProfileForegroundViewDepth;

void NVHBAO_destroy_fBlurSharpnessProfileForegroundViewDepth()
{
    NVHBAO_fBlurSharpnessProfileForegroundViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff0a0

// @f4 0x142bff0e0
// NVHBAO::`dynamic atexit destructor for 'fCoarseAO''
namespace f4m_142bff0f0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fCoarseAO;

void NVHBAO_destroy_fCoarseAO()
{
    NVHBAO_fCoarseAO.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff0f0

// @f4 0x142bff130
// NVHBAO::`dynamic atexit destructor for 'fDepthThresholdMaxViewDepth''
namespace f4m_142bff140 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fDepthThresholdMaxViewDepth;

void NVHBAO_destroy_fDepthThresholdMaxViewDepth()
{
    NVHBAO_fDepthThresholdMaxViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff140

// @f4 0x142bff180
// NVHBAO::`dynamic atexit destructor for 'fDepthThresholdSharpness''
namespace f4m_142bff190 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fDepthThresholdSharpness;

void NVHBAO_destroy_fDepthThresholdSharpness()
{
    NVHBAO_fDepthThresholdSharpness.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff190

// @f4 0x142bff1d0
// NVHBAO::`dynamic atexit destructor for 'fDetailAO''
namespace f4m_142bff1e0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fDetailAO;

void NVHBAO_destroy_fDetailAO()
{
    NVHBAO_fDetailAO.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff1e0

// @f4 0x142bff220
// NVHBAO::`dynamic atexit destructor for 'fPowerExponent''
namespace f4m_142bff230 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fPowerExponent;

void NVHBAO_destroy_fPowerExponent()
{
    NVHBAO_fPowerExponent.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff230

// @f4 0x142bff270
// NVHBAO::`dynamic atexit destructor for 'fRadius''
namespace f4m_142bff280 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fRadius;

void NVHBAO_destroy_fRadius()
{
    NVHBAO_fRadius.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bff280

// @f4 0x142bff2c0
// BSGraphics::`dynamic atexit destructor for 'gRenderer''
namespace f4m_142bff2d0 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION DAT_1461e2e90;

void BSGraphics_destroy_gRenderer()
{
    DeleteCriticalSection(&DAT_1461e2e90);
}
}   // namespace f4m_142bff2d0

// @f4 0x142bff2d0
// BSGraphics::`dynamic atexit destructor for 'strShaderIDPath''
namespace f4m_142bff2e0 {
// src: placeholder name BSGraphics_destroy_strShaderIDPath (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff2e0)

extern SettingT<INISettingCollection> BSGraphics_strShaderIDPath;

void BSGraphics_destroy_strShaderIDPath()
{
    BSGraphics_strShaderIDPath.~SettingT();
}
}   // namespace f4m_142bff2e0
