#include "f4_common.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <stdarg.h>
#include <stdio.h>

// @f4 0x140046d80
// PluginsFile::Backup   bgspluginsfile_win32.cpp:44
namespace f4m_140046d80 {
// Always false (a trivial override).
bool PluginsFile_Backup()
{
    return false;
}
}   // namespace f4m_140046d80

// @f4 0x140046d90
// PluginsFile::Restore   bgspluginsfile_win32.cpp:52
namespace f4m_140046d90 {
// Always false (a trivial override).
bool PluginsFile_Restore()
{
    return false;
}
}   // namespace f4m_140046d90
