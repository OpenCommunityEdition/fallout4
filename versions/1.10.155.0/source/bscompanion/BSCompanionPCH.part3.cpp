#include "f4_common.h"
#include "Setting.h"

// @f4 0x142aeca20
// `dynamic initializer for 'fKeepAliveReceiveTimeoutMs''   bscompanionpch.cpp:14
namespace f4m_142aeca30 {
// src: PC_PDB_2019 0x142aeca30: fKeepAliveReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aeca30 and its atexit
// destructor 0x142bfd190.
SettingT<INISettingCollection> fKeepAliveReceiveTimeoutMs("fKeepAliveReceiveTimeoutMs:Companion", 10000.0f);
}   // namespace f4m_142aeca30
