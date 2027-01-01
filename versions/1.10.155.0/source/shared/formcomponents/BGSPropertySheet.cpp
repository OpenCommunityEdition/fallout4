#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgspropertysheet.h"
#include "shared/formcomponents/tesform.h"

namespace BGSTypedFormValuePair { void Clear(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&); }
namespace BGSTypedFormValuePair { void SetFormValueFloat(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&, const TESForm *, float); }
namespace BGSTypedFormValuePair { void Load(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&, TESFile *); }
namespace BGSTypedFormValuePair { void ChangeIntToFloat(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&); }
namespace BGSTypedFormValuePair { void InitItem(BSTArray<BSTTuple<TESForm *, SharedVal>, BSTArrayHeapAllocator> *&, TESForm *); }

BGSPropertySheet::~BGSPropertySheet() {
    BGSTypedFormValuePair::Clear(pProperties);
}

void BGSPropertySheet::SetPropertyValue(const ActorValueInfo &arActorValue, float afValue) {
    BGSTypedFormValuePair::SetFormValueFloat(pProperties, &arActorValue, afValue);
}

void BGSPropertySheet::InitializeDataComponent() {}

void BGSPropertySheet::ClearDataComponent() {
    BGSTypedFormValuePair::Clear(pProperties);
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
