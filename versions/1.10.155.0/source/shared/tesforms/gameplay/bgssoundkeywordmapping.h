#pragma once
#include "bscore/bsthashmap.h"
#include "bscore/bstset.h"
#include "shared/formcomponents/tesform.h"

class BGSKeyword;
class BGSSoundDescriptorForm;
class TESFile;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class BSScrapArray;
template <class T> struct BSTScatterTableDefaultHashPolicy;
namespace BSStreamer { class ScrapStreamer; }

class BGSSoundKeywordMapping : public TESForm {
public:
    struct ReverbMapTESFileHelper {
        ReverbMapTESFileHelper(unsigned int auiReverbClass, BGSSoundDescriptorForm * apDescriptor);
        ReverbMapTESFileHelper();
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        unsigned int uiReverbClass;  // 0x0
        unsigned int uiDescriptorFormID;  // 0x4
    };
    BGSSoundKeywordMapping();
    virtual ~BGSSoundKeywordMapping();
    const BGSSoundDescriptorForm * QDescriptor() const;
    const BGSSoundDescriptorForm * QExteriorTail() const;
    const BSTSet<BGSKeyword *, BSTScatterTableDefaultHashPolicy> & QKeywordSet() const;
    const BGSSoundDescriptorForm * QVATSDescriptor() const;
    float QVATSDescriptorThreshold() const;
    const BGSSoundDescriptorForm * GetReverbDescriptor(unsigned int auiReverbClass) const;
    void GetSortedKeywordArray(BSScrapArray<const BGSKeyword *> & arOutputArray) const;
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
protected:
    BSTSet<BGSKeyword *, BSTScatterTableDefaultHashPolicy> KeywordSet;  // 0x20
    BSTHashMap<unsigned int, BGSSoundDescriptorForm *, BSTDefaultScatterTable> ReverbDescMap;  // 0x50
    BGSSoundDescriptorForm * pDescriptor;  // 0x80
    BGSSoundDescriptorForm * pExteriorTail;  // 0x88
    BGSSoundDescriptorForm * pVATSDescriptor;  // 0x90
    float fVATSDescThreshold;  // 0x98
};
