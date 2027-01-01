#include "bscore/bsassert.h"
#include "bscore/bscoremessage.h"
#include "bscore/bsrandom.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "game/misc/taskqueueinterface.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/misc/xgamesetting.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "sdk/jsoncpp/include/json/json.h"
#include "shared/formcomponents/bgsmodelmaterialswap.h"
#include "shared/formcomponents/tesdescription.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/tesforms/objects/bgsmod_object.local.h"
#endif

namespace TESModelDB { bool ExistsIn(const char *); }
namespace { extern SettingT<GameSettingCollection> *strRankSuffixA[11]; }
namespace { extern SettingT<GameSettingCollection> sRankSuffixXX; }
namespace BGSMod { namespace Attachment { BaseFormComponent *GetComponentsOMOD(TESForm *, unsigned int); } }
extern BGSDefaultObject ModCreationSkillKeywordList;
extern BGSDefaultObject ModCreationSkillGlobalList;
namespace BGSMod {
namespace Attachment {
extern SettingT<GameSettingCollection> iDefaultObjectModKeywordChance;
}}

#ifdef BETAVERSION
namespace TESFullNameJSON { void ApplyValues(TESFullName *, const Json::Value &); }
namespace TESDescriptionJSON { void ApplyValues(TESDescription *, const Json::Value &); }
namespace BGSModelMaterialSwapJSON { void ApplyValues(BGSModelMaterialSwap *, const Json::Value &); }
namespace BGSMod_ObjectJSON { void CollectValues(const BGSMod::Attachment::Mod *, Json::Value &); }
namespace BGSMod_ObjectJSON { void BGSMod_Object_MetaData(Json::Value &); }
#endif

BGSDefaultObject InspectMenu_NullMod("InspectMenu_NullMod_DO", 4,
    "Indicates that a mod is standard with a weapon and should not be listed in a list of mods in the inspect menu.");

namespace {

BGSDefaultObject ModCreationSkillKeywordList("ModCreationSkillKeywordList_DO", 94,
    "This form list should contain the same number of items as ModCreationSkillGlobalList_DO. If a mod/object has the keyword in the list, the matching global in the other list is added to the created mod rank.");

BGSDefaultObject ModCreationSkillGlobalList("ModCreationSkillGlobalList_DO", 94,
    "This form list should contain the same number of items as ModCreationSkillKeywordList_DO. If a mod/object has the keyword in the other list, the matching global in this list is added to the created mod rank.");

SettingT<GameSettingCollection> iLootJoyLevelsPerTier("iLootJoyLevelsPerTier", 5);
SettingT<GameSettingCollection> iLootJoyLvlsPerTierScaledOffset("iLootJoyLvlsPerTierScaledOffset", 0);
SettingT<GameSettingCollection> iLootJoyStandardTiersAllowedBelow("iLootJoyStandardTiersAllowedBelow", 10);
SettingT<GameSettingCollection> iLootJoyEpicTiersAllowedBelow("iLootJoyEpicTiersAllowedBelow", 0);
SettingT<GameSettingCollection> iLootJoyMaxRankDefault("iLootJoyMaxRankDefault", 4);
SettingT<GameSettingCollection> sRankSuffix00("sRankSuffix00", "");
SettingT<GameSettingCollection> sRankSuffix01("sRankSuffix01", "I");
SettingT<GameSettingCollection> sRankSuffix02("sRankSuffix02", "II");
SettingT<GameSettingCollection> sRankSuffix03("sRankSuffix03", "III");
SettingT<GameSettingCollection> sRankSuffix04("sRankSuffix04", "IV");
SettingT<GameSettingCollection> sRankSuffix05("sRankSuffix05", "V");
SettingT<GameSettingCollection> sRankSuffix06("sRankSuffix06", "VI");
SettingT<GameSettingCollection> sRankSuffix07("sRankSuffix07", "VII");
SettingT<GameSettingCollection> sRankSuffix08("sRankSuffix08", "VIII");
SettingT<GameSettingCollection> sRankSuffix09("sRankSuffix09", "IX");
SettingT<GameSettingCollection> sRankSuffix10("sRankSuffix10", "X");
SettingT<GameSettingCollection> sRankSuffixXX("sRankSuffixXX", "X+");

}  // namespace

namespace BGSMod { namespace Attachment {

SettingT<GameSettingCollection> iDefaultObjectModKeywordChance("iDefaultObjectModKeywordChance", 50);
BSFixedString FirstPersonSuffix("_1st");
BSFixedString HighResLODSuffix("_1");

}}  // namespace BGSMod::Attachment

namespace BGSMod { namespace Attachment { namespace {

RegisterComponentAccessFunction OMODregister(144, GetComponentsOMOD);

}}}  // namespace BGSMod::Attachment

namespace BGSMod { namespace Attachment {

void Mod::Reset() {
    bOptional = false;
    bChildrenExclusive = false;
    cTargetFormType = 0;
    cMaxRank = 0;
    cLvlsPerTierScaledOffset = 0;
    cPriority = 0;
}

void Mod::InitializeData() {
    bOptional = false;
    bChildrenExclusive = false;
    cTargetFormType = 0;
    cMaxRank = 0;
    cLvlsPerTierScaledOffset = 0;
    cPriority = 0;
}

unsigned int Mod::Data::GetSaveSize() const {
    return static_cast<unsigned __int64>(Container::Data::GetSaveSize()) + 8;
}

unsigned int Mod::Attach3D(BGSMod::Attachment::LoadData &arData, const char *apSuffix) const {
    unsigned int uiattached = 0;
    if (GetModelLength()) {
        NiAVObject *pav = arData.GetNext();
        NiNode *pchild = pav ? pav->IsNode() : nullptr;
        if (pchild) {
            SwapMaterials(pchild);
            uiattached = Attach3D(arData.QParent(), pchild, apSuffix);
            if (!uiattached) {
                auto attach = [&](NiAVObject *apObject) -> BSContainer::ForEachResult {
                    NiNode *pnode = apObject ? apObject->IsNode() : nullptr;
                    if (pnode && pnode != pchild)
                        uiattached = Attach3D(pnode, pchild, apSuffix);
                    return uiattached ? BSContainer::Stop : BSContainer::Continue;
                };
                arData.ForEachStackEntry(attach);
                if (!uiattached)
                    BSWARNING(WARN_LOOTJOY, "Failed to attach 3D for mod '%s' (%08X)", GetFormEditorID(), GetFormID());
            }
        }
    }
    return uiattached;
}

bool Mod::GetHighResOrFirstPersonModelName(bool abFirstPerson, char *apOutModelNameBuffer, unsigned int auiOutModelNameBufferSize) const {
    if (apOutModelNameBuffer) {
        if (abFirstPerson && GetFirstPersonModel(apOutModelNameBuffer, auiOutModelNameBufferSize)) {
            bool bExistsIn = TESModelDB::ExistsIn(apOutModelNameBuffer);
            if (!bExistsIn) {
                if (GetHighResLODModel(apOutModelNameBuffer, auiOutModelNameBufferSize))
                    return TESModelDB::ExistsIn(apOutModelNameBuffer);
                return false;
            }
            return bExistsIn;
        }
        if (GetHighResLODModel(apOutModelNameBuffer, auiOutModelNameBufferSize))
            return TESModelDB::ExistsIn(apOutModelNameBuffer);
        return false;
    }
    return false;
}

bool Mod::CanBeUsedOnForm(TESForm *apForm, const ExtraDataList &arExtra) const {
    bool busable = !cTargetFormType || (apForm && apForm->GetFormType() == cTargetFormType);
    if (busable) {
        BGSTypedKeywordValueArray<5> *passociations = GetModAssociationArray();
        if (passociations) {
            const BGSKeywordForm *pkeywords = BGSKeywordForm::GetFormAsKeywordForm(apForm);
            if (pkeywords) {
                pkeywords = pkeywords->GetInstanceKeywordData(arExtra.GetInstanceData());
                if (pkeywords) {
                    passociations->ForEachKeyword([&](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                        busable = apKeyword && pkeywords->HasKeyword(apKeyword, arExtra.GetInstanceData());
                        return busable ? BSContainer::Continue : BSContainer::Stop;
                    });
                }
            }
        }
    }

    if (busable && pAttachPoint.GetKeyword() && apForm) {
        BGSObjectInstanceExtra *pextra = static_cast<BGSObjectInstanceExtra *>(arExtra.GetExtraData(EXTRA_OBJECTINSTANCE));
        BGSAttachParentArray *parray = apForm->GetFormComponentT<BGSAttachParentArray>();
        busable = parray && parray->HasKeyword(pAttachPoint.GetKeyword());
        if (!busable && pextra) {
            pextra->ForEachAttachmentAndIndex(
                [&](Mod &arMod, unsigned char) -> BSContainer::ForEachResult {
                    BGSAttachParentArray *pparents = arMod.GetFormComponentT<BGSAttachParentArray>();
                    busable = pparents && pparents->HasKeyword(pAttachPoint.GetKeyword());
                    return busable ? BSContainer::Stop : BSContainer::Continue;
                },
                false);
        }
    } else {
        busable = false;
    }
    return busable;
}

unsigned int Mod::GetFilterChance(const INSTANCE_FILTER &arFilter, const Mod *apParentMod, bool &arbOutDefault) const {
    unsigned int uichance = 0xFFFFFFFF;
    ForEachFilterKeyword([&](BGSKeyword *apKey) -> BSContainer::ForEachResult {
        if (apKey && apKey->QRestrictedKeyword()) {
            if (!arFilter.GetKeywordChance(apKey))
                uichance = 0;
        }
        return uichance > 0 ? BSContainer::Continue : BSContainer::Stop;
    });

    if (uichance > 0) {
        bool bdone = false;
        arFilter.ForEachKeywordChance([&, this](BGSKeyword *apKey, unsigned int auiChance) -> BSContainer::ForEachResult {
            if (apKey) {
                if (auiChance == 0) {
                    if (HasFilterKeyword(apKey)) {
                        uichance = 0;
                        bdone = true;
                    }
                } else if (auiChance >= 100) {
                    if (HasFilterKeyword(apKey)) {
                        uichance = 100;
                    } else if (apParentMod && apParentMod->HasFilterKeyword(apKey)) {
                        uichance = 0;
                        bdone = true;
                    }
                } else if (HasFilterKeyword(apKey)) {
                    uichance = uichance == 0xFFFFFFFF ? auiChance : BSMAX(uichance, auiChance);
                } else if (apParentMod && apParentMod->HasFilterKeyword(apKey)) {
                    uichance = uichance == 0xFFFFFFFF ? 100 - auiChance : BSMAX(uichance, 100 - auiChance);
                }
            }
            return bdone ? BSContainer::Stop : BSContainer::Continue;
        });
    }

    if (uichance == 0xFFFFFFFF) {
        uichance = iDefaultObjectModKeywordChance.Int();
        arbOutDefault = true;
    } else {
        arbOutDefault = false;
    }
    return uichance;
}

void Mod::FindModsForLooseMod(TESObjectMISC *apLooseMod, BSScrapArray<Mod *> &arModA) {
    if (apLooseMod && apLooseMod->IsLooseMod()) {
        TESDataHandler::QInstance().ForEachFormOfType(OMOD_ID, [apLooseMod, &arModA](TESForm *apForm) -> BSContainer::ForEachResult {
            Mod *pmod = static_cast<Mod *>(apForm);
            if (pmod->GetLooseMod() == apLooseMod)
                arModA.Add(pmod);
            return BSContainer::Continue;
        });
    }
}

}}  // namespace BGSMod::Attachment

namespace BGSMod { namespace Attachment { namespace {

unsigned int CalcLevelForRankHelper(unsigned char acRank, int aiLPT, unsigned char acLPTOffset) {
    unsigned int uilevel = 0;
    if (acRank > 1)
        uilevel = (acRank - 1) * aiLPT;
    for (; acRank > 2; --acRank)
        uilevel += (acRank - 2) * acLPTOffset;
    return uilevel;
}

}}}  // namespace BGSMod::Attachment

namespace BGSMod { namespace Attachment {

const char *Mod::GetRankSuffix(unsigned int auiRank) {
    if (auiRank <= 10)
        return strRankSuffixA[auiRank]->String();
    const char *pString = sRankSuffixXX.String();
    BSWARNING(WARN_LOOTJOY, "Attempting to get rank suffix for out of range rank %u.", auiRank);
    return pString;
}

}}  // namespace BGSMod::Attachment

namespace BGSMod {

void DetachParentsAddedByNode(NiPointer<NiAVObject> &arspNode, NiNode &arRoot) {
    BSVisit::TraverseScenegraphAVObjects(arspNode, [&arRoot](NiAVObject *apPartObj) -> BSVisit::BSVisitControl {
        BSConnectPoint::ForEachParent(
            apPartObj, [&arRoot](const BSTSmartPointer<BSConnectPoint::Parent> &aspParent) -> BSContainer::ForEachResult {
                bool bfoundAttachPoint = false;
                BSVisit::TraverseScenegraphNodes(&arRoot, [&](NiNode *apNode) -> BSVisit::BSVisitControl {
                    if (apNode->GetName() == aspParent->QName()) {
                        bfoundAttachPoint = true;
                        TESObjectREFR::RemoveAddonNodes(apNode);
                        TaskQueueInterface::GetInstance()->QueueNodeDetach(apNode);
                    }
                    return bfoundAttachPoint ? BSVisit::Stop : BSVisit::Continue;
                });
                return BSContainer::Continue;
            });
        return BSVisit::Continue;
    });
}

}  // namespace BGSMod

namespace {

#ifdef BETAVERSION
void BGSMod_ObjectSerializer::DoApplyValues(BGSMod::Attachment::Mod *apMod, const Json::Value &arRoot) {
    TESFullNameJSON::ApplyValues(apMod, arRoot);
    TESDescriptionJSON::ApplyValues(apMod, arRoot);
    BGSModelMaterialSwapJSON::ApplyValues(apMod, arRoot);
}

void BGSMod_ObjectSerializer::DoCollectValues(const BGSMod::Attachment::Mod *apMod, Json::Value &arRoot) {
    BGSMod_ObjectJSON::CollectValues(apMod, arRoot);
}

void BGSMod_ObjectSerializer::CollectMetaData(Json::Value &arRoot) {
    BGSMod_ObjectJSON::BGSMod_Object_MetaData(arRoot);
}

GetFormsWithAttachParentsFunctor::GetFormsWithAttachParentsFunctor(BSScrapArray<const TESForm *> &arArrayToFillA) :
                                                                   rArrayToFillA(arArrayToFillA) {}
#endif

}  // namespace

namespace BGSMod_ObjectJSON {

#ifdef BETAVERSION
void ApplyValues(BGSMod::Attachment::Mod *apMod, const Json::Value &arRoot) {
    TESFullNameJSON::ApplyValues(apMod, arRoot);
    TESDescriptionJSON::ApplyValues(apMod, arRoot);
    BGSModelMaterialSwapJSON::ApplyValues(apMod, arRoot);
}
#endif

}  // namespace BGSMod_ObjectJSON
