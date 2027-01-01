#pragma once
#include "shared/formcomponents/baseformcomponent.h"

class TESImageSpaceModifier;

template <int T>
class TESImageSpaceModifiableCountForm : public BaseFormComponent {
    // TODO TESImageSpaceModifiableCountForm: DEPENDENT TESImageSpaceModifiableCountForm()
    // TODO InitializeDataComponent: DEPENDENT InitializeDataComponent()
    // TODO ClearDataComponent: DEPENDENT ClearDataComponent()
    // TODO InitItem: DEPENDENT InitItem(TESForm *)
    // TODO CopyComponent: DEPENDENT CopyComponent(BaseFormComponent *)
    // TODO GetFormImageSpaceModifying: TESImageSpaceModifier * GetFormImageSpaceModifying(DEPENDENT)
    // TODO SetFormImageSpaceModifying: DEPENDENT SetFormImageSpaceModifying(DEPENDENT, TESImageSpaceModifier *)
protected:
    TESImageSpaceModifier * pFormImageSpaceModifying[4];
};
