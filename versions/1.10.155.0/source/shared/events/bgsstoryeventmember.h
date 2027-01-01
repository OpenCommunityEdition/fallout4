#pragma once
#include "bscore/bsstring.h"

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
    static unsigned int ConvertStringIDToUniqueID(const char *apUniqueID) { return apUniqueID[0] + (apUniqueID[1] << 8); }
    const char * QName() const;
    unsigned int QUniqueID() const { return uiUniqueID; }
    BGSStoryEventMember::DATA_TYPE QDataType() const { return eType; }
protected:
    BGSStoryEventMember::DATA_TYPE eType;  // 0x0
    unsigned int uiUniqueID;  // 0x4
    BSStringT<char, -1, DynamicMemoryManagementPol> Name;  // 0x8
};
