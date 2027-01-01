#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSMessage;
class TESFile;
class TESForm;

class BGSFeaturedItemMessage : public BaseFormComponent {
public:
    BGSFeaturedItemMessage();
    virtual ~BGSFeaturedItemMessage();
    static unsigned int GetComponentType();
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    void Load(TESFile *);
    virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
    virtual void InitComponent(TESForm *apOwner);
    BGSMessage *QFeaturedItemMessage() const { return pFeaturedItemMessage; }
    static BGSMessage *GetFeaturedItemMessage(TESForm *apForm);
    void SetFeaturedItemMessage(BGSMessage *);
    static const unsigned int uiComponentType = 'MIEF';
protected:
    BGSMessage *pFeaturedItemMessage;
};
