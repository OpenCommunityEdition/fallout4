#pragma once
#include "bscore/bsassert.h"
#include "bscore/bsstring.h"

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\shared\\events\\BGSStoryEventMember.h"

template <class T, int U> class DynamicMemoryManagementPol;

class BGSStoryEventMember {
public:
    enum DATA_TYPE {
        REF,
        FORM,
        LOCATION,
        VALUE,
        KEYWORD,
        COUNT,
    };
    BGSStoryEventMember(BGSStoryEventMember::DATA_TYPE aeType, const char * apName, const char * apUniqueID);
    BGSStoryEventMember();
    static unsigned int ConvertStringIDToUniqueID(const char *apUniqueID) {
        BSASSERT(48, strlen(apUniqueID) == 2 || strlen(apUniqueID) == 1, "BGSStoryEventMember ID must be 1 or 2 characters");
        return apUniqueID[0] + (apUniqueID[1] << 8);
    }
    const char * QName() const;
    unsigned int QUniqueID() const { return uiUniqueID; }
    BGSStoryEventMember::DATA_TYPE QDataType() const { return eType; }
protected:
    BGSStoryEventMember::DATA_TYPE eType;  // 0x0
    unsigned int uiUniqueID;  // 0x4
    BSStringT<char, -1, DynamicMemoryManagementPol> Name;  // 0x8
};
