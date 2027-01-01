#pragma once
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/tesnpcdef.h"

class TESFile;

class BGSAssociationType : public TESForm {
public:
    enum MEMBER {
        PARENT,
        CHILD,
        MEMBER_COUNT,
    };
    enum FLAGS {
        FAMILY = 1,
    };
    BGSAssociationType();
    virtual ~BGSAssociationType();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    const char *GetAssociationLabel(BGSAssociationType::MEMBER aeMember, SEX aeSex) const;
    bool QFamilyAssociation() const { return uiFlags & 1; }
    static const unsigned int uiTypeID = ASTP_ID;
protected:
    BSFixedStringCS pAssociationLabel[2][2];
    unsigned int uiFlags;
};
