#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "Setting.h"

// @f4 0x142bfec60
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureD
namespace f4m_142bfec70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bfec70

// @f4 0x142bfec70
// BSGraphics::`dynamic atexit destructor for 'InputLayoutLock''
namespace f4m_142bfec80 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION BSGraphics_InputLayoutLock;

void BSGraphics_destroy_InputLayoutLock()
{
    DeleteCriticalSection(&BSGraphics_InputLayoutLock);
}
}   // namespace f4m_142bfec80

// @f4 0x142bfec80
// NVHBAO::`dynamic atexit destructor for 'bBackgroundAOEnable''
namespace f4m_142bfec90 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBackgroundAOEnable;

void NVHBAO_destroy_bBackgroundAOEnable()
{
    NVHBAO_bBackgroundAOEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfec90

// @f4 0x142bfecd0
// NVHBAO::`dynamic atexit destructor for 'bBlurEnable''
namespace f4m_142bfece0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurEnable;

void NVHBAO_destroy_bBlurEnable()
{
    NVHBAO_bBlurEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfece0

// @f4 0x142bfed20
// NVHBAO::`dynamic atexit destructor for 'bBlurSharpnessProfileEnable''
namespace f4m_142bfed30 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bBlurSharpnessProfileEnable;

void NVHBAO_destroy_bBlurSharpnessProfileEnable()
{
    NVHBAO_bBlurSharpnessProfileEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfed30

// @f4 0x142bfed70
// NVHBAO::`dynamic atexit destructor for 'bDepthThresholdEnable''
namespace f4m_142bfed80 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bDepthThresholdEnable;

void NVHBAO_destroy_bDepthThresholdEnable()
{
    NVHBAO_bDepthThresholdEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfed80

// @f4 0x142bfedc0
// NVHBAO::`dynamic atexit destructor for 'bEnable''
namespace f4m_142bfedd0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_bEnable;

void NVHBAO_destroy_bEnable()
{
    NVHBAO_bEnable.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfedd0

// @f4 0x142bfee10
// BSGraphics::`dynamic atexit destructor for 'bShaderCache''
namespace f4m_142bfee20 {
// src: placeholder name BSGraphics_destroy_bShaderCache (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bfee20)

extern SettingT<INISettingCollection> BSGraphics_bShaderCache;

void BSGraphics_destroy_bShaderCache()
{
    BSGraphics_bShaderCache.~SettingT();
}
}   // namespace f4m_142bfee20

// @f4 0x142bfee60
// NVHBAO::`dynamic atexit destructor for 'eBlurRadius''
namespace f4m_142bfee70 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_eBlurRadius;

void NVHBAO_destroy_eBlurRadius()
{
    NVHBAO_eBlurRadius.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfee70

// @f4 0x142bfeeb0
// NVHBAO::`dynamic atexit destructor for 'eDepthClampMode''
namespace f4m_142bfeec0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_eDepthClampMode;

void NVHBAO_destroy_eDepthClampMode()
{
    NVHBAO_eDepthClampMode.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfeec0

// @f4 0x142bfef00
// NVHBAO::`dynamic atexit destructor for 'fBackgroundAOViewDepth''
namespace f4m_142bfef10 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBackgroundAOViewDepth;

void NVHBAO_destroy_fBackgroundAOViewDepth()
{
    NVHBAO_fBackgroundAOViewDepth.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfef10

// @f4 0x142bfef50
// NVHBAO::`dynamic atexit destructor for 'fBias''
namespace f4m_142bfef60 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBias;

void NVHBAO_destroy_fBias()
{
    NVHBAO_fBias.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfef60

// @f4 0x142bfefa0
// NVHBAO::`dynamic atexit destructor for 'fBlurSharpness''
namespace f4m_142bfefb0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

extern SettingT<INIPrefSettingCollection> NVHBAO_fBlurSharpness;

void NVHBAO_destroy_fBlurSharpness()
{
    NVHBAO_fBlurSharpness.~SettingT<INIPrefSettingCollection>();
}
}   // namespace f4m_142bfefb0
