#pragma once
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"

class BGSSoundDescriptorForm;
class TESFile;
template <class T, class U> struct BSTDefaultScatterTable;

class BGSSoundTagSet : public TESForm {
public:
    struct TagMapTESFileHelper {
        TagMapTESFileHelper(const BSFixedString & asTag, BGSSoundDescriptorForm * apDescriptor);
        TagMapTESFileHelper();
        BGSSoundDescriptorForm * QDescriptorAsForm();
        void Load(TESFile & arFile);
        BSFixedString sTag;  // 0x0
        unsigned int uiDescriptorFormID;  // 0x8
    };
    typedef BSTHashMap<BSFixedString, BGSSoundDescriptorForm *, BSTDefaultScatterTable> SoundTagMap;
    BGSSoundTagSet();
    virtual ~BGSSoundTagSet();
    BGSSoundDescriptorForm * LookupTag(const BSFixedString & arTag);
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    static const ENUM_FORM_ID eTypeIDC;
    static const unsigned int uiTypeID;
private:
    BSTHashMap<BSFixedString, BGSSoundDescriptorForm *, BSTDefaultScatterTable> SoundTags;  // 0x20
};
