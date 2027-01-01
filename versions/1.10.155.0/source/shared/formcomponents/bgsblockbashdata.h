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
    virtual void InitComponent(TESForm *apForm);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    BGSImpactDataSet *QBlockBashImpactDataSet() const { return pBlockBashImpactDataSet; }
    BGSMaterialType *QBlockMaterial() const { return pAltBlockMaterialType; }
    void SetImpactDataSet(BGSImpactDataSet *apSet) { pBlockBashImpactDataSet = apSet; }
    void SetBlockMaterial(BGSMaterialType *apMat) { pAltBlockMaterialType = apMat; }
    static const BGSBlockBashData *GetBlockBashDataForForm(TESForm *apForm, const TBO_InstanceData *apData);
    static void ModBlockBashImpactData(TBO_InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                                       unsigned char acRank);
    static void ModBlockBashMaterial(TBO_InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
                                     unsigned char acRank);
    static const unsigned int uiComponentType = 'DBBC';
protected:
    BGSImpactDataSet *pBlockBashImpactDataSet;
    BGSMaterialType *pAltBlockMaterialType;
};
