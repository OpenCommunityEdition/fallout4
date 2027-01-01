#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include "Actor.h"
#include <emmintrin.h>

// @f4 0x1401bd490
// BGSVersion::GetCompName   bgsversion.cpp:38
namespace f4m_1401bd4a0 {
// src: the BuildMachine string literal returned by this getter.
const char* GetBuildMachine()
{
    return "\"RKVBGSBUILD08\"";
}
}   // namespace f4m_1401bd4a0

// @f4 0x1401bd4a0
// BGSVersion::GetConfigName   bgsversion.cpp:43
namespace f4m_1401bd4b0 {
// src: the BuildConfiguration string literal returned by this getter.
const char* GetBuildConfiguration()
{
    return "\"Release Final\"";
}
}   // namespace f4m_1401bd4b0

// @f4 0x1401bd4b0
// BGSVersion::GetVersionNumber   bgsversion.cpp:47
namespace f4m_1401bd4c0 {
// src: the BuildVersion string literal returned by this getter.
const char* GetBuildVersion()
{
    return "1.10.163.0";
}
}   // namespace f4m_1401bd4c0

// @f4 0x1401bd4c0
// BGSVersion::GetTargetFileName   bgsversion.cpp:52
namespace f4m_1401bd4d0 {
const char* BGSVersion_GetTargetFileName()
{
    return "Target File Unknown";
}
}   // namespace f4m_1401bd4d0
