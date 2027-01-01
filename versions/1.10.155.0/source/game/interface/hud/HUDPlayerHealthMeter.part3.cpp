#include "f4_common.h"


// @f4 0x140a81730
// HUDMenuUtils::ShouldShowHealthBar   hudplayerhealthmeter.cpp:31
namespace f4m_140a81740 {
// src: reasoned name. The object the getter returns: its part at +0xd8.
struct LevelSource {
    char unk00[0xd8];
    void* part;  // D8
};

LevelSource* BSTSingletonImplicit_QInstance();      // returns the source object
float HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(void* part);   // reads the level from the part

// src: reasoned name. Whether the source's level is below full.
bool HUDMenuUtils_ShouldShowHealthBar()
{
    return HUDMenuUtils_CalculatePercentRelativeToAdjustedMaximumValue(BSTSingletonImplicit_QInstance()->part) < 100.0f;
}
}   // namespace f4m_140a81740
