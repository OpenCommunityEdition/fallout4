#pragma once
#include "bscore/bsthashmap.h"
#include "shared/formcomponents/tesform.h"

class BGSSoundCategory;
class TESFile;
template <class T, class U> struct BSTDefaultScatterTable;
namespace BSStreamer { class ScrapStreamer; }

class BGSSoundCategorySnapshot : public TESForm {
public:
    struct CategoryMapTESFileHelper {
        CategoryMapTESFileHelper(BGSSoundCategory * apCategory, float afMultiplier);
        CategoryMapTESFileHelper();
        BGSSoundCategory * QCategoryAsForm();
        void LoadFrom(const BSStreamer::ScrapStreamer & arStreamer);
        unsigned int uiCategoryFormID;  // 0x0
        float fMultiplier;  // 0x4
    };
    BGSSoundCategorySnapshot(unsigned char aucPriority);
    BGSSoundCategorySnapshot();
    virtual ~BGSSoundCategorySnapshot();
    float GetCategoryMult(BGSSoundCategory * apCategory) const;
    unsigned char QPriority() const;
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    static const unsigned int uiTypeID;
    static const unsigned char ucHighestPrioritySC;
    static const unsigned char ucLowestPrioritySC;
private:
    BSTHashMap<BGSSoundCategory *, float, BSTDefaultScatterTable> CategoryMultM;  // 0x20
    unsigned char ucPriority;  // 0x50
};
