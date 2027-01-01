#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tesform.h"

namespace BGSTypedFormValuePair { void Clear(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&); }
namespace BGSTypedFormValuePair { void SetFormValueFloat(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&, const TESForm *, float); }
namespace BGSTypedFormValuePair { void Load(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&, TESFile *); }
namespace BGSTypedFormValuePair { void ChangeIntToFloat(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&); }
namespace BGSTypedFormValuePair { void InitItem(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&, TESForm *); }
namespace BGSTypedFormValuePair { float GetFormValueFloat(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *, const TESForm *); }
namespace BGSTypedFormValuePair { void Copy(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&, BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *); }

BGSPropertySheet::~BGSPropertySheet() {
    BGSTypedFormValuePair::Clear(pProperties);
}

float BGSPropertySheet::GetPropertyValue(const ActorValueInfo &arActorValue) const {
    if (pProperties)
        return BGSTypedFormValuePair::GetFormValueFloat(pProperties, &arActorValue);
    return 0.0f;
}

void BGSPropertySheet::SetPropertyValue(const ActorValueInfo &arActorValue, float afValue) {
    BGSTypedFormValuePair::SetFormValueFloat(pProperties, &arActorValue, afValue);
}

void BGSPropertySheet::InitializeDataComponent() {}

void BGSPropertySheet::ClearDataComponent() {
    BGSTypedFormValuePair::Clear(pProperties);
}

void BGSPropertySheet::CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner) {
    if (apCopyFC && apCopyFC->GetFormComponentType() == GetFormComponentType())
        BGSTypedFormValuePair::Copy(pProperties, static_cast<BGSPropertySheet *>(apCopyFC)->pProperties);
}

void BGSPropertySheet::Load(BGSPropertySheet *apSheet, TESFile *apFile) {
    if (apSheet) {
        if (apFile) {
            BGSTypedFormValuePair::Load(apSheet->pProperties, apFile);
            if (apFile->GetFormVersion() < 94)
                BGSTypedFormValuePair::ChangeIntToFloat(apSheet->pProperties);
        }
    }
}

void BGSPropertySheet::InitComponent(TESForm *apOwner) {
    BGSTypedFormValuePair::InitItem(pProperties, apOwner);
}
