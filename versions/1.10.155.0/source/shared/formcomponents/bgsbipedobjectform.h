#pragma once
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/misc/bipedanimdef.h"

class BGSBipedObjectForm;
class TESForm;

struct BIPED_MODEL {
    BIPED_MODEL() : iBipedObjectSlots(0) {}
    unsigned int iBipedObjectSlots;
};

class BGSBipedObjectForm : public BaseFormComponent {
public:
    virtual bool FillsBipedSlot(BIPED_OBJECT aeBipedSlot) const;
    BGSBipedObjectForm();
    virtual ~BGSBipedObjectForm();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    unsigned int QFilledSlots() const { return bipedModelData.iBipedObjectSlots; }
    bool FillsMatchingBipedSlots(BGSBipedObjectForm *apOtherBiped);
    void SetFillsBipedSlot(BIPED_OBJECT aeBipedSlot, bool abVal);
    static const BGSBipedObjectForm *GetFormAsBipedObject(const TESForm *apForm);
    static BGSBipedObjectForm *GetFormAsBipedObject(TESForm *apForm);
    static const unsigned int uiComponentType = 'FOBC';
protected:
    BIPED_MODEL bipedModelData;
};
