#include "f4_common.h"
#include "Setting.h"

// @f4 0x1429adf50
// `dynamic initializer for 'fSprayDecalsGravity''   bgsdecalmanager.cpp:117
namespace f4m_1429adf60 {
// src: PC_PDB_2019 0x1429adf60: fSprayDecalsGravity. One definition, two functions: its dynamic initializer 0x1429adf60 and its atexit
// destructor 0x142b58d40.
SettingT<GameSettingCollection> fSprayDecalsGravity("fSprayDecalsGravity", 128.0f);
}   // namespace f4m_1429adf60
