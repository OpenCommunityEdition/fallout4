#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class BGSTransform;
class NiAVObject;
class TESFile;
class TESForm;

class BGSPreviewTransform : public BaseFormComponent {
public:
    BGSPreviewTransform();
    virtual unsigned int GetFormComponentType() const { return 'NRTP'; }
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    void Load(TESFile *apFile);
    virtual void InitComponent(TESForm *apForm);
    virtual void CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner);
    virtual void CopyComponent(BaseFormComponent *) {}
    static BGSTransform *GetPreviewTransform(TESForm *apForm);
    static void ApplyPreviewTransform(TESForm *apForm, NiAVObject *ap3D);
    BGSTransform *QTransform() const { return pTransform; }
    static const unsigned int uiComponentType = 'NRTP';
protected:
    BGSTransform *pTransform;
};
