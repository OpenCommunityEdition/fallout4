#include "f4_common.h"
#include <memory>
#include "BSSpinLock.h"
#include <new>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <string.h>
#include <intrin.h>
#include "BSTArray.h"
#include <type_traits>
#include <typeinfo>
#include "Setting.h"
#include <windows.h>
#include <stdint.h>
#include <stdlib.h>
#include <functional>
#include <utility>

// @f4 0x141377550
// GameVM::HandleIDRemap   bgsgamevm.cpp:2936
namespace f4m_141377560 {
// src: PC_PDB_2019 0x141377560
// GameVM::HandleIDRemap: a form ID was remapped; tells the VM the old handle became the new one (allocations made
// meanwhile are tagged with memory context 0x12).

extern __declspec(thread) uint32_t etMemContextS;  // the thread's current memory context

class BSAutoMemContext
{
public:
    explicit BSAutoMemContext(uint32_t auiContext) : uiOldContext(etMemContextS) { etMemContextS = auiContext; }
    ~BSAutoMemContext() { etMemContextS = uiOldContext; }

    uint32_t uiOldContext;
};

namespace GameScript
{
class HandlePolicy
{
public:
    static uint64_t GetHandleForFormID(unsigned int aFormID);
};
}

class GameVM
{
private:
    void HandleIDRemap(unsigned int aOldID, unsigned int aNewID);
    void HandleChanged(uint64_t aOldHandle, uint64_t aNewHandle);
};

void GameVM::HandleIDRemap(unsigned int aOldID, unsigned int aNewID)
{
    BSAutoMemContext kContext(0x12);
    const uint64_t oldHandle = GameScript::HandlePolicy::GetHandleForFormID(aOldID);
    const uint64_t newHandle = GameScript::HandlePolicy::GetHandleForFormID(aNewID);
    HandleChanged(oldHandle, newHandle);
}
}   // namespace f4m_141377560

// @f4 0x142ad5480
// `dynamic initializer for 'bVMAssertOnOverflow''   bgsgamevm.cpp:71
namespace f4m_142ad5490 {
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);
}   // namespace f4m_142ad5490

// @f4 0x142ad54e0
// `dynamic initializer for 'bVMEnableProfiling''   bgsgamevm.cpp:70
namespace f4m_142ad54f0 {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace f4m_142ad54f0

// @f4 0x142ad5540
// `dynamic initializer for 'bVMLoadDebugInfo''   bgsgamevm.cpp:69
namespace f4m_142ad5550 {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace f4m_142ad5550

// @f4 0x142ad5770
// `dynamic initializer for 'iVMMaxAllocatedMemoryBytes''   bgsgamevm.cpp:67
namespace f4m_142ad5780 {
// src: PC_PDB_2019 0x142ad5780: iVMMaxAllocatedMemoryBytes. One definition, two functions: its dynamic initializer 0x142ad5780 and its atexit
// destructor 0x142bf80f0.
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
}   // namespace f4m_142ad5780

// @f4 0x142ad57d0
// `dynamic initializer for 'iVMMaxMemoryPageSize''   bgsgamevm.cpp:66
namespace f4m_142ad57e0 {
// src: PC_PDB_2019 0x142ad57e0: iVMMaxMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad57e0 and its atexit
// destructor 0x142bf8130.
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
}   // namespace f4m_142ad57e0

// @f4 0x142ad5830
// `dynamic initializer for 'iVMMaxStackDepth''   bgsgamevm.cpp:68
namespace f4m_142ad5840 {
// src: PC_PDB_2019 0x142ad5840: iVMMaxStackDepth. One definition, two functions: its dynamic initializer 0x142ad5840 and its atexit
// destructor 0x142bf8170.
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
}   // namespace f4m_142ad5840

// @f4 0x142ad5890
// `dynamic initializer for 'iVMMinMemoryPageSize''   bgsgamevm.cpp:65
namespace f4m_142ad58a0 {
// src: PC_PDB_2019 0x142ad58a0: iVMMinMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad58a0 and its atexit
// destructor 0x142bf81b0.
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
}   // namespace f4m_142ad58a0

// @f4 0x142bf7f60
// `dynamic atexit destructor for 'bVMAssertOnOverflow''
namespace f4m_142bf7f70 {
// src: PC_PDB_2019 0x142ad5490: bVMAssertOnOverflow. One definition, two functions: its dynamic initializer 0x142ad5490 and its atexit
// destructor 0x142bf7f70.
SettingT<INISettingCollection> bVMAssertOnOverflow("bAssertOnOverflow:Papyrus", false);
}   // namespace f4m_142bf7f70

// @f4 0x142bf7fa0
// `dynamic atexit destructor for 'bVMEnableProfiling''
namespace f4m_142bf7fb0 {
// src: PC_PDB_2019 0x142ad54f0: bVMEnableProfiling. One definition, two functions: its dynamic initializer 0x142ad54f0 and its atexit
// destructor 0x142bf7fb0.
SettingT<INISettingCollection> bVMEnableProfiling("bEnableProfiling:Papyrus", false);
}   // namespace f4m_142bf7fb0

// @f4 0x142bf7fe0
// `dynamic atexit destructor for 'bVMLoadDebugInfo''
namespace f4m_142bf7ff0 {
// src: PC_PDB_2019 0x142ad5550: bVMLoadDebugInfo. One definition, two functions: its dynamic initializer 0x142ad5550 and its atexit
// destructor 0x142bf7ff0.
SettingT<INISettingCollection> bVMLoadDebugInfo("bLoadDebugInformation:Papyrus", false);
}   // namespace f4m_142bf7ff0

// @f4 0x142bf8020
// `dynamic atexit destructor for 'fVMExtraTaskletBudgetMS''
namespace f4m_142bf8030 {
// src: PC_PDB_2019 0x142ad5630: fVMExtraTaskletBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5630 and its atexit
// destructor 0x142bf8030.
SettingT<INISettingCollection> fVMExtraTaskletBudgetMS("fExtraTaskletBudgetMS:Papyrus", 1.2f);
}   // namespace f4m_142bf8030

// @f4 0x142bf8060
// `dynamic atexit destructor for 'fVMPostLoadUpdateTimeMS''
namespace f4m_142bf8070 {
// src: PC_PDB_2019 0x142ad56a0: fVMPostLoadUpdateTimeMS. One definition, two functions: its dynamic initializer 0x142ad56a0 and its atexit
// destructor 0x142bf8070.
SettingT<INISettingCollection> fVMPostLoadUpdateTimeMS("fPostLoadUpdateTimeMS:Papyrus", 500.0f);
}   // namespace f4m_142bf8070

// @f4 0x142bf80a0
// `dynamic atexit destructor for 'fVMUpdateBudgetMS''
namespace f4m_142bf80b0 {
// src: PC_PDB_2019 0x142ad5710: fVMUpdateBudgetMS. One definition, two functions: its dynamic initializer 0x142ad5710 and its atexit
// destructor 0x142bf80b0.
SettingT<INISettingCollection> fVMUpdateBudgetMS("fUpdateBudgetMS:Papyrus", 1.2f);
}   // namespace f4m_142bf80b0

// @f4 0x142bf80e0
// `dynamic atexit destructor for 'iVMMaxAllocatedMemoryBytes''
namespace f4m_142bf80f0 {
// src: PC_PDB_2019 0x142ad5780: iVMMaxAllocatedMemoryBytes. One definition, two functions: its dynamic initializer 0x142ad5780 and its atexit
// destructor 0x142bf80f0.
SettingT<INISettingCollection> iVMMaxAllocatedMemoryBytes("iMaxAllocatedMemoryBytes:Papyrus", 153600);
}   // namespace f4m_142bf80f0

// @f4 0x142bf8120
// `dynamic atexit destructor for 'iVMMaxMemoryPageSize''
namespace f4m_142bf8130 {
// src: PC_PDB_2019 0x142ad57e0: iVMMaxMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad57e0 and its atexit
// destructor 0x142bf8130.
SettingT<INISettingCollection> iVMMaxMemoryPageSize("iMaxMemoryPageSize:Papyrus", 512);
}   // namespace f4m_142bf8130

// @f4 0x142bf8160
// `dynamic atexit destructor for 'iVMMaxStackDepth''
namespace f4m_142bf8170 {
// src: PC_PDB_2019 0x142ad5840: iVMMaxStackDepth. One definition, two functions: its dynamic initializer 0x142ad5840 and its atexit
// destructor 0x142bf8170.
SettingT<INISettingCollection> iVMMaxStackDepth("iMaxStackDepth:Papyrus", 100);
}   // namespace f4m_142bf8170

// @f4 0x142bf81a0
// `dynamic atexit destructor for 'iVMMinMemoryPageSize''
namespace f4m_142bf81b0 {
// src: PC_PDB_2019 0x142ad58a0: iVMMinMemoryPageSize. One definition, two functions: its dynamic initializer 0x142ad58a0 and its atexit
// destructor 0x142bf81b0.
SettingT<INISettingCollection> iVMMinMemoryPageSize("iMinMemoryPageSize:Papyrus", 128);
}   // namespace f4m_142bf81b0
