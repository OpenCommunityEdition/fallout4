#include "shared/ai/actorvalue.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgslocalizedstring.h"

bool ActorValueInfo::HasImplicitBaseValue(float &afBaseValue) const {
    afBaseValue = 0.0f;
    unsigned int flags = uFlags;
    if (static_cast<unsigned char>(flags >> 10) & 1) {
        afBaseValue = 0.0f;
        return true;
    }
    if (static_cast<unsigned char>(flags >> 11) & 1) {
        afBaseValue = 1.0f;
        return true;
    }
    if (static_cast<unsigned char>(flags >> 12) & 1) {
        afBaseValue = 100.0f;
        return true;
    }
    if (static_cast<unsigned char>(flags >> 13) & 1) {
        afBaseValue = fDefaultValue;
        return true;
    }
    return false;
}

namespace {

unsigned int GetActorValueFormID(int aeActorValue) {
    return aeActorValue + 700;
}

}  // namespace

void ActorValueInfo::ClearData() {
}

ActorValueInfo::ActorValueInfo(int aiOldActorValue, const char *apEditorID, ActorValue::AVType aeAVType, unsigned int auFlags) {
    iOldActorValue = aiOldActorValue;
    uFlags = auFlags | 0x80000000;
    eAVType = aeAVType;
    uiNumDependentActorValues = 0;
    uiEnumCount = 0;
    iFullCacheIndex = -1;
    iPermanentCacheIndex = -1;
    fDefaultValue = 0.0f;
    uiSortIndex = 99;
    SetFormType(AVIF_ID);
    TESForm::SetFormID(aiOldActorValue + 700, false);
    if (apEditorID)
        ActorValueInfo::SetFormEditorID(apEditorID);
    for (unsigned int iresult = 0; iresult < 15; ++iresult)
        pDependentActorValues[iresult] = 0;
    for (unsigned int i = 0; i < 10; ++i)
        sEnumNames[i] = 0;
}

void ActorValueInfo::AddEnumeration(const char *acName) {
    unsigned int uiValue = uiEnumCount;
    if (static_cast<unsigned int>(static_cast<unsigned __int64>(uiValue) + 1) < 10) {
        sEnumNames[uiValue] = acName;
        uiEnumCount += 1;
    }
}

const char *ActorValueInfo::GetDefaultPath() const {
    return "Textures\\";
}

const char *ActorValueInfo::QAbbreviation() const {
    return strAbbreviation.QString();
}
