#pragma once
#include "bscore/bstscattertable.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesmodel.h"

class BGSImpactDataSet;
class BGSMaterialType;
class TESFile;
template <class T, class U, template <class, class> class V> class BSTHashMap;
template <class T, class U> struct BSTDefaultScatterTable;

class BGSMaterialType : public TESForm {
public:
    enum FLAG {
        STAIRS = 1,
        ARROWS_STICK,
        CAN_TUNNEL = 4,
    };
    BGSMaterialType();
    virtual ~BGSMaterialType();
    virtual void InitializeData();
    virtual bool Load(TESFile *apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    const BGSMaterialType *QParentType() const { return pParentType; }
    const BSFixedString &QMaterialName() const { return MaterialName; }
    unsigned int QMaterialID() const { return uiMaterialID; }
    const NiColor &QMaterialColor() const { return MaterialColor; }
    float QBuoyancy() const { return fBuoyancy; }
    bool QIsStairs() const { return uiFlags & 1; }
    bool QArrowsStick() const { return (uiFlags >> 1) & 1; }
    bool QCanTunnel() const { return (uiFlags >> 2) & 1; }
    bool IsDescendant(const BGSMaterialType *apPotentialParent) const;
    const BSFixedString &GetModelForBreakableFX() const;
    BGSImpactDataSet *QHavokImpactDataSet() const { return pHavokImpactDataSet; }
    static BGSMaterialType *GetMaterialFromID(unsigned int auiID);
    static unsigned int GetIDFromMaterial(BGSMaterialType *apMaterial) {
        if (apMaterial)
            return apMaterial->uiMaterialID;
        return 0;
    }
    static const NiColor &GetColorByMaterial(unsigned int auiMaterialCRC);
    static bool GetIsStairs(unsigned int auiMaterialCRC);
    static bool GetMaterialName(unsigned int auiMaterialCRC, BSFixedString &arMaterialName);
protected:
    void CalcMaterialID();
public:
    static const unsigned int uiTypeID = MATT_ID;
protected:
    static BSTHashMap<unsigned int, BGSMaterialType *, BSTDefaultScatterTable> MaterialIDMap;
    TESModel BreakableFXModel;
    BGSMaterialType *pParentType;
    BGSImpactDataSet *pHavokImpactDataSet;
    BSFixedString MaterialName;
    unsigned int uiMaterialID;
    NiColor MaterialColor;
    float fBuoyancy;
    unsigned int uiFlags;
};
