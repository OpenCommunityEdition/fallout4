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
    float QTrunkFlexibility() const;
    void SetTrunkFlexibility(float afValue);
    float QBranchFlexibility() const;
    void SetBranchFlexibility(float afValue);
    float QLeafFlexibility() const;
    void SetLeafFlexibility(float);
    float QTrunkAmplitude() const;
    void SetTrunkAmplitude(float afValue);
    float QFrontAmplitude() const;
    void SetFrontAmplitude(float afValue);
    float QBackAmplitude() const;
    void SetBackAmplitude(float afValue);
    float QSideAmplitude() const;
    void SetSideAmplitude(float afValue);
    float QFrontFrequency() const;
    void SetFrontFrequency(float afValue);
    float QBackFrequency() const;
    void SetBackFrequency(float afValue);
    float QSideFrequency() const;
    void SetSideFrequency(float afValue);
    float QLeafAmplitude() const;
    void SetLeafAmplitude(float afValue);
    float QLeafFrequency() const;
    void SetLeafFrequency(float afValue);
    BaseTreeData * QBaseData() const;
    void SetBaseData(BaseTreeData * apData);
    TESObjectTREE::etTreeType GetTreeType() const;
    void SetTreeType(const TESObjectTREE::etTreeType);
    virtual bool Load(TESFile * apFile);
    virtual void InitializeData();
    virtual bool Activate(TESObjectREFR *, TESObjectREFR *, TESBoundObject *, int);
    virtual bool GetActivateText(TESObjectREFR * apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> & arstrResultString);
    virtual bool ReplaceModel();
    virtual void OnRemove3D(NiAVObject * ap3D);
    virtual void OnCheckModels();
    virtual void OnCopyReference();
    virtual void OnFinishScale();
    const OBJ_TREE & QTreeData() const;
protected:
    OBJ_TREE Data;  // 0xd8
    BaseTreeData * pBaseData;  // 0x108
    TESObjectTREE::etTreeType eType;  // 0x110
};
