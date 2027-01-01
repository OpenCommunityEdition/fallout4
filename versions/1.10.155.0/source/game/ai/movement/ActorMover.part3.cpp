#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aae170
// `dynamic initializer for 'fINICombatTurnSpeedScale''   actormover.cpp:61
namespace f4m_142aae180 {
// src: PC_PDB_2019 0x142aae180: fINICombatTurnSpeedScale. One definition, two functions: its dynamic initializer 0x142aae180 and its atexit
// destructor 0x142be4e20.
SettingT<INISettingCollection> fINICombatTurnSpeedScale("fAICombatTurnSpeedScale:Pathfinding", 2.5f);
}   // namespace f4m_142aae180

// @f4 0x142aae1e0
// `dynamic initializer for 'fINITurnSpeedScale''   actormover.cpp:60
namespace f4m_142aae1f0 {
// src: PC_PDB_2019 0x142aae1f0: fINITurnSpeedScale. One definition, two functions: its dynamic initializer 0x142aae1f0 and its atexit
// destructor 0x142be4e60.
SettingT<INISettingCollection> fINITurnSpeedScale("fAITurnSpeedScale:Pathfinding", 1.5f);
}   // namespace f4m_142aae1f0

// @f4 0x142aae290
// `dynamic initializer for 'fPathPointTurningSpeed''   actormover.cpp:59
namespace f4m_142aae2a0 {
// src: PC_PDB_2019 0x142aae2a0: fPathPointTurningSpeed. One definition, two functions: its dynamic initializer 0x142aae2a0 and its atexit
// destructor 0x142be4ea0.
SettingT<GameSettingCollection> fPathPointTurningSpeed("fPathPointTurningSpeed", 10.0f);
}   // namespace f4m_142aae2a0

// @f4 0x142aae300
// `dynamic initializer for 'fPathPointZDistanceAllowance''   actormover.cpp:58
namespace f4m_142aae310 {
// src: PC_PDB_2019 0x142aae310: fPathPointZDistanceAllowance. One definition, two functions: its dynamic initializer 0x142aae310 and its atexit
// destructor 0x142be4ee0.
SettingT<GameSettingCollection> fPathPointZDistanceAllowance("fPathPointZDistanceAllowance", 10.0f);
}   // namespace f4m_142aae310
