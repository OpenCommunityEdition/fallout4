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
    virtual void CopyComponent(BaseFormComponent * apCopyFC);
    virtual void InitComponent(TESForm * apOwner);
    static BGSSoundDescriptorForm * GetPickupSound(TESForm * apForm, bool abReturnDefaultIfNone);
    BGSSoundDescriptorForm * GetPickupSound() const;
    static BGSSoundDescriptorForm * GetPutdownSound(TESForm * apForm, bool abReturnDefaultIfNone);
    BGSSoundDescriptorForm * GetPutdownSound() const;
    void SetPickupSound(BGSSoundDescriptorForm * apSound);
    void SetPutdownSound(BGSSoundDescriptorForm * apSound);
    static const unsigned int uiComponentType;
private:
    BGSSoundDescriptorForm * pPickupSound;  // 0x8
    BGSSoundDescriptorForm * pPutdownSound;  // 0x10
};
