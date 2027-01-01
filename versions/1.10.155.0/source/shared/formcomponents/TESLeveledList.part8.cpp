#include "f4_common.h"
#include "Setting.h"
#include <stddef.h>
#include <string.h>
#include "BSTArray_inst.h"
#include "BSScrapArray.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <new>

// @f4 0x1429ac350
// `dynamic initializer for 'fSpecialLootMaxPCLevelBase''   tesleveledlist.cpp:41
namespace f4m_1429ac360 {
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
}   // namespace f4m_1429ac360

// @f4 0x1429ac3c0
// `dynamic initializer for 'fSpecialLootMaxPCLevelMult''   tesleveledlist.cpp:42
namespace f4m_1429ac3d0 {
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
}   // namespace f4m_1429ac3d0

// @f4 0x1429ac430
// `dynamic initializer for 'fSpecialLootMaxZoneLevelBase''   tesleveledlist.cpp:43
namespace f4m_1429ac440 {
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
}   // namespace f4m_1429ac440

// @f4 0x1429ac4a0
// `dynamic initializer for 'fSpecialLootMaxZoneLevelMult''   tesleveledlist.cpp:44
namespace f4m_1429ac4b0 {
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
}   // namespace f4m_1429ac4b0

// @f4 0x1429ac510
// `dynamic initializer for 'fSpecialLootMinPCLevelBase''   tesleveledlist.cpp:37
namespace f4m_1429ac520 {
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
}   // namespace f4m_1429ac520

// @f4 0x1429ac580
// `dynamic initializer for 'fSpecialLootMinPCLevelMult''   tesleveledlist.cpp:38
namespace f4m_1429ac590 {
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
}   // namespace f4m_1429ac590

// @f4 0x1429ac5f0
// `dynamic initializer for 'fSpecialLootMinZoneLevelBase''   tesleveledlist.cpp:39
namespace f4m_1429ac600 {
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
}   // namespace f4m_1429ac600

// @f4 0x1429ac660
// `dynamic initializer for 'fSpecialLootMinZoneLevelMult''   tesleveledlist.cpp:40
namespace f4m_1429ac670 {
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
}   // namespace f4m_1429ac670

// @f4 0x1429ac6d0
// `dynamic initializer for 'fSpecialLootWeighting''   tesleveledlist.cpp:45
namespace f4m_1429ac6e0 {
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
}   // namespace f4m_1429ac6e0

// @f4 0x1429ac740
// `dynamic initializer for 'iDefaultLLKeywordChance''   tesleveledlist.cpp:47
namespace f4m_1429ac750 {
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);
}   // namespace f4m_1429ac750

// @f4 0x1429ac7a0
// `dynamic initializer for 'iSpecialLootEpicKeywordChance''   tesleveledlist.cpp:46
namespace f4m_1429ac7b0 {
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
}   // namespace f4m_1429ac7b0

// @f4 0x142b57e70
// `dynamic atexit destructor for 'fSpecialLootMaxPCLevelBase''
namespace f4m_142b57e80 {
// src: PC_PDB_2019 0x1429ac360: fSpecialLootMaxPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac360 and its atexit
// destructor 0x142b57e80.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelBase("fEpicLootMaxPCLevelBase", 0.0f);
}   // namespace f4m_142b57e80

// @f4 0x142b57eb0
// `dynamic atexit destructor for 'fSpecialLootMaxPCLevelMult''
namespace f4m_142b57ec0 {
// src: PC_PDB_2019 0x1429ac3d0: fSpecialLootMaxPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac3d0 and its atexit
// destructor 0x142b57ec0.
SettingT<GameSettingCollection> fSpecialLootMaxPCLevelMult("fEpicLootMaxPCLevelMult", 1.0f);
}   // namespace f4m_142b57ec0

// @f4 0x142b57ef0
// `dynamic atexit destructor for 'fSpecialLootMaxZoneLevelBase''
namespace f4m_142b57f00 {
// src: PC_PDB_2019 0x1429ac440: fSpecialLootMaxZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac440 and its atexit
// destructor 0x142b57f00.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelBase("fEpicLootMaxZoneLevelBase", 0.0f);
}   // namespace f4m_142b57f00

// @f4 0x142b57f30
// `dynamic atexit destructor for 'fSpecialLootMaxZoneLevelMult''
namespace f4m_142b57f40 {
// src: PC_PDB_2019 0x1429ac4b0: fSpecialLootMaxZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac4b0 and its atexit
// destructor 0x142b57f40.
SettingT<GameSettingCollection> fSpecialLootMaxZoneLevelMult("fEpicLootMaxZoneLevelMult", 1.5f);
}   // namespace f4m_142b57f40

// @f4 0x142b57f70
// `dynamic atexit destructor for 'fSpecialLootMinPCLevelBase''
namespace f4m_142b57f80 {
// src: PC_PDB_2019 0x1429ac520: fSpecialLootMinPCLevelBase. One definition, two functions: its dynamic initializer 0x1429ac520 and its atexit
// destructor 0x142b57f80.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelBase("fEpicLootMinPCLevelBase", 0.0f);
}   // namespace f4m_142b57f80

// @f4 0x142b57fb0
// `dynamic atexit destructor for 'fSpecialLootMinPCLevelMult''
namespace f4m_142b57fc0 {
// src: PC_PDB_2019 0x1429ac590: fSpecialLootMinPCLevelMult. One definition, two functions: its dynamic initializer 0x1429ac590 and its atexit
// destructor 0x142b57fc0.
SettingT<GameSettingCollection> fSpecialLootMinPCLevelMult("fEpicLootMinPCLevelMult", 0.5f);
}   // namespace f4m_142b57fc0

// @f4 0x142b57ff0
// `dynamic atexit destructor for 'fSpecialLootMinZoneLevelBase''
namespace f4m_142b58000 {
// src: PC_PDB_2019 0x1429ac600: fSpecialLootMinZoneLevelBase. One definition, two functions: its dynamic initializer 0x1429ac600 and its atexit
// destructor 0x142b58000.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelBase("fEpicLootMinZoneLevelBase", 0.0f);
}   // namespace f4m_142b58000

// @f4 0x142b58030
// `dynamic atexit destructor for 'fSpecialLootMinZoneLevelMult''
namespace f4m_142b58040 {
// src: PC_PDB_2019 0x1429ac670: fSpecialLootMinZoneLevelMult. One definition, two functions: its dynamic initializer 0x1429ac670 and its atexit
// destructor 0x142b58040.
SettingT<GameSettingCollection> fSpecialLootMinZoneLevelMult("fEpicLootMinZoneLevelMult", 0.5f);
}   // namespace f4m_142b58040

// @f4 0x142b58070
// `dynamic atexit destructor for 'fSpecialLootWeighting''
namespace f4m_142b58080 {
// src: PC_PDB_2019 0x1429ac6e0: fSpecialLootWeighting. One definition, two functions: its dynamic initializer 0x1429ac6e0 and its atexit
// destructor 0x142b58080.
SettingT<GameSettingCollection> fSpecialLootWeighting("fEpicLootWeighting", 4.0f);
}   // namespace f4m_142b58080

// @f4 0x142b580b0
// `dynamic atexit destructor for 'iDefaultLLKeywordChance''
namespace f4m_142b580c0 {
// src: PC_PDB_2019 0x1429ac750: iDefaultLLKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac750 and its atexit
// destructor 0x142b580c0.
SettingT<GameSettingCollection> iDefaultLLKeywordChance("iDefaultLLKeywordChance", 50);
}   // namespace f4m_142b580c0

// @f4 0x142b580f0
// `dynamic atexit destructor for 'iSpecialLootEpicKeywordChance''
namespace f4m_142b58100 {
// src: PC_PDB_2019 0x1429ac7b0: iSpecialLootEpicKeywordChance. One definition, two functions: its dynamic initializer 0x1429ac7b0 and its atexit
// destructor 0x142b58100.
SettingT<GameSettingCollection> iSpecialLootEpicKeywordChance("iEpicLootEpicKeywordChance", 20);
}   // namespace f4m_142b58100
