#include "f4_common.h"
#include <string.h>
#include <xmmintrin.h>
#include "BSFixedString.h"
#include "NiExtraData.h"
#include "NiRefObject.h"

// @f4 0x141c937d0
// INISettingCollection::Open   xinisetting.cpp:93
namespace f4m_141c937e0 {
struct SelfLinkedObject
{
    uint8_t objectState[0x110];
    SelfLinkedObject* activeLink;

    bool INISettingCollection_Open();
};

bool SelfLinkedObject::INISettingCollection_Open()
{
    activeLink = this;
    return true;
}
}   // namespace f4m_141c937e0

// @f4 0x141c937e0
// INISettingCollection::Close   xinisetting.cpp:103
namespace f4m_141c937f0 {
// Stand-in for INISettingCollection.
struct SettingCollection141c937f0 {
    char pad000[0x110];
    void* handle;  // 110

    bool INISettingCollection_Close();
};

// src: RTTI - INISettingCollection, virtual function slot 6: close (forget the file handle); always succeeds.
bool SettingCollection141c937f0::INISettingCollection_Close()
{
    handle = NULL;
    return true;
}
}   // namespace f4m_141c937f0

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
