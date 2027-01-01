#include "f4_common.h"
#include "Setting.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "TESForm.h"
#include "NiRefObject.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include <string.h>
#include <new>

// @f4 0x1429d8ae0
// `dynamic initializer for 'iSpeechChallengeDifficultyAverage''   testopicinfo.cpp:54
namespace f4m_1429d8af0 {
// src: PC_PDB_2019 0x1429d8af0: iSpeechChallengeDifficultyAverage. One definition, two functions: its dynamic initializer 0x1429d8af0 and its atexit
// destructor 0x142b6fe00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyAverage("iSpeechChallengeDifficultyAverage", 50);
}   // namespace f4m_1429d8af0

// @f4 0x1429d8b40
// `dynamic initializer for 'iSpeechChallengeDifficultyEasy''   testopicinfo.cpp:53
namespace f4m_1429d8b50 {
// src: PC_PDB_2019 0x1429d8b50: iSpeechChallengeDifficultyEasy. One definition, two functions: its dynamic initializer 0x1429d8b50 and its atexit
// destructor 0x142b6fe40.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyEasy("iSpeechChallengeDifficultyEasy", 25);
}   // namespace f4m_1429d8b50

// @f4 0x1429d8ba0
// `dynamic initializer for 'iSpeechChallengeDifficultyHard''   testopicinfo.cpp:55
namespace f4m_1429d8bb0 {
// src: PC_PDB_2019 0x1429d8bb0: iSpeechChallengeDifficultyHard. One definition, two functions: its dynamic initializer 0x1429d8bb0 and its atexit
// destructor 0x142b6fe80.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyHard("iSpeechChallengeDifficultyHard", 75);
}   // namespace f4m_1429d8bb0

// @f4 0x1429d8c00
// `dynamic initializer for 'iSpeechChallengeDifficultyVeryEasy''   testopicinfo.cpp:52
namespace f4m_1429d8c10 {
// src: PC_PDB_2019 0x1429d8c10: iSpeechChallengeDifficultyVeryEasy. One definition, two functions: its dynamic initializer 0x1429d8c10 and its atexit
// destructor 0x142b6fec0.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryEasy("iSpeechChallengeDifficultyVeryEasy", 0);
}   // namespace f4m_1429d8c10

// @f4 0x1429d8c60
// `dynamic initializer for 'iSpeechChallengeDifficultyVeryHard''   testopicinfo.cpp:56
namespace f4m_1429d8c70 {
// src: PC_PDB_2019 0x1429d8c70: iSpeechChallengeDifficultyVeryHard. One definition, two functions: its dynamic initializer 0x1429d8c70 and its atexit
// destructor 0x142b6ff00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryHard("iSpeechChallengeDifficultyVeryHard", 100);
}   // namespace f4m_1429d8c70

// @f4 0x1429d8cc0
// `dynamic initializer for 'sDefaultPlayerAddressDisplayFemale''   testopicinfo.cpp:60
namespace f4m_1429d8cd0 {
// src: PC_PDB_2019 0x1429d8cd0: sDefaultPlayerAddressDisplayFemale. One definition, two functions: its dynamic initializer 0x1429d8cd0 and its atexit
// destructor 0x142b6ff40.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale("sDefaultPlayerAddressDisplayFemale", "Madam");
}   // namespace f4m_1429d8cd0

// @f4 0x1429d8d20
// `dynamic initializer for 'sDefaultPlayerAddressDisplayMale''   testopicinfo.cpp:58
namespace f4m_1429d8d30 {
// src: PC_PDB_2019 0x1429d8d30: sDefaultPlayerAddressDisplayMale. One definition, two functions: its dynamic initializer 0x1429d8d30 and its atexit
// destructor 0x142b6ff80.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale("sDefaultPlayerAddressDisplayMale", "Sir");
}   // namespace f4m_1429d8d30

// @f4 0x1429d8d80
// `dynamic initializer for 'sDefaultPlayerAddressFileFemale''   testopicinfo.cpp:61
namespace f4m_1429d8d90 {
// src: PC_PDB_2019 0x1429d8d90: sDefaultPlayerAddressFileFemale. One definition, two functions: its dynamic initializer 0x1429d8d90 and its atexit
// destructor 0x142b6ffc0.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale("sDefaultPlayerAddressFileFemale", "Madam");
}   // namespace f4m_1429d8d90

// @f4 0x1429d8de0
// `dynamic initializer for 'sDefaultPlayerAddressFileMale''   testopicinfo.cpp:59
namespace f4m_1429d8df0 {
// src: PC_PDB_2019 0x1429d8df0: sDefaultPlayerAddressFileMale. One definition, two functions: its dynamic initializer 0x1429d8df0 and its atexit
// destructor 0x142b70000.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale("sDefaultPlayerAddressFileMale", "Sir");
}   // namespace f4m_1429d8df0

// @f4 0x142b6fdf0
// `dynamic atexit destructor for 'iSpeechChallengeDifficultyAverage''
namespace f4m_142b6fe00 {
// src: PC_PDB_2019 0x1429d8af0: iSpeechChallengeDifficultyAverage. One definition, two functions: its dynamic initializer 0x1429d8af0 and its atexit
// destructor 0x142b6fe00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyAverage("iSpeechChallengeDifficultyAverage", 50);
}   // namespace f4m_142b6fe00

// @f4 0x142b6fe30
// `dynamic atexit destructor for 'iSpeechChallengeDifficultyEasy''
namespace f4m_142b6fe40 {
// src: PC_PDB_2019 0x1429d8b50: iSpeechChallengeDifficultyEasy. One definition, two functions: its dynamic initializer 0x1429d8b50 and its atexit
// destructor 0x142b6fe40.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyEasy("iSpeechChallengeDifficultyEasy", 25);
}   // namespace f4m_142b6fe40

// @f4 0x142b6fe70
// `dynamic atexit destructor for 'iSpeechChallengeDifficultyHard''
namespace f4m_142b6fe80 {
// src: PC_PDB_2019 0x1429d8bb0: iSpeechChallengeDifficultyHard. One definition, two functions: its dynamic initializer 0x1429d8bb0 and its atexit
// destructor 0x142b6fe80.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyHard("iSpeechChallengeDifficultyHard", 75);
}   // namespace f4m_142b6fe80

// @f4 0x142b6feb0
// `dynamic atexit destructor for 'iSpeechChallengeDifficultyVeryEasy''
namespace f4m_142b6fec0 {
// src: PC_PDB_2019 0x1429d8c10: iSpeechChallengeDifficultyVeryEasy. One definition, two functions: its dynamic initializer 0x1429d8c10 and its atexit
// destructor 0x142b6fec0.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryEasy("iSpeechChallengeDifficultyVeryEasy", 0);
}   // namespace f4m_142b6fec0

// @f4 0x142b6fef0
// `dynamic atexit destructor for 'iSpeechChallengeDifficultyVeryHard''
namespace f4m_142b6ff00 {
// src: PC_PDB_2019 0x1429d8c70: iSpeechChallengeDifficultyVeryHard. One definition, two functions: its dynamic initializer 0x1429d8c70 and its atexit
// destructor 0x142b6ff00.
SettingT<GameSettingCollection> iSpeechChallengeDifficultyVeryHard("iSpeechChallengeDifficultyVeryHard", 100);
}   // namespace f4m_142b6ff00

// @f4 0x142b6ff30
// `dynamic atexit destructor for 'sDefaultPlayerAddressDisplayFemale''
namespace f4m_142b6ff40 {
// src: PC_PDB_2019 0x1429d8cd0: sDefaultPlayerAddressDisplayFemale. One definition, two functions: its dynamic initializer 0x1429d8cd0 and its atexit
// destructor 0x142b6ff40.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayFemale("sDefaultPlayerAddressDisplayFemale", "Madam");
}   // namespace f4m_142b6ff40

// @f4 0x142b6ff70
// `dynamic atexit destructor for 'sDefaultPlayerAddressDisplayMale''
namespace f4m_142b6ff80 {
// src: PC_PDB_2019 0x1429d8d30: sDefaultPlayerAddressDisplayMale. One definition, two functions: its dynamic initializer 0x1429d8d30 and its atexit
// destructor 0x142b6ff80.
SettingT<GameSettingCollection> sDefaultPlayerAddressDisplayMale("sDefaultPlayerAddressDisplayMale", "Sir");
}   // namespace f4m_142b6ff80

// @f4 0x142b6ffb0
// `dynamic atexit destructor for 'sDefaultPlayerAddressFileFemale''
namespace f4m_142b6ffc0 {
// src: PC_PDB_2019 0x1429d8d90: sDefaultPlayerAddressFileFemale. One definition, two functions: its dynamic initializer 0x1429d8d90 and its atexit
// destructor 0x142b6ffc0.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileFemale("sDefaultPlayerAddressFileFemale", "Madam");
}   // namespace f4m_142b6ffc0

// @f4 0x142b6fff0
// `dynamic atexit destructor for 'sDefaultPlayerAddressFileMale''
namespace f4m_142b70000 {
// src: PC_PDB_2019 0x1429d8df0: sDefaultPlayerAddressFileMale. One definition, two functions: its dynamic initializer 0x1429d8df0 and its atexit
// destructor 0x142b70000.
SettingT<GameSettingCollection> sDefaultPlayerAddressFileMale("sDefaultPlayerAddressFileMale", "Sir");
}   // namespace f4m_142b70000
