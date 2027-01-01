#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgspreviewtransform.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgstransform.h"

extern BGSDefaultObject DefaultPreviewTransform;

BGSDefaultObject DefaultPreviewTransform("DefaultPreviewTransform_DO", 7,
    "This transform is the one used for preview on all forms which do not have a hand tagged transform.");

BGSPreviewTransform::BGSPreviewTransform() : pTransform(0) {}

void BGSPreviewTransform::InitializeDataComponent() {
    pTransform = 0;
}

void BGSPreviewTransform::ClearDataComponent() {}

void BGSPreviewTransform::CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner) {
    if (apCopyFC && apCopyFC->GetFormComponentType() == GetFormComponentType())
        pTransform = static_cast<BGSPreviewTransform *>(apCopyFC)->pTransform;
}

BGSTransform *BGSPreviewTransform::GetPreviewTransform(TESForm *apForm) {
    if (apForm) {
        BGSPreviewTransform *pPreviewTransform = apForm->GetPreviewTransform();
        if (pPreviewTransform && pPreviewTransform->pTransform)
            return pPreviewTransform->pTransform;
        return static_cast<BGSTransform *>(DefaultPreviewTransform.QForm());
    }
    return static_cast<BGSTransform *>(DefaultPreviewTransform.QForm());
}

void BGSPreviewTransform::ApplyPreviewTransform(TESForm *apForm, NiAVObject *ap3D) {
    if (apForm) {
        if (ap3D) {
            BGSPreviewTransform *pPreviewTransform = apForm->GetPreviewTransform();
            if (pPreviewTransform) {
                if (!pPreviewTransform->pTransform) {
                    if (DefaultPreviewTransform.QForm())
                        static_cast<BGSTransform *>(DefaultPreviewTransform.QForm())->ApplyTo3D(ap3D);
                } else {
                    pPreviewTransform->pTransform->ApplyTo3D(ap3D);
                }
            } else if (DefaultPreviewTransform.QForm())
                static_cast<BGSTransform *>(DefaultPreviewTransform.QForm())->ApplyTo3D(ap3D);
        }
    }
}
