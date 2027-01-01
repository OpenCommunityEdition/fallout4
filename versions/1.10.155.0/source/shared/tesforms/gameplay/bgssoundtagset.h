#pragma once
#include "bscore/bstscattertable.h"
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
        TagMapTESFileHelper(const BSFixedString &asTag, BGSSoundDescriptorForm *apDescriptor);
        TagMapTESFileHelper() : uiDescriptorFormID(0) {}
        BGSSoundDescriptorForm *QDescriptorAsForm() {
            return reinterpret_cast<BGSSoundDescriptorForm *>(static_cast<size_t>(uiDescriptorFormID));
        }
        void Load(TESFile &arFile);
        BSFixedString sTag;
        unsigned int uiDescriptorFormID;
    };
    typedef BSTHashMap<BSFixedString, BGSSoundDescriptorForm *, BSTDefaultScatterTable> SoundTagMap;
    BGSSoundTagSet();
    virtual ~BGSSoundTagSet();
    BGSSoundDescriptorForm *LookupTag(const BSFixedString &arTag);
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    static const ENUM_FORM_ID eTypeIDC = STAG_ID;
    static const unsigned int uiTypeID = STAG_ID;
private:
    BSTHashMap<BSFixedString, BGSSoundDescriptorForm *, BSTDefaultScatterTable> SoundTags;
};
