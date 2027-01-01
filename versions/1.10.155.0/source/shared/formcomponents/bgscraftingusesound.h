#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSSoundDescriptorForm;
class TESFile;
class TESForm;

class BGSCraftingUseSound : public BaseFormComponent {
public:
    BGSCraftingUseSound();
    virtual ~BGSCraftingUseSound();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    void Load(TESFile *);
    virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
    virtual void InitComponent(TESForm *apOwner);
    BGSSoundDescriptorForm *QCraftingUseSound() const { return pCraftingUseSound; }
    static BGSSoundDescriptorForm *GetCraftingUseSound(TESForm *apForm);
    void SetCraftingUseSound(BGSSoundDescriptorForm *apSound) { pCraftingUseSound = apSound; }
    static const unsigned int uiComponentType = 'SUCC';
protected:
    BGSSoundDescriptorForm *pCraftingUseSound;
};
