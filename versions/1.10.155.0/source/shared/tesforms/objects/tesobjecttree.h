#pragma once
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesproduceform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjecttree_defs.h"

class NiAVObject;
class TESFile;
class TESObjectREFR;
struct BaseTreeData;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class TESObjectTREE : public TESBoundObject, public BGSModelMaterialSwap, public TESFullName, public TESProduceForm {
public:
    enum etTreeType {
        TREE_TYPE_SHORT_AND_THIN,
        TREE_TYPE_SHORT_AND_THICK,
        TREE_TYPE_TALL_AND_THIN,
        TREE_TYPE_TALL_AND_THICK,
        TREE_TYPE_COUNT,
    };
    TESObjectTREE();
    virtual ~TESObjectTREE();
    float QTrunkFlexibility() const { return Data.fTrunkFlexibility; }
    void SetTrunkFlexibility(float afValue) { Data.fTrunkFlexibility = afValue; }
    float QBranchFlexibility() const { return Data.fBranchFlexibility; }
    void SetBranchFlexibility(float afValue) { Data.fBranchFlexibility = afValue; }
    float QLeafFlexibility() const;
    void SetLeafFlexibility(float);
    float QTrunkAmplitude() const;
    void SetTrunkAmplitude(float afValue) { Data.fTrunkAmplitude = afValue; }
    float QFrontAmplitude() const;
    void SetFrontAmplitude(float afValue) { Data.fFrontAmplitude = afValue; }
    float QBackAmplitude() const;
    void SetBackAmplitude(float afValue) { Data.fBackAmplitude = afValue; }
    float QSideAmplitude() const;
    void SetSideAmplitude(float afValue) { Data.fSideAmplitude = afValue; }
    float QFrontFrequency() const;
    void SetFrontFrequency(float afValue) { Data.fFrontFrequency = afValue; }
    float QBackFrequency() const;
    void SetBackFrequency(float afValue) { Data.fBackFrequency = afValue; }
    float QSideFrequency() const;
    void SetSideFrequency(float afValue) { Data.fSideFrequency = afValue; }
    float QLeafAmplitude() const { return Data.fLeafAmplitude; }
    void SetLeafAmplitude(float afValue) { Data.fLeafAmplitude = afValue; }
    float QLeafFrequency() const { return Data.fLeafFrequency; }
    void SetLeafFrequency(float afValue) { Data.fLeafFrequency = afValue; }
    BaseTreeData *QBaseData() const { return pBaseData; }
    void SetBaseData(BaseTreeData *apData) { pBaseData = apData; }
    TESObjectTREE::etTreeType GetTreeType() const { return eType; }
    void SetTreeType(const TESObjectTREE::etTreeType);
    virtual bool Load(TESFile *apFile);
    virtual void InitializeData();
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual bool GetActivateText(TESObjectREFR *apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString);
    virtual bool ReplaceModel();
    virtual void OnRemove3D(NiAVObject *ap3D);
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    const OBJ_TREE &QTreeData() const { return Data; }
protected:
    OBJ_TREE Data;
    BaseTreeData *pBaseData;
    TESObjectTREE::etTreeType eType;
};
