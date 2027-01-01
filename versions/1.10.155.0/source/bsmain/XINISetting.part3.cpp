#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiRefObject.h"

// @f4 0x141c93860
// INISettingCollection::SubKey   xinisetting.cpp:149
namespace f4m_141c93870 {
struct NamedEntry {
    void INISettingCollection_SubKey(char* prefix);

    uint8_t unk00[0x10];
    const char* name;
};

// Copies the part of the name before the first ':' (or all of it).
void NamedEntry::INISettingCollection_SubKey(char* prefix) {
    if (!prefix) {
        return;
    }
    *prefix = 0;
    const char* text = name;
    if (text) {
        const char* colon = strchr(text, ':');
        size_t span = colon ? static_cast<size_t>(colon - text) : strlen(text);
        uint32_t length = static_cast<uint32_t>(span);
        strncpy_s(prefix, length + static_cast<size_t>(1), text, length);
        prefix[length] = 0;
    }
}
}   // namespace f4m_141c93870
