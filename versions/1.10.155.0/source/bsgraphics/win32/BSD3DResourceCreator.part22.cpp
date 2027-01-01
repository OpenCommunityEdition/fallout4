#include "f4_common.h"
#include "Setting.h"
#include "BSTArray.h"
#include <intrin.h>

// @f4 0x142bff8f0
// `dynamic atexit destructor for 'iMaxNumberOfCopiesPerFrame''
namespace f4m_142bff900 {
// src: placeholder name destroy_iMaxNumberOfCopiesPerFrame (dynamic atexit destructor of an INI setting; PC_PDB_2019 0x142bff900)

extern SettingT<INISettingCollection> iMaxNumberOfCopiesPerFrame_f;

void destroy_iMaxNumberOfCopiesPerFrame()
{
    iMaxNumberOfCopiesPerFrame_f.~SettingT();
}
}   // namespace f4m_142bff900

// @f4 0x142bff940
// `anonymous namespace'::`dynamic atexit destructor for 'pDeviceProxy''
namespace f4m_142bff950 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_pDeviceProxy()
{
}
}   // namespace f4m_142bff950
