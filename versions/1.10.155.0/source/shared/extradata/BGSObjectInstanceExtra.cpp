#include <string.h>
#include "bscore/win32/bsstring_win32.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/bgsobjectinstanceextra.local.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { bool CommonCompare(const BGSObjectInstanceExtra &arThis, const BGSObjectInstanceExtra &arCompare, unsigned short ausItemIndex1, unsigned short ausItemIndex2); }

namespace {

SettingT<INISettingCollection> bWarnOnRemoveInvalidMod("bWarnOnRemoveInvalidMod:General", false);

unsigned int AttachModAndIndex(BGSMod::Attachment::Mod *apMod, unsigned char aucIndex, BGSMod::Attachment::LoadData &arData) {
    unsigned int uiattached = 0;
    if (apMod) {
        const char *psuffix = 0;
        if (aucIndex) {
            char suffixA[8];
            BSsprintf(&suffixA[0], uiattached + 8, "%u", static_cast<unsigned int>(aucIndex));
            psuffix = &suffixA[0];
        }
        uiattached = apMod->Attach3D(arData, psuffix);
    }
    return uiattached;
}

}  // namespace

bool BGSObjectInstanceExtra::CompareImpl(const BSExtraData &arCompare) const {
    if (arCompare.GetExtraType() == GetExtraType())
        return CommonCompare(*this, static_cast<const BGSObjectInstanceExtra &>(arCompare), usItemIndex,
            static_cast<const BGSObjectInstanceExtra &>(arCompare).usItemIndex);
    return true;
}

bool BGSObjectInstanceExtra::CompareForUI(const BSExtraData *apCompare) const {
    if (apCompare && apCompare->GetExtraType() == GetExtraType())
        return CommonCompare(*this, *static_cast<const BGSObjectInstanceExtra *>(apCompare), 0, 0);
    return true;
}

void BGSObjectInstanceExtra::CreateBaseInstanceData(const TESBoundObject *apObject,
    BSTSmartPointer<TBO_InstanceData> &arpInstanceData) const {
    if (apObject) {
        if (pValues || usItemIndex != 65535)
            const_cast<TESBoundObject *>(apObject)->ApplyMods(arpInstanceData, this);
    }
}

void BGSObjectInstanceExtra::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm *ploadform = (*apLoadGameBuffer).GetForm();
    if (ploadform && ploadform->IsReference())
        RecreateSubsegmentDamage(*static_cast<const TESObjectREFR *>(ploadform), true);
}

namespace {

ModDamageData::ModDamageData(BGSMod::Attachment::Mod *apMod, const BSConnectPoint::ChildOrigin *apOrigin) : pMod(apMod), pOrigin(apOrigin),
                             bIsVisible(false), bWasVisible(false), bExplode(false), bSomethingVisible(false) {}

bool ModDamageData::ShouldRemove() const {
    return (bWasVisible && !bIsVisible) ? true : false;
}

bool ModDamageData::ShouldAdd() const {
    return (!bWasVisible && bIsVisible) ? true : false;
}

bool IsDecal(const char *apName) {
    return !BSstrncmp(apName, "Decal:", 6);
}

}  // namespace
