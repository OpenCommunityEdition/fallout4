#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a64990
// `dynamic initializer for 'bINIGlobalNavMeshCheck''   navmesh_loadsave.cpp:48
namespace f4m_142a649a0 {
// src: PC_PDB_2019 0x142a649a0: bINIGlobalNavMeshCheck. One definition, two functions: its dynamic initializer 0x142a649a0 and its atexit
// destructor 0x142bbda30.
SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);
}   // namespace f4m_142a649a0

// @f4 0x142a649f0
// `dynamic initializer for 'bINIGlobalNavMeshCheckDeleteWarningTriangles''   navmesh_loadsave.cpp:49
namespace f4m_142a64a00 {
// src: PC_PDB_2019 0x142a64a00: bINIGlobalNavMeshCheckDeleteWarningTriangles. One definition, two functions: its dynamic initializer 0x142a64a00 and its atexit
// destructor 0x142bbda70.
SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration", false);
}   // namespace f4m_142a64a00

// @f4 0x142bbda20
// `dynamic atexit destructor for 'bINIGlobalNavMeshCheck''
namespace f4m_142bbda30 {
// src: PC_PDB_2019 0x142a649a0: bINIGlobalNavMeshCheck. One definition, two functions: its dynamic initializer 0x142a649a0 and its atexit
// destructor 0x142bbda30.
SettingT<INISettingCollection> bINIGlobalNavMeshCheck("bGlobalNavMeshCheck:NavMeshGeneration", false);
}   // namespace f4m_142bbda30

// @f4 0x142bbda60
// `dynamic atexit destructor for 'bINIGlobalNavMeshCheckDeleteWarningTriangles''
namespace f4m_142bbda70 {
// src: PC_PDB_2019 0x142a64a00: bINIGlobalNavMeshCheckDeleteWarningTriangles. One definition, two functions: its dynamic initializer 0x142a64a00 and its atexit
// destructor 0x142bbda70.
SettingT<INISettingCollection> bINIGlobalNavMeshCheckDeleteWarningTriangles("bGlobalNavMeshCheckDeleteWarningTriangles:NavMeshGeneration", false);
}   // namespace f4m_142bbda70
