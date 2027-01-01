#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bssystem/bsbasicstreamer.h"
#include "bssystem/bstsmartpointer.h"
#include "shared/extradata/extradatalist.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bsreadwritelock.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/formcomponents/bgsmod_template.local.h"
#include "shared/tesforms/objects/bgsmod_object.h"

namespace BGSMod { namespace Template { namespace Utility { void OutputModInfo(const TESBoundObject &, const BGSObjectInstanceExtra &, OutputModsFunctor &, unsigned int); } } }
extern SettingT<INISettingCollection> bLogModTemplateInstantiation;
namespace BSCoreMessage { void ProgramFlow(const char *, ...); }

SettingT<INISettingCollection> bLogModTemplateInstantiation("bLogModTemplateInstantiation:Debug", false);
#endif

BGSMod::Template::Items::~Items() {
    BGSMod::Template::Items::ClearDataComponent();
}

namespace BGSMod { namespace Template {

void Items::ClearDataComponent() {
    ItemA.ForEach([](const Item *apItem) -> BSContainer::ForEachResult {
        delete apItem;
        return BSContainer::Continue;
    });
    ItemA.Clear(true);
}

void Items::CopyComponent(BaseFormComponent *apCopyFC, TESForm *apOwner) {
    if (apCopyFC && apCopyFC->GetFormComponentType() == GetFormComponentType()) {
        ClearDataComponent();
        Items *pcopyItems = static_cast<Items *>(apCopyFC);
        ItemA.SetAllocSize(pcopyItems->QCount());
        for (unsigned int i = 0; i < pcopyItems->QCount(); ++i) {
            Item::Data copyData;
            pcopyItems->GetItem(i)->GetData(copyData);
            copyData.CloneNameKeywords();
            Add(copyData);
            ItemA[i]->TESFullName::CopyComponent(pcopyItems->GetItem(i));
        }
    }
}

Item *Item::GetParentItem() const {
    return pParentTemplate && usParent != 0xFFFF ? pParentTemplate->GetItem(usParent) : nullptr;
}

void Item::CopyNameTo(Item::Data &arDest) const {
    arDest.cKeywords = cKeywords;
    arDest.pNameKeywordA = pNameKeywordA;
}

bool Item::PassesFilter(const INSTANCE_FILTER &arFilter) const {
    bool bpasses = true;
    ForNameKeyword(
        [&](BGSKeyword *apKey) -> BSContainer::ForEachResult {
            if (apKey && apKey->QRestrictedKeyword())
                bpasses = arFilter.GetKeywordChance(apKey) != 0;
            return bpasses ? BSContainer::Continue : BSContainer::Stop;
        },
        true);
    if (bpasses) {
        arFilter.ForEachKeywordChance([&](BGSKeyword *apKey, unsigned int auiChance) -> BSContainer::ForEachResult {
            if (apKey && auiChance >= 100)
                bpasses = HasNameKeyword(apKey);
            return bpasses ? BSContainer::Continue : BSContainer::Stop;
        });
    }
    return bpasses;
}

}}  // namespace BGSMod::Template

void BGSMod::Template::Item::ClearName() {
    BGSKeyword **resource = pNameKeywordA;
    cKeywords = 0;
    delete resource;
    pNameKeywordA = 0;
}

void BGSMod::Template::Item::SetName(BGSMod::Template::Item::Data &arData) {
    BGSKeyword **pData = pNameKeywordA;
    cKeywords = 0;
    delete pData;
    pNameKeywordA = 0;
    unsigned char uiValue = arData.cKeywords;
    if (uiValue) {
        cKeywords = uiValue;
        pNameKeywordA = arData.pNameKeywordA;
        arData.pNameKeywordA = 0;
        arData.cKeywords = 0;
    }
}

void BGSMod::Template::Item::Data::ClearName() {
    BGSKeyword **resource = pNameKeywordA;
    cKeywords = 0;
    delete resource;
    pNameKeywordA = 0;
}

void BGSMod::Template::Item::Data::CloneNameKeywords() {
    if (cKeywords) {
        BGSKeyword **pkws = pNameKeywordA;
        pNameKeywordA = reinterpret_cast<BGSKeyword **>(new void *[cKeywords]);
        for (unsigned int i = 0; i < cKeywords; ++i)
            pNameKeywordA[i] = pkws[i];
    }
}

bool BGSMod::Template::Items::CreateInstanceDataForReference(TESObjectREFR *apRef, const INSTANCE_FILTER *apInstanceFilter,
    bool abUseDefault) {
    bool bcalced = false;
    {
        AutoMemContext tempMemContext(MC_GAME_MISC, false, __FILE__, __LINE__);
        if (apRef) {
            TESBoundObject *pObject = apRef->GetObjectReference();
            if (pObject) {
                bcalced = CreateInstanceDataForObjectAndExtra(*pObject, apRef->QExtra(), apInstanceFilter, abUseDefault);
                if (bcalced)
                    apRef->AddChange(-2147483648);
            }
        }
    }
    return bcalced;
}

namespace BGSMod { namespace Template { namespace Utility {

#ifdef BETAVERSION
void OutputModInfo(const TESBoundObject &arObject, const ExtraDataList &arExtra, OutputModsFunctor &arOutputFunctor,
                   unsigned int auiItemIndex) {
    BSExtraData *pExtraData = arExtra.GetExtraData(53);
    if (pExtraData)
        OutputModInfo(arObject, *static_cast<const BGSObjectInstanceExtra *>(pExtraData), arOutputFunctor, auiItemIndex);
}

void LogOutputModsFunctor::OutputTemplateItem(const char *apBuffer) {
    if (bLogModTemplateInstantiation.Bool())
        BSCoreMessage::ProgramFlow("Item '%s' chosen. Property Mods:", apBuffer);
}

void LogOutputModsFunctor::OutputMod(const Attachment::Mod &arMod, unsigned char acRank) {
    if (bLogModTemplateInstantiation.Bool())
        BSCoreMessage::ProgramFlow("...Mod '%s' %08x...Rank %u", arMod.GetFormEditorID(), arMod.GetFormID(), acRank);
}

void LogOutputModsFunctor::OutputPropertyMod(const char *apBuffer) {
    if (bLogModTemplateInstantiation.Bool())
        BSCoreMessage::ProgramFlow("......Property Mod: %s", apBuffer);
}
#endif

}}}  // namespace BGSMod::Template::Utility
