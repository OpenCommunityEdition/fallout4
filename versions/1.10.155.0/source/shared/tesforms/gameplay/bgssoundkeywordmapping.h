#pragma once
#include "bscore/bstscattertable.h"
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
        ReverbMapTESFileHelper(unsigned int auiReverbClass, BGSSoundDescriptorForm *apDescriptor);
        ReverbMapTESFileHelper() : uiReverbClass(0), uiDescriptorFormID(0) {}
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        unsigned int uiReverbClass;
        unsigned int uiDescriptorFormID;
    };
    BGSSoundKeywordMapping();
    virtual ~BGSSoundKeywordMapping();
    const BGSSoundDescriptorForm *QDescriptor() const { return pDescriptor; }
    const BGSSoundDescriptorForm *QExteriorTail() const { return pExteriorTail; }
    const BSTSet<BGSKeyword *, BSTScatterTableDefaultHashPolicy> &QKeywordSet() const;
    const BGSSoundDescriptorForm *QVATSDescriptor() const { return pVATSDescriptor; }
    float QVATSDescriptorThreshold() const { return fVATSDescThreshold; }
    const BGSSoundDescriptorForm *GetReverbDescriptor(unsigned int auiReverbClass) const;
    void GetSortedKeywordArray(BSScrapArray<const BGSKeyword *> &arOutputArray) const;
    virtual void InitializeData();
    virtual void ClearData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
protected:
    BSTSet<BGSKeyword *, BSTScatterTableDefaultHashPolicy> KeywordSet;
    BSTHashMap<unsigned int, BGSSoundDescriptorForm *, BSTDefaultScatterTable> ReverbDescMap;
    BGSSoundDescriptorForm *pDescriptor;
    BGSSoundDescriptorForm *pExteriorTail;
    BGSSoundDescriptorForm *pVATSDescriptor;
    float fVATSDescThreshold;
};
