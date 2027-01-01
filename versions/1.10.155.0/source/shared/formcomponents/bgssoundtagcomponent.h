#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSSoundDescriptorForm;
class BGSSoundTagSet;
class BSFixedString;
class TESFile;
class TESForm;

class BGSSoundTagComponent : public BaseFormComponent {
public:
    BGSSoundTagComponent();
    virtual ~BGSSoundTagComponent();
    static unsigned int GetComponentType() { return 'CTAC'; }
    BGSSoundDescriptorForm *LookupTag(const BSFixedString &arTag) const;
    BGSSoundTagSet *GetTagSet() const;
    void SetTagSet(BGSSoundTagSet *apNewSet);
    void Load(TESFile *apFile);
    virtual unsigned int GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent(TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *);
    static const unsigned int uiComponentType = 'CTAC';
};
