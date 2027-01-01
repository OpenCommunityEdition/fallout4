#pragma once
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
    virtual bool Load(TESFile * apFile);
    virtual void InitItemImpl();
    virtual void ClearData();
    const BGSMaterialType * QParentType() const;
    const BSFixedString & QMaterialName() const;
    unsigned int QMaterialID() const;
    const NiColor & QMaterialColor() const;
    float QBuoyancy() const;
    bool QIsStairs() const;
    bool QArrowsStick() const;
    bool QCanTunnel() const;
    bool IsDescendant(const BGSMaterialType * apPotentialParent) const;
    const BSFixedString & GetModelForBreakableFX() const;
    BGSImpactDataSet * QHavokImpactDataSet() const;
    static BGSMaterialType * GetMaterialFromID(unsigned int auiID);
    static unsigned int GetIDFromMaterial(BGSMaterialType * apMaterial);
    static const NiColor & GetColorByMaterial(unsigned int auiMaterialCRC);
    static bool GetIsStairs(unsigned int auiMaterialCRC);
    static bool GetMaterialName(unsigned int auiMaterialCRC, BSFixedString & arMaterialName);
protected:
    void CalcMaterialID();
public:
    static const unsigned int uiTypeID;
protected:
    static BSTHashMap<unsigned int, BGSMaterialType *, BSTDefaultScatterTable> MaterialIDMap;
    TESModel BreakableFXModel;  // 0x20
    BGSMaterialType * pParentType;  // 0x50
    BGSImpactDataSet * pHavokImpactDataSet;  // 0x58
    BSFixedString MaterialName;  // 0x60
    unsigned int uiMaterialID;  // 0x68
    NiColor MaterialColor;  // 0x6c
    float fBuoyancy;  // 0x78
    unsigned int uiFlags;  // 0x7c
};
