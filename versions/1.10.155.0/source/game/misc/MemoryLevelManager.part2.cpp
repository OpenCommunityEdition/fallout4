#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa3440
// `dynamic initializer for 'bShowCheckMemoryOutput''   memorylevelmanager.cpp:53
namespace f4m_142aa3450 {
// src: PC_PDB_2019 0x142aa3450: bShowCheckMemoryOutput. One definition, two functions: its dynamic initializer 0x142aa3450 and its atexit
// destructor 0x142bdc230.
SettingT<INISettingCollection> bShowCheckMemoryOutput("bShowCheckMemoryOutput:General", false);
}   // namespace f4m_142aa3450

// @f4 0x142aa34c0
// `dynamic initializer for 'uiMemoryLevelBufferSize''   memorylevelmanager.cpp:57
namespace f4m_142aa34d0 {
// src: PC_PDB_2019 0x142aa34d0: uiMemoryLevelBufferSize. One definition, two functions: its dynamic initializer 0x142aa34d0 and its atexit
// destructor 0x142bdc270.
SettingT<INISettingCollection> uiMemoryLevelBufferSize("uiMemoryLevelBufferSize:General", 10485760u);
}   // namespace f4m_142aa34d0

// @f4 0x142aa3520
// `dynamic initializer for 'uiMemoryLevelIdle''   memorylevelmanager.cpp:55
namespace f4m_142aa3530 {
// src: PC_PDB_2019 0x142aa3530: uiMemoryLevelIdle. One definition, two functions: its dynamic initializer 0x142aa3530 and its atexit
// destructor 0x142bdc2b0.
SettingT<INISettingCollection> uiMemoryLevelIdle("uiMemoryLevelIdle:General", 104857600u);
}   // namespace f4m_142aa3530

// @f4 0x142aa3580
// `dynamic initializer for 'uiMemoryLevelIdleCritical''   memorylevelmanager.cpp:56
namespace f4m_142aa3590 {
// src: PC_PDB_2019 0x142aa3590: uiMemoryLevelIdleCritical. One definition, two functions: its dynamic initializer 0x142aa3590 and its atexit
// destructor 0x142bdc2f0.
SettingT<INISettingCollection> uiMemoryLevelIdleCritical("uiMemoryLevelIdleCritical:General", 26214400u);
}   // namespace f4m_142aa3590

// @f4 0x142aa35e0
// `dynamic initializer for 'uiMemoryLevelLoading''   memorylevelmanager.cpp:54
namespace f4m_142aa35f0 {
// src: PC_PDB_2019 0x142aa35f0: uiMemoryLevelLoading. One definition, two functions: its dynamic initializer 0x142aa35f0 and its atexit
// destructor 0x142bdc330.
SettingT<INISettingCollection> uiMemoryLevelLoading("uiMemoryLevelLoading:General", 419430400u);
}   // namespace f4m_142aa35f0

// @f4 0x142aa3640
// `dynamic initializer for 'uiMemoryLevelNumPasses''   memorylevelmanager.cpp:58
namespace f4m_142aa3650 {
// src: PC_PDB_2019 0x142aa3650: uiMemoryLevelNumPasses. One definition, two functions: its dynamic initializer 0x142aa3650 and its atexit
// destructor 0x142bdc370.
SettingT<INISettingCollection> uiMemoryLevelNumPasses("uiMemoryLevelNumPasses:General", 3u);
}   // namespace f4m_142aa3650

// @f4 0x142bdc220
// `dynamic atexit destructor for 'bShowCheckMemoryOutput''
namespace f4m_142bdc230 {
// src: PC_PDB_2019 0x142aa3450: bShowCheckMemoryOutput. One definition, two functions: its dynamic initializer 0x142aa3450 and its atexit
// destructor 0x142bdc230.
SettingT<INISettingCollection> bShowCheckMemoryOutput("bShowCheckMemoryOutput:General", false);
}   // namespace f4m_142bdc230

// @f4 0x142bdc260
// `dynamic atexit destructor for 'uiMemoryLevelBufferSize''
namespace f4m_142bdc270 {
// src: PC_PDB_2019 0x142aa34d0: uiMemoryLevelBufferSize. One definition, two functions: its dynamic initializer 0x142aa34d0 and its atexit
// destructor 0x142bdc270.
SettingT<INISettingCollection> uiMemoryLevelBufferSize("uiMemoryLevelBufferSize:General", 10485760u);
}   // namespace f4m_142bdc270

// @f4 0x142bdc2a0
// `dynamic atexit destructor for 'uiMemoryLevelIdle''
namespace f4m_142bdc2b0 {
// src: PC_PDB_2019 0x142aa3530: uiMemoryLevelIdle. One definition, two functions: its dynamic initializer 0x142aa3530 and its atexit
// destructor 0x142bdc2b0.
SettingT<INISettingCollection> uiMemoryLevelIdle("uiMemoryLevelIdle:General", 104857600u);
}   // namespace f4m_142bdc2b0

// @f4 0x142bdc2e0
// `dynamic atexit destructor for 'uiMemoryLevelIdleCritical''
namespace f4m_142bdc2f0 {
// src: PC_PDB_2019 0x142aa3590: uiMemoryLevelIdleCritical. One definition, two functions: its dynamic initializer 0x142aa3590 and its atexit
// destructor 0x142bdc2f0.
SettingT<INISettingCollection> uiMemoryLevelIdleCritical("uiMemoryLevelIdleCritical:General", 26214400u);
}   // namespace f4m_142bdc2f0

// @f4 0x142bdc320
// `dynamic atexit destructor for 'uiMemoryLevelLoading''
namespace f4m_142bdc330 {
// src: PC_PDB_2019 0x142aa35f0: uiMemoryLevelLoading. One definition, two functions: its dynamic initializer 0x142aa35f0 and its atexit
// destructor 0x142bdc330.
SettingT<INISettingCollection> uiMemoryLevelLoading("uiMemoryLevelLoading:General", 419430400u);
}   // namespace f4m_142bdc330

// @f4 0x142bdc360
// `dynamic atexit destructor for 'uiMemoryLevelNumPasses''
namespace f4m_142bdc370 {
// src: PC_PDB_2019 0x142aa3650: uiMemoryLevelNumPasses. One definition, two functions: its dynamic initializer 0x142aa3650 and its atexit
// destructor 0x142bdc370.
SettingT<INISettingCollection> uiMemoryLevelNumPasses("uiMemoryLevelNumPasses:General", 3u);
}   // namespace f4m_142bdc370
