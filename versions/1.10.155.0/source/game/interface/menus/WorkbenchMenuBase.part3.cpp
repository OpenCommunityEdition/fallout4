#include "f4_common.h"
#include "Setting.h"

// @f4 0x142a8d870
// `dynamic initializer for 'fExamine3DScreenPositionX''   workbenchmenubase.cpp:55
namespace f4m_142a8d880 {
// src: PC_PDB_2019 0x142a8d880: fExamine3DScreenPositionX. One definition, two functions: its dynamic initializer 0x142a8d880 and its atexit
// destructor 0x142bd1c40.
SettingT<INISettingCollection> fExamine3DScreenPositionX("fExamine3DScreenPositionX:Interface", 0.5f);
}   // namespace f4m_142a8d880

// @f4 0x142a8d8e0
// `dynamic initializer for 'fExamine3DScreenPositionY''   workbenchmenubase.cpp:56
namespace f4m_142a8d8f0 {
// src: PC_PDB_2019 0x142a8d8f0: fExamine3DScreenPositionY. One definition, two functions: its dynamic initializer 0x142a8d8f0 and its atexit
// destructor 0x142bd1c80.
SettingT<INISettingCollection> fExamine3DScreenPositionY("fExamine3DScreenPositionY:Interface", 0.35f);
}   // namespace f4m_142a8d8f0

// @f4 0x142a8d950
// `dynamic initializer for 'fExamineAnimTime''   workbenchmenubase.cpp:57
namespace f4m_142a8d960 {
// src: PC_PDB_2019 0x142a8d960: fExamineAnimTime. One definition, two functions: its dynamic initializer 0x142a8d960 and its atexit
// destructor 0x142bd1cc0.
SettingT<INISettingCollection> fExamineAnimTime("fExamineAnimTime:Interface", 128.0f);
}   // namespace f4m_142a8d960

// @f4 0x142a8da20
// `dynamic initializer for 'fWorkbenchItemScreenScale''   workbenchmenubase.cpp:58
namespace f4m_142a8da30 {
// src: PC_PDB_2019 0x142a8da30: fWorkbenchItemScreenScale. One definition, two functions: its dynamic initializer 0x142a8da30 and its atexit
// destructor 0x142bd1d00.
SettingT<INISettingCollection> fWorkbenchItemScreenScale("fWorkbenchItemScreenScale:Interface", 1.5f);
}   // namespace f4m_142a8da30
