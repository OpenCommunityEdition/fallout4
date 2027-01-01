#include "f4_common.h"
#include <intrin.h>
#include "Setting.h"

// @f4 0x1429dbfd0
// `dynamic initializer for 'fSunDirXExtreme''   sun.cpp:62
namespace f4m_1429dbfe0 {
// src: PC_PDB_2019 0x1429dbfe0: fSunDirXExtreme. One definition, two functions: its dynamic initializer 0x1429dbfe0 and its atexit
// destructor 0x142b71a50.
SettingT<GameSettingCollection> fSunDirXExtreme("fSunDirXExtreme", 400.0f);
}   // namespace f4m_1429dbfe0

// @f4 0x142b71a40
// `dynamic atexit destructor for 'fSunDirXExtreme''
namespace f4m_142b71a50 {
// src: PC_PDB_2019 0x1429dbfe0: fSunDirXExtreme. One definition, two functions: its dynamic initializer 0x1429dbfe0 and its atexit
// destructor 0x142b71a50.
SettingT<GameSettingCollection> fSunDirXExtreme("fSunDirXExtreme", 400.0f);
}   // namespace f4m_142b71a50
