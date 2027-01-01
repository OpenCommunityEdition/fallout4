#include <string.h>
#include "bscore/bsassert.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscrapset.h"
#include "bscore/bstsingleton.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorymanager.h"
#include "bscore/win32/bsstring_win32.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bsutilities.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bsfixedstring.local.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "gamebryo/corelibs/nimain/bsflattenedbonetree.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bsgeometrysegmentdata.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nisystem/nifile.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/package.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/facegen/bsfacegenmanager.h"
#include "shared/facegen/bsfacegenmorphdata.h"
#include "shared/facegen/bsfacegenninode.h"
#include "shared/facegen/bsfacegenutils.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgsmod_filter.h"
#include "shared/formcomponents/bgsoverridepackcollection.h"
#include "shared/formcomponents/tesactorbasedata.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesraceform.h"
#include "shared/formulas/aiformulas.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bstransformextra.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsassociationtype.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgscharactermorph.h"
#include "shared/tesforms/character/bgscharactertint.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrelationship.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/creaturesounds.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesclass.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesnpc.local.h"
#include "shared/tesforms/character/tesnpcdef.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/gameplay/bgscolorform.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgsdefaultobjectmanager.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/gameplay/bgstextureset.h"
#include "shared/tesforms/objects/bgsformstreamer.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#ifdef BETAVERSION
#include "bscore/bstscattertable.h"
#endif

namespace { extern BSFixedString GenderSubTag; }
namespace { extern BSFixedString PronounIntSubTag; }
namespace { extern BSFixedString PronounObjSubTag; }
namespace { extern BSFixedString PronounPosObjSubTag; }
namespace { extern BSFixedString PronounPosSubTag; }
namespace { extern BSFixedString PronounRefSubTag; }
namespace { extern BSFixedString PronounSubTag; }
namespace { extern BSFixedString RaceSubTag; }
namespace { extern BSFixedString ShortNameSubTag; }
namespace { extern SettingT<GameSettingCollection> sGenderFemale; }
namespace { extern SettingT<GameSettingCollection> sGenderMale; }
namespace { extern SettingT<GameSettingCollection> sPronounFemale; }
namespace { extern SettingT<GameSettingCollection> sPronounIntFemale; }
namespace { extern SettingT<GameSettingCollection> sPronounIntMale; }
namespace { extern SettingT<GameSettingCollection> sPronounMale; }
namespace { extern SettingT<GameSettingCollection> sPronounObjFemale; }
namespace { extern SettingT<GameSettingCollection> sPronounObjMale; }
namespace { extern SettingT<GameSettingCollection> sPronounPosFemale; }
namespace { extern SettingT<GameSettingCollection> sPronounPosMale; }
namespace { extern SettingT<GameSettingCollection> sPronounPosObjFemale; }
namespace { extern SettingT<GameSettingCollection> sPronounPosObjMale; }
namespace { extern SettingT<GameSettingCollection> sPronounRefFemale; }
namespace { extern SettingT<GameSettingCollection> sPronounRefMale; }
namespace NPCAutoCalc { extern NPCAutoCalc::ThreadLocalStorage *pThreadLocalStorage; }
namespace BSGraphics {
namespace Utility {
unsigned char *GetCustomizationRemapExtraData(BSTriShape *apSrcTriShape);
}}
namespace BSGraphics {
namespace Utility {
bool ApplyExtraDataRemapBones(BSTriShape *apTriShape, bool &arBonesAdded);
}}
namespace BSGraphics {
namespace Utility {
void BakeSkinningToSkinnedGeometry(BSTriShape *apDestTriShape, BSTriShape *apSrcTriShape, unsigned char *apExtraSkinData);
}}
namespace BSGraphics {
namespace Utility {
bool CreateCustomizationRemapData(BSTriShape *apDestTriShape, BSTriShape *apSrcTriShape, unsigned char *apDataOut);
}}
namespace  {
extern BSTHashMap<unsigned int, BGSLocalizedString> AltActivateTextMap;
}
namespace  {
extern BSTHashMap<const TESNPC *, float> FacialBoneMorphIntensityMap;
}
namespace NPCAutoCalc {
static __declspec(thread) ThreadLocalStorage *pstorage;
}
extern SettingT<INISettingCollection> sLanguage;
extern SettingT<GameSettingCollection> sAttack;
extern SettingT<GameSettingCollection> sEmpty;
extern SettingT<GameSettingCollection> sPickpocket;
extern SettingT<GameSettingCollection> sRide;
extern SettingT<GameSettingCollection> sSearch;
extern SettingT<GameSettingCollection> sSteal;
extern SettingT<GameSettingCollection> sTalk;
namespace { extern BGSDefaultObject FemaleKeyword; }
extern NiPoint3 kDefaultMorphWeight;
extern FORM_ENUM_STRING formEnumString[159];
extern NiPointer<PlayerCharacter> pPlayer;
namespace { BaseFormComponent *GetComponentsNPC(TESForm *, unsigned int); }

#ifdef BETAVERSION
namespace BodyMorphingServer { TESNPC *GetEditNPC(); }
namespace BSSystemFileStreamer { void UncacheAll(bool); }
#endif

namespace {

void ModKeywords(TESNPC::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    BGSKeywordForm::ModKeywords(arData, arMod, apObj, acRank);
}

void ModEnchantments(TESNPC::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    EnchantmentItem::ModEnchantments(arData, arMod, apObj, acRank);
}

void ModMaterialSwaps(TESNPC::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    BGSMaterialSwap::ModMaterialSwaps(arData, arMod, apObj, acRank);
}

}  // namespace

void ModsXPOffset(TESNPC::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj, unsigned char acRank) {
    short cx = apObj ? const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData() ? static_cast<const TESNPC::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->sXPOffset : 0 : 0;
    arData.sXPOffset = static_cast<unsigned short>(arMod.StepValue(arData.sXPOffset, cx, acRank));
}

bool GetsXPOffset(const TESNPC::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    short sXPOffset = arData.sXPOffset;
    arDest.eOP = BGSMod::Filter::OP_INT;
    arDest.uValue.i = sXPOffset;
    return true;
}

void ModfColorRemappingIndex(TESNPC::InstanceData &arData, const BGSMod::Property::Mod &arMod, const TESBoundObject *apObj,
    unsigned char acRank) {
    float basedata;
    if (apObj && const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())
        basedata = static_cast<const TESNPC::InstanceData *>(const_cast<TESBoundObject *>(apObj)->GetBaseInstanceData())->fColorRemappingIndex;
    else
        basedata = 0.0f;
    arData.fColorRemappingIndex = arMod.StepValue(arData.fColorRemappingIndex, basedata, acRank);
}

bool GetfColorRemappingIndex(const TESNPC::InstanceData &arData, BGSMod::Filter::Value &arDest) {
    float fColorRemappingIndex = arData.fColorRemappingIndex;
    arDest.eOP = BGSMod::Filter::OP_FLOAT;
    arDest.uValue.f = fColorRemappingIndex;
    return true;
}

namespace {

BGSDefaultObject FemaleKeyword("FemaleKeyword_DO", 4,
    "This keyword gets used by TESNPC's HasKeyword to say the npc should load female anims.");

}  // namespace

namespace NPCUtils {

const BGSKeyword *GetFemaleKeyword() {
    if (FemaleKeyword.QForm() && FemaleKeyword.QForm()->GetFormTypeAsChar() == 4)
        return static_cast<const BGSKeyword *>(FemaleKeyword.QForm());
    return 0;
}

}  // namespace NPCUtils

BGSDefaultObject PlayerSpouseMale("PlayerSpouseMale_DO", 45, "The player male spouse NPC.");
BGSDefaultObject PlayerSpouseFemale("PlayerSpouseFemale_DO", 45, "The player female spouse NPC.");

BGSDefaultObject PlayerChildKeyword("PlayerChildKeyword_DO", 4,
    "Actors with this keyword use the player features combined with their opposite spouse NPC.");

BGSDefaultObject RemoveBeforeFastTravel_DO("RemoveBeforeFastTravel_DO", 4,
    "Objects with this keyword will be removed from the player before fast travel");

BGSDefaultObject NoWorkbenchRename_DO("NoWorkbenchRename_DO", 4,
    "Keyword to designate a robot that cannot be renamed at a workbench, e.g. Codsworth.");

BGSDefaultObject ScaleCustomCharController_DO("ScaleCustomCharController_DO", 4,
    "Actors with this keyword will scale their custom character controller shape.");

SettingT<GameSettingCollection> iNoseMorphCount("iNoseMorphCount", 10);
SettingT<GameSettingCollection> iBrowMorphCount("iBrowMorphCount", 10);
SettingT<GameSettingCollection> iEyeMorphCount("iEyeMorphCount", 10);
SettingT<GameSettingCollection> iLipMorphCount("iLipMorphCount", 10);
SettingT<INISettingCollection> bWarnWhenReplacingInvalidHeadParts("bWarnWhenReplacingInvalidHeadParts:General", false);
SettingT<INISettingCollection> fDefaultNPCWeightMin("fDefaultNPCWeightMin:General", 25.0f);
SettingT<INISettingCollection> fDefaultNPCWeightMax("fDefaultNPCWeightMax:General", 25.0f);

namespace HeadPart {

void HideShowHair(NiAVObject *apObj, unsigned int auiObjectNumber, bool abHide) {
    if (!apObj)
        return;
    BSGeometry *pGeometry = apObj->IsGeometry();
    if (!pGeometry)
        return;
    BSGeometry *obj = apObj->IsGeometry();
    BSGeometrySegmentData *pseg = obj->GetSegmentData();
    bool bsubSegmentsFound = false;
    if (pseg) {
        unsigned int uiuserIndex = auiObjectNumber + 30;
        for (unsigned int uiSegmentIndex = 0; uiSegmentIndex < pseg->GetNumSegments(); ++uiSegmentIndex) {
            unsigned int uisubSegmentIndex = pseg->GetSubSegmentIndex(uiSegmentIndex, uiuserIndex);
            if (uisubSegmentIndex != 255) {
                bsubSegmentsFound = true;
                if (abHide)
                    pseg->DisableSegment(uiSegmentIndex, uisubSegmentIndex, false);
                else
                    pseg->EnableSegment(uiSegmentIndex, uisubSegmentIndex, false);
            }
        }
    }
    if (!bsubSegmentsFound)
        apObj->SetAppCulled(abHide);
}

}  // namespace HeadPart

namespace {

BSReadWriteLock UniqueActorLock;
RegisterComponentAccessFunction NPCregister(45, GetComponentsNPC);

}  // namespace

BGSDefaultObject DefaultRace("DefaultRace_DO", 17, "Default race for newly-created NPCs.");
SettingT<INISettingCollection> bDisableGearedUp("bDisableGearedUp:General", true);
SettingT<GameSettingCollection> TESNPC::fNPCGeneticVariation("fNPCGeneticVariation", 0.5f);
SettingT<GameSettingCollection> fAttributeClassPrimaryBonus("fAttributeClassPrimaryBonus", 5.0f);
SettingT<GameSettingCollection> fAttributeClassSecondaryBonus("fAttributeClassSecondaryBonus", 5.0f);

#ifdef BETAVERSION
SettingT<INISettingCollection> bWarnMissingFaceTexture("bWarnMissingFaceTexture:MESSAGES", false);
#endif

TESNPC::HeadRelatedData::HeadRelatedData() : pHairColor(0), pFacialHairColor(0), pFaceDetails(0) {}

TESNPC::HeadRelatedData::HeadRelatedData(const TESNPC::HeadRelatedData &arThat) : pHairColor(arThat.pHairColor),
                                         pFacialHairColor(arThat.pFacialHairColor), pFaceDetails(arThat.pFaceDetails) {}

TESNPC::HeadRelatedData::~HeadRelatedData() {}

TESNPC::HeadRelatedData &TESNPC::HeadRelatedData::operator=(const TESNPC::HeadRelatedData &arThat) {
    pHairColor = arThat.pHairColor;
    pFacialHairColor = arThat.pFacialHairColor;
    pFaceDetails = arThat.pFaceDetails;
    return *this;
}

bool TESNPC::HeadRelatedData::operator==(const TESNPC::HeadRelatedData &arOther) const {
    return pHairColor == arOther.pHairColor && pFacialHairColor == arOther.pFacialHairColor && pFaceDetails == arOther.pFaceDetails;
}

bool TESNPC::IsHeadRelatedDataRequired() const {
    return pHeadRelatedData && (pHeadRelatedData->pHairColor || pHeadRelatedData->pFacialHairColor || pHeadRelatedData->pFaceDetails);
}

void TESNPC::SetFaceDetails(BGSTextureSet *apFaceDetails) {
    bool bResult = !pHeadRelatedData && apFaceDetails;
    if (bResult) {
        HeadRelatedData *data = static_cast<HeadRelatedData *>(MemoryManager::Instance().Allocate(24));
        if (data) {
            data->pHairColor = 0;
            data->pFacialHairColor = 0;
            data->pFaceDetails = 0;
        } else {
            data = 0;
        }
        pHeadRelatedData = data;
    }
    HeadRelatedData *headData = pHeadRelatedData;
    if (headData)
        headData->pFaceDetails = apFaceDetails;
}

void TESNPC::CopyHeadPartsFrom(BGSHeadPart *const *apHeadParts, unsigned int auiNumHeadParts) {
    unsigned int uicurrNumHeadParts = uiNumHeadParts;
    CopyHeadPartsFrom(apHeadParts, auiNumHeadParts, pHeadPartsA, uicurrNumHeadParts);
    uiNumHeadParts = uicurrNumHeadParts;
}

void TESNPC::CopyHeadPartsFrom(BGSHeadPart *const *apFromHeadPartsA, unsigned int auiFromNumHeadParts, BGSHeadPart **&apToHeadPartsA,
                               unsigned int &auiToNumHeadParts) {
    if (auiFromNumHeadParts) {
        unsigned int uistartAt = auiToNumHeadParts;
        if (apToHeadPartsA) {
            BGSHeadPart **pnewHeadPartsA = new BGSHeadPart *[uistartAt + auiFromNumHeadParts];
            for (unsigned int i = 0; i < auiToNumHeadParts; ++i)
                pnewHeadPartsA[i] = apToHeadPartsA[i];
            delete[] apToHeadPartsA;
            apToHeadPartsA = pnewHeadPartsA;
        } else {
            apToHeadPartsA = new BGSHeadPart *[auiFromNumHeadParts];
        }
        for (unsigned int i = 0; i < auiFromNumHeadParts; ++i)
            (&apToHeadPartsA[uistartAt])[i] = apFromHeadPartsA[i];
        auiToNumHeadParts = static_cast<unsigned char>(auiFromNumHeadParts + uistartAt);
    }
}

void TESNPC::CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart *> &arHeadParts) {
    if (!arHeadParts.QEmpty())
        CopyHeadPartsFrom(&arHeadParts[0], arHeadParts.QSize());
}

void TESNPC::CopyHeadPartsFrom(const BSScrapArray<BGSHeadPart *> &arHeadParts, BGSHeadPart **&apToHeadPartsA,
                               unsigned int &auiToNumHeadParts) {
    if (!arHeadParts.QEmpty())
        CopyHeadPartsFrom(&arHeadParts[0], arHeadParts.QSize(), apToHeadPartsA, auiToNumHeadParts);
}

void TESNPC::ClearHeadParts() {
    unsigned int uinumParts = uiNumHeadParts;
    ClearHeadParts(pHeadPartsA, uinumParts);
    uiNumHeadParts = uinumParts;
}

void TESNPC::ClearHeadParts(BGSHeadPart **&apHeadPartsA, unsigned int &auiNumHeadParts) {
    if (apHeadPartsA) {
        delete[] apHeadPartsA;
        apHeadPartsA = nullptr;
        auiNumHeadParts = 0;
    }
}

void TESNPC::ClearData() {
    if (pHeadRelatedData) {
        delete pHeadRelatedData;
        pHeadRelatedData = nullptr;
    }
    ClearHeadParts();
    uiNumHeadParts = 0;

    if ((actorData.iActorBaseFlags & 0x100) ? true : false) {
        delete pCreatureSounds;
        pCreatureSounds = nullptr;
    }
    AltActivateTextMap.Remove(GetFormID());

    if (pRelationshipA) {
        delete pRelationshipA;
        pRelationshipA = nullptr;
    }

    delete pTintingData;
    pTintingData = nullptr;
    delete pMorphSliderValues;
    pMorphSliderValues = nullptr;
    delete pMorphRegionSliderValuesA;
    pMorphRegionSliderValuesA = nullptr;
    delete pFacialBoneRegionSliderValues;
    pFacialBoneRegionSliderValues = nullptr;
    ResetMorphSliderValues();
    FacialBoneMorphIntensityMap.Remove(this);
}

const char *TESNPC::GetShortName() const {
    const char *pString = ShortName.QString();
    if (pString && *pString != 0)
        return pString;
    return GetFullName();
}

const char *TESNPC::GetModel(bool abChargen) const {
    if (GetFormRace())
        return GetFormRace()->GetModel(GetSex(), abChargen);
    return "";
}

bool TESNPC::GetRootBehaviorGraphName(BSFixedString &arOutFileName) const {
    return GetFormRace() && GetRootBehaviorGraphName(*GetFormRace(), GetSex(), arOutFileName, false);
}

void TESNPC::GetChargenModelName(char *apBuffer, unsigned int auiBufferLength, const char *apModelName, bool abFemale) {
    if (apModelName) {
        unsigned __int64 ilen = BSstrlen(apModelName);
        if (ilen > 4) {
            unsigned __int64 baseLen = ilen - 4;
            if (auiBufferLength > baseLen) {
                BSstrncpy(apBuffer, apModelName, baseLen);
                apBuffer[ilen - 4] = '\0';
                if (abFemale)
                    BSstrcat(apBuffer, auiBufferLength, "_female");
                BSstrcat(apBuffer, auiBufferLength, "_faceBones.nif");
            }
        }
    }
}

BGSListForm *TESNPC::GetDefaultPackList() const {
    BGSListForm *ppacklist = pDefaultPackList;
    if (!ppacklist)
        ppacklist = static_cast<BGSListForm *>(BGSDefaultObjectManager::GetDefaultObject(DO_DEFAULT_PACKLIST));
    return ppacklist;
}

namespace {

FindPackageFunctor::FindPackageFunctor(Actor *apActor) : pFound(0), pActor(apActor) {}

BSContainer::ForEachResult FindPackageFunctor::operator()(TESForm *apForm) {
    if (apForm && static_cast<TESPackage *>(apForm)->QualifyAsCurrentPackage(pActor)) {
        pFound = static_cast<TESPackage *>(apForm);
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

}  // namespace

void TESNPC::SetClass(TESClass *apClass) {
    pCl = apClass;
    AddChange(1024);
}

NPC_DATA_PERSIST::NPC_DATA_PERSIST() {}

namespace {

AddNpcsToListFunctor::AddNpcsToListFunctor(bool abCheckFlag, SEX aeSex, BSScrapArray<TESNPC *> &arOutA, TESRace *apRace)
    : pRace(apRace), eSex(aeSex), bCheckFlag(abCheckFlag), rOutA(arOutA) {}

}  // namespace

void TESNPC::CopyHeadData(const TESNPC *apNPC, bool abSetFaceNPC) {
    ClearHeadParts();

    if (apNPC->IsHeadRelatedDataRequired()) {
        if (!pHeadRelatedData)
            pHeadRelatedData = new HeadRelatedData;
        *pHeadRelatedData = *apNPC->pHeadRelatedData;
    } else if (pHeadRelatedData) {
        delete pHeadRelatedData;
        pHeadRelatedData = nullptr;
    }

    uiBodyTintColorR = apNPC->uiBodyTintColorR;
    uiBodyTintColorG = apNPC->uiBodyTintColorG;
    uiBodyTintColorB = apNPC->uiBodyTintColorB;
    uiBodyTintColorA = apNPC->uiBodyTintColorA;

    uiNumHeadParts = apNPC->uiNumHeadParts;
    if (uiNumHeadParts) {
        pHeadPartsA = new BGSHeadPart *[uiNumHeadParts];
        for (unsigned int i = 0; i < uiNumHeadParts; ++i)
            pHeadPartsA[i] = apNPC->pHeadPartsA[i];
    }

    if (apNPC->pMorphSliderValues) {
        if (!pMorphSliderValues)
            pMorphSliderValues = new BSTHashMap<unsigned int, float>;
        apNPC->pMorphSliderValues->CopyTo(*pMorphSliderValues);
    } else if (pMorphSliderValues) {
        delete pMorphSliderValues;
        pMorphSliderValues = nullptr;
    }

    if (apNPC->pTintingData) {
        if (!pTintingData)
            pTintingData = new BGSCharacterTint::Entries(0);
        pTintingData->CopyFrom(*apNPC->pTintingData);
    } else {
        delete pTintingData;
        pTintingData = nullptr;
    }

    if (apNPC->pFacialBoneRegionSliderValues) {
        if (!pFacialBoneRegionSliderValues)
            pFacialBoneRegionSliderValues = new BSTHashMap<unsigned int, BGSCharacterMorph::Transform>;
        else
            pFacialBoneRegionSliderValues->Clear();
        apNPC->pFacialBoneRegionSliderValues->CopyTo(*pFacialBoneRegionSliderValues);
    } else {
        delete pFacialBoneRegionSliderValues;
        pFacialBoneRegionSliderValues = nullptr;
    }

    if (abSetFaceNPC && (!pPlayer || this != pPlayer->GetObjectReference()))
        SetFaceNPC(const_cast<TESNPC *>(apNPC));
}

float TESNPC::GetSexFaceOffset() {
    if (GetSex() == SEX_MALE)
        return -2.0f;
    return 2.0f;
}

BGSHeadPart *TESNPC::GetHeadPart(BGSHeadPart::HeadPartType aeType) const {
    BGSHeadPart *pret;
    TESRace *u;
    SEX eValue;
    BGSHeadPart *pHeadPart;
    unsigned int i;
    pHeadPart = 0;
    i = 0;
    do {
        if (i >= uiNumHeadParts)
            break;
        pret = pHeadPartsA[i];
        if (pret->QHeadPartType() == aeType)
            pHeadPart = pret;
        ++i;
    } while (!pHeadPart);
    if (pOriginalRace && this != pPlayer->GetObjectReference()) {
        u = GetRace();
        eValue = GetSex();
        return u->GetDefaultHeadPart(eValue, aeType);
    }
    return pHeadPart;
}

void TESNPC::InitValues(bool abPC) {
    if (GetFormRace() && pCl) {
        if (IsAutoCalc())
            AutoCalcSkillsAttributes();
        AddChange(520);
    }
}

namespace NPCAutoCalc {

AVWeightPair::AVWeightPair() : pInfo(0), iWeight(0), pPrev(0), pNext(0) {}

AVWeightPairList::AVWeightPairList() : pHead(0) {}

AVWeightPairPool::AVWeightPairPool() {
    healthPair.pInfo = 0;
    healthPair.iWeight = 0;
    healthPair.pPrev = 0;
    healthPair.pNext = 0;
    actionPointsPair.pInfo = 0;
    actionPointsPair.iWeight = 0;
    actionPointsPair.pPrev = 0;
    actionPointsPair.pNext = 0;
    staminaPair.pInfo = 0;
    staminaPair.iWeight = 0;
    staminaPair.pPrev = 0;
    staminaPair.pNext = 0;
}

ThreadLocalStorage::ThreadLocalStorage() : pNext(0) {
    Pool.healthPair.pInfo = 0;
    Pool.healthPair.iWeight = 0;
    Pool.healthPair.pPrev = 0;
    Pool.healthPair.pNext = 0;
    Pool.actionPointsPair.pInfo = 0;
    Pool.actionPointsPair.iWeight = 0;
    Pool.actionPointsPair.pPrev = 0;
    Pool.actionPointsPair.pNext = 0;
    Pool.staminaPair.pInfo = 0;
    Pool.staminaPair.iWeight = 0;
    Pool.staminaPair.pPrev = 0;
    Pool.staminaPair.pNext = 0;
}

AVWeightPairPool *GetAVWeightPairPool() {
    AVWeightPairPool *presult = nullptr;
    if (!pstorage) {
        AutoMemContext tempMemContext(MC_GAME_ACTOR, true, "..\\Shared\\TESForms\\Character\\TESNPC.cpp", 2478);
        pstorage = new ThreadLocalStorage;
        // Into the list of all threads.
        ThreadLocalStorage *pold = pThreadLocalStorage;
        ThreadLocalStorage *pwitness = pold;
        do {
            pold = pwitness;
            pstorage->pNext = pold;
            pwitness = static_cast<ThreadLocalStorage *>(
                _InterlockedCompareExchangePointer(reinterpret_cast<void *volatile *>(&pThreadLocalStorage), pstorage, pold));
        } while (pwitness != pold);
    }
    if (pstorage)
        presult = &pstorage->Pool;
    return presult;
}

void ClearThreadLocalStorage() {
    while (pThreadLocalStorage) {
        ThreadLocalStorage *pcurr = pThreadLocalStorage;
        pThreadLocalStorage = pcurr->pNext;
        MemoryManager::Instance().Deallocate(pcurr);
    }
}

}  // namespace NPCAutoCalc

void TESNPC::ClearThreadLocalStorage() {
    NPCAutoCalc::ThreadLocalStorage *pcurr = NPCAutoCalc::pThreadLocalStorage;
    if (pcurr) {
        do {
            void *cur = pcurr;
            pcurr = pcurr->pNext;
            NPCAutoCalc::pThreadLocalStorage = pcurr;
            delete cur;
            pcurr = NPCAutoCalc::pThreadLocalStorage;
        } while (pcurr);
    }
}

SettingT<GameSettingCollection> iAVDAutoCalcSkillMax("iAVDAutoCalcSkillMax", 100);
SettingT<GameSettingCollection> iAVDSkillsLevelUp("iAVDSkillsLevelUp", 10);
SettingT<GameSettingCollection> iAVDhmsLevelUp("iAVDhmsLevelUp", 10);
SettingT<GameSettingCollection> iAVDSkillStart("iAVDSkillStart", 15);

TESNPC *TESNPC::GetDefaultNPC() {
    if (!pDefaultNPC) {
        TESNPC *pNPC = new TESNPC;
        pDefaultNPC = pNPC;
        pNPC->SetTemporary();
        pDefaultNPC->SetFormRace(static_cast<TESRace *>(TESDataHandler::QInstance().GetFormOfTypeAtIndex(17, 0)));
        TESForm *pFormOfTypeAtIndex = TESDataHandler::QInstance().GetFormOfTypeAtIndex(13, 0);
        TESNPC *pDefaultNP = pDefaultNPC;
        pDefaultNP->pCl = static_cast<TESClass *>(pFormOfTypeAtIndex);
        pDefaultNP->AddChange(1024);
    }
    return pDefaultNPC;
}

void TESNPC::FreeDefaultNPC() {
    if (pDefaultNPC) {
        delete pDefaultNPC;
        pDefaultNPC = 0;
    }
}

void TESNPC::UpdateAttachPointsFromRace(TESRace *apOldRace) {
    TESRace *prace = GetFormRace();
    if (prace != apOldRace) {
        if (apOldRace) {
            apOldRace->QAttachParents().ForEachKeyword([&](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                AttachParents.RemoveKeyword(apKeyword);
                return BSContainer::Continue;
            });
        }
        if (prace) {
            prace->QAttachParents().ForEachKeyword([&](BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
                AttachParents.AddKeyword(apKeyword);
                return BSContainer::Continue;
            });
        }
    }
}

void TESNPC::UnClone3D(TESObjectREFR *apRequester) {
    TESObject::UnClone3D(apRequester);
}

bool TESNPC::GetFaceGenGeomFileName(char *apFileName) const {
    const TESNPC *pnpc = this;
    while (pnpc->QFaceNPC()) {
        const TESNPC *next = pnpc;
        while (next->QFaceNPC())
            next = next->QFaceNPC();
        pnpc = next;
    }
    TESFile *pownerFile = const_cast<TESNPC *>(pnpc)->GetFile(0);
    if (!pownerFile)
        return false;
    BSsprintf(apFileName, 260, "Meshes\\Actors\\Character\\FaceGenData\\FaceGeom\\%s\\%08X.NIF", pownerFile->GetFilename(),
        (pownerFile->GetSmallFile() ? 4095 : 0xFFFFFF) & pnpc->GetFormID());
    return true;
}

void TESNPC::SetActorValue(const ActorValueInfo &arInfo, float afValue) {
    SetBaseActorValue(arInfo, afValue);
    if (arInfo.QType() != ActorValue::DERIVED_ATTRIBUTE)
        AddChange(512);
}

TESCombatStyle *TESNPC::GetCombatStyle() {
    return pCombatStyle;
}

void TESNPC::SetCombatStyle(TESCombatStyle *apCombatStyle) {
    pCombatStyle = apCombatStyle;
}

COMMAND_REFUSAL_TYPE TESNPC::CalculateDoFavor(Actor *apActor, bool, TESObjectREFR *apItemActivated, float afMoralityMult) const {
    if (apItemActivated && !apItemActivated->IsDead(true) && !static_cast<Actor *>(apItemActivated)->IsMount()) {
        Actor *targetActor = static_cast<Actor *>(apItemActivated);
        FIGHT_REACTION efight = apActor->GetFactionFightReaction(targetActor);
        if (efight == FIGHT_REACTION_ALLY || efight == FIGHT_REACTION_FRIEND) {
            apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_REFUSE, pPlayer, 0, false, false, true, false);
            apActor->GetCurrentAIProcess()->SetDoingCommand(false);
            return COMMAND_REFUSAL_ANY;
        }
        if (targetActor->GetCrimeTrackingFaction() && afMoralityMult > 0.0f) {
            apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_MORALITY_REFUSE, pPlayer, 0, false, false, true,
                false);
            return COMMAND_REFUSAL_MORAL;
        }
    }
    return COMMAND_REFUSAL_NONE;
}

bool TESNPC::GetActivateText(TESObjectREFR *apItemActivated, BSString &arstrResultString) {
    bool bretVal = false;
    if (apItemActivated) {
        Actor *pactor = apItemActivated->IsActor();
        if (pactor) {
            BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Actor, HandleManager> > spcommander(pactor->GetCommandingActor());
            if (spcommander && !pactor->IsMount()) {
                if (FixedStrings::strEnglish == sLanguage.String())
                    arstrResultString.SPrintF("%s's %s", pactor->GetDisplayFullName(), spcommander->GetDisplayFullName());
                else
                    arstrResultString.SPrintF("%s - %s", spcommander->GetDisplayFullName(), pactor->GetDisplayFullName());
                bretVal = true;
            }
        }

        NiPointer<TESObjectREFR> spdroppedWeapon;
        NiPointer<TESObjectREFR> spdroppedShieldTorchStaff;
        if (pactor) {
            pactor->QExtra().GetDroppedWeapon(spdroppedWeapon, nullptr);
            pactor->QExtra().GetDroppedShieldTorchStaff(spdroppedShieldTorchStaff);
        }
        bool breallyDead = !pactor || pactor->IsDead(true);
        bool bempty = breallyDead && apItemActivated->GetInventoryCount(false, false) == 0 && !spdroppedWeapon && !spdroppedShieldTorchStaff;
        bool bfavorAttack = pPlayer->GetActorDoingPlayerCommand() && pPlayer->GetActorDoingPlayerCommand() != pactor && pactor &&
                            !pactor->IsDead(false) && !pPlayer->ObjectCloseEnoughToPickUp(pactor);

        if (!bretVal) {
            bretVal = true;
            if (pactor && pactor->GetCurrentScene() && pactor->GetCurrentScene()->QPlayerDialogueScene()) {
                bretVal = false;
            } else if (bfavorAttack) {
                arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(), sAttack.String());
            } else if (bempty) {
                arstrResultString.SPrintF("%s\n%s\n%s", apItemActivated->GetDisplayFullName(), sSearch.String(), sEmpty.String());
            } else if (breallyDead) {
                arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(), sSearch.String());
            } else if (pactor && pactor->IsMount() && pPlayer->SeatAvailableOnMount(pactor)) {
                arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(),
                                          pactor->IsCrimeToActivate() ? sSteal.String() : sRide.String());
            } else if (pactor && !pactor->IsMount() && pPlayer->IsSneaking() && !pactor->IsPlayerTeammate() &&
                       pactor->GetAllowPickpocket()) {
                arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(), sPickpocket.String());
            } else if (pactor && !pactor->IsMount() && (!pPlayer->IsSneaking() || pactor->IsPlayerTeammate()) && pactor->CanTalk() &&
                       (!pactor->IsEssentialDown() || pactor->CanEssentialDownSpeak())) {
                BGSLocalizedString altText;
                arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(),
                                          GetActivateOverrideText(altText) ? altText.QString() : sTalk.String());
            } else {
                bretVal = false;
            }
        }
    }
    return bretVal;
}

void TESNPC::LoadSharedPlayerData(const BSStreamer::BGSFormStreamer &arStreamer) {
    bool bfemale;
    arStreamer.ReadData(bfemale);
    SetFlagBit(0x1, bfemale, true);
    AddChange(0x1000000);

    bool bloadheadData;
    arStreamer.ReadData(bloadheadData);
    if (bloadheadData) {
        if (!pHeadRelatedData)
            pHeadRelatedData = new HeadRelatedData;
        arStreamer.ReadForm(&pHeadRelatedData->pHairColor);
        unsigned int uibodyTint = 0;
        arStreamer.ReadData(uibodyTint);
        uiBodyTintColorR = static_cast<unsigned char>(uibodyTint);
        uiBodyTintColorG = static_cast<unsigned char>(uibodyTint >> 8);
        uiBodyTintColorB = static_cast<unsigned char>(uibodyTint >> 16);
        uiBodyTintColorA = static_cast<unsigned char>(uibodyTint >> 24);
        arStreamer.ReadForm(&pHeadRelatedData->pFaceDetails);
    }

    ClearHeadParts();
    arStreamer.ReadData(uiNumHeadParts);
    pHeadPartsA = new BGSHeadPart *[uiNumHeadParts];
    for (unsigned int i = 0; i < uiNumHeadParts; ++i)
        arStreamer.ReadForm(&pHeadPartsA[i]);

    bool bloadSliders;
    arStreamer.ReadData(bloadSliders);
    if (bloadSliders) {
        if (pMorphSliderValues)
            pMorphSliderValues->Clear();
        else
            pMorphSliderValues = new BSTHashMap<unsigned int, float>;
        unsigned int uisliderCount = 0;
        arStreamer.ReadData(uisliderCount);
        for (unsigned int i = 0; i < uisliderCount; ++i) {
            unsigned int uiid = 0;
            float fvalue = 0.0f;
            arStreamer.ReadData(uiid);
            arStreamer.ReadData(fvalue);
            pMorphSliderValues->SetAt(uiid, fvalue);
        }
    }

    unsigned int uifacialBoneRegionDataCount = 0;
    arStreamer.ReadData(uifacialBoneRegionDataCount);
    if (uifacialBoneRegionDataCount) {
        if (!pFacialBoneRegionSliderValues)
            pFacialBoneRegionSliderValues = new BSTHashMap<unsigned int, BGSCharacterMorph::Transform>;
        else
            pFacialBoneRegionSliderValues->Clear();
        for (unsigned int i = 0; i < uifacialBoneRegionDataCount; ++i) {
            unsigned int uiid = 0;
            arStreamer.ReadData(uiid);
            BGSCharacterMorph::Transform ktransform;
            ktransform.LoadFrom(arStreamer.QSimpleStreamer());
            pFacialBoneRegionSliderValues->SetAt(uiid, ktransform);
        }
    } else {
        delete pFacialBoneRegionSliderValues;
        pFacialBoneRegionSliderValues = nullptr;
    }

    unsigned int numEntries = 0;
    arStreamer.ReadData(numEntries);
    if (numEntries) {
        BGSCharacterTint::Template::Groups *ptemplate = GetFormRace()->GetTintingTemplate(GetSex());
        if (!pTintingData)
            pTintingData = new BGSCharacterTint::Entries(0);
        pTintingData->LoadFromBuffer(ptemplate, arStreamer.QSimpleStreamer(), numEntries);
    }
    AddChange(0x800);

    unsigned int uinumScales = 0;
    arStreamer.ReadData(uinumScales);
    if (uinumScales) {
        if (!pMorphRegionSliderValuesA)
            pMorphRegionSliderValuesA = new BSTArray<float>;
        else
            pMorphRegionSliderValuesA->Clear(true);
        for (unsigned int i = 0; i < uinumScales; ++i) {
            float fvalue = 0.0f;
            arStreamer.ReadData(fvalue);
            pMorphRegionSliderValuesA->Add(fvalue);
        }
    } else {
        delete pMorphRegionSliderValuesA;
        pMorphRegionSliderValuesA = nullptr;
    }
    arStreamer.ReadData(MorphWeight);
}

namespace {

RemovePartsFromList::RemovePartsFromList(BSScrapArray<BGSHeadPart *> *apScrap) : pScrap(apScrap), bHeadPartsChanged(false) {}

bool RemovePartsFromList::QPartsChanged() const {
    return bHeadPartsChanged;
}

}  // namespace

bool TESNPC::FindInFileFast(TESFile *apFile) {
    return apFile && iFileOffset != 0 && apFile->OpenTES(NiFile::READ_ONLY, false) && apFile->SetOffset(iFileOffset) &&
        apFile->GetTESForm() == formEnumString[45].cFormID && apFile->GetFormData()->iFormID == GetFormID();
}

void TESNPC::ApplyWeightFaceMorph(BSFaceGenNiNode *apFaceGenNiNode) const {}

void TESNPC::ApplyWeightFaceMorph(BSTriShape *apTriShape) const {}

void TESNPC::ApplyAllCustomizationMorphs(const BSScrapArray<BGSHeadPart *> &arHeadPartA, BSFaceGenNiNode *apHeadNode) const {
    TESRace *prace = GetFormRace();
    if (prace) {
        if (pMorphSliderValues) {
            pMorphSliderValues->ForEach([&](unsigned int auiID, float afValue) -> BSContainer::ForEachResult {
                BGSCharacterMorph::Preset *ppreset = prace->GetMorphPreset(auiID);
                if (ppreset) {
                    float fpresetValue = GetMorphSliderValue(ppreset->QID());
                    BSFaceGenManager::QInstance().ApplyCharGenMorphToHead(arHeadPartA, apHeadNode, this, ppreset->cMorph, fpresetValue);
                } else {
                    BSFixedString cmorphName(GetMorphNameForSlider(auiID, afValue));
                    if (!cmorphName.QEmpty())
                        BSFaceGenManager::QInstance().ApplyCharGenMorphToHead(arHeadPartA, apHeadNode, this, cmorphName, fabs(afValue));
                }
                return BSContainer::Continue;
            });
        }
    }
}

void TESNPC::ApplyAllCustomizationMorphs(BGSHeadPart *apHeadPart, BSFaceGenNiNode *apHeadNode) const {
    TESRace *prace = GetFormRace();
    if (prace) {
        if (pMorphSliderValues) {
            pMorphSliderValues->ForEach([&](unsigned int auiID, float afValue) -> BSContainer::ForEachResult {
                BGSCharacterMorph::Preset *ppreset = prace->GetMorphPreset(auiID);
                if (ppreset) {
                    float fpresetValue = GetMorphSliderValue(ppreset->QID());
                    BSFaceGenManager::QInstance().ApplyCharGenMorphToHeadPart(apHeadNode, apHeadPart, ppreset->cMorph, fpresetValue);
                } else {
                    BSFixedString cmorphName(GetMorphNameForSlider(auiID, afValue));
                    if (!cmorphName.QEmpty())
                        BSFaceGenManager::QInstance().ApplyCharGenMorphToHeadPart(apHeadNode, apHeadPart, cmorphName, fabs(afValue));
                }
                return BSContainer::Continue;
            });
        }
    }
}

void TESNPC::BakeChargenMorphs(NiNode *apDestFaceNode, NiNode *apSrcFaceNode, const BSTHashMap<BSFixedString, NiPoint3> *apBoneScaleMap) {
    if (apDestFaceNode) {
        NiUpdateData kupdate;
        apDestFaceNode->Update(kupdate);
        apSrcFaceNode->Update(kupdate);
        apDestFaceNode->ForEachChild([&](NiAVObject *apObject) -> BSContainer::ForEachResult {
            BSTriShape *ptriShape = apObject->IsTriShape();
            if (ptriShape && ptriShape->QSkinInstance()) {
                BSTriShape *pcustomTriShape = nullptr;
                apSrcFaceNode->ForEachChild([&](NiAVObject *apCustChild) -> BSContainer::ForEachResult {
                    if (apCustChild->GetName() == ptriShape->GetName()) {
                        BSTriShape *pcustTriShape = apCustChild->IsTriShape();
                        if (pcustTriShape && pcustTriShape->QVertexCount() == ptriShape->QVertexCount())
                            pcustomTriShape = pcustTriShape;
                    }
                    return pcustomTriShape ? BSContainer::Stop : BSContainer::Continue;
                });

                if (pcustomTriShape) {
                    unsigned char *pextraSkinData = BSGraphics::Utility::GetCustomizationRemapExtraData(pcustomTriShape);
                    if (pextraSkinData) {
                        bool bbonesAdded = false;
                        if (BSGraphics::Utility::ApplyExtraDataRemapBones(pcustomTriShape, bbonesAdded)) {
                            if (bbonesAdded)
                                ScaleSkinBones(pcustomTriShape->QSkinInstance(), apBoneScaleMap, nullptr, nullptr);
                            BSGraphics::Utility::BakeSkinningToSkinnedGeometry(ptriShape, pcustomTriShape, pextraSkinData);
                        }
                    } else {
                        MemoryManager::AutoScrapBuffer buffer(ptriShape->QVertexCount() * 12, 8);
                        unsigned char *pdata = static_cast<unsigned char *>(buffer.QPtr());
                        if (BSGraphics::Utility::CreateCustomizationRemapData(ptriShape, pcustomTriShape, pdata))
                            BSGraphics::Utility::BakeSkinningToSkinnedGeometry(ptriShape, pcustomTriShape, pdata);
                    }
                }
                BSFaceGenBaseMorphExtraData *pextraData = BSFaceGenUtils::GetFaceGenExtraData<BSFaceGenBaseMorphExtraData>(ptriShape);
                if (pextraData)
                    pextraData->ResetAllBaseVertices(ptriShape);
            }
            return BSContainer::Continue;
        });
    }
}

int TESNPC::GetSoundLevelValue() {
    return AiFormulas::GetSoundLevelValue(static_cast<SOUND_LEVEL>(ucSoundLevel), 1.0f);
}

TESObjectARMO *TESNPC::GetSkin() const {
    TESObjectARMO *pskin = QFormSkin();
    if (!pskin && GetFormRace())
        pskin = GetFormRace()->QFormSkin();
    return pskin;
}

bool TESNPC::CanUseHeadPart(BGSHeadPart *apPart) const {
    bool bResult = apPart && apPart->GetIsValidForRace(GetRace());
    if (bResult) {
        bool bOtherResult;
        if (!GetSex())
            bOtherResult = apPart->QCanBeMale();
        else
            bOtherResult = apPart->QCanBeFemale();
        if (bOtherResult)
            return true;
    }
    return false;
}

void TESNPC::IntegrityCheckForPackFormLists(BGSListForm *&arpFormList, const char *apListName) {
    if (!arpFormList || !apListName)
        return;
    unsigned int uitempint = reinterpret_cast<unsigned int>(arpFormList);
    unsigned int local = uitempint;
    TESFile *a = GetFile(-1);
    AddCompileIndex(local, a);
    TESForm *pform = GetFormByNumericID(local);
    if (pform && pform->GetFormTypeAsChar() == FLST_ID) {
        arpFormList = static_cast<BGSListForm *>(pform);
        return;
    }
    arpFormList = 0;
}

namespace {

BSFixedString PronounSubTag("Pronoun");
SettingT<GameSettingCollection> sPronounMale("sPronounMale", "he");
SettingT<GameSettingCollection> sPronounFemale("sPronounFemale", "she");
BSFixedString PronounObjSubTag("PronounObj");
SettingT<GameSettingCollection> sPronounObjMale("sPronounObjMale", "him");
SettingT<GameSettingCollection> sPronounObjFemale("sPronounObjFemale", "her");
BSFixedString PronounPosSubTag("PronounPos");
SettingT<GameSettingCollection> sPronounPosMale("sPronounPosMale", "his");
SettingT<GameSettingCollection> sPronounPosFemale("sPronounPosFemale", "hers");
BSFixedString PronounPosObjSubTag("PronounPosObj");
SettingT<GameSettingCollection> sPronounPosObjMale("sPronounPosObjMale", "his");
SettingT<GameSettingCollection> sPronounPosObjFemale("sPronounPosObjFemale", "her");
BSFixedString PronounRefSubTag("PronounRef");
SettingT<GameSettingCollection> sPronounRefMale("sPronounRefMale", "himself");
SettingT<GameSettingCollection> sPronounRefFemale("sPronounRefFemale", "herself");
BSFixedString PronounIntSubTag("PronounInt");
SettingT<GameSettingCollection> sPronounIntMale("sPronounIntMale", "himself");
SettingT<GameSettingCollection> sPronounIntFemale("sPronounIntFemale", "herself");
BSFixedString GenderSubTag("Gender");
SettingT<GameSettingCollection> sGenderMale("sGenderMale", "male");
SettingT<GameSettingCollection> sGenderFemale("sGenderFemale", "female");
BSFixedString RaceSubTag("Race");
BSFixedString ShortNameSubTag("ShortName");

}  // namespace

const char *TESNPC::GetTextForParsedSubTag(const BSFixedString &aSubTag) const {
    return !operator!=(aSubTag,
        PronounSubTag) ? !static_cast<unsigned __int64>(GetSex()) ? sPronounMale.uValue.str : sPronounFemale.uValue.str : !operator!=(aSubTag, PronounObjSubTag) ? !static_cast<unsigned __int64>(GetSex()) ? sPronounObjMale.uValue.str : sPronounObjFemale.uValue.str : !operator!=(aSubTag, PronounPosSubTag) ? !static_cast<unsigned __int64>(GetSex()) ? sPronounPosMale.uValue.str : sPronounPosFemale.uValue.str : !operator!=(aSubTag, PronounPosObjSubTag) ? !static_cast<unsigned __int64>(GetSex()) ? sPronounPosObjMale.uValue.str : sPronounPosObjFemale.uValue.str : !operator!=(aSubTag, PronounRefSubTag) ? !static_cast<unsigned __int64>(GetSex()) ? sPronounRefMale.uValue.str : sPronounRefFemale.uValue.str : !operator!=(aSubTag, PronounIntSubTag) ? !static_cast<unsigned __int64>(GetSex()) ? sPronounIntMale.uValue.str : sPronounIntFemale.uValue.str : !operator!=(aSubTag, RaceSubTag) ? GetFullName(GetRace()) : !operator!=(aSubTag, GenderSubTag) ? !static_cast<unsigned __int64>(GetSex()) ? sGenderMale.uValue.str : sGenderFemale.uValue.str : !operator!=(aSubTag, ShortNameSubTag) ? GetShortName() : TESForm::GetTextForParsedSubTag(aSubTag);
}

FindAssociationType::FindAssociationType(BGSAssociationType *apType) : pSearchType(apType), bFound(false) {}

BSContainer::ForEachResult FindAssociationType::operator()(const BGSRelationship *apRel) {
    if (apRel && apRel->QAssociationType() == pSearchType) {
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

FindFamilyType::FindFamilyType() : bFound(false) {}

BSContainer::ForEachResult FindFamilyType::operator()(const BGSRelationship *apRel) {
    if (apRel && apRel->QAssociationType() && apRel->QAssociationType()->QFamilyAssociation()) {
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

FindMinMaxRelationships::FindMinMaxRelationships() : pBest(0), iBest(-2147483648), pWorst(0), iWorst(0x7FFFFFFF) {}

BSContainer::ForEachResult FindMinMaxRelationships::operator()(const BGSRelationship *apRel) {
    if (apRel) {
        int iRelationshipValue = BGSRelationship::GetRelationshipValue(apRel->GetRelationshipLevel());
        if (iRelationshipValue > iBest) {
            iBest = iRelationshipValue;
            pBest = apRel;
        }
        if (iRelationshipValue < iWorst) {
            iWorst = iRelationshipValue;
            pWorst = apRel;
        }
    }
    return BSContainer::Continue;
}

MakeFriendanEnemyofPlayerfunctor::MakeFriendanEnemyofPlayerfunctor() {}

BSContainer::ForEachResult MakeFriendanEnemyofPlayerfunctor::operator()(const BGSRelationship *apRel) {
    if (apRel && apRel->GetRelationshipLevel() <= BGSRelationship::FRIEND)
        BGSRelationship::SetRelationshipLevel(apRel->QNPC2(), pPlayer->GetNPC(), BGSRelationship::FOE);
    return BSContainer::Continue;
}

TESPackage *TESNPC::ComputeSpectatorOverrideInteruptPackage(Actor *apActor) {
    ExtraAliasInstanceArray *paliasextra = apActor->QExtra().GetExtraAliasInstanceArray();
    if (paliasextra) {
        TESPackage *poverride = paliasextra->FindSpectatorOverrideInteruptPackage(apActor);
        if (poverride)
            return poverride;
    }
    return ComputePackage(apActor, pSpectatorOverRidePackList);
}

TESPackage *TESNPC::ComputeFollowerCommandPackage(Actor *apActor) {
    return ComputePackage(apActor, pFollowerCommandPackList);
}

TESPackage *TESNPC::ComputePlayerOnElevatorOverridePackage(Actor *apActor) {
    return ComputePackage(apActor, pElevatorOverRidePackList);
}

void TESNPC::SetDefaultOutfit(BGSOutfit *apOutfit) {
    pDefOutfit = apOutfit;
    AddChange(0x1000);
}

void TESNPC::SetSleepOutfit(BGSOutfit *apOutfit) {
    pSleepOutfit = apOutfit;
    AddChange(0x2000);
}

const char *TESNPC::GetMorphNameForSlider(unsigned int auiSliderID, float afVal) const {
    const char *pret = nullptr;
    if (GetFormRace()) {
        BGSCharacterMorph::Slider *pslider = GetFormRace()->GetMorphSlider(auiSliderID);
        if (pslider) {
            pret = (afVal >= 0.0f ? pslider->pMorphNamesA[1] : pslider->pMorphNamesA[0]).QString();
            if (BSstrempty(pret))
                pret = afVal < 0.0f ? pslider->pMorphNamesA[1].QString() : pslider->pMorphNamesA[0].QString();
        }
    }
    return pret;
}

bool TESNPC::AddMorphPreset(unsigned int auiPresetID, float afValue) {
    bool bcanAdd = false;
    if (GetFormRace()) {
        BGSCharacterMorph::Preset *ppresetExists = GetFormRace()->GetMorphPreset(auiPresetID);
        if (ppresetExists) {
            const BGSCharacterMorph::Group *pgroup = GetFormRace()->GetOwnerMorphGroupForPreset(auiPresetID);
            if (pMorphSliderValues) {
                pMorphSliderValues->ForEach([&](unsigned int auiTestID, float) -> BSContainer::ForEachResult {
                    BGSCharacterMorph::Preset *ppreset = GetFormRace()->GetMorphPreset(auiTestID);
                    if (ppreset) {
                        const BGSCharacterMorph::Group *ptestGroup = GetFormRace()->GetOwnerMorphGroupForPreset(auiTestID);
                        if (ptestGroup == pgroup)
                            bcanAdd = false;
                    }
                    return bcanAdd ? BSContainer::Continue : BSContainer::Stop;
                });
            }
            if (bcanAdd) {
                if (!pMorphSliderValues)
                    pMorphSliderValues = new BSTHashMap<unsigned int, float>;
                pMorphSliderValues->SetAt(auiPresetID, afValue);
            }
        }
    }
    return bcanAdd;
}

float TESNPC::GetMorphSliderValue(unsigned int auiSliderID) const {
    float fretval = 0.0f;
    if (pMorphSliderValues)
        pMorphSliderValues->GetAt(auiSliderID, fretval);
    return fretval;
}

void TESNPC::RemoveHeadPart(BGSHeadPart *apHeadPart, bool abRemoveExtraParts) {
    if (apHeadPart) {
        if (abRemoveExtraParts) {
            apHeadPart->ForEachExtraHeadPart([&](BGSHeadPart *apExtra) -> BSContainer::ForEachResult {
                RemoveHeadPart(apExtra, true);
                return BSContainer::Continue;
            });
        }
        BSScrapArray<BGSHeadPart *> temparray(uiNumHeadParts);
        for (unsigned int i = 0; i < uiNumHeadParts; ++i) {
            if (apHeadPart != pHeadPartsA[i])
                temparray.Add(pHeadPartsA[i]);
        }
        if (temparray.QSize() != uiNumHeadParts) {
            ClearHeadParts();
            CopyHeadPartsFrom(temparray);
        }
    }
}

const BGSCharacterTint::Template::Groups *TESNPC::GetTintingTemplate() const {
    return GetRace() ? GetRace()->GetTintingTemplate(GetSex()) : nullptr;
}

bool TESNPC::AddHeadPart(BGSHeadPart *apPart, bool abEnsureUnique, bool abIgnoreIfRaceDefault, bool abAddExtraParts) {
    bool badded = false;
    if (apPart && (!abIgnoreIfRaceDefault || !GetRace()->GetHasDefaultHeadPart(GetSex(), apPart))) {
        if (abAddExtraParts) {
            apPart->ForEachExtraHeadPart([&](BGSHeadPart *apExtra) -> BSContainer::ForEachResult {
                AddHeadPart(apExtra, true, false, true);
                return BSContainer::Continue;
            });
        }
        BSScrapArray<BGSHeadPart *> temparray(uiNumHeadParts + 1);
        temparray.Add(apPart);
        for (unsigned int i = 0; i < uiNumHeadParts; ++i) {
            if (!abEnsureUnique || !BGSHeadPart::GetMustHeadPartBeUnique(apPart->QHeadPartType()) ||
                pHeadPartsA[i]->QHeadPartType() != apPart->QHeadPartType())
                temparray.Add(pHeadPartsA[i]);
        }
        ClearHeadParts();
        CopyHeadPartsFrom(temparray);
        badded = true;
    }
    return badded;
}

BGSHeadPart *TESNPC::GetHeadPart(BGSHeadPart::HeadPartType aeType) {
    BGSHeadPart *pret = 0;
    for (unsigned int i = 0; !pret && i < uiNumHeadParts; ++i) {
        BGSHeadPart *pHeadPart = pHeadPartsA[i];
        if (pHeadPart && pHeadPart->QType() == aeType)
            pret = pHeadPart;
    }
    return pret;
}

void TESNPC::InitNaked(const BSTSmartPointer<BipedAnim> &aspBipedAnim) {
    if (aspBipedAnim)
        aspBipedAnim->InitNaked(GetFormRace(), GetSkin(), GetFlagBit(1) ? SEX_FEMALE : SEX_MALE);
}

void TESNPC::FillBoneScaleMap(NiAVObject *apRoot, BSTHashMap<BSFixedString, NiPoint3> *&arpMap, const NiPoint3 *apWeight) const {
    if (arpMap)
        arpMap->Clear();

    NiPoint3 scales(NiPoint3::UNIT_ALL);
    TESRace *prace = GetFormRace();
    const NiPoint3 *pweight = apWeight ? apWeight : &MorphWeight;

    // The weight is a place in a triangle with sides of one: thin, muscular and large at the corners.
    const float ftriHeight = sqrt(3.0f) * 0.5f;
    NiPoint2 p0(0.5f, 0.0f);
    NiPoint2 p1(0.0f, ftriHeight);
    NiPoint2 p2(1.0f, ftriHeight);
    NiPoint2 tri = p1 * pweight->x + p0 * pweight->y + p2 * pweight->z;
    NiPoint2 center = (p0 + p1 + p2) / 3.0f;
    NiPoint2 fromCenter = tri - center;
    float delta = (ftriHeight - sqrtf(fromCenter.y * fromCenter.y + fromCenter.x * fromCenter.x)) / ftriHeight;

    auto fnGetBoneScales = [&](const BSFixedString &arBoneName, const BGSCharacterMorph::BoneBaseScales &arBoneBaseScales) {
        NiPoint3 average = (arBoneBaseScales.ScalesA[0] + arBoneBaseScales.ScalesA[1] + arBoneBaseScales.ScalesA[2]) / 3.0f;
        NiPoint3 offset = average - NiPoint3::UNIT_ALL;
        NiPoint3 blend = arBoneBaseScales.ScalesA[0] * pweight->x + arBoneBaseScales.ScalesA[1] * pweight->y +
                         arBoneBaseScales.ScalesA[2] * pweight->z;
        NiPoint3 blendOffset = offset * delta;
        scales = blend - blendOffset;

        BGSCharacterMorph::BONE_MODIFIER_MIN_MAX *pmodifiers = prace->GetBodyMorphBoneModifiers(GetSex(), arBoneName);
        if (pmodifiers) {
            float sliderValue = GetBodyMorphRegionValue(arBoneName);
            float interpY = fabs(sliderValue) * (sliderValue < 0.0f ? pmodifiers->fMinY : pmodifiers->fMaxY);
            float interpZ = fabs(sliderValue) * (sliderValue < 0.0f ? pmodifiers->fMinZ : pmodifiers->fMaxZ);
            scales.y += interpY;
            scales.z += interpZ;
        }
    };

    if (prace) {
        BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *> *pboneBaseScales = prace->GetBoneBaseScales(GetSex());
        if (pboneBaseScales) {
            BSFlattenedBoneTree *pflattenedNode = BSUtilities::GetFlattenedBoneTree(apRoot);
            if (pflattenedNode && pflattenedNode->QFlattenedBoneCount()) {
                for (unsigned int n = 0; n < pflattenedNode->QFlattenedBoneCount(); ++n) {
                    const BSFixedString &boneName = pflattenedNode->GetBoneName(n);
                    const char *pname = boneName.QString();
                    if (pname) {
                        size_t len = BSstrlen(pname);
                        if (len > 5 && BSstricmp(pname + len - 5, "_skin") == 0) {
                            BSFlattenedBoneRef foundBone;
                            if (BSFlattenedBoneTree::GetBoneByName(pflattenedNode, boneName, foundBone)) {
                                BGSCharacterMorph::BoneBaseScales *pscales;
                                if (pboneBaseScales->GetAt(boneName, pscales)) {
                                    fnGetBoneScales(boneName, *pscales);
                                    BSFixedString cname(pname);
                                    if (scales != NiPoint3::UNIT_ALL) {
                                        if (!arpMap)
                                            arpMap = new BSTHashMap<BSFixedString, NiPoint3>;
                                        arpMap->SetAt(cname, scales);
                                    }
                                }
                            }
                        }
                    }
                }
            } else {
                auto scaleBones = [&](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                    if (apObj) {
                        const char *pname = apObj->GetName().QString();
                        if (pname) {
                            size_t len = BSstrlen(pname);
                            if (len > 5 && BSstricmp(pname + len - 5, "_skin") == 0) {
                                BSFixedString cname(pname);
                                BGSCharacterMorph::BoneBaseScales *pscales;
                                if (pboneBaseScales->GetAt(cname, pscales)) {
                                    fnGetBoneScales(cname, *pscales);
                                    if (scales != NiPoint3::UNIT_ALL) {
                                        if (!arpMap)
                                            arpMap = new BSTHashMap<BSFixedString, NiPoint3>;
                                        arpMap->SetAt(cname, scales);
                                    }
                                }
                            }
                        }
                    }
                    return BSVisit::Continue;
                };
                BSVisit::TraverseScenegraphNodes(apRoot, scaleBones);
            }
        }
    }
}

namespace {

BSFixedString cneckBoneName("Neck");

bool GetIsFaceBone(const NiAVObject *apObj) {
    const char *pname = apObj ? apObj->GetName().QString() : nullptr;
    return pname && BSstristr(pname, "skin_bone") == pname;
}

void ResetFaceBones(NiAVObject *apRoot) {
    auto scaleBones = [](NiAVObject *apObj) -> BSVisit::BSVisitControl {
        if (GetIsFaceBone(apObj))
            apObj->RemoveExtraData(BSTransformExtra::Tag());
        return BSVisit::Continue;
    };
    BSVisit::TraverseScenegraphNodes(apRoot, scaleBones);
}

}  // namespace

void TESNPC::ScaleFaceBones(NiAVObject *apRoot, bool aUpdate3D) const {
    auto scaleBones = [&](NiAVObject *apObj) -> BSVisit::BSVisitControl {
        if (GetIsFaceBone(apObj))
            MorphFaceBone(apObj, aUpdate3D);
        return BSVisit::Continue;
    };
    BSVisit::TraverseScenegraphNodes(apRoot, scaleBones);
}

void TESNPC::CalcFacialBoneTransform(BGSCharacterMorph::Transform &arTransform, const BSFixedString &arcBone) const {
    BGSCharacterMorph::Transform kregionTransform;
    unsigned int uiregionCount = 0;
    arTransform.kPosition = NiPoint3::ZERO;
    arTransform.kRotation = NiPoint3::ZERO;
    arTransform.kScale = NiPoint3::ZERO;
    TESRace *prace = GetFormRace();
    if (prace && pFacialBoneRegionSliderValues) {
        float intensity = GetFacialBoneMorphIntensity();
        pFacialBoneRegionSliderValues->ForEach(
            [&](unsigned int auiRegionID, const BGSCharacterMorph::Transform kWeights) -> BSContainer::ForEachResult {
                if (prace->CalcFacialBoneTransform(kregionTransform, arcBone, auiRegionID, kWeights, intensity)) {
                    ++uiregionCount;
                    arTransform += kregionTransform;
                }
                return BSContainer::Continue;
            });
    }
}

short TESNPC::GetXPValue(const TESNPC::InstanceData *apData) const {
    TESRace *prace = GetRace();
    unsigned short raceXP;
    if (prace)
        raceXP = prace->QXPValue();
    else
        raceXP = 0;
    return raceXP + (apData ? apData->sXPOffset : QXPValueOffset());
}

const NiPoint3 &TESNPC::QDefaultMorphWeight() {
    return kDefaultMorphWeight;
}

void TESNPC::SetMorphWeight(const NiPoint3 &arkWeight) {
    MorphWeight = arkWeight;
}

float TESNPC::GetBodyMorphRegionValue(BGSCharacterMorph::BODY_MORPH_REGION arcBoneName) const {
    if (pMorphRegionSliderValuesA && arcBoneName != BGSCharacterMorph::BMR_COUNT)
        return (*pMorphRegionSliderValuesA)[arcBoneName];
    return 0.0f;
}

void TESNPC::ReplaceInvalidFacePresets(bool abWarn) {
    if (pMorphSliderValues) {
        TESRace *prace = GetFormRace();
        if (prace) {
            if (prace->GetFaceGenHead()) {
                SEX esex = GetSex();
                BSTScrapSet<const BGSCharacterMorph::Group *> usedGroups;
                pMorphSliderValues->ConditionalRemove([&](unsigned int auiSlider, float, bool &arbRemove) -> BSContainer::ForEachResult {
                    BGSCharacterMorph::Preset *ppreset = prace->GetMorphPreset(auiSlider);
                    if (ppreset) {
                        const BGSCharacterMorph::Group *pmorphGroup = prace->GetOwnerMorphGroupForPreset(esex, ppreset->QID());
                        if (!pmorphGroup) {
                            if (abWarn)
                                BSWARNING(WARN_DEFAULT, "Morph preset %s on NPC '%s' (%08X) is not available for this NPC's gender.",
                                          ppreset->Name.QString(), GetFormEditorID(), GetFormID());
                            arbRemove = true;
                        } else if (usedGroups.GetIsElement(pmorphGroup)) {
                            if (abWarn)
                                BSWARNING(WARN_DEFAULT,
                                          "Morph preset %s on NPC '%s' (%08X) cannot be applied because another preset has already been "
                                          "selected for group %s.",
                                          ppreset->Name.QString(), GetFormEditorID(), GetFormID(), pmorphGroup->Name.QString());
                            arbRemove = true;
                        } else {
                            usedGroups.AddElement(pmorphGroup);
                        }
                    } else if (prace->GetMorphSlider(auiSlider)) {
                        if (!prace->GetOwnerMorphGroupForSlider(GetSex(), auiSlider)) {
                            if (abWarn)
                                BSWARNING(WARN_DEFAULT, "Morph slider %u on NPC '%s' (%08X) is not available for this NPC's gender.",
                                          auiSlider, GetFormEditorID(), GetFormID());
                            arbRemove = true;
                        }
                    } else {
                        if (abWarn)
                            BSWARNING(WARN_DEFAULT, "Morph preset/slider %u on NPC '%s' (%08X) was not found on this NPC's race.", auiSlider,
                                      GetFormEditorID(), GetFormID());
                        arbRemove = true;
                    }
                    return BSContainer::Continue;
                });
            } else {
                delete pMorphSliderValues;
                pMorphSliderValues = nullptr;
            }
        }
    }
}

void TESNPC::RemoveInvalidSliderValues(bool abWarn) {
    if (pMorphSliderValues) {
        TESRace *prace = GetFormRace();
        if (prace) {
            if (prace->GetFaceGenHead()) {
                pMorphSliderValues->ConditionalRemove([&](unsigned int auiSlider, float, bool &arbRemove) -> BSContainer::ForEachResult {
                    if (!prace->GetMorphSlider(auiSlider) && !prace->GetMorphPreset(auiSlider)) {
                        if (abWarn)
                            BSWARNING("Morph slider %u referenced by NPC '%s' (%08X) does not exist in race '%s' (%08X).", auiSlider,
                                      GetFormEditorID(), GetFormID(), prace->GetFormEditorID(), prace->GetFormID());
                        arbRemove = true;
                    }
                    return BSContainer::Continue;
                });
            } else {
                delete pMorphSliderValues;
                pMorphSliderValues = nullptr;
            }
        }
    }
}

void TESNPC::ApplyChangesToTemplatedNPCs() const {
    TESDataHandler::QInstance().ForEachFormOfType(NPC__ID, [&](TESForm *apForm) -> BSContainer::ForEachResult {
        TESNPC *ptestNPC = GetFormAsTypeChecked<TESNPC>(apForm);
        for (unsigned int i = 0; i < TU_COUNT; ++i) {
            if (ptestNPC->GetTemplateForm(static_cast<TEMPLATE_USE_FLAG>(i)) == this) {
                ptestNPC->SetCopiedTemplate(false);
                ptestNPC->CopyFromTemplateForms(nullptr);
                break;
            }
        }
        return BSContainer::Continue;
    });
}

namespace {

template <class Functor>
const NiAVObject *CheckUpSceneGraph(const NiAVObject *apObject, const Functor &arFunctor) {
    return apObject ? (arFunctor(apObject) ? CheckUpSceneGraph(apObject->GetParent(), arFunctor) : apObject) : nullptr;
}

}  // namespace

void TESNPC::InstanceData::PostAttach3D(NiAVObject *ap3D, TESObjectREFR *apRef) const {
    TBO_InstanceData::PostAttach3D(ap3D, apRef);
    if (ap3D) {
        NiNode *proot = ap3D->IsNode();
        if (proot) {
            const Actor *pactor = apRef ? apRef->IsActor() : nullptr;
            TESRace *prace = pactor ? pactor->GetRace() : nullptr;
            if (prace) {
                proot->ForEachChild([&](NiAVObject *apChild) -> BSContainer::ForEachResult {
                    BSGeometry *pgeom = apChild ? apChild->IsGeometry() : nullptr;
                    if (pgeom) {
                        BSGeometrySegmentData *psourceData = pgeom->GetSegmentData();
                        if (psourceData && psourceData->GetNumPrimitives(0, 255)) {
                            const BSConnectPoint::ChildOrigin *poData = BSConnectPoint::ChildOrigin::Find(pgeom);
                            if (poData) {
                                int isegment = -1;
                                auto isBodyPartRoot = [&](const NiAVObject *apObject) -> bool {
                                    bool bcont = true;
                                    const BSFixedString &objName = apObject->GetName();
                                    prace->GetBodyPartData()->ForEachPart([&](BGSBodyPart &arBodyPart) -> bool {
                                        bcont = arBodyPart.QNodeName() != objName;
                                        if (!bcont)
                                            isegment = arBodyPart.GetGeometrySegmentIndex();
                                        return bcont;
                                    });
                                    return bcont;
                                };
                                CheckUpSceneGraph(poData->QOrigin(), isBodyPartRoot);
                                if (isegment >= 0)
                                    psourceData->SetSegToZeroMap(BSMAX(isegment, 0));
                            }
                        }
                    }
                    return BSContainer::Continue;
                });
            }
        }
    }
}

BGSKeywordForm *TESNPC::InstanceData::GetKeywordData() const {
    return pKeywords;
}

void TESNPC::InstanceData::CreateKeywordData() {
    DeleteKeywordData();
    pKeywords = new BGSKeywordForm;
}

void TESNPC::InstanceData::DeleteKeywordData() {
    delete pKeywords;
    pKeywords = 0;
}

BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *TESNPC::InstanceData::GetEnchantmentArray() const {
    return pEnchantments;
}

BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *TESNPC::InstanceData::GetMaterialSwapArray() const {
    return pMaterialSwapA;
}

float TESNPC::InstanceData::GetColorRemappingIndex() const {
    return fColorRemappingIndex;
}

namespace TESNPCJSON {

#ifdef BETAVERSION
SettingT<INISettingCollection> bLogActorCustomizationDataOnApply("bLogActorCustomizationDataOnApply:General", false);
#endif

}  // namespace TESNPCJSON

namespace BodyMorphingServer {

#ifdef BETAVERSION
BSTHashMap<BSFixedString, BGSCharacterMorph::BoneBaseScales *, BSTDefaultScatterTable> *GetEditBoneBaseScales() {
    TESNPC *pEditNPC = GetEditNPC();
    TESRace *pFormRace = pEditNPC->GetFormRace();
    BSSystemFileStreamer::UncacheAll(true);
    if (pFormRace) {
        pFormRace->ImportBodyMorphBoneBaseScales(pEditNPC->GetSex(), false);
        return pFormRace->GetBoneBaseScales(pEditNPC->GetSex());
    }
    return 0;
}
#endif

}  // namespace BodyMorphingServer
