#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429b2510
// `dynamic initializer for 'fJetpackDrainIntial''   jetpackutils.cpp:18
namespace f4m_1429b2520 {
// src: PC_PDB_2019 0x1429b2520: fJetpackDrainIntial. One definition, two functions: its dynamic initializer 0x1429b2520 and its atexit
// destructor 0x142b5ab20.
SettingT<GameSettingCollection> fJetpackDrainIntial("fJetpackDrainInital", 45.0f);
}   // namespace f4m_1429b2520

// @f4 0x1429b2580
// `dynamic initializer for 'fJetpackDrainSustained''   jetpackutils.cpp:19
namespace f4m_1429b2590 {
// src: PC_PDB_2019 0x1429b2590: fJetpackDrainSustained. One definition, two functions: its dynamic initializer 0x1429b2590 and its atexit
// destructor 0x142b5ab60.
SettingT<GameSettingCollection> fJetpackDrainSustained("fJetpackDrainSustained", 16.0f);
}   // namespace f4m_1429b2590

// @f4 0x1429b25f0
// `dynamic initializer for 'fJetpackMinFuelRequired''   jetpackutils.cpp:21
namespace f4m_1429b2600 {
// src: PC_PDB_2019 0x1429b2600: fJetpackMinFuelRequired. One definition, two functions: its dynamic initializer 0x1429b2600 and its atexit
// destructor 0x142b5aba0.
SettingT<GameSettingCollection> fJetpackMinFuelRequired("fJetpackMinFuelRequired", 3.0f);
}   // namespace f4m_1429b2600

// @f4 0x1429b2660
// `dynamic initializer for 'fJetpackThrustInital''   jetpackutils.cpp:16
namespace f4m_1429b2670 {
// src: PC_PDB_2019 0x1429b2670: fJetpackThrustInital. One definition, two functions: its dynamic initializer 0x1429b2670 and its atexit
// destructor 0x142b5abe0.
SettingT<GameSettingCollection> fJetpackThrustInital("fJetpackThrustInitial", 350.0f);
}   // namespace f4m_1429b2670

// @f4 0x1429b26d0
// `dynamic initializer for 'fJetpackThrustSustained''   jetpackutils.cpp:17
namespace f4m_1429b26e0 {
// src: PC_PDB_2019 0x1429b26e0: fJetpackThrustSustained. One definition, two functions: its dynamic initializer 0x1429b26e0 and its atexit
// destructor 0x142b5ac20.
SettingT<GameSettingCollection> fJetpackThrustSustained("fJetpackThrustSustained", 85.0f);
}   // namespace f4m_1429b26e0

// @f4 0x1429b2740
// `dynamic initializer for 'fJetpackTimeToSustained''   jetpackutils.cpp:20
namespace f4m_1429b2750 {
// src: PC_PDB_2019 0x1429b2750: fJetpackTimeToSustained. One definition, two functions: its dynamic initializer 0x1429b2750 and its atexit
// destructor 0x142b5ac60.
SettingT<GameSettingCollection> fJetpackTimeToSustained("fJetpackTimeToSustained", 0.6f);
}   // namespace f4m_1429b2750
