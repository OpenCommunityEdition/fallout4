#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgsmessageicon.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesicon.h"
#include "shared/formcomponents/tesmodelrdt.h"
#include "shared/tesforms/character/tesnpcdef.h"

class TESBipedModelForm;
class TESForm;
class TESObjectREFR;
template <class T, int U, template <class, int> class V> class BSStringT;
template <class T, int U> class DynamicMemoryManagementPol;

class TESBipedModelForm : public BaseFormComponent {
public:
    TESBipedModelForm();
    virtual ~TESBipedModelForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    static TESBipedModelForm *GetFormAsBipedModel(TESForm *apForm);
    const char *GetBipedConstraint() { return ConstraintTemplate.GetModel(); }
    const char *GetIcon(SEX aeSex);
    static const char *GetIcon(TESForm *apObj, TESObjectREFR *apRef);
    const char *GetMessageIcon(SEX aeSex);
    static const char *GetMessageIcon(TESForm *apObj, TESObjectREFR *apRef);
    const char *GetWorldModel(SEX aeSex);
    static const char *GetWorldModel(TESForm *apObj, TESObjectREFR *apRef);
    BGSModelMaterialSwap *GetWorldTESModel(SEX aeSex);
    static BGSModelMaterialSwap *GetWorldTESModel(TESForm *apObj, TESObjectREFR *apRef);
    const char *GetIconDefaultPath() { return inventoryIcon[0].GetDefaultPath(); }
    const char *GetMessageIconDefaultPath();
    void SetWorldModel(SEX aeSex, const char *apModelName);
    static void CalcFemaleFilename(const char *apMaleFilename, BSStringT<char, -1, DynamicMemoryManagementPol> &aOutFemaleFilename);
    static const unsigned int uiComponentType = 'FMBC';
protected:
    BGSModelMaterialSwap worldModel[2];
    TESIcon inventoryIcon[2];
    BGSMessageIcon messageIcon[2];
    TESModelRDT ConstraintTemplate;
};
