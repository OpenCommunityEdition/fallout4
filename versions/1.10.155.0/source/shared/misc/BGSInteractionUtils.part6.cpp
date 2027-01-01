#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429aeca0
// `dynamic initializer for 'fFurnitureCurbHeightPerc''   bgsinteractionutils.cpp:52
namespace f4m_1429aecb0 {
// src: PC_PDB_2019 0x1429aecb0: fFurnitureCurbHeightPerc. One definition, two functions: its dynamic initializer 0x1429aecb0 and its atexit
// destructor 0x142b594a0.
SettingT<GameSettingCollection> fFurnitureCurbHeightPerc("fFurnitureCurbHeightPerc", 0.1f);
}   // namespace f4m_1429aecb0

// @f4 0x1429aed10
// `dynamic initializer for 'fFurnitureUprightAngle''   bgsinteractionutils.cpp:51
namespace f4m_1429aed20 {
// src: PC_PDB_2019 0x1429aed20: fFurnitureUprightAngle. One definition, two functions: its dynamic initializer 0x1429aed20 and its atexit
// destructor 0x142b594e0.
SettingT<GameSettingCollection> fFurnitureUprightAngle("fFurnitureUprightAngle", 10.0f);
}   // namespace f4m_1429aed20
