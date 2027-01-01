#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "TESForm.h"
#include "BaseFormComponent.h"
#include "ENUM_FORM_ID.h"
#include <type_traits>
#include "Setting.h"

// @f4 0x1429ab580
// `dynamic initializer for 'fAlignMaxKarma''   tesactorbasedata.cpp:98
namespace f4m_1429ab590 {
// src: PC_PDB_2019 0x1429ab590: fAlignMaxKarma. One definition, two functions: its dynamic initializer 0x1429ab590 and its atexit
// destructor 0x142b577d0.
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);
}   // namespace f4m_1429ab590

// @f4 0x1429ab5f0
// `dynamic initializer for 'fAlignMinKarma''   tesactorbasedata.cpp:97
namespace f4m_1429ab600 {
// src: PC_PDB_2019 0x1429ab600: fAlignMinKarma. One definition, two functions: its dynamic initializer 0x1429ab600 and its atexit
// destructor 0x142b57810.
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
}   // namespace f4m_1429ab600

// @f4 0x1429ab6e0
// `dynamic initializer for 'uLegendaryRarity''   tesactorbasedata.cpp:95
namespace f4m_1429ab6f0 {
// src: PC_PDB_2019 0x1429ab6f0: uLegendaryRarity. One definition, two functions: its dynamic initializer 0x1429ab6f0 and its atexit
// destructor 0x142b57850.
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
}   // namespace f4m_1429ab6f0

// @f4 0x142b577c0
// `dynamic atexit destructor for 'fAlignMaxKarma''
namespace f4m_142b577d0 {
// src: PC_PDB_2019 0x1429ab590: fAlignMaxKarma. One definition, two functions: its dynamic initializer 0x1429ab590 and its atexit
// destructor 0x142b577d0.
SettingT<GameSettingCollection> fAlignMaxKarma("fAlignMaxKarma", 1000.0f);
}   // namespace f4m_142b577d0

// @f4 0x142b57800
// `dynamic atexit destructor for 'fAlignMinKarma''
namespace f4m_142b57810 {
// src: PC_PDB_2019 0x1429ab600: fAlignMinKarma. One definition, two functions: its dynamic initializer 0x1429ab600 and its atexit
// destructor 0x142b57810.
SettingT<GameSettingCollection> fAlignMinKarma("fAlignMinKarma", -1000.0f);
}   // namespace f4m_142b57810

// @f4 0x142b57840
// `dynamic atexit destructor for 'uLegendaryRarity''
namespace f4m_142b57850 {
// src: PC_PDB_2019 0x1429ab6f0: uLegendaryRarity. One definition, two functions: its dynamic initializer 0x1429ab6f0 and its atexit
// destructor 0x142b57850.
SettingT<GameSettingCollection> uLegendaryRarity("uLegendaryRarity", 200u);
}   // namespace f4m_142b57850
