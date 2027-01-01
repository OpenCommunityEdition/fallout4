#include "f4_common.h"


// @f4 0x141c46bf0
// NiTextKeyExtraData::IsEqual   nitextkeyextradata.cpp:99
namespace f4m_141c46c00 {
struct TextKey_141c46c00
{
    float    time; // 0x00
    uint64_t text; // 0x08, a BSFixedString
};

// src: RTTI
class NiTextKeyExtraData
{
public:
    bool NiObject_IsEqual(NiTextKeyExtraData* other); // base class IsEqual
    bool NiTextKeyExtraData_IsEqual(NiTextKeyExtraData* other);

    uint8_t            unk00[0x18];
    uint32_t           keyCount; // 0x18
    TextKey_141c46c00* keys;     // 0x20
};

// IsEqual: the same number of keys, with the same times and texts.
bool NiTextKeyExtraData::NiTextKeyExtraData_IsEqual(NiTextKeyExtraData* other)
{
    if (!other)
    {
        return false;
    }
    if (!NiObject_IsEqual(other))
    {
        return false;
    }
    if (keyCount != other->keyCount)
    {
        return false;
    }
    for (uint32_t i = 0; i < keyCount; ++i)
    {
        if (keys[i].time != other->keys[i].time || keys[i].text != other->keys[i].text)
        {
            return false;
        }
    }
    return true;
}
}   // namespace f4m_141c46c00
