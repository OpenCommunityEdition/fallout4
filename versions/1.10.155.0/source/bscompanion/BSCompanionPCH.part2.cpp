#include "f4_common.h"
#include "Setting.h"
#include <new>

// @f4 0x142aeca90
// `dynamic initializer for 'iKeepAliveSendDelayMs''   bscompanionpch.cpp:13
namespace f4m_142aecaa0 {
// src: PC_PDB_2019 0x142aecaa0: iKeepAliveSendDelayMs. One definition, two functions: its dynamic initializer 0x142aecaa0 and its atexit
// destructor 0x142bfd1d0.
SettingT<INISettingCollection> iKeepAliveSendDelayMs("iKeepAliveSendDelayMs:Companion", 1000);
}   // namespace f4m_142aecaa0

// @f4 0x142aecaf0
// `dynamic initializer for 'iMaxIncomingMessageSize''   bscompanionpch.cpp:16
namespace f4m_142aecb00 {
// src: PC_PDB_2019 0x142aecb00: iMaxIncomingMessageSize. One definition, two functions: its dynamic initializer 0x142aecb00 and its atexit
// destructor 0x142bfd210.
SettingT<INISettingCollection> iMaxIncomingMessageSize("iMaxIncomingMessageSize:Companion", 1000000);
}   // namespace f4m_142aecb00

// @f4 0x142aecb50
// `dynamic initializer for 'iReceiveBufferInitialSize''   bscompanionpch.cpp:17
namespace f4m_142aecb60 {
// src: PC_PDB_2019 0x142aecb60: iReceiveBufferInitialSize. One definition, two functions: its dynamic initializer 0x142aecb60 and its atexit
// destructor 0x142bfd250.
SettingT<INISettingCollection> iReceiveBufferInitialSize("iReceiveBufferInitialSize:Companion", 256);
}   // namespace f4m_142aecb60

// @f4 0x142aecbb0
// `dynamic initializer for 'iSmartglassReceiveTimeoutMs''   bscompanionpch.cpp:19
namespace f4m_142aecbc0 {
// src: PC_PDB_2019 0x142aecbc0: iSmartglassReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecbc0 and its atexit
// destructor 0x142bfd290.
SettingT<INISettingCollection> iSmartglassReceiveTimeoutMs("iSmartglassReceiveTimeoutMs:Companion", 2000);
}   // namespace f4m_142aecbc0

// @f4 0x142aecc10
// `dynamic initializer for 'iSocketAcceptTimeoutMs''   bscompanionpch.cpp:21
namespace f4m_142aecc20 {
// src: PC_PDB_2019 0x142aecc20: iSocketAcceptTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc20 and its atexit
// destructor 0x142bfd2d0.
SettingT<INISettingCollection> iSocketAcceptTimeoutMs("iSocketAcceptTimeoutMs:Companion", 800);
}   // namespace f4m_142aecc20

// @f4 0x142aecc70
// `dynamic initializer for 'iSocketReceiveTimeoutMs''   bscompanionpch.cpp:23
namespace f4m_142aecc80 {
// src: PC_PDB_2019 0x142aecc80: iSocketReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc80 and its atexit
// destructor 0x142bfd310.
SettingT<INISettingCollection> iSocketReceiveTimeoutMs("iSocketReceiveTimeoutMs:Companion", 2000);
}   // namespace f4m_142aecc80

// @f4 0x142aeccd0
// `dynamic initializer for 'iSocketSendTimeoutMs''   bscompanionpch.cpp:22
namespace f4m_142aecce0 {
// src: PC_PDB_2019 0x142aecce0: iSocketSendTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecce0 and its atexit
// destructor 0x142bfd350.
SettingT<INISettingCollection> iSocketSendTimeoutMs("iSocketSendTimeoutMs:Companion", 5000);
}   // namespace f4m_142aecce0

// @f4 0x142bfd180
// `dynamic atexit destructor for 'fKeepAliveReceiveTimeoutMs''
namespace f4m_142bfd190 {
// src: PC_PDB_2019 0x142aeca30: fKeepAliveReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aeca30 and its atexit
// destructor 0x142bfd190.
SettingT<INISettingCollection> fKeepAliveReceiveTimeoutMs("fKeepAliveReceiveTimeoutMs:Companion", 10000.0f);
}   // namespace f4m_142bfd190

// @f4 0x142bfd1c0
// `dynamic atexit destructor for 'iKeepAliveSendDelayMs''
namespace f4m_142bfd1d0 {
// src: PC_PDB_2019 0x142aecaa0: iKeepAliveSendDelayMs. One definition, two functions: its dynamic initializer 0x142aecaa0 and its atexit
// destructor 0x142bfd1d0.
SettingT<INISettingCollection> iKeepAliveSendDelayMs("iKeepAliveSendDelayMs:Companion", 1000);
}   // namespace f4m_142bfd1d0

// @f4 0x142bfd200
// `dynamic atexit destructor for 'iMaxIncomingMessageSize''
namespace f4m_142bfd210 {
// src: PC_PDB_2019 0x142aecb00: iMaxIncomingMessageSize. One definition, two functions: its dynamic initializer 0x142aecb00 and its atexit
// destructor 0x142bfd210.
SettingT<INISettingCollection> iMaxIncomingMessageSize("iMaxIncomingMessageSize:Companion", 1000000);
}   // namespace f4m_142bfd210

// @f4 0x142bfd240
// `dynamic atexit destructor for 'iReceiveBufferInitialSize''
namespace f4m_142bfd250 {
// src: PC_PDB_2019 0x142aecb60: iReceiveBufferInitialSize. One definition, two functions: its dynamic initializer 0x142aecb60 and its atexit
// destructor 0x142bfd250.
SettingT<INISettingCollection> iReceiveBufferInitialSize("iReceiveBufferInitialSize:Companion", 256);
}   // namespace f4m_142bfd250

// @f4 0x142bfd280
// `dynamic atexit destructor for 'iSmartglassReceiveTimeoutMs''
namespace f4m_142bfd290 {
// src: PC_PDB_2019 0x142aecbc0: iSmartglassReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecbc0 and its atexit
// destructor 0x142bfd290.
SettingT<INISettingCollection> iSmartglassReceiveTimeoutMs("iSmartglassReceiveTimeoutMs:Companion", 2000);
}   // namespace f4m_142bfd290

// @f4 0x142bfd2c0
// `dynamic atexit destructor for 'iSocketAcceptTimeoutMs''
namespace f4m_142bfd2d0 {
// src: PC_PDB_2019 0x142aecc20: iSocketAcceptTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc20 and its atexit
// destructor 0x142bfd2d0.
SettingT<INISettingCollection> iSocketAcceptTimeoutMs("iSocketAcceptTimeoutMs:Companion", 800);
}   // namespace f4m_142bfd2d0

// @f4 0x142bfd300
// `dynamic atexit destructor for 'iSocketReceiveTimeoutMs''
namespace f4m_142bfd310 {
// src: PC_PDB_2019 0x142aecc80: iSocketReceiveTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecc80 and its atexit
// destructor 0x142bfd310.
SettingT<INISettingCollection> iSocketReceiveTimeoutMs("iSocketReceiveTimeoutMs:Companion", 2000);
}   // namespace f4m_142bfd310

// @f4 0x142bfd340
// `dynamic atexit destructor for 'iSocketSendTimeoutMs''
namespace f4m_142bfd350 {
// src: PC_PDB_2019 0x142aecce0: iSocketSendTimeoutMs. One definition, two functions: its dynamic initializer 0x142aecce0 and its atexit
// destructor 0x142bfd350.
SettingT<INISettingCollection> iSocketSendTimeoutMs("iSocketSendTimeoutMs:Companion", 5000);
}   // namespace f4m_142bfd350
