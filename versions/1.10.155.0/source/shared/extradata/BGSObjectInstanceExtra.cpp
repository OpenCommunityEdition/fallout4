#include <string.h>
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bstarrayalg.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bsstring_win32.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "bssystem/bstsmartpointer.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/bgsobjectinstanceextra.local.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/modelloader.h"
#include "shared/fileio/tesmodeldb.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace { bool CommonCompare(const BGSObjectInstanceExtra &arThis, const BGSObjectInstanceExtra &arCompare, unsigned short ausItemIndex1, unsigned short ausItemIndex2); }
namespace { void RemoveModGeometry(BSFadeNode *apNode, const BGSMod::Attachment::Mod *apMod); }
namespace { unsigned short FindIndexForItem(const BGSMod::Template::Item *apItem); }
#undef BS_FILE
#define BS_FILE "..\\Shared\\ExtraData\\BGSObjectInstanceExtra.cpp"

namespace {

unsigned short FindIndexForItem(const BGSMod::Template::Item *apItem) {
    unsigned short iindex = 0xffff;
    if (apItem && apItem->QParentTemplate()) {
        for (unsigned short i = 0; i < apItem->QParentTemplate()->QCount(); ++i) {
            if (apItem->QParentTemplate()->GetItem(i) == apItem) {
                iindex = i;
                break;
            }
        }
    }
    return iindex;
}

SettingT<INISettingCollection> bWarnOnRemoveInvalidMod("bWarnOnRemoveInvalidMod:General", false);

}  // namespace

BGSObjectInstanceExtra::~BGSObjectInstanceExtra() {
    delete pValues;
}

unsigned int BGSObjectInstanceExtra::Queue(const QueueData &arData) const {
    return Queue(*arData.pQueue, *arData.pArgs, false);
}

unsigned int BGSObjectInstanceExtra::Queue(BSAutoQueuedResourceCollection<TESModelDB::TESQueuedHandles> &arQueue, BSModelDB::DBTraits::ArgsType &arArgs,
                                           bool aForPlayer) {
    unsigned int uiqueued = 0;
    ForEachMod([&](BGSMod::Attachment::Mod &arMod, const ModIndexData &) -> BSContainer::ForEachResult {
        uiqueued += arMod.Queue(arQueue, arArgs, aForPlayer);
        return BSContainer::Continue;
    });
    return uiqueued;
}

unsigned int BGSObjectInstanceExtra::Queue(TESModelDB::TESQueuedHandles &arQueue, BSModelDB::DBTraits::ArgsType &arArgs, bool aForPlayer) const {
    unsigned int uiqueued = 0;
    ForEachMod([&](BGSMod::Attachment::Mod &arMod, const ModIndexData &) -> BSContainer::ForEachResult {
        uiqueued += arMod.Queue(arQueue, arArgs, aForPlayer);
        return BSContainer::Continue;
    });
    return uiqueued;
}

unsigned int BGSObjectInstanceExtra::TryQueue(const QueueData &arData) {
    const BGSObjectInstanceExtra *pextra = static_cast<const BGSObjectInstanceExtra *>(arData.pRef->QExtra().GetExtraData(EXTRA_OBJECTINSTANCE));
    return pextra ? pextra->Queue(arData) : 0;
}

namespace {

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

unsigned int BGSObjectInstanceExtra::TryAttach3D(QueueData &arData) {
    BSExtraData *extra;
    {
        extra = arData.pRef->QExtra().GetExtraData(EXTRA_OBJECTINSTANCE);
    }
    if (extra)
        return static_cast<BGSObjectInstanceExtra *>(extra)->Attach3D(arData);
    return 0;
}

BGSObjectInstanceExtra *BGSObjectInstanceExtra::MakeCopy(const BSExtraData &arCopy) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 461);
    return arCopy.GetExtraType() == EXTRA_OBJECTINSTANCE ? new BGSObjectInstanceExtra(static_cast<const BGSObjectInstanceExtra &>(arCopy)) : nullptr;
}

BGSMod::Attachment::Mod *BGSObjectInstanceExtra::GetModFromID(unsigned int auiID) {
    BGSMod::Attachment::Mod *pretval = nullptr;
    TESForm *pform = TESForm::GetFormByNumericID(auiID);
    if (pform && pform->GetFormType() == BGSMod::Attachment::Mod::uiTypeID)
        pretval = static_cast<BGSMod::Attachment::Mod *>(pform);
    return pretval;
}

bool BGSObjectInstanceExtra::HasMod(const BGSMod::Attachment::Mod &arSearchMod) {
    bool bfound = false;
    ForEachMod([&](const BGSMod::Attachment::Mod &arMod, const ModIndexData &) -> BSContainer::ForEachResult {
        bfound = arMod.GetFormID() == arSearchMod.GetFormID();
        return bfound ? BSContainer::Stop : BSContainer::Continue;
    });
    return bfound;
}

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

unsigned int BGSObjectInstanceExtra::GetNumMods(bool abIgnoreCollections) const {
    unsigned int uiresult = 0;
    ForEachModIndexData([&](const ModIndexData &arData) -> BSContainer::ForEachResult {
        TESForm *pform = TESForm::GetFormByNumericID(arData.uiObjectID);
        if (pform && pform->GetFormType() == BGSMod::Attachment::Mod::uiTypeID &&
            (!abIgnoreCollections || !static_cast<BGSMod::Attachment::Mod *>(pform)->QModCollection()))
            ++uiresult;
        return BSContainer::Continue;
    });
    return uiresult;
}

void BGSObjectInstanceExtra::InitLoadGame(BGSLoadFormBuffer *apLoadGameBuffer) {
    TESForm *ploadform = (*apLoadGameBuffer).GetForm();
    if (ploadform && ploadform->IsReference())
        RecreateSubsegmentDamage(*static_cast<const TESObjectREFR *>(ploadform), true);
}

const BGSMod::Template::Item *BGSObjectInstanceExtra::GetItem(const TESBoundObject &arObject) const {
    if (usItemIndex != 0xffff) {
        const BGSMod::Template::Items *ptemplate = arObject.GetFormComponentT<BGSMod::Template::Items>();
        if (ptemplate && usItemIndex < ptemplate->QCount())
            return ptemplate->GetItem(usItemIndex);
    }
    return nullptr;
}

bool BGSObjectInstanceExtra::AlreadyAttached(const BSFadeNode &arRoot, const BGSMod::Attachment::Mod &arMod, const char *apSuffix) {
    bool bres = false;
    unsigned int id = arMod.GetFormID();
    unsigned int suffix = apSuffix ? *apSuffix - '0' : 0;
    arRoot.ForEachGeometry([&](const BSGeometry *apGeometry) -> BSContainer::ForEachResult {
        const BSConnectPoint::ChildOrigin *pcpExtra = BSConnectPoint::ChildOrigin::Find(apGeometry);
        bres = pcpExtra && pcpExtra->QID() == id && suffix == pcpExtra->QIndex();
        return bres ? BSContainer::Stop : BSContainer::Continue;
    });
    return bres;
}

namespace {

void RemoveModGeometry(BSFadeNode *apNode, const BGSMod::Attachment::Mod *apMod) {
    if (apNode && apMod) {
        apNode->ForEachGeometry([&](BSGeometry *apGeometry) -> bool {
            const BSConnectPoint::ChildOrigin *porigin = apGeometry ? BSConnectPoint::ChildOrigin::Find(apGeometry) : nullptr;
            if (porigin && porigin->QID()) {
                if (BGSObjectInstanceExtra::GetModFromID(porigin->QID()) == apMod)
                    apGeometry->SetAppCulled(true);
            }
            return true;
        });
    }
}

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
