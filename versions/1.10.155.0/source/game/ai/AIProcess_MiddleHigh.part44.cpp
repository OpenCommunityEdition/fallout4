#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aa8cf0
// `dynamic initializer for 'fAimDownDegrees''   aiprocess_middlehigh.cpp:190
namespace f4m_142aa8d00 {
// src: PC_PDB_2019 0x142aa8d00: fAimDownDegrees. One definition, two functions: its dynamic initializer 0x142aa8d00 and its atexit
// destructor 0x142bdfc10.
SettingT<INISettingCollection> fAimDownDegrees("fAimDownDegrees:Combat", 90.0f);
}   // namespace f4m_142aa8d00

// @f4 0x142aa8f40
// `dynamic initializer for 'fFurnitureAnimationTimeout''   aiprocess_middlehigh.cpp:197
namespace f4m_142aa8f50 {
// src: PC_PDB_2019 0x142aa8f50: fFurnitureAnimationTimeout. One definition, two functions: its dynamic initializer 0x142aa8f50 and its atexit
// destructor 0x142bdfd50.
SettingT<INISettingCollection> fFurnitureAnimationTimeout("fFurnitureAnimationTimeout:Animation", 24.0f);
}   // namespace f4m_142aa8f50

// @f4 0x142aa8fb0
// `dynamic initializer for 'fFurnitureWalkingEntryMinAcceptableDistance''   aiprocess_middlehigh.cpp:194
namespace f4m_142aa8fc0 {
// src: PC_PDB_2019 0x142aa8fc0: fFurnitureWalkingEntryMinAcceptableDistance. One definition, two functions: its dynamic initializer 0x142aa8fc0 and its atexit
// destructor 0x142bdfd90.
SettingT<INISettingCollection> fFurnitureWalkingEntryMinAcceptableDistance("fFurnitureWalkingEntryMinAcceptableDistanceSq:Animation", 60.0f);
}   // namespace f4m_142aa8fc0

// @f4 0x142aa9060
// `dynamic initializer for 'fMountDismountTimeoutG''   aiprocess_middlehigh.cpp:193
namespace f4m_142aa9070 {
// src: PC_PDB_2019 0x142aa9070: fMountDismountTimeoutG. One definition, two functions: its dynamic initializer 0x142aa9070 and its atexit
// destructor 0x142bdfdd0.
SettingT<INISettingCollection> fMountDismountTimeoutG("fMountDismountTimeout:Animation", 8.0f);
}   // namespace f4m_142aa9070

// @f4 0x142aa90d0
// `dynamic initializer for 'fMovementBlockedTimer''   aiprocess_middlehigh.cpp:192
namespace f4m_142aa90e0 {
// src: PC_PDB_2019 0x142aa90e0: fMovementBlockedTimer. One definition, two functions: its dynamic initializer 0x142aa90e0 and its atexit
// destructor 0x142bdfe10.
SettingT<INISettingCollection> fMovementBlockedTimer("fMovementBlockedTimer:Pathfinding", 0.02f);
}   // namespace f4m_142aa90e0
