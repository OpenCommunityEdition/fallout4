#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "shared/formcomponents/tesform.h"

class BGSSoundCategory;
class TESFile;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BSStreamer { class ScrapStreamer; }

class BGSSoundCategorySnapshot : public TESForm {
public:
    struct CategoryMapTESFileHelper {
        CategoryMapTESFileHelper(BGSSoundCategory *apCategory, float afMultiplier);
        CategoryMapTESFileHelper() : uiCategoryFormID(0), fMultiplier(1.0f) {}
        BGSSoundCategory *QCategoryAsForm() { return reinterpret_cast<BGSSoundCategory *>(static_cast<size_t>(uiCategoryFormID)); }
        void LoadFrom(const BSStreamer::ScrapStreamer &arStreamer);
        unsigned int uiCategoryFormID;
        float fMultiplier;
    };
    BGSSoundCategorySnapshot(unsigned char aucPriority);
    BGSSoundCategorySnapshot();
    virtual ~BGSSoundCategorySnapshot();
    float GetCategoryMult(BGSSoundCategory *apCategory) const;
    unsigned char QPriority() const { return ucPriority; }
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    static const unsigned int uiTypeID = SCSN_ID;
    static const unsigned char ucHighestPrioritySC = 0;
    static const unsigned char ucLowestPrioritySC = 100;
private:
    BSTHashMap<BGSSoundCategory *, float, BSTDefaultScatterTable> CategoryMultM;
    unsigned char ucPriority;
};
