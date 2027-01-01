#include "gamebryo/corelibs/nimain/nitlargearray.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/niformarray.h"
#include "shared/tesforms/character/tesidleform.h"

namespace BSRandom { int Int(int, int); }

bool TESIdleForm::CheckIdleEvent() const {
    return AnimEventName.QLength() != 0;
}

unsigned int TESIdleForm::GetChildCount() const {
    if (pChildIdles)
        return pChildIdles->GetSize();
    return 0;
}

TESIdleForm *TESIdleForm::GetChildByIndex(unsigned int auiIndex) {
    if (pChildIdles)
        return static_cast<TESIdleForm *>(pChildIdles->GetFormAt(auiIndex));
    return 0;
}

const TESIdleForm *TESIdleForm::GetChildByIndex(unsigned int auiIndex) const {
    if (pChildIdles)
        return static_cast<const TESIdleForm *>(pChildIdles->GetFormAt(auiIndex));
    return 0;
}

unsigned int TESIdleForm::GetIndexForChild(TESIdleForm *apChild) {
    if (pChildIdles)
        return pChildIdles->GetIndexForForm(apChild);
    return 0xFFFFFFFF;
}

void TESIdleForm::RemoveChild(TESIdleForm *apChild) {
    if (apChild && pChildIdles)
        RemoveChildAtIndex(pChildIdles->GetIndexForForm(apChild));
}

unsigned char TESIdleForm::GetLoops() const {
    if (data.cLoopMin != 0 && data.cLoopMax != 0) {
        if (data.cLoopMin == 255)
            return 255;
        if (data.cLoopMax > data.cLoopMin)
            return BSRandom::Int(data.cLoopMin, data.cLoopMax);
        return data.cLoopMax;
    }
    return 0;
}
