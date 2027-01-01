#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSSoundDescriptorForm;
class TESFile;
class TESForm;

class BGSPickupPutdownSounds : public BaseFormComponent {
public:
    BGSPickupPutdownSounds();
    virtual ~BGSPickupPutdownSounds();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    void Load(TESFile *);
    virtual void CopyComponent(BaseFormComponent *apCopyFC);
    virtual void InitComponent(TESForm *apOwner);
    static BGSSoundDescriptorForm *GetPickupSound(TESForm *apForm, bool abReturnDefaultIfNone);
    BGSSoundDescriptorForm *GetPickupSound() const { return pPickupSound; }
    static BGSSoundDescriptorForm *GetPutdownSound(TESForm *apForm, bool abReturnDefaultIfNone);
    BGSSoundDescriptorForm *GetPutdownSound() const { return pPutdownSound; }
    void SetPickupSound(BGSSoundDescriptorForm *apSound) { pPickupSound = apSound; }
    void SetPutdownSound(BGSSoundDescriptorForm *apSound) { pPutdownSound = apSound; }
    static const unsigned int uiComponentType = 'SPPC';
private:
    BGSSoundDescriptorForm *pPickupSound;
    BGSSoundDescriptorForm *pPutdownSound;
};
