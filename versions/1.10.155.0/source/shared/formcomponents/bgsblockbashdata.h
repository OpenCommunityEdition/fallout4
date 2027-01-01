#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSBlockBashData;
class BGSImpactDataSet;
class BGSMaterialType;
class TBO_InstanceData;
class TESBoundObject;
class TESForm;
namespace BGSMod { namespace Property { class Mod; }}

class BGSBlockBashData : public BaseFormComponent {
public:
    BGSBlockBashData();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm * apForm);
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    BGSImpactDataSet * QBlockBashImpactDataSet() const;
    BGSMaterialType * QBlockMaterial() const;
    void SetImpactDataSet(BGSImpactDataSet * apSet);
    void SetBlockMaterial(BGSMaterialType * apMat);
    static const BGSBlockBashData * GetBlockBashDataForForm(TESForm * apForm, const TBO_InstanceData * apData);
    static void ModBlockBashImpactData(TBO_InstanceData & arData, const BGSMod::Property::Mod & arMod, const TESBoundObject * apObj, unsigned char acRank);
    static void ModBlockBashMaterial(TBO_InstanceData & arData, const BGSMod::Property::Mod & arMod, const TESBoundObject * apObj, unsigned char acRank);
    static const unsigned int uiComponentType;
protected:
    BGSImpactDataSet * pBlockBashImpactDataSet;  // 0x8
    BGSMaterialType * pAltBlockMaterialType;  // 0x10
};
