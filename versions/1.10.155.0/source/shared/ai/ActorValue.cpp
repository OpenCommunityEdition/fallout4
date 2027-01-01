#include <ctype.h>
#include <float.h>
#include <math.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "bscore/bscoretypes.h"
#include "bscore/bstarray.h"
#include "shared/ai/actorvalue.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgslocalizedstring.h"

static bool bActorValuesRegistered = false;
namespace { const ActorValueInfo *FromCacheIndex(ActorValue::Flags aeFlag, unsigned int auiIndex); }

namespace {

const ActorValueInfo *FromCacheIndex(ActorValue::Flags aeFlag, unsigned int auiIndex) {
    const ActorValueInfo *presult = nullptr;

    ActorValue::ForEachActorValue([&](const ActorValueInfo &arInfo) -> BSContainer::ForEachResult {
        const int iindex = aeFlag == ActorValue::CACHE ? arInfo.QFullCacheIndex() : arInfo.QPermanentCacheIndex();

        if (iindex == auiIndex)
            presult = &arInfo;

        return presult ? BSContainer::Stop : BSContainer::Continue;
    }, ActorValue::TYPE_COUNT);
    return presult;
}

}  // namespace

const ActorValueInfo *ActorValue::RemapActorValueIndex(int aiOldActorValue) {
    const ActorValueInfo *presult = nullptr;

    if (aiOldActorValue >= 0) {
        ForEachActorValue([&](const ActorValueInfo &arInfo) -> BSContainer::ForEachResult {
            if (arInfo.IsFlagSet(HARDCODED) && arInfo.iOldActorValue == aiOldActorValue)
                presult = &arInfo;
            return presult ? BSContainer::Stop : BSContainer::Continue;
        }, TYPE_COUNT);
    }
    return presult;
}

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

void ActorValue::FreeActorValues() {
    kHardcodedActorValuesA.Clear(true);
    iFullCacheIndexCounter = 0;
    iPermanentCacheIndexCounter = 0;
    bActorValuesRegistered = false;
}

void ActorValue::InitializeActorValues() {
    unsigned int uisize = TESDataHandler::QInstance().GetSizeOfFormList(98);
    for (unsigned int uiindex = 0; uiindex < uisize; ++uiindex) {
        TESForm *pform = TESDataHandler::QInstance().GetFormOfTypeAtIndex(98, uiindex);
        if (pform && !static_cast<ActorValueInfo *>(pform)->IsFlagSet(DEPRECATED))
            pform->InitItem();
    }
}

void ActorValueInfo::ClearData() {
}

ActorValueInfo::ActorValueInfo() : iOldActorValue(-1), uFlags(0), eAVType(ActorValue::VARIABLE), uiNumDependentActorValues(0),
    uiEnumCount(0), iFullCacheIndex(-1), iPermanentCacheIndex(-1), fDefaultValue(0.0f), uiSortIndex(99) {
    SetFormType(AVIF_ID);
    for (int i = 0; i < 15; ++i)
        pDependentActorValues[i] = 0;
    for (int j = 0; j < 10; ++j)
        sEnumNames[j] = 0;
}

#ifndef BETAVERSION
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
#endif

ActorValueInfo::~ActorValueInfo() {}

void ActorValueInfo::AddEnumeration(const char *acName) {
    if (uiEnumCount + 1 < 10) {
        sEnumNames[uiEnumCount] = acName;
        ++uiEnumCount;
    }
}

const char *ActorValueInfo::GetDefaultPath() const {
    return "Textures\\";
}

const char *ActorValueInfo::GetActorValueName() const {
    if (GetFullName() && strlen(GetFullName()) != 0)
        return GetFullName();
    return GetFormEditorID();
}

const char *ActorValueInfo::QAbbreviation() const {
    return strAbbreviation.QString();
}
