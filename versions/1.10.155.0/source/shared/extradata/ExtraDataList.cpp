#include <windows.h>
#include "bsanimation/bsanimationgraphmanager.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bssimplelist.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsmallarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsmain/bscurrent.h"
#include "bsmain/bsmultibound.h"
#include "bsmain/bsmultiboundroom.h"
#include "bsmain/bsocclusionshape.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsportal.h"
#include "bsmain/setting.h"
#include "bsmenu/idebugtext.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/visibility/bsprecomputedvisibility.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorpackagedata.h"
#include "game/ai/custompackages/alarmpackage.h"
#include "game/ai/custompackages/trespasspackage.h"
#include "game/ai/refrinteraction.h"
#include "game/dialogue/dialogueitem.h"
#include "game/misc/seendata.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/buffers/bgsloadformbuffer.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "shared/ai/package.h"
#include "shared/ai/packagedatapatrol.h"
#include "shared/animation/bgsanimationsubgraphdatasingleton.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatacell.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradatalist.local.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/extradata/mapmarkerdata.h"
#include "shared/extradata/multiboundmarkerdata.h"
#include "shared/extradata/teleportdata.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/baseformcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/teshealthform.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/magic/alchemyitem.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsprimitive.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/ragdolldata.h"
#include "shared/misc/xgamesetting.h"
#include "shared/regions/tesregion.h"
#include "shared/regions/tesregionlist.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesfaction.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgsacousticspace.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/gameplay/bgsmusictype.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/gameplay/tesglobal.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/bgsprojectile.h"
#include "shared/tesforms/objects/tescombatstyle.h"
#include "shared/tesforms/objects/teslevitem.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgsencounterzone.h"
#include "shared/tesforms/world/bgsgodrays.h"
#include "shared/tesforms/world/bgslightingtemplate.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesimagespace.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"
#include "shared/tesforms/world/teswaterform.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/water/bgswatercollisionmanager.h"

namespace ComparisonQualifiers { bool ContainerQualifier(const BSExtraData *apExtraData); }
namespace ComparisonQualifiers { bool UIQualifier(const BSExtraData *apExtraData); }
#undef BS_FILE
#define BS_FILE "..\\Shared\\ExtraData\\ExtraDataList.cpp"
extern BGSLoadGameSubBuffer EmptySubBuffer;
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern SettingT<GameSettingCollection> iMaxAttachedArrows;
typedef BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > TESObjectREFRPtr;

namespace {

ForEachLinkedRefChildFunctor::ForEachLinkedRefChildFunctor(TESObjectREFRDef::ILinkedReferenceFunctor &arFunc) : pFunc(&arFunc) {}

}  // namespace

bool BSExtraData::Compare(const BSExtraData *apCompare) const {
    if (apCompare && cEtype == apCompare->cEtype)
        return const_cast<BSExtraData *>(this)->CompareImpl(*apCompare);
    return true;
}

bool BSExtraData::CompareImpl(const BSExtraData &arCompare) const {
    return false;
}

BSSpinLock BaseExtraList::ExtraCritSection;

BaseExtraList::BaseExtraList() : pHead(0), ppTail(&pHead), pFlags(0) {}

BaseExtraList::~BaseExtraList() {
    RemoveAll(true);
}

bool BaseExtraList::IsHighUseExtra(EXTRA_DATA_TYPE aeType) {
    return (aeType - 11 & ~0x22) == 0 && aeType != EXTRA_LEVELEDCREATURE;
}

unsigned int BaseExtraList::ItemsInList() const {
    unsigned int uiValue = 0;
    BSExtraData *pHead2 = pHead;
    for (; pHead2; ++uiValue)
        pHead2 = pHead2->pNext;
    return uiValue;
}

bool BaseExtraList::HasExtra(unsigned char acType) const {
    unsigned char *d = pFlags;
    bool bretval = false;
    if (d) {
        int byte = acType >> 3;
        if (static_cast<unsigned int>(byte) < 27)
            bretval = (d[byte] & 1 << (acType & 7)) != 0;
    }
    return bretval;
}

BSExtraData *BaseExtraList::AddExtra(BSExtraData *apExtra) {
    if (pHead && IsHighUseExtra(static_cast<EXTRA_DATA_TYPE>(apExtra->GetExtraType()))) {
        apExtra->SetNext(pHead);
        pHead = apExtra;
    } else {
        *ppTail = apExtra;
        ppTail = &apExtra->pNext;
        apExtra->SetNext(nullptr);
    }

    SetHasExtra(apExtra->GetExtraType());
    return apExtra;
}

void BaseExtraList::RemoveExtra(BSExtraData *apExtra, bool abDelete) {
    BSExtraData *pfound;
    if (apExtra && (pfound = UnlinkExtra(apExtra->GetExtraType()), pfound != 0) && abDelete)
        delete pfound;
}

bool BaseExtraList::RemoveExtra(unsigned char acType) {
    bool bReturn = false;
    if (HasExtra(acType)) {
        BSExtraData *pExtra = UnlinkExtra(acType);
        if (pExtra)
            delete pExtra;
        bReturn = true;
    }
    return bReturn;
}

BSExtraData *BaseExtraList::GetExtraData(unsigned char acType) const {
    BSExtraData *pFound = 0;
    if (HasExtra(acType)) {
        for (BSExtraData *pExtra = pHead; pExtra && !pFound; pExtra = pExtra->GetNext()) {
            if (pExtra->GetExtraType() == acType)
                pFound = pExtra;
        }
    }
    return pFound;
}

ExtraDataList::ExtraDataList() {
}

ExtraDataList::~ExtraDataList() {}

bool ExtraDataList::IsCopyableExtra(const BSExtraData *apExtra) {
    bool bretval = true;
    if (apExtra) {
        switch (apExtra->GetExtraType()) {
        case EXTRA_HAVOK:
        case EXTRA_CELL3D:
        case EXTRA_REGIONLIST:
        case EXTRA_PERSISTENT_CELL:
        case EXTRA_STARTINGPOSITION:
        case EXTRA_ANIM:
        case EXTRA_HAVOKANIM:
        case EXTRA_BIPED:
        case EXTRA_CELL_PREVISREFS:
        case EXTRA_INITACTIONS:
        case EXTRA_ESSENTIAL_PROTECTED:
        case EXTRA_LIGHT:
        case EXTRA_MASTERFILECELL:
        case EXTRA_ENABLESTATECHILDREN:
        case EXTRA_MAGIC_LIGHT:
        case EXTRA_EDITOR_REF3D_DATA:
        case EXTRA_LINKED_REF_CHILDREN:
        case EXTRA_ACTIVATE_REF_CHILDREN:
        case EXTRA_TALK_TO_PLAYER:
        case EXTRA_MASTERLOCATION:
        case EXTRA_DECAL_GROUP:
        case EXTRA_CELL_GRASS_DATA:
        case EXTRA_ATTACH_REF_CHILDREN:
        case EXTRA_GROUP_CONSTRAINT:
        case EXTRA_INPUT_ENABLE_LAYER:
        case EXTRA_DIRECT_AT_TARGET:
        case EXTRA_CELL_COMBINEDREFS:
        case EXTRA_OBJECT_BREAKABLE:
        case EXTRA_REF_FURNITURE_ENTRY_DATA:
            bretval = false;
        }
    }
    return bretval;
}

bool ExtraDataList::ShouldClearFor(EXTRA_DATA_TYPE aeType, ExtraDataList::CLEAR_FOR aeFor) {
    bool bclear = false;
    switch (aeType) {
    case EXTRA_PERSISTENT_CELL:
    case EXTRA_KEYWORDS:
    case EXTRA_STARTINGPOSITION:
    case EXTRA_OWNERSHIP:
    case EXTRA_GLOBAL:
    case EXTRA_RANK:
    case EXTRA_HEALTH:
    case EXTRA_TIMELEFT:
    case EXTRA_CHARGE:
    case EXTRA_LEVELITEM:
    case EXTRA_OBJECTINSTANCE:
    case EXTRA_POISON:
    case EXTRA_STARTINGWORLDORCELL:
    case EXTRA_ALIAS_INSTANCE_ARRAY:
    case EXTRA_PROMOTED_REF:
    case EXTRA_OUTFIT_ITEM:
    case EXTRA_SHOULD_WEAR:
    case EXTRA_TEXTDISPLAY_DATA:
    case EXTRA_ENCHANTMENT:
    case EXTRA_UNIQUE_ID:
    case EXTRA_FLAGS:
    case EXTRA_INSTANCE_DATA:
    case EXTRA_MODRANK:
        break;
    case EXTRA_REFERENCE_HANDLE:
    case EXTRA_SCALE:
    case EXTRA_CANNOTWEAR:
    case EXTRA_BOUND_ARMOR:
    case EXTRA_FAVORITE:
    case EXTRA_FROMALIAS:
        bclear = aeFor != 0;
        break;
    case EXTRA_LIGHT_DATA:
        bclear = aeFor != CF_REFERENCE;
        break;
    default:
        bclear = true;
        break;
    }
    return bclear;
}

namespace ComparisonQualifiers {

bool ContainerQualifier(const BSExtraData *apExtraData) {
    bool counts = true;
    if (apExtraData->GetExtraType() == 36 || apExtraData->GetExtraType() == 73 || apExtraData->GetExtraType() == 112)
        counts = false;
    return counts;
}

bool UIQualifier(const BSExtraData *apExtraData) {
    if (!apExtraData)
        return false;
    switch (apExtraData->GetExtraType()) {
    case EXTRA_PERSISTENT_CELL:
    case EXTRA_KEYWORDS:
    case EXTRA_STARTINGPOSITION:
    case EXTRA_REFERENCE_HANDLE:
    case EXTRA_ORIGINAL_REFERENCE:
    case EXTRA_OWNERSHIP:
    case EXTRA_GLOBAL:
    case EXTRA_RANK:
    case EXTRA_COUNT:
    case EXTRA_TIMELEFT:
    case EXTRA_LEVELITEM:
    case EXTRA_SCALE:
    case EXTRA_STARTINGWORLDORCELL:
    case EXTRA_FAVORITE:
    case EXTRA_ALIAS_INSTANCE_ARRAY:
    case EXTRA_PROMOTED_REF:
    case EXTRA_OUTFIT_ITEM:
    case EXTRA_FROMALIAS:
    case EXTRA_SHOULD_WEAR:
    case EXTRA_UNIQUE_ID:
    case EXTRA_FLAGS:
        return false;
    }
    switch (apExtraData->GetExtraType()) {
    case EXTRA_PERSISTENT_CELL:
    case EXTRA_KEYWORDS:
    case EXTRA_STARTINGPOSITION:
    case EXTRA_REFERENCE_HANDLE:
    case EXTRA_OWNERSHIP:
    case EXTRA_GLOBAL:
    case EXTRA_RANK:
    case EXTRA_HEALTH:
    case EXTRA_TIMELEFT:
    case EXTRA_CHARGE:
    case EXTRA_LEVELITEM:
    case EXTRA_SCALE:
    case EXTRA_OBJECTINSTANCE:
    case EXTRA_CANNOTWEAR:
    case EXTRA_POISON:
    case EXTRA_BOUND_ARMOR:
    case EXTRA_STARTINGWORLDORCELL:
    case EXTRA_FAVORITE:
    case EXTRA_ALIAS_INSTANCE_ARRAY:
    case EXTRA_PROMOTED_REF:
    case EXTRA_OUTFIT_ITEM:
    case EXTRA_FROMALIAS:
    case EXTRA_SHOULD_WEAR:
    case EXTRA_TEXTDISPLAY_DATA:
    case EXTRA_ENCHANTMENT:
    case EXTRA_UNIQUE_ID:
    case EXTRA_FLAGS:
    case EXTRA_INSTANCE_DATA:
    case EXTRA_MODRANK:
        return true;
    case EXTRA_LIGHT_DATA:
        return false;
    }
    return false;
}

}  // namespace ComparisonQualifiers

bool ExtraDataList::CompareListForContainer(const ExtraDataList &arCompare) const {
    return const_cast<ExtraDataList *>(this)->CompareList(arCompare, ComparisonQualifiers::ContainerQualifier);
}

bool ExtraDataList::CompareListForUI(const ExtraDataList &arCompare) const {
    return const_cast<ExtraDataList *>(this)->CompareList(arCompare, ComparisonQualifiers::UIQualifier);
}

bool BSExtraData::CompareForUI(const BSExtraData *apCompare) const {
    if (apCompare && cEtype == apCompare->cEtype)
        return const_cast<BSExtraData *>(this)->CompareImpl(*apCompare);
    return true;
}

FILE_POS_ROT *ExtraDataList::GetStartingPosition() {
    BSExtraData *pExtraData = GetExtraData(14);
    if (pExtraData)
        return &static_cast<ExtraStartingPosition *>(pExtraData)->startPosition;
    return 0;
}

bool ExtraDataList::GetLight(REFR_LIGHT &aLightOut) const {
    BSExtraData *pExtraData = GetExtraData(41);
    if (pExtraData)
        aLightOut = static_cast<ExtraLight *>(pExtraData)->LightData;
    return pExtraData != 0;
}

bool ExtraDataList::GetSpellEffectLight(REFR_LIGHT &aLightOut) const {
    ExtraLight *pextra = static_cast<ExtraLight *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_MAGIC_LIGHT));
    if (pextra)
        aLightOut = pextra->LightData;
    return pextra != 0;
}

REFR_LOCK *ExtraDataList::GetLock() const {
    BSExtraData *pExtraData = GetExtraData(42);
    if (pExtraData)
        return static_cast<ExtraLock *>(pExtraData)->pLock;
    return 0;
}

RADIO_DATA *ExtraDataList::GetRadioData() const {
    BSExtraData *pExtraData = GetExtraData(100);
    if (pExtraData)
        return &static_cast<ExtraRadioData *>(pExtraData)->Data;
    return 0;
}

DoorTeleportData *ExtraDataList::GetTeleport() const {
    BSExtraData *pExtraData = GetExtraData(43);
    if (pExtraData)
        return static_cast<ExtraTeleport *>(pExtraData)->pTeleportData;
    return 0;
}

BGSMessage *ExtraDataList::GetTeleportNameMessage() const {
    ExtraTeleportName *pExtraData = static_cast<ExtraTeleportName *>(GetExtraData(EXTRA_TELEPORT_NAME));
    if (pExtraData)
        return pExtraData->pMessage;
    return 0;
}

void ExtraDataList::SetTeleportNameMessage(BGSMessage *apName) {
    if (apName) {
        BSExtraData *extra = GetExtraData(EXTRA_TELEPORT_NAME);
        if (!extra) {
            extra = new ExtraTeleportName;
            AddExtra(extra);
        }
        static_cast<ExtraTeleportName *>(extra)->pMessage = apName;
    } else {
        RemoveExtra(EXTRA_TELEPORT_NAME);
    }
}

MapMarkerData *ExtraDataList::GetMapMarkerData() const {
    BSExtraData *pExtraData = GetExtraData(44);
    if (pExtraData)
        return static_cast<ExtraMapMarker *>(pExtraData)->pMapData;
    return 0;
}

TESNPC *ExtraDataList::GetOwnerNPC() {
    ExtraOwnership *pExtraData = static_cast<ExtraOwnership *>(GetExtraData(EXTRA_OWNERSHIP));
    if (pExtraData && pExtraData->Data.pOwner && pExtraData->Data.pOwner->GetFormTypeAsChar() == 45)
        return static_cast<TESNPC *>(pExtraData->Data.pOwner);
    return 0;
}

void ExtraDataList::RemoveOriginalReferenceExtra() {
    RemoveExtra(32);
}

TESFaction *ExtraDataList::GetOwnerFaction() const {
    ExtraOwnership *pExtraData = static_cast<ExtraOwnership *>(GetExtraData(EXTRA_OWNERSHIP));
    if (pExtraData && pExtraData->Data.pOwner && pExtraData->Data.pOwner->GetFormTypeAsChar() == 14)
        return static_cast<TESFaction *>(pExtraData->Data.pOwner);
    return 0;
}

TESForm *ExtraDataList::GetOwner() const {
    TESForm *pForm = 0;
    ExtraOwnership *pExtraData = static_cast<ExtraOwnership *>(GetExtraData(EXTRA_OWNERSHIP));
    if (pExtraData) {
        TESForm *pFormByNumericID = TESForm::GetFormByNumericID(pExtraData->Data.uiRefOwnerID);
        if (pFormByNumericID) {
            TESForm *pForm2 = pFormByNumericID->GetFormTypeAsChar() == 65 ? pFormByNumericID : 0;
            if (pForm2)
                pForm = static_cast<Actor *>(pForm2)->GetNPC();
            else
                pForm = pExtraData->Data.pOwner;
        } else {
            pForm = pExtraData->Data.pOwner;
        }
    }
    return pForm;
}

TESNPC *ExtraDataList::GetOwnerAsNPC() const {
    TESNPC *presultNPC = 0;
    ExtraOwnership *pownership = static_cast<ExtraOwnership *>(GetExtraData(EXTRA_OWNERSHIP));
    if (pownership) {
        TESForm *pownerForm = pownership->Data.pOwner;
        Actor *pactorOwner = 0;
        if (pownership->Data.uiRefOwnerID) {
            TESForm *prefOwner = TESForm::GetFormByNumericID(pownership->Data.uiRefOwnerID);
            pactorOwner = static_cast<Actor *>(!prefOwner ? 0 : prefOwner->GetFormTypeAsChar() == ACHR_ID ? prefOwner : 0);
        }
        if (pactorOwner)
            presultNPC = pactorOwner->GetNPC();
        else
            presultNPC = static_cast<TESNPC *>(!pownerForm ? 0 : pownerForm->IsActorBase() ? pownerForm : 0);
    }
    return presultNPC;
}

Actor *ExtraDataList::GetOwnerAsRef() const {
    Actor *pActor = 0;
    ExtraOwnership *pExtraData = static_cast<ExtraOwnership *>(GetExtraData(EXTRA_OWNERSHIP));
    if (pExtraData && pExtraData->Data.uiRefOwnerID != 0) {
        TESForm *pFormByNumericID = TESForm::GetFormByNumericID(pExtraData->Data.uiRefOwnerID);
        if (pFormByNumericID)
            pActor = static_cast<Actor *>(pFormByNumericID->GetFormTypeAsChar() == 65 ? pFormByNumericID : 0);
    }
    return pActor;
}

bool ExtraDataList::HasOwnerRef() const {
    ExtraOwnership *pExtraData = static_cast<ExtraOwnership *>(GetExtraData(EXTRA_OWNERSHIP));
    return pExtraData && pExtraData->Data.uiRefOwnerID != 0;
}

bool ExtraDataList::GetOwnedNoCrime() const {
    ExtraOwnership *pExtraData = static_cast<ExtraOwnership *>(GetExtraData(EXTRA_OWNERSHIP));
    return pExtraData && pExtraData->Data.bNoCrime;
}

TESForm *ExtraDataList::GetLockList() const {
    BSExtraData *pExtraData = GetExtraData(163);
    if (pExtraData)
        return static_cast<ExtraLockList *>(pExtraData)->pList;
    return 0;
}

TESGlobal *ExtraDataList::GetGlobal() const {
    BSExtraData *pExtraData = GetExtraData(34);
    if (pExtraData)
        return static_cast<ExtraGlobal *>(pExtraData)->pGlobal;
    return 0;
}

int ExtraDataList::GetRank() const {
    BSExtraData *pExtraData = GetExtraData(35);
    if (pExtraData)
        return static_cast<ExtraRank *>(pExtraData)->iRank;
    return -1;
}

bool ExtraDataList::IsBroken() const {
    ExtraHealth *pExtraData = static_cast<ExtraHealth *>(GetExtraData(EXTRA_HEALTH));
    if (pExtraData)
        return 0.0f >= pExtraData->fHealth;
    return false;
}

bool ExtraDataList::IsDamaged() const {
    ExtraHealth *pExtraData = static_cast<ExtraHealth *>(GetExtraData(EXTRA_HEALTH));
    if (pExtraData)
        return 1.0f > pExtraData->fHealth;
    return false;
}

float ExtraDataList::GetHealth(const TESBoundObject *apObj) const {
    unsigned int uiFormHealth = TESHealthForm::GetFormHealth(apObj, GetInstanceData());
    if (uiFormHealth != 0) {
        BSExtraData *pExtraData = GetExtraData(37);
        if (pExtraData)
            return static_cast<float>(uiFormHealth) * static_cast<ExtraHealth *>(pExtraData)->fHealth;
        return static_cast<float>(uiFormHealth);
    }
    return -1.0f;
}

float ExtraDataList::GetHealthPerc() const {
    ExtraHealth *pExtraData = static_cast<ExtraHealth *>(GetExtraData(EXTRA_HEALTH));
    if (pExtraData)
        return pExtraData->fHealth;
    return -1.0f;
}

ExtraLeveledItem *ExtraDataList::GetLeveledItem() const {
    return static_cast<ExtraLeveledItem *>(GetExtraData(46));
}

ExtraOutfitItem *ExtraDataList::GetOutfitItem() const {
    return static_cast<ExtraOutfitItem *>(GetExtraData(142));
}

bool ExtraDataList::HasLeveledItem() const {
    unsigned char levelItemType = 46;
    return const_cast<ExtraDataList *>(this)->HasExtra(levelItemType);
}

short ExtraDataList::GetCount() const {
    BSExtraData *pExtraData = GetExtraData(36);
    return pExtraData ? static_cast<ExtraCount *>(pExtraData)->iCount : 1;
}

float ExtraDataList::GetTimeLeft() const {
    BSExtraData *pExtraData = GetExtraData(39);
    if (pExtraData)
        return static_cast<ExtraTimeLeft *>(pExtraData)->fTime;
    return -1.0f;
}

float ExtraDataList::GetCurrentCharge() const {
    ExtraCharge *pExtraData = static_cast<ExtraCharge *>(GetExtraData(EXTRA_CHARGE));
    if (pExtraData)
        return pExtraData->fCharge;
    return -1.0f;
}

SOUL_LEVEL ExtraDataList::GetSoul() {
    BSExtraData *pExtraData = GetExtraData(156);
    if (pExtraData)
        return static_cast<SOUL_LEVEL>(static_cast<ExtraSoul *>(pExtraData)->cSoul);
    return SOUL_NONE;
}

AlchemyItem *ExtraDataList::GetPoison() const {
    BSExtraData *pExtraData = GetExtraData(62);
    if (pExtraData)
        return static_cast<ExtraPoison *>(pExtraData)->QPoison();
    return 0;
}

unsigned int ExtraDataList::GetPoisonDoses() {
    ExtraPoison *pExtraData = static_cast<ExtraPoison *>(GetExtraData(EXTRA_POISON));
    if (pExtraData)
        return pExtraData->uiCount;
    return 0;
}

ExtraPoison *ExtraDataList::GetPoisonExtra() const {
    return static_cast<ExtraPoison *>(GetExtraData(62));
}

float ExtraDataList::GetScale() const {
    BSExtraData *pExtraData = GetExtraData(47);
    if (pExtraData)
        return static_cast<ExtraScale *>(pExtraData)->fScale;
    return 1.0f;
}

float ExtraDataList::GetCached3DScale() {
    ExtraCachedScale *pExtraData = static_cast<ExtraCachedScale *>(GetExtraData(EXTRA_CACHED_SCALE));
    if (pExtraData)
        return pExtraData->f3DScale;
    return 1.0f;
}

float ExtraDataList::GetCachedRefScale() {
    ExtraCachedScale *pExtraData = static_cast<ExtraCachedScale *>(GetExtraData(EXTRA_CACHED_SCALE));
    if (pExtraData)
        return pExtraData->fRefScale;
    return 1.0f;
}

bool ExtraDataList::GetSound(BSSoundHandle &arResult) const {
    ExtraSound *pextra = static_cast<ExtraSound *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_SOUND));
    if (pextra)
        arResult = pextra->pHandle;
    else
        arResult.Clear();
    return pextra != 0;
}

bool ExtraDataList::GetCreatureAwakeSound(BGSAwakeSoundData &arData) const {
    BSExtraData *pExtraData = GetExtraData(121);
    if (pExtraData)
        arData = static_cast<ExtraCreatureAwakeSound *>(pExtraData)->Data;
    return pExtraData != 0;
}

void ExtraDataList::GetCreatureMovementSound(BSSoundHandle &result) const {
    ExtraCreatureMovementSound *pSound = static_cast<ExtraCreatureMovementSound *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_CREATURE_MOVEMENT_SOUND));
    if (pSound) {
        result = pSound->pHandle;
        return;
    }
    result.Clear();
}

void ExtraDataList::GetActivateLoopSound(BSSoundHandle &result) const {
    ExtraActivateLoopSound *pSound = static_cast<ExtraActivateLoopSound *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_ACTIVATE_LOOP_SOUND));
    if (pSound)
        result = pSound->pHandle;
    else
        result.Clear();
}

bool ExtraDataList::GetGhost() const {
    BSExtraData *pExtraData = GetExtraData(31);
    if (pExtraData)
        return static_cast<ExtraGhost *>(pExtraData)->bGhost;
    return false;
}

unsigned char ExtraDataList::GetSeedIndex() {
    ExtraSeed *pExtraData = static_cast<ExtraSeed *>(GetExtraData(EXTRA_SEED));
    if (pExtraData)
        return pExtraData->iSeed;
    return 255;
}

WORLD_LOCATION *ExtraDataList::GetPackageStartLocation() {
    BSExtraData *pExtraData = GetExtraData(24);
    if (pExtraData)
        return &static_cast<ExtraPackageStartLocation *>(pExtraData)->worldLoc;
    return 0;
}

ExtraAnimGraphManager *ExtraDataList::SetAnimationGraphManager(const BSTSmartPointer<BSAnimationGraphManager> &arspAnimationGraphManager) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6424);
    BSExtraData *data = GetExtraData(EXTRA_HAVOKANIM);
    if (data) {
        static_cast<ExtraAnimGraphManager *>(data)->SetAnimationGraphManager(arspAnimationGraphManager);
    } else {
        data = new ExtraAnimGraphManager(arspAnimationGraphManager);
        AddExtra(data);
    }
    return static_cast<ExtraAnimGraphManager *>(data);
}

void ExtraDataList::AddScriptedAnimDependentRefr(TESObjectREFR &arRefr) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6441);
    BSExtraData *pExtra = GetExtraData(EXTRA_SCRIPTED_ANIM_DEPENDENCE);
    if (!pExtra) {
        pExtra = new ExtraScriptedAnimDependence;
        AddExtra(pExtra);
    }
    if (pExtra) {
        BSPointerHandle<TESObjectREFR> refrHandle = arRefr.GetHandle();
        static_cast<ExtraScriptedAnimDependence *>(pExtra)->AddScriptedDependentManager(refrHandle);
    }
}

void ExtraDataList::AddCulledBone(const BSFixedString &aCulledBoneC, const BSFixedString &arParentBoneC) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSExtraData *extra = GetExtraData(EXTRA_CULLED_BONE);
    if (extra) {
        static_cast<ExtraCulledBone *>(extra)->AddCulledBone(aCulledBoneC, arParentBoneC);
    } else {
        extra = new ExtraCulledBone(aCulledBoneC, arParentBoneC);
        AddExtra(extra);
    }
}

void ExtraDataList::RemoveCulledBone(const BSFixedString &aCulledBoneC) {
    AutoMemContext memContext(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);
    BSExtraData *pExtraData = GetExtraData(193);
    if (pExtraData) {
        static_cast<ExtraCulledBone *>(pExtraData)->RemoveCulledBone(aCulledBoneC);
        if (static_cast<ExtraCulledBone *>(pExtraData)->CulledBoneA.QSize() == 0) {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(ExtraRWLock);
            delete ExtraData.UnlinkExtra(pExtraData->GetExtraType());
        }
    }
}

ExtraLight *ExtraDataList::SetLight(const REFR_LIGHT &arLightData) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6551);
    BSExtraData *extra = GetExtraData(EXTRA_LIGHT);
    if (extra) {
        static_cast<ExtraLight *>(extra)->LightData = arLightData;
    } else {
        extra = new ExtraLight(arLightData);
        AddExtra(extra);
    }
    return static_cast<ExtraLight *>(extra);
}

ExtraLight *ExtraDataList::SetSpellEffectLight(const REFR_LIGHT &arLightData) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6569);
    BSExtraData *extra = GetExtraData(EXTRA_MAGIC_LIGHT);
    if (extra) {
        static_cast<ExtraLight *>(extra)->LightData = arLightData;
    } else {
        extra = new ExtraLight(arLightData);
        extra->SetExtraType(63);
        AddExtra(extra);
    }
    return static_cast<ExtraLight *>(extra);
}

ExtraTeleport *ExtraDataList::SetTeleportPtr(DoorTeleportData *apTeleport) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6612);
    BSExtraData *pExtra = 0;
    if (apTeleport) {
        pExtra = GetExtraData(EXTRA_TELEPORT);
        if (!pExtra) {
            pExtra = new ExtraTeleport(apTeleport);
            AddExtra(pExtra);
        } else if (static_cast<ExtraTeleport *>(pExtra)->pTeleportData != apTeleport) {
            delete static_cast<ExtraTeleport *>(pExtra)->pTeleportData;
            static_cast<ExtraTeleport *>(pExtra)->pTeleportData = apTeleport;
        }
    } else {
        RemoveExtra(EXTRA_TELEPORT);
    }
    return static_cast<ExtraTeleport *>(pExtra);
}

ExtraMapMarker *ExtraDataList::SetMapMarkerPtr(MapMarkerData *apMapData) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6638);
    BSExtraData *pExtra = 0;
    if (apMapData) {
        pExtra = GetExtraData(EXTRA_MAPMARKER);
        if (pExtra) {
            if (apMapData != static_cast<ExtraMapMarker *>(pExtra)->pMapData) {
                delete static_cast<ExtraMapMarker *>(pExtra)->pMapData;
                static_cast<ExtraMapMarker *>(pExtra)->pMapData = apMapData;
            }
        } else {
            pExtra = new ExtraMapMarker(apMapData);
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(EXTRA_MAPMARKER);
    }
    return static_cast<ExtraMapMarker *>(pExtra);
}

void ExtraDataList::SetOwnershipFormID(unsigned int auiOwner, bool abNoCrime) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6700);
    if (auiOwner) {
        BSExtraData *extra = GetExtraData(EXTRA_OWNERSHIP);
        if (!extra) {
            extra = new ExtraOwnership;
            AddExtra(extra);
        }
        static_cast<ExtraOwnership *>(extra)->SetOwnerFormID(auiOwner);
        static_cast<ExtraOwnership *>(extra)->Data.bNoCrime = abNoCrime;
    } else {
        RemoveExtra(EXTRA_OWNERSHIP);
    }
}

void ExtraDataList::SetOwnedNoCrime(bool abNoCrime) {
    ExtraOwnership *pExtraData = static_cast<ExtraOwnership *>(GetExtraData(EXTRA_OWNERSHIP));
    if (pExtraData)
        pExtraData->Data.bNoCrime = abNoCrime;
}

void ExtraDataList::SetLockList(TESForm *apList) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6731);
    if (apList) {
        BSExtraData *child = GetExtraData(EXTRA_LOCK_LIST);
        if (child) {
            static_cast<ExtraLockList *>(child)->pList = apList;
        } else {
            child = new ExtraLockList(apList);
            AddExtra(child);
        }
    } else {
        RemoveExtra(EXTRA_LOCK_LIST);
    }
}

void ExtraDataList::SetGlobal(TESGlobal *apGlobal) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6748);
    if (apGlobal) {
        ExtraGlobal *pGlobal = static_cast<ExtraGlobal *>(GetExtraData(EXTRA_GLOBAL));
        if (pGlobal)
            pGlobal->pGlobal = apGlobal;
        else
            AddExtra(new ExtraGlobal(apGlobal));
    } else {
        RemoveExtra(EXTRA_GLOBAL);
    }
}

void ExtraDataList::SetRank(int aiRank) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6764);
    if (aiRank != -1) {
        ExtraRank *pRank = static_cast<ExtraRank *>(GetExtraData(EXTRA_RANK));
        if (pRank)
            pRank->iRank = aiRank;
        else
            AddExtra(new ExtraRank(aiRank));
    } else {
        RemoveExtra(EXTRA_RANK);
    }
}

void ExtraDataList::SetHealth(const TESBoundObject *apObj, float afHealth) {
    TBO_InstanceData *object = GetInstanceData();
    unsigned int uihealth = TESHealthForm::GetFormHealth(apObj, object);
    if (uihealth) {
        float scale = afHealth / uihealth;
        SetHealthPerc(scale);
    }
}

void ExtraDataList::SetHealthPerc(float afHealth) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6791);
    if (afHealth != -1.0f && afHealth != 1.0f) {
        ExtraHealth *pHealth = static_cast<ExtraHealth *>(GetExtraData(EXTRA_HEALTH));
        if (pHealth)
            pHealth->fHealth = afHealth;
        else
            AddExtra(new ExtraHealth(afHealth));
    } else {
        RemoveExtra(EXTRA_HEALTH);
    }
}

void ExtraDataList::SetCount(short aiCount) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6809);
    if (static_cast<unsigned short>(aiCount) > 1) {
        ExtraCount *pcount = static_cast<ExtraCount *>(GetExtraData(EXTRA_COUNT));
        if (pcount)
            pcount->iCount = aiCount;
        else
            AddExtra(new ExtraCount(aiCount));
    } else {
        RemoveExtra(EXTRA_COUNT);
    }
}

void ExtraDataList::SetCurrentCharge(float afCharge) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    ExtraCharge *pcharge = static_cast<ExtraCharge *>(GetExtraData(EXTRA_CHARGE));
    if (pcharge)
        pcharge->fCharge = afCharge;
    else
        AddExtra(new ExtraCharge(afCharge));
}

void ExtraDataList::SetPoison(AlchemyItem *apPoison, unsigned int auiCount) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (!auiCount)
        auiCount = 1;
    ExtraPoison *ppoison = static_cast<ExtraPoison *>(GetExtraData(EXTRA_POISON));
    if (ppoison) {
        ppoison->SetPoison(apPoison);
        ppoison->uiCount = auiCount;
    } else {
        AddExtra(new ExtraPoison(apPoison, auiCount));
    }
}

void ExtraDataList::SetCreatureAwakeSound(const BGSAwakeSoundData *apNewData) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6956);
    if (apNewData && (apNewData->hSound.GetID() != -1 || 1.0f != apNewData->fVolume || apNewData->eState)) {
        ExtraCreatureAwakeSound *pextra = static_cast<ExtraCreatureAwakeSound *>(GetExtraData(EXTRA_CREATURE_AWAKE_SOUND));
        if (pextra)
            pextra->Data = *apNewData;
        else
            AddExtra(new ExtraCreatureAwakeSound(*apNewData));
    } else {
        RemoveExtra(EXTRA_CREATURE_AWAKE_SOUND);
    }
}

void ExtraDataList::EndCreatureAwakeSound() {
    AutoMemContext memContext(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);
    ExtraCreatureAwakeSound *pExtraData = static_cast<ExtraCreatureAwakeSound *>(GetExtraData(EXTRA_CREATURE_AWAKE_SOUND));
    if (pExtraData) {
        pExtraData->Data.hSound.Stop();
        pExtraData->Data.hSound.Release(true);
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(ExtraRWLock);
        delete ExtraData.UnlinkExtra(pExtraData->GetExtraType());
    }
}

void ExtraDataList::SetCreatureMovementSound(const BSSoundHandle &afSound) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 6986);
    unsigned char type = EXTRA_CREATURE_MOVEMENT_SOUND;
    if (afSound.GetID() != 0xFFFFFFFF) {
        ExtraCreatureMovementSound *pSound = static_cast<ExtraCreatureMovementSound *>(GetExtraData(type));
        if (pSound)
            pSound->pHandle = afSound;
        else
            AddExtra(new ExtraCreatureMovementSound(afSound));
    } else {
        RemoveExtra(type);
    }
}

void ExtraDataList::SetActivateLoopSound(const BSSoundHandle &afSound) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7004);
    if (afSound.GetID() != 0xFFFFFFFF) {
        ExtraActivateLoopSound *pSound = static_cast<ExtraActivateLoopSound *>(GetExtraData(EXTRA_ACTIVATE_LOOP_SOUND));
        if (pSound) {
            pSound->pHandle = afSound;
        } else {
            ExtraActivateLoopSound *created = new ExtraActivateLoopSound(afSound);
            AddExtra(created);
        }
    } else {
        RemoveExtra(EXTRA_ACTIVATE_LOOP_SOUND);
    }
}

void ExtraDataList::SetSound(const BSSoundHandle &afSound) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7022);
    if (afSound.GetID() != 0xFFFFFFFF) {
        ExtraSound *pSound = static_cast<ExtraSound *>(GetExtraData(EXTRA_SOUND));
        if (pSound) {
            pSound->pHandle = afSound;
        } else {
            ExtraSound *created = new ExtraSound(afSound);
            AddExtra(created);
        }
    } else {
        RemoveExtra(EXTRA_SOUND);
    }
}

void ExtraDataList::SetGhost(bool abGhost) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7039);
    ExtraGhost *pghostextra = static_cast<ExtraGhost *>(GetExtraData(EXTRA_GHOST));
    if (!pghostextra)
        AddExtra(new ExtraGhost(abGhost));
    else
        pghostextra->bGhost = abGhost;
}

void ExtraDataList::SetSeedIndex(unsigned char aiSeed) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7077);
    if (aiSeed != 255) {
        BSExtraData *extra = GetExtraData(EXTRA_SEED);
        if (extra) {
            static_cast<ExtraSeed *>(extra)->iSeed = aiSeed;
        } else {
            extra = new ExtraSeed(aiSeed);
            AddExtra(extra);
        }
    } else {
        RemoveExtra(EXTRA_SEED);
    }
}

void ExtraDataList::SetPackageStartLocation(TESWorldSpace *apWorld, TESObjectCELL *apIntCell, const NiPoint3 &aPt, float afzrotation) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    ExtraPackageStartLocation *pextra = static_cast<ExtraPackageStartLocation *>(GetExtraData(EXTRA_PACKAGESTARTLOC));
    if (!pextra) {
        AddExtra(new ExtraPackageStartLocation(apWorld, apIntCell, aPt, afzrotation));
    } else {
        pextra->worldLoc.pLocationForm = apWorld ? apWorld : reinterpret_cast<TESWorldSpace *>(apIntCell);
        pextra->worldLoc.locPt = aPt;
    }
}

void ExtraDataList::RemoveCell3D() {
    RemoveExtra(2);
}

void ExtraDataList::RemoveStartingPositionPtr() {
    RemoveExtra(14);
}

void ExtraDataList::RemoveScriptedAnimDependentRefr(TESObjectREFR &arRefr) {
    BSExtraData *pExtraData = GetExtraData(175);
    if (pExtraData) {
        BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > spHandle = arRefr.GetHandle();
        bool bRemoveScriptedDependentManager =
            static_cast<ExtraScriptedAnimDependence *>(pExtraData)->RemoveScriptedDependentManager(spHandle);
        if (bRemoveScriptedDependentManager) {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(ExtraRWLock);
            BSExtraData *pUnlinkExtra = ExtraData.UnlinkExtra(pExtraData->GetExtraType());
            delete pUnlinkExtra;
        }
    }
}

void ExtraDataList::RemoveCulledBone() {
    RemoveExtra(193);
}

void ExtraDataList::RemoveBipedPtr() {
    RemoveExtra(17);
}

void ExtraDataList::RemoveLightPtr() {
    RemoveExtra(41);
}

void ExtraDataList::RemoveSpellEffectLightPtr() {
    RemoveExtra(63);
}

void ExtraDataList::RemoveLockPtr() {
    RemoveExtra(42);
}

void ExtraDataList::RemoveTeleportPtr() {
    RemoveExtra(43);
}

void ExtraDataList::RemoveActionPtr() {
    RemoveExtra(13);
}

void ExtraDataList::RemoveOwnership() {
    RemoveExtra(33);
}

void ExtraDataList::RemoveGlobal() {
    RemoveExtra(34);
}

void ExtraDataList::RemoveRank() {
    RemoveExtra(35);
}

void ExtraDataList::RemoveHealth() {
    RemoveExtra(37);
}

void ExtraDataList::RemoveCount() {
    RemoveExtra(36);
}

void ExtraDataList::RemoveTimeLeft() {
    RemoveExtra(39);
}

void ExtraDataList::RemoveCharge() {
    RemoveExtra(40);
}

void ExtraDataList::RemovePoison() {
    AutoMemContext memContext(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);
    BSExtraData *pExtraData = GetExtraData(62);
    if (pExtraData) {
        if (static_cast<ExtraPoison *>(pExtraData)->uiCount != 0)
            --static_cast<ExtraPoison *>(pExtraData)->uiCount;
        if (static_cast<ExtraPoison *>(pExtraData)->uiCount == 0) {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(ExtraRWLock);
            delete ExtraData.UnlinkExtra(pExtraData->GetExtraType());
        }
    }
}

void ExtraDataList::RemoveScale() {
    RemoveExtra(47);
}

void ExtraDataList::RemoveGhost() {
    RemoveExtra(31);
}

void ExtraDataList::RemoveCannotWearExtra() {
    RemoveExtra(61);
}

void ExtraDataList::RemoveSeedIndex() {
    RemoveExtra(48);
}

void ExtraDataList::RemovePackageStartLocation() {
    RemoveExtra(24);
}

NiPoint3 ExtraDataList::GetStartingAngle(TESObjectREFR *apObject) {
    return SetStartingPositionPtr(apObject)->startPosition.rot;
}

NiPoint3 ExtraDataList::GetStartingLocation(TESObjectREFR *apObject) {
    return SetStartingPositionPtr(apObject)->startPosition.pos;
}

NiPoint3 *ExtraDataList::GetStartingAnglePtr(TESObjectREFR *apObject) {
    return &SetStartingPositionPtr(apObject)->startPosition.rot;
}

NiPoint3 *ExtraDataList::GetStartingLocationPtr(TESObjectREFR *apObject) {
    return &SetStartingPositionPtr(apObject)->startPosition.pos;
}

const NiPoint3 &ExtraDataList::SetStartingLocation(TESObjectREFR *apObject, const NiPoint3 &arNewLocation, const NiPoint3 &arNewAngle,
                                                   BGSLocation *apLocation) {
    AutoMemContext memContext(MC_GAME_EXTRADATA, true, BS_FILE, 0x1C7A);
    ExtraStartingPosition *pSetStartingPositionPtr = SetStartingPositionPtr(apObject);
    pSetStartingPositionPtr->startPosition.pos = arNewLocation;
    pSetStartingPositionPtr->startPosition.rot = arNewAngle;
    pSetStartingPositionPtr->pLocation = apLocation;
    return arNewLocation;
}

void ExtraDataList::SetStartingWorldOrCell(TESForm *apWorldOrCell) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7303);
    if (!apWorldOrCell) {
        RemoveExtra(EXTRA_STARTINGWORLDORCELL);
        return;
    }
    BSExtraData *extra = GetExtraData(EXTRA_STARTINGWORLDORCELL);
    if (!extra) {
        extra = new ExtraStartingWorldOrCell;
        AddExtra(extra);
    }
    static_cast<ExtraStartingWorldOrCell *>(extra)->pStartingWorldOrCell = apWorldOrCell;
}

TESForm *ExtraDataList::GetStartingWorldOrCell() {
    BSExtraData *pExtraData = GetExtraData(72);
    if (pExtraData)
        return static_cast<ExtraStartingWorldOrCell *>(pExtraData)->pStartingWorldOrCell;
    return 0;
}

void ExtraDataList::RemoveStartingWorldOrCell() {
    RemoveExtra(72);
}

unsigned int ExtraDataList::GetActionFlag() const {
    ExtraAction *pExtraData = static_cast<ExtraAction *>(GetExtraData(EXTRA_ACTION));
    if (pExtraData)
        return pExtraData->eAction;
    return 1;
}

bool ExtraDataList::GetAction(OBJECT_ACTION aeType) const {
    ExtraAction *pextra = static_cast<ExtraAction *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_ACTION));
    return (aeType & (pextra ? pextra->eAction : 1)) != 0;
}

TESObjectREFR *ExtraDataList::GetActionRef() {
    BSExtraData *pExtraData = GetExtraData(13);
    if (pExtraData)
        return static_cast<ExtraAction *>(pExtraData)->pActionRef;
    return 0;
}

float ExtraDataList::GetObjectHealth() {
    BSExtraData *pExtraData = GetExtraData(85);
    if (pExtraData)
        return static_cast<ExtraObjectHealth *>(pExtraData)->fHealth;
    return -1.0f;
}

void ExtraDataList::RemoveObjectHealth() {
    RemoveExtra(85);
}

void ExtraDataList::RemoveHavok() {
    RemoveExtra(1);
}

void ExtraDataList::SetRegionList(TESRegionList *apList) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7614);
    if (apList) {
        BSExtraData *extra = GetExtraData(EXTRA_REGIONLIST);
        if (extra) {
            TESRegionList *old = static_cast<ExtraRegionList *>(extra)->pList;
            if (old && old != apList)
                delete old;
            static_cast<ExtraRegionList *>(extra)->pList = apList;
        } else {
            extra = new ExtraRegionList(apList);
            AddExtra(extra);
        }
    } else {
        RemoveExtra(EXTRA_REGIONLIST);
    }
}

TESRegionList *ExtraDataList::GetRegionList() {
    BSExtraData *pExtraData = GetExtraData(4);
    if (pExtraData)
        return static_cast<ExtraRegionList *>(pExtraData)->pList;
    return 0;
}

void ExtraDataList::SetMusicType(BGSMusicType *apType) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7642);
    if (apType) {
        BSExtraData *extra = GetExtraData(EXTRA_CELLMUSICTYPE);
        if (extra) {
            static_cast<ExtraCellMusicType *>(extra)->pType = apType;
        } else {
            extra = new ExtraCellMusicType(apType);
            AddExtra(extra);
        }
    } else {
        RemoveExtra(EXTRA_CELLMUSICTYPE);
    }
}

BGSMusicType *ExtraDataList::GetMusicType() const {
    BSExtraData *pExtraData = GetExtraData(7);
    if (pExtraData)
        return static_cast<ExtraCellMusicType *>(pExtraData)->pType;
    return 0;
}

void ExtraDataList::SetAcousticSpace(BGSAcousticSpace *apSpace) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7666);
    if (apSpace) {
        ExtraCellAcousticSpace *pextra = static_cast<ExtraCellAcousticSpace *>(GetExtraData(EXTRA_CELL_ACOUSTIC_SPACE));
        if (pextra)
            pextra->pSpace = apSpace;
        else
            AddExtra(new ExtraCellAcousticSpace(apSpace));
    } else {
        RemoveExtra(EXTRA_CELL_ACOUSTIC_SPACE);
    }
}

BGSAcousticSpace *ExtraDataList::GetAcousticSpace() {
    BSExtraData *pExtraData = GetExtraData(125);
    if (pExtraData)
        return static_cast<ExtraCellAcousticSpace *>(pExtraData)->pSpace;
    return 0;
}

void ExtraDataList::SetSkyRegion(TESRegion *apRegion) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7692);
    if (apRegion) {
        ExtraCellSkyRegion *pextra = static_cast<ExtraCellSkyRegion *>(GetExtraData(EXTRA_SKYREGION));
        if (pextra)
            pextra->pSkyRegion = apRegion;
        else
            AddExtra(new ExtraCellSkyRegion(apRegion));
    } else {
        RemoveExtra(EXTRA_SKYREGION);
    }
}

TESRegion *ExtraDataList::GetSkyRegion() const {
    BSExtraData *pExtraData = GetExtraData(8);
    if (pExtraData)
        return static_cast<ExtraCellSkyRegion *>(pExtraData)->pSkyRegion;
    return 0;
}

void ExtraDataList::SetImageSpace(TESImageSpace *apImageSpace) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7721);
    if (apImageSpace) {
        BSExtraData *extra = GetExtraData(EXTRA_IMAGESPACE);
        if (extra) {
            static_cast<ExtraCellImageSpace *>(extra)->pImageSpace = apImageSpace;
        } else {
            extra = new ExtraCellImageSpace(apImageSpace);
            AddExtra(extra);
        }
    } else {
        RemoveExtra(EXTRA_IMAGESPACE);
    }
}

TESImageSpace *ExtraDataList::GetImageSpace() const {
    BSExtraData *pExtraData = GetExtraData(86);
    if (pExtraData)
        return static_cast<ExtraCellImageSpace *>(pExtraData)->pImageSpace;
    return 0;
}

void ExtraDataList::SetGodRays(BGSGodRays *apGodRays) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 7745);
    if (apGodRays) {
        BSExtraData *extra = GetExtraData(EXTRA_GOD_RAYS);
        if (extra) {
            static_cast<ExtraCellGodRays *>(extra)->pGodRays = apGodRays;
        } else {
            extra = new ExtraCellGodRays(apGodRays);
            AddExtra(extra);
        }
    } else {
        RemoveExtra(EXTRA_GOD_RAYS);
    }
}

BGSGodRays *ExtraDataList::GetGodRays() const {
    BSExtraData *pExtraData = GetExtraData(118);
    if (pExtraData)
        return static_cast<ExtraCellGodRays *>(pExtraData)->pGodRays;
    return 0;
}

ExtraEditorID::ExtraEditorID(const char *apEditorID) : BSExtraData(6), cEditorID(apEditorID) {}

void ExtraDataList::RemoveEditorID() {
    RemoveExtra(6);
}

const char *ExtraDataList::GetEditorID() const {
    ExtraEditorID *pextra = static_cast<ExtraEditorID *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_EDITOR_ID));
    if (pextra)
        return pextra->Get();
}

void ExtraDataList::RemoveReferenceHandle() {
    RemoveExtra(28);
}

void ExtraDataList::SetPackageExtraTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    ExtraPackage *pExtraData = static_cast<ExtraPackage *>(GetExtraData(EXTRA_PACKAGE));
    if (pExtraData)
        pExtraData->hTarget = ahRef;
}

void ExtraDataList::SetPackageExtraIndex(int aiIndex) {
    ExtraPackage *pExtraData = static_cast<ExtraPackage *>(GetExtraData(EXTRA_PACKAGE));
    if (pExtraData)
        pExtraData->iindex = aiIndex;
}

TESPackage *ExtraDataList::GetPackageExtra() const {
    BSExtraData *pExtraData = GetExtraData(25);
    if (pExtraData)
        return static_cast<ExtraPackage *>(pExtraData)->pPack;
    return 0;
}

int ExtraDataList::GetPackageExtraIndex() {
    BSExtraData *pExtraData = GetExtraData(25);
    if (pExtraData)
        return static_cast<ExtraPackage *>(pExtraData)->iindex;
    return 0;
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetPackageExtraTarget() {
    ExtraPackage *pextra = static_cast<ExtraPackage *>(GetExtraData(EXTRA_PACKAGE));
    return BSPointerHandle<TESObjectREFR>(pextra ? pextra->hTarget : BSUntypedPointerHandle<>::hNull);
}

bool ExtraDataList::GetPackageExtraComplete() {
    BSExtraData *pExtraData = GetExtraData(25);
    if (pExtraData)
        return static_cast<ExtraPackage *>(pExtraData)->bActionComplete;
    return false;
}

void ExtraDataList::SetPackageExtraActionComplete(bool abFlag) {
    ExtraPackage *pExtraData = static_cast<ExtraPackage *>(GetExtraData(EXTRA_PACKAGE));
    if (pExtraData)
        pExtraData->bActionComplete = abFlag;
}

bool ExtraDataList::GetPackageExtraActivate() {
    ExtraPackage *pExtraData = static_cast<ExtraPackage *>(GetExtraData(EXTRA_PACKAGE));
    if (pExtraData)
        return pExtraData->bActivated;
    return false;
}

bool ExtraDataList::GetPackageExtraDoneOnce() {
    BSExtraData *pExtraData = GetExtraData(25);
    if (pExtraData)
        return static_cast<ExtraPackage *>(pExtraData)->bDoneOnce;
    return false;
}

void ExtraDataList::RemovePackageExtra() {
    RemoveExtra(25);
}

void ExtraDataList::SetTrespassPackageExtra(TrespassPackage *apPack) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 8017);
    ExtraTresPassPackage *pextra = static_cast<ExtraTresPassPackage *>(GetExtraData(EXTRA_TRESPASS_PACKAGE));
    if (pextra) {
        delete pextra->pPack;
        pextra->pPack = apPack;
    } else {
        AddExtra(new ExtraTresPassPackage(apPack));
    }
}

TrespassPackage *ExtraDataList::GetTrespassPackage() {
    BSExtraData *pExtraData = GetExtraData(26);
    if (pExtraData)
        return static_cast<ExtraTresPassPackage *>(pExtraData)->pPack;
    return 0;
}

void ExtraDataList::RemoveTrespassPackage() {
    BSExtraData *entry = UnlinkExtra(EXTRA_TRESPASS_PACKAGE);
    if (entry) {
        static_cast<ExtraTresPassPackage *>(entry)->pPack->SetIsCreated(true);
        static_cast<ExtraTresPassPackage *>(entry)->pPack = 0;
        delete entry;
    }
}

void ExtraDataList::ClearTrespassPackage(TESPackage *apPackage) {
    ExtraTresPassPackage *pExtraData = static_cast<ExtraTresPassPackage *>(GetExtraData(EXTRA_TRESPASS_PACKAGE));
    if (pExtraData && pExtraData->pPack == apPackage)
        pExtraData->pPack = 0;
}

BSSimpleList<Crime *> *ExtraDataList::GetPlayerCrimeList() {
    BSExtraData *pExtraData = GetExtraData(52);
    if (pExtraData)
        return static_cast<ExtraPlayerCrimeList *>(pExtraData)->pCrime;
    return 0;
}

void ExtraDataList::RemoveLevelItemExtra() {
    RemoveExtra(46);
}

void ExtraDataList::RemoveOutfitItemExtra() {
    RemoveExtra(142);
}

void ExtraDataList::SetLevelItemExtra(unsigned int aiLevItemFormID) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 8146);
    ExtraLeveledItem *pExtra = static_cast<ExtraLeveledItem *>(GetExtraData(EXTRA_LEVELITEM));
    if (!pExtra)
        AddExtra(new ExtraLeveledItem(aiLevItemFormID));
    else
        pExtra->iLevItemFormID = aiLevItemFormID;
}

unsigned int ExtraDataList::GetExtraLevelItemFormID() const {
    ExtraLeveledItem *pExtraData = static_cast<ExtraLeveledItem *>(GetExtraData(EXTRA_LEVELITEM));
    if (pExtraData)
        return pExtraData->iLevItemFormID;
    return 0;
}

void ExtraDataList::SetOutfitItemExtra(BGSOutfit *apOutfit) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 8170);
    BSExtraData *extra = GetExtraData(EXTRA_OUTFIT_ITEM);
    if (!extra) {
        extra = new ExtraOutfitItem(apOutfit->GetFormID());
        AddExtra(extra);
    } else {
        static_cast<ExtraOutfitItem *>(extra)->iID = apOutfit->GetFormID();
    }
}

void ExtraDataList::SetPersistentCell(TESObjectCELL *apCell) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 8185);
    if (apCell) {
        ExtraPersistentCell *pextra = static_cast<ExtraPersistentCell *>(GetExtraData(EXTRA_PERSISTENT_CELL));
        if (!pextra) {
            ExtraPersistentCell *created = new ExtraPersistentCell(apCell);
            AddExtra(created);
        } else {
            pextra->pPersistentCell = apCell;
        }
    } else {
        RemoveExtra(EXTRA_PERSISTENT_CELL);
    }
}

TESObjectCELL *ExtraDataList::GetPersistentCell() const {
    BSExtraData *pExtraData = GetExtraData(11);
    if (pExtraData)
        return static_cast<ExtraPersistentCell *>(pExtraData)->pPersistentCell;
    return 0;
}

void ExtraDataList::SetRagDollData(TESObjectREFR *apRef) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 8243);
    if (apRef) {
        BSExtraData *pExtra = GetExtraData(EXTRA_RAGDOLLDATA);
        if (!pExtra) {
            pExtra = new ExtraRagDollData;
            static_cast<ExtraRagDollData *>(pExtra)->pRagDollData = new RagDollData;
            AddExtra(pExtra);
        }
        static_cast<ExtraRagDollData *>(pExtra)->pRagDollData->UpdateDataFromReference(apRef);
    } else {
        RemoveExtra(EXTRA_RAGDOLLDATA);
    }
}

RagDollData *ExtraDataList::GetRagDollData() {
    BSExtraData *pExtraData = GetExtraData(20);
    if (pExtraData)
        return static_cast<ExtraRagDollData *>(pExtraData)->pRagDollData;
    return 0;
}

bool ExtraDataList::IsInRunOnceDayPackageList(TESPackage *apPackage) {
    ExtraRunOncePacks *pExtraData = static_cast<ExtraRunOncePacks *>(GetExtraData(EXTRA_RUN_ONCE_PACKAGES));
    if (pExtraData && pExtraData->pPackageList) {
        BSSimpleList<RunOncePackage *> *pPackageList = pExtraData->pPackageList;
        do {
            if (!pPackageList->GetItem())
                break;
            if (pPackageList->GetItem()->pPackage == apPackage)
                return true;
            pPackageList = pPackageList->GetNext();
        } while (pPackageList);
    }
    return false;
}

char ExtraDataList::GetExtraRunOnceDay(TESPackage *apPackage) {
    ExtraRunOncePacks *pExtraData = static_cast<ExtraRunOncePacks *>(GetExtraData(EXTRA_RUN_ONCE_PACKAGES));
    if (pExtraData && pExtraData->pPackageList) {
        BSSimpleList<RunOncePackage *> *pPackageList = pExtraData->pPackageList;
        do {
            if (!pPackageList->GetItem())
                break;
            if (pPackageList->GetItem()->pPackage == apPackage)
                return pPackageList->GetItem()->cday;
            pPackageList = pPackageList->GetNext();
        } while (pPackageList);
    }
    return -1;
}

void ExtraDataList::RemoveExtraRunOncePackageList() {
    RemoveExtra(27);
}

void ExtraDataList::SetDistantDataNormal(const NiPoint3 &aNormal) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 8406);
    BSExtraData *extra = GetExtraData(EXTRA_DISTANTDATA);
    if (!extra) {
        extra = new ExtraDistantData;
        AddExtra(extra);
    }
    static_cast<ExtraDistantData *>(extra)->LandNormal = aNormal;
}

void ExtraDataList::SetEnableStateInverse(bool abVal) {
    ExtraEnableStateParent *pExtraData = static_cast<ExtraEnableStateParent *>(GetExtraData(EXTRA_ENABLESTATEPARENT));
    if (pExtraData) {
        if (abVal)
            pExtraData->cFlags |= 1;
        else
            pExtraData->cFlags &= ~0x1;
    }
}

bool ExtraDataList::ShouldPopInWhenEnabledByParent() {
    ExtraEnableStateParent *pExtraData = static_cast<ExtraEnableStateParent *>(GetExtraData(EXTRA_ENABLESTATEPARENT));
    if (pExtraData)
        return (pExtraData->cFlags & 2) ? true : false;
    return false;
}

void ExtraDataList::SetPopInWhenEnabledByParent(bool abVal) {
    ExtraEnableStateParent *pExtraData = static_cast<ExtraEnableStateParent *>(GetExtraData(EXTRA_ENABLESTATEPARENT));
    if (pExtraData) {
        if (abVal)
            pExtraData->cFlags |= 2;
        else
            pExtraData->cFlags &= ~0x2;
    }
}

bool ExtraDataList::ShouldPopOutWhenDisabledByParent() {
    ExtraEnableStateParent *pExtraData = static_cast<ExtraEnableStateParent *>(GetExtraData(EXTRA_ENABLESTATEPARENT));
    if (pExtraData)
        return (pExtraData->cFlags & 4) ? true : false;
    return false;
}

void ExtraDataList::SetPopOutWhenDisabledByParent(bool abVal) {
    ExtraEnableStateParent *pExtraData = static_cast<ExtraEnableStateParent *>(GetExtraData(EXTRA_ENABLESTATEPARENT));
    if (pExtraData) {
        if (abVal)
            pExtraData->cFlags |= 4;
        else
            pExtraData->cFlags &= ~0x4;
    }
}

void ExtraDataList::SetEnableStateParentFlags(unsigned char acFlags) {
    ExtraEnableStateParent *pExtraData = static_cast<ExtraEnableStateParent *>(GetExtraData(EXTRA_ENABLESTATEPARENT));
    if (pExtraData)
        pExtraData->cFlags = acFlags;
}

BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *ExtraDataList::GetEnableStateChildren() {
    BSExtraData *pExtraData = GetExtraData(55);
    if (pExtraData)
        return &static_cast<ExtraEnableStateChildren *>(pExtraData)->ChildList;
    return 0;
}

void ExtraDataList::GetAttachRef(NiPointer<TESObjectREFR> &arspOutRef) const {
    arspOutRef = 0;
    ExtraAttachRef *pExtraData = static_cast<ExtraAttachRef *>(GetExtraData(EXTRA_ATTACH_REF));
    if (pExtraData) {
        BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pExtraData->hAttachRef, arspOutRef);
        if (!arspOutRef && HasExtra(EXTRA_MISSING_REF_IDS)) {
            TESForm *pFormByNumericID =
                TESForm::GetFormByNumericID(static_cast<ExtraMissingRefIDs *>(GetExtraData(EXTRA_MISSING_REF_IDS))->uiAttachRefID);
            arspOutRef = pFormByNumericID ? pFormByNumericID->IsReference() : 0;
            if (arspOutRef)
                pExtraData->hAttachRef = arspOutRef->GetHandle();
        }
    }
}

BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *ExtraDataList::GetAttachRefChildren() const {
    BSExtraData *pExtraData = GetExtraData(173);
    if (pExtraData)
        return &static_cast<ExtraAttachRefChildren *>(pExtraData)->ChildList;
    return 0;
}

bool ExtraDataList::GetAttachNodeInitialTransform(NiTransform &arOutTrans) const {
    ExtraAttachRefChildren *pextra = static_cast<ExtraAttachRefChildren *>(GetExtraData(EXTRA_ATTACH_REF_CHILDREN));
    if (pextra) {
        if (pextra->InitTransform.m_fScale <= 0.0f)
            return false;
        arOutTrans = pextra->InitTransform;
        return true;
    }
    return false;
}

void ExtraDataList::SetAttachNodeInitialTransform(const NiTransform &arTrans) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 8688);
    BSExtraData *pExtra = GetExtraData(EXTRA_ATTACH_REF_CHILDREN);
    if (!pExtra) {
        pExtra = new ExtraAttachRefChildren;
        AddExtra(pExtra);
    }
    static_cast<ExtraAttachRefChildren *>(pExtra)->InitTransform = arTrans;
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetItemDropper() const {
    BSPointerHandle<TESObjectREFR> hRef;
    ExtraItemDropper *pextra = static_cast<ExtraItemDropper *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_ITEMDROPPER));
    if (pextra)
        hRef = pextra->hDropper;
    return hRef;
}

bool ExtraDataList::GetIsPlayableDroppedWeapon(const TESObjectREFR &arDroppedItem) {
    TESBoundObject *pobj = arDroppedItem.GetObjectReference();
    if (pobj && pobj->GetFormTypeAsChar() == WEAP_ID) {
        TESObjectWEAP *pWeapon = static_cast<TESObjectWEAP *>(pobj);
        if (pWeapon->QWeaponData().eType != 8) {
            TESObjectWEAP::InstanceData *pData = static_cast<TESObjectWEAP::InstanceData *>(arDroppedItem.QExtra().GetInstanceData());
            bool bNotPlayable;
            if (pData)
                bNotPlayable = (pData->uiFlags & 0x100000) != 0;
            else
                bNotPlayable = (pWeapon->QWeaponData().uiFlags & 0x100000) != 0;
            if (!bNotPlayable)
                return true;
        }
    }
    return false;
}

BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *ExtraDataList::GetDroppedItemList() {
    BSExtraData *pExtraData = GetExtraData(57);
    if (pExtraData)
        return &static_cast<ExtraDroppedItemList *>(pExtraData)->DroppedItemList;
    return 0;
}

void ExtraDataList::RemoveDroppedItemList() {
    RemoveExtra(57);
}

TESWaterForm *ExtraDataList::GetWaterType() const {
    BSExtraData *pExtraData = GetExtraData(3);
    if (pExtraData)
        return static_cast<ExtraCellWaterType *>(pExtraData)->pWater;
    return 0;
}

void ExtraDataList::SetWaterType(TESWaterForm *apWater) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 8925);
    if (apWater) {
        ExtraCellWaterType *pextra = static_cast<ExtraCellWaterType *>(GetExtraData(EXTRA_WATERTYPE));
        if (pextra) {
            pextra->pWater = apWater;
        } else {
            ExtraCellWaterType *created = new ExtraCellWaterType;
            created->pWater = apWater;
            AddExtra(created);
        }
    } else {
        RemoveExtra(EXTRA_WATERTYPE);
    }
}

BGSDecalGroup *ExtraDataList::GetDecalGroup() const {
    BSExtraData *pExtraData = GetExtraData(162);
    if (pExtraData)
        return static_cast<ExtraDecalGroup *>(pExtraData)->pDecalGroup;
    return 0;
}

void ExtraDataList::SetDecalGroup(BGSDecalGroup *apGroup) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 8957);
    if (apGroup) {
        ExtraDecalGroup *pextra = static_cast<ExtraDecalGroup *>(GetExtraData(EXTRA_DECAL_GROUP));
        if (pextra) {
            delete pextra->pDecalGroup;
            pextra->pDecalGroup = apGroup;
        } else {
            ExtraDecalGroup *pNew = new ExtraDecalGroup;
            pNew->pDecalGroup = apGroup;
            AddExtra(pNew);
        }
    } else {
        RemoveExtra(EXTRA_DECAL_GROUP);
    }
}

TESLevItem *ExtraDataList::GetLeveledItemBase() const {
    BSExtraData *pExtraData = GetExtraData(144);
    if (pExtraData)
        return static_cast<ExtraLeveledItemBase *>(pExtraData)->pLevItem;
    return 0;
}

void ExtraDataList::SetLeveledItemBase(TESLevItem *apItem) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 9158);
    if (apItem) {
        ExtraLeveledItemBase *pextra = static_cast<ExtraLeveledItemBase *>(GetExtraData(EXTRA_LEVELED_ITEM_BASE));
        if (pextra) {
            pextra->pLevItem = apItem;
        } else {
            ExtraLeveledItemBase *created = new ExtraLeveledItemBase;
            created->pLevItem = apItem;
            AddExtra(created);
        }
    } else {
        RemoveExtra(EXTRA_LEVELED_ITEM_BASE);
    }
}

TESObjectREFR *ExtraDataList::GetRandomTeleportMarker() const {
    BSExtraData *pExtraData = GetExtraData(58);
    if (pExtraData)
        return static_cast<ExtraRandomTeleportMarker *>(pExtraData)->pMarker;
    return 0;
}

void ExtraDataList::SetRandomTeleportMarker(TESObjectREFR *apMarker) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 9190);
    if (apMarker) {
        ExtraRandomTeleportMarker *pextra = static_cast<ExtraRandomTeleportMarker *>(GetExtraData(EXTRA_TELEPORTMARKER));
        if (pextra) {
            pextra->pMarker = apMarker;
        } else {
            ExtraRandomTeleportMarker *created = new ExtraRandomTeleportMarker;
            created->pMarker = apMarker;
            AddExtra(created);
        }
    } else {
        RemoveExtra(EXTRA_TELEPORTMARKER);
    }
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetAshPileRef() {
    BSPointerHandle<TESObjectREFR> hRef;
    ExtraAshPileRef *pextra = static_cast<ExtraAshPileRef *>(GetExtraData(EXTRA_ASHPILE_REF));
    if (pextra)
        hRef = pextra->hAshPileRef;
    return hRef;
}

namespace {

LinkedRefFinder::LinkedRefFinder(BGSKeyword *apKeyword) : pRef(0), pKeyword(apKeyword) {}

TESObjectREFR *LinkedRefFinder::QRef() const {
    return pRef;
}

}  // namespace

void ExtraDataList::SetLinkedRefData(TESObjectREFR *apRef, BGSKeyword *apKeyword, bool aIsFormID) {
    AutoMemContext tempMemContext135(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);

    ExtraLinkedRef *pextra = static_cast<ExtraLinkedRef *>(GetExtraData(EXTRA_LINKED_REF));

    if (apRef) {
        if (!pextra) {
            pextra = new ExtraLinkedRef();
            AddExtra(pextra);
        }

        pextra->SetLinkedRef(apKeyword, apRef, aIsFormID);
    } else if (pextra) {
        pextra->SetLinkedRef(apKeyword, nullptr, aIsFormID);
    }
}

void ExtraDataList::SetLinkedRefsTransient(bool abVal) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 9355);
    BSExtraData *extra = GetExtraData(EXTRA_LINKED_REF);
    if (abVal) {
        if (!extra) {
            extra = new ExtraLinkedRef;
            AddExtra(extra);
        }
        static_cast<ExtraLinkedRef *>(extra)->SetTransientRefs(true);
    } else if (extra)
        static_cast<ExtraLinkedRef *>(extra)->SetTransientRefs(false);
}

bool ExtraDataList::GetIsLinkedTo(TESObjectREFR *apRef, BGSKeyword **appByKeyword) const {
    bool bfound = false;
    ExtraLinkedRef *pextra = static_cast<ExtraLinkedRef *>(GetExtraData(EXTRA_LINKED_REF));
    if (pextra) {
        pextra->ForEachPair([&bfound, apRef, appByKeyword](BGSKeyword *apPairKey, TESObjectREFR *apPairRef) -> BSContainer::ForEachResult {
            if (apPairRef == apRef) {
                if (appByKeyword)
                    *appByKeyword = apPairKey;
                bfound = true;
            }
            return bfound ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bfound;
}

void ExtraDataList::ClearLinkedRefs() {
    RemoveExtra(80);
}

void ExtraDataList::AddLinkedRefChild(BSPointerHandle<TESObjectREFR> ahChild, BGSKeyword *apKeyword) {
    TESObjectREFR *pchild = TESObjectREFRPtr(ahChild);
    if (pchild) {
        AutoMemContext tempMemContext137(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);

        ExtraLinkedRefChildren *pextra = static_cast<ExtraLinkedRefChildren *>(GetExtraData(EXTRA_LINKED_REF_CHILDREN));
        if (!pextra) {
            pextra = new ExtraLinkedRefChildren();
            AddExtra(pextra);
        }

        AddUnique(pextra->LinkedChildrenA, ExtraLinkedRefChildren::LinkedRefChild(apKeyword, ahChild));
    }
}

void ExtraDataList::RemoveLinkedRefChild(BSPointerHandle<TESObjectREFR> ahChild, BGSKeyword *apKeyword) {
    if (ahChild != 0) {
        AutoMemContext tempMemContext138(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);

        ExtraLinkedRefChildren *pextra = static_cast<ExtraLinkedRefChildren *>(GetExtraData(EXTRA_LINKED_REF_CHILDREN));
        if (pextra) {
            unsigned int ui = 0;
            while (ui < pextra->LinkedChildrenA.QSize()) {
                if (pextra->LinkedChildrenA[ui].hREFR == ahChild && (!apKeyword || pextra->LinkedChildrenA[ui].pKeyword == apKeyword))
                    pextra->LinkedChildrenA.RemoveFast(ui);
                else
                    ++ui;
            }

            if (pextra->LinkedChildrenA.QEmpty())
                RemoveExtra(pextra, true);
        }
    }
}

namespace {

SearchLinkedRefChildrenFunctor::SearchLinkedRefChildrenFunctor(BGSKeyword *apKeyword, TESObjectREFR *apFindAfter) : pKeyword(apKeyword),
                                                               pFindAfter(apFindAfter), pChild(0) {}

}  // namespace

void ExtraDataList::RemovePowerLink(TESObjectREFR &arChild) {
    ExtraPowerLinks *pextra = static_cast<ExtraPowerLinks *>(GetExtraData(EXTRA_POWER_LINKS));
    if (pextra) {
        AutoMemContext tempMemContext140(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);
        pextra->PowerLinksA.ConditionalRemove([&](const ExtraPowerLinks::Element &arElement, bool &arRemove) -> BSContainer::ForEachResult {
            arRemove = arElement.FormID == arChild.GetFormID();
            return BSContainer::Continue;
        });
        if (pextra->PowerLinksA.QEmpty())
            RemoveExtra(EXTRA_POWER_LINKS);
    }
}

bool ExtraDataList::IsPowerLink(unsigned int aFormID) const {
    ExtraPowerLinks *pextra = static_cast<ExtraPowerLinks *>(GetExtraData(EXTRA_POWER_LINKS));
    if (!pextra)
        return false;
    for (ExtraPowerLinks::Element &first : pextra->PowerLinksA) {
        if (first.FormID == aFormID)
            return true;
    }
    return false;
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetOpenCloseActivateRef() {
    BSPointerHandle<TESObjectREFR> hRef;
    ExtraOpenCloseActivateRef *pextra = static_cast<ExtraOpenCloseActivateRef *>(GetExtraData(EXTRA_OPENCLOSEACTIVATE_REF));
    if (pextra)
        hRef = pextra->hActivateRef;
    return hRef;
}

BSSimpleList<REF_ACTIVATE_DATA *> *ExtraDataList::GetActivateParentList() const {
    ExtraActivateRef *pExtraData = static_cast<ExtraActivateRef *>(GetExtraData(EXTRA_ACTIVATE_REF));
    if (pExtraData)
        return &pExtraData->ParentList;
    return 0;
}

float ExtraDataList::GetActivateDelay(TESObjectREFR *apRef) {
    BSExtraData *pExtraData = GetExtraData(82);
    if (pExtraData) {
        REF_ACTIVATE_DATA *pData = static_cast<ExtraActivateRef *>(pExtraData)->GetData(apRef);
        if (pData)
            return pData->fActivateDelay;
        return 0.0f;
    }
    return 0.0f;
}

bool ExtraDataList::IsActivateParentOnly() const {
    ExtraActivateRef *pExtraData = static_cast<ExtraActivateRef *>(GetExtraData(EXTRA_ACTIVATE_REF));
    return pExtraData && (pExtraData->cActivateFlags & 1) != 0;
}

BSSimpleList<REF_ACTIVATE_DATA *> *ExtraDataList::GetActivateRefChildren() {
    BSExtraData *pExtraData = GetExtraData(83);
    if (pExtraData)
        return &static_cast<ExtraActivateRefChildren *>(pExtraData)->ChildList;
    return 0;
}

void ExtraDataList::SetActivateChildrenTimer(float afTimer) {
    ExtraActivateRefChildren *pExtraData = static_cast<ExtraActivateRefChildren *>(GetExtraData(EXTRA_ACTIVATE_REF_CHILDREN));
    if (pExtraData)
        pExtraData->fActivateChildrenTimer = afTimer;
}

float ExtraDataList::GetActivateChildrenTimer() {
    BSExtraData *pExtraData = GetExtraData(83);
    if (pExtraData)
        return static_cast<ExtraActivateRefChildren *>(pExtraData)->fActivateChildrenTimer;
    return -1.0f;
}

BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> *ExtraDataList::GetReflectedRefs() {
    BSExtraData *pExtraData = GetExtraData(97);
    if (pExtraData)
        return &static_cast<ExtraReflectedRefs *>(pExtraData)->RefList;
    return 0;
}

BSTArray<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> >, BSTArrayHeapAllocator> *ExtraDataList::GetReflectorRefs() {
    BSExtraData *pExtraData = GetExtraData(98);
    if (pExtraData)
        return &static_cast<ExtraReflectorRefs *>(pExtraData)->RefList;
    return 0;
}

BSSimpleList<TESObjectREFR *> *ExtraDataList::GetWaterLightRefs() {
    BSExtraData *pExtraData = GetExtraData(128);
    if (pExtraData)
        return &static_cast<ExtraWaterLightRefs *>(pExtraData)->RefList;
    return 0;
}

BSSimpleList<TESObjectREFR *> *ExtraDataList::GetLitWaterRefs() {
    BSExtraData *pExtraData = GetExtraData(129);
    if (pExtraData)
        return &static_cast<ExtraLitWaterRefs *>(pExtraData)->RefList;
    return 0;
}

void ExtraDataList::SetPrimitive(BGSPrimitive *apPrimitive) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10070);
    if (apPrimitive) {
        ExtraPrimitive *pextra = static_cast<ExtraPrimitive *>(GetExtraData(EXTRA_PRIMITIVE));
        if (pextra) {
            delete pextra->pPrimitive;
            pextra->pPrimitive = apPrimitive;
        } else {
            AddExtra(new ExtraPrimitive(apPrimitive));
        }
    } else {
        RemoveExtra(EXTRA_PRIMITIVE);
    }
}

BGSPrimitive *ExtraDataList::GetPrimitive() const {
    BSExtraData *pExtraData = GetExtraData(103);
    if (pExtraData)
        return static_cast<ExtraPrimitive *>(pExtraData)->pPrimitive;
    return 0;
}

ExtraPrimitive::~ExtraPrimitive() {
    delete pPrimitive;
}

void ExtraDataList::SetPatrolRefData(PatrolRefData *apPatrolRefData) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10108);
    if (apPatrolRefData) {
        BSExtraData *pExtra = GetExtraData(EXTRA_PATROL_REF_DATA);
        if (pExtra) {
            static_cast<ExtraPatrolRefData *>(pExtra)->Clear();
        } else {
            pExtra = new ExtraPatrolRefData;
            AddExtra(pExtra);
        }
        static_cast<ExtraPatrolRefData *>(pExtra)->SetPatrolRefData(apPatrolRefData);
    } else {
        RemoveExtra(EXTRA_PATROL_REF_DATA);
    }
}

PatrolRefData *ExtraDataList::GetPatrolRefData() const {
    BSExtraData *pExtraData = GetExtraData(107);
    if (pExtraData)
        return static_cast<ExtraPatrolRefData *>(pExtraData)->pPatrolData;
    return 0;
}

void ExtraDataList::RemovePatrolRefData() {
    RemoveExtra(107);
}

void ExtraDataList::SetOcclusionPlaneLinkedRefData(OcclusionPlaneLinkedRefData *apData) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10145);
    if (apData) {
        BSExtraData *pExtra = GetExtraData(EXTRA_OCCLUSION_PLANE_REF_DATA);
        if (pExtra) {
            static_cast<ExtraOcclusionPlaneRefData *>(pExtra)->Clear();
        } else {
            pExtra = new ExtraOcclusionPlaneRefData;
            AddExtra(pExtra);
        }
        static_cast<ExtraOcclusionPlaneRefData *>(pExtra)->SetOcclusionPlaneLinkedRefData(apData);
    } else {
        RemoveExtra(EXTRA_OCCLUSION_PLANE_REF_DATA);
    }
}

OcclusionPlaneLinkedRefData *ExtraDataList::GetOcclusionPlaneLinkedRefData() {
    BSExtraData *pExtraData = GetExtraData(114);
    if (pExtraData)
        return static_cast<ExtraOcclusionPlaneRefData *>(pExtraData)->pData;
    return 0;
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetLinkedPlaneRef(int aiEdge) {
    BSPointerHandle<TESObjectREFR> hRef;
    ExtraOcclusionPlaneRefData *pextra = static_cast<ExtraOcclusionPlaneRefData *>(GetExtraData(EXTRA_OCCLUSION_PLANE_REF_DATA));
    if (pextra) {
        OcclusionPlaneLinkedRefData *pdata = pextra->pData;
        if (pdata)
            hRef = pdata->hLinkedRefs[aiEdge];
    }
    return hRef;
}

PortalLinkedRefData *ExtraDataList::GetPortalLinkedRefData() {
    BSExtraData *pExtraData = GetExtraData(115);
    if (pExtraData)
        return static_cast<ExtraPortalRefData *>(pExtraData)->pData;
    return 0;
}

void ExtraDataList::SetRoomLinkedRefData(RoomRefData *apData) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10225);
    if (apData) {
        BSExtraData *pExtra = GetExtraData(EXTRA_ROOM_REF_DATA);
        if (pExtra) {
            static_cast<ExtraRoomRefData *>(pExtra)->Clear();
        } else {
            pExtra = new ExtraRoomRefData;
            AddExtra(pExtra);
        }
        static_cast<ExtraRoomRefData *>(pExtra)->SetRoomLinkedRefData(apData);
    } else {
        RemoveExtra(EXTRA_ROOM_REF_DATA);
    }
}

BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *ExtraDataList::GetRoomLinkedRoomRefList() {
    ExtraRoomRefData *pExtraData = static_cast<ExtraRoomRefData *>(GetExtraData(EXTRA_ROOM_REF_DATA));
    if (pExtraData && pExtraData->pData)
        return &pExtraData->pData->RoomList;
    return 0;
}

void ExtraDataList::SetRoomImageSpace(TESImageSpace *apImageSpace) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10254);
    if (apImageSpace) {
        BSExtraData *pExtra = GetExtraData(EXTRA_ROOM_REF_DATA);
        if (!pExtra) {
            pExtra = new ExtraRoomRefData;
            static_cast<ExtraRoomRefData *>(pExtra)->SetRoomLinkedRefData(new RoomRefData);
            AddExtra(pExtra);
        }
        static_cast<ExtraRoomRefData *>(pExtra)->pData->pImageSpace = apImageSpace;
    }
}

void ExtraDataList::SetRoomLightingTemplate(BGSLightingTemplate *apLightingTemplate) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10272);
    if (apLightingTemplate) {
        BSExtraData *pExtra = GetExtraData(EXTRA_ROOM_REF_DATA);
        if (!pExtra) {
            pExtra = new ExtraRoomRefData;
            static_cast<ExtraRoomRefData *>(pExtra)->SetRoomLinkedRefData(new RoomRefData);
            AddExtra(pExtra);
        }
        static_cast<ExtraRoomRefData *>(pExtra)->pData->pLightingTemplate = apLightingTemplate;
    }
}

BGSLightingTemplate *ExtraDataList::GetRoomLightingTemplate() const {
    ExtraRoomRefData *pExtraData = static_cast<ExtraRoomRefData *>(GetExtraData(EXTRA_ROOM_REF_DATA));
    if (pExtraData && pExtraData->pData)
        return pExtraData->pData->pLightingTemplate;
    return 0;
}

TESImageSpace *ExtraDataList::GetRoomImageSpace() const {
    ExtraRoomRefData *pExtraData = static_cast<ExtraRoomRefData *>(GetExtraData(EXTRA_ROOM_REF_DATA));
    if (pExtraData && pExtraData->pData)
        return pExtraData->pData->pImageSpace;
    return 0;
}

BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *ExtraDataList::GetRoomLinkedPortalRefList() {
    ExtraRoomRefData *pExtraData = static_cast<ExtraRoomRefData *>(GetExtraData(EXTRA_ROOM_REF_DATA));
    if (pExtraData && pExtraData->pData)
        return reinterpret_cast<BSSimpleList<BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > > *>(pExtraData->pData);
    return 0;
}

RoomRefData *ExtraDataList::GetRoomLinkedRefData() const {
    BSExtraData *pExtraData = GetExtraData(119);
    if (pExtraData)
        return static_cast<ExtraRoomRefData *>(pExtraData)->pData;
    return 0;
}

namespace {

bool IsRoomMaster(const ExtraRoomRefData *apExtra) {
    return !apExtra || apExtra->pData->cMaster != 0 || (!apExtra->pData->RoomList.GetNext() && apExtra->pData->RoomList.GetItem() == 0);
}

}  // namespace

bool ExtraDataList::GetRoomIsMaster() {
    ExtraRoomRefData *pExtraData = static_cast<ExtraRoomRefData *>(GetExtraData(EXTRA_ROOM_REF_DATA));
    return !pExtraData || pExtraData->pData->cMaster != 0 || (!pExtraData->pData->RoomList.GetNext() &&
        pExtraData->pData->RoomList.GetItem() == 0);
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetPortalLinkedRoomRef(int aiWhich) {
    ExtraPortalRefData *pextra = static_cast<ExtraPortalRefData *>(GetExtraData(EXTRA_PORTAL_REF_DATA));
    return BSPointerHandle<TESObjectREFR>(pextra && pextra->pData ? pextra->pData->hLinkedRefs[aiWhich] : BSUntypedPointerHandle<>::hNull);
}

namespace {

RoomRefData *GetOrCreateRoomRefData(ExtraDataList &arExtra) {
    BSExtraData *extra = arExtra.GetExtraData(EXTRA_ROOM_REF_DATA);
    if (!extra) {
        extra = new ExtraRoomRefData(new RoomRefData);
        arExtra.AddExtra(extra);
    }
    RoomRefData *pdata = static_cast<ExtraRoomRefData *>(extra)->pData;
    if (!pdata) {
        pdata = new RoomRefData;
        static_cast<ExtraRoomRefData *>(extra)->pData = pdata;
    }
    return pdata;
}

}  // namespace

void ExtraDataList::RemoveRoomLinkedPortalRef(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahRef) {
    AutoMemContext memContext(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);
    ExtraRoomRefData *pExtraData = static_cast<ExtraRoomRefData *>(GetExtraData(EXTRA_ROOM_REF_DATA));
    if (pExtraData && pExtraData->pData)
        pExtraData->pData->PortalList.Remove(ahRef, 0, 0);
}

void ExtraDataList::SetPortal(BSPortal *apPortal) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10531);
    if (apPortal) {
        BSExtraData *pExtra = GetExtraData(EXTRA_PORTAL);
        if (pExtra) {
            static_cast<ExtraPortal *>(pExtra)->spPortal = apPortal;
        } else {
            pExtra = new ExtraPortal;
            static_cast<ExtraPortal *>(pExtra)->spPortal = apPortal;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(EXTRA_PORTAL);
    }
}

void ExtraDataList::SetRoom(BSMultiBoundRoom *apRoom) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10563);
    if (apRoom) {
        BSExtraData *pExtra = GetExtraData(EXTRA_ROOM);
        if (pExtra) {
            static_cast<ExtraRoom *>(pExtra)->spRoom = apRoom;
        } else {
            pExtra = new ExtraRoom;
            static_cast<ExtraRoom *>(pExtra)->spRoom = apRoom;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(EXTRA_ROOM);
    }
}

CollisionData *ExtraDataList::GetCollisionData() const {
    BSExtraData *pExtraData = GetExtraData(110);
    if (pExtraData)
        return static_cast<ExtraCollisionData *>(pExtraData)->pCollisionData;
    return 0;
}

void ExtraDataList::SetActorPackageData(ActorPackageData *apData) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10619);
    BSExtraData *extra = GetExtraData(EXTRA_PACKAGE_DATA);
    if (extra) {
        static_cast<ExtraPackageData *>(extra)->pActorPackageData = apData;
    } else {
        extra = new ExtraPackageData(apData);
        AddExtra(extra);
    }
}

ActorPackageData *ExtraDataList::GetActorPackageData() {
    BSExtraData *pExtraData = GetExtraData(108);
    if (pExtraData)
        return static_cast<ExtraPackageData *>(pExtraData)->pActorPackageData;
    return 0;
}

void ExtraDataList::RemoveActorPackageData() {
    RemoveExtra(108);
}

void ExtraDataList::SetSceneExtra(BGSScene *apScene) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10746);
    if (apScene) {
        ExtraSceneData *pextra = static_cast<ExtraSceneData *>(GetExtraData(EXTRA_SCENE));
        if (pextra)
            pextra->pScene = apScene;
        else
            AddExtra(new ExtraSceneData(apScene));
    } else {
        RemoveExtra(EXTRA_SCENE);
    }
}

BGSScene *ExtraDataList::GetSceneExtra() const {
    BSExtraData *pExtraData = GetExtraData(146);
    if (pExtraData)
        return static_cast<ExtraSceneData *>(pExtraData)->pScene;
    return 0;
}

int ExtraDataList::GetLevCreaModifier() const {
    BSExtraData *pExtraData = GetExtraData(30);
    if (pExtraData)
        return static_cast<ExtraLevCreaModifier *>(pExtraData)->eModifier;
    return 4;
}

void ExtraDataList::SetLevCreaModifier(int aiVal) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10796);
    if (aiVal != 4) {
        BSExtraData *extra = GetExtraData(EXTRA_LEVCREA_MOD);
        if (extra) {
            static_cast<ExtraLevCreaModifier *>(extra)->eModifier = static_cast<LEV_CREA_MODIFIER>(aiVal);
        } else {
            extra = new ExtraLevCreaModifier;
            static_cast<ExtraLevCreaModifier *>(extra)->eModifier = static_cast<LEV_CREA_MODIFIER>(aiVal);
            AddExtra(extra);
        }
    } else {
        RemoveExtra(EXTRA_LEVCREA_MOD);
    }
}

void ExtraDataList::SetNoRumors(bool abVal) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10820);
    ExtraHasNoRumors *pextra = static_cast<ExtraHasNoRumors *>(GetExtraData(EXTRA_NO_RUMORS));
    if (pextra)
        pextra->bNoRumors = abVal;
    else
        AddExtra(new ExtraHasNoRumors(abVal));
}

void ExtraDataList::ClearRumorsExtra() {
    RemoveExtra(77);
}

bool ExtraDataList::HasLevCreaCalced() const {
    unsigned char leveledCreatureType = 45;
    return const_cast<ExtraDataList *>(this)->HasExtra(leveledCreatureType);
}

TESActorBase *ExtraDataList::GetLevCreaOriginalBase() const {
    BSExtraData *pExtraData = GetExtraData(45);
    if (pExtraData)
        return static_cast<ExtraLeveledCreature *>(pExtraData)->pOriginalBase;
    return 0;
}

TESActorBase *ExtraDataList::GetLevCreaTemplate(unsigned int auiTemplateUseFlag) const {
    ExtraLeveledCreature *pExtraData = static_cast<ExtraLeveledCreature *>(GetExtraData(EXTRA_LEVELEDCREATURE));
    if (pExtraData)
        return pExtraData->pTemplateA[auiTemplateUseFlag];
    return 0;
}

void ExtraDataList::SetLeveledCreature(TESActorBase *apOriginalBase, TESActorBase **appTemplateA) {
    AutoMemContext memContext(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);
    if (apOriginalBase && appTemplateA) {
        ExtraLeveledCreature *pExtraData = static_cast<ExtraLeveledCreature *>(GetExtraData(EXTRA_LEVELEDCREATURE));
        if (!pExtraData) {
            pExtraData = new ExtraLeveledCreature;
            AddExtra(pExtraData);
        }
        pExtraData->pOriginalBase = apOriginalBase;
        memcpy_s(pExtraData->pTemplateA, 104, appTemplateA, 104);
    } else {
        RemoveExtra(EXTRA_LEVELEDCREATURE);
    }
}

unsigned int ExtraDataList::GetDetachTime() {
    BSExtraData *pExtraData = GetExtraData(10);
    if (pExtraData)
        return static_cast<ExtraDetachTime *>(pExtraData)->iTime;
    return 0;
}

void ExtraDataList::SetDetachTime(unsigned int aiTime) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10906);
    if (aiTime) {
        ExtraDetachTime *pextra = static_cast<ExtraDetachTime *>(GetExtraData(EXTRA_CELLDETACHTIME));
        if (pextra) {
            pextra->iTime = aiTime;
        } else {
            ExtraDetachTime *node = new ExtraDetachTime;
            node->iTime = aiTime;
            AddExtra(node);
        }
    } else {
        RemoveExtra(EXTRA_CELLDETACHTIME);
    }
}

SeenData *ExtraDataList::GetSeenData() const {
    BSExtraData *pExtraData = GetExtraData(5);
    if (pExtraData)
        return static_cast<ExtraSeenData *>(pExtraData)->pSeenData;
    return 0;
}

void ExtraDataList::SetSeenData(SeenData *apData) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10939);
    if (apData) {
        BSExtraData *pExtra = GetExtraData(EXTRA_SEENDATA);
        if (pExtra) {
            delete static_cast<ExtraSeenData *>(pExtra)->pSeenData;
            static_cast<ExtraSeenData *>(pExtra)->pSeenData = apData;
        } else {
            pExtra = new ExtraSeenData;
            static_cast<ExtraSeenData *>(pExtra)->pSeenData = apData;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(EXTRA_SEENDATA);
    }
}

float ExtraDataList::GetNorthRotation() {
    BSExtraData *pExtraData = GetExtraData(66);
    if (pExtraData)
        return static_cast<ExtraNorthRotation *>(pExtraData)->fNorthRot;
    return 0.0f;
}

void ExtraDataList::SetNorthRotation(float afVal) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 10973);
    if (afVal != 0.0f) {
        BSExtraData *pExtra = GetExtraData(EXTRA_NORTHROTATION);
        if (pExtra) {
            static_cast<ExtraNorthRotation *>(pExtra)->fNorthRot = afVal;
        } else {
            pExtra = new ExtraNorthRotation;
            static_cast<ExtraNorthRotation *>(pExtra)->fNorthRot = afVal;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(EXTRA_NORTHROTATION);
    }
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetSpawnContainer() const {
    BSPointerHandle<TESObjectREFR> hRef(BSUntypedPointerHandle<>::hNull);
    ExtraSpawnContainer *pextra = static_cast<ExtraSpawnContainer *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_SPAWNCONT));
    if (pextra)
        hRef = pextra->hContainer;
    return hRef;
}

void ExtraDataList::SetSpawnContainer(BSPointerHandle<TESObjectREFR> ahCont) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11011);
    unsigned char recordType = EXTRA_SPAWNCONT;
    if (ahCont != BSUntypedPointerHandle<>::hNull) {
        ExtraSpawnContainer *pextra = static_cast<ExtraSpawnContainer *>(GetExtraData(recordType));
        if (pextra) {
            pextra->hContainer = ahCont;
        } else {
            ExtraSpawnContainer *extra = new ExtraSpawnContainer;
            extra->hContainer = ahCont;
            AddExtra(extra);
        }
    } else {
        RemoveExtra(recordType);
    }
}

void ExtraDataList::SetAcousticParent(BSPointerHandle<TESObjectREFR> aParentSpace) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11048);
    if (aParentSpace != BSUntypedPointerHandle<>::hNull) {
        BSExtraData *pExtra = GetExtraData(EXTRA_ACOUSTIC_PARENT);
        if (!pExtra) {
            pExtra = new ExtraAcousticParent;
            AddExtra(pExtra);
        }
        static_cast<ExtraAcousticParent *>(pExtra)->ParentSpace = aParentSpace;
    } else {
        RemoveExtra(EXTRA_ACOUSTIC_PARENT);
    }
}

BGSEncounterZone *ExtraDataList::GetEncounterZone() const {
    BSExtraData *pExtraData = GetExtraData(112);
    if (pExtraData)
        return static_cast<ExtraEncounterZone *>(pExtraData)->pZone;
    return 0;
}

BGSLocation *ExtraDataList::GetLocation() const {
    BSExtraData *pExtraData = GetExtraData(137);
    if (pExtraData)
        return static_cast<ExtraLocation *>(pExtraData)->pLocation;
    return 0;
}

void ExtraDataList::SetLocation(BGSLocation *apLoc) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11114);
    if (apLoc) {
        ExtraLocation *pextra = static_cast<ExtraLocation *>(GetExtraData(EXTRA_LOCATION));
        if (pextra)
            pextra->pLocation = apLoc;
        else
            AddExtra(new ExtraLocation(apLoc));
    } else {
        RemoveExtra(EXTRA_LOCATION);
    }
}

BGSLocation *ExtraDataList::GetEditorLocation() const {
    BSExtraData *pExtraData = GetExtraData(14);
    if (pExtraData)
        return static_cast<ExtraStartingPosition *>(pExtraData)->pLocation;
    return 0;
}

void ExtraDataList::SetEditorLocation(BGSLocation *apLoc) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11141);
    ExtraStartingPosition *pextra = static_cast<ExtraStartingPosition *>(GetExtraData(EXTRA_STARTINGPOSITION));
    if (pextra) {
        pextra->pLocation = apLoc;
    } else if (apLoc)
        AddExtra(new ExtraStartingPosition(apLoc));
}

TESForm *ExtraDataList::GetEmittanceSource() const {
    BSExtraData *pExtraData = GetExtraData(99);
    if (pExtraData)
        return static_cast<ExtraEmittanceSource *>(pExtraData)->pSource;
    return 0;
}

void ExtraDataList::SetEmittanceSource(TESForm *apSource) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11168);
    if (apSource) {
        ExtraEmittanceSource *pextra = static_cast<ExtraEmittanceSource *>(GetExtraData(EXTRA_EMITTANCE_SOURCE));
        if (pextra) {
            pextra->pSource = apSource;
        } else {
            ExtraEmittanceSource *created = new ExtraEmittanceSource;
            created->pSource = apSource;
            AddExtra(created);
        }
    } else {
        RemoveExtra(EXTRA_EMITTANCE_SOURCE);
    }
}

TESObjectREFR *ExtraDataList::GetMultiBoundRef() const {
    BSExtraData *pExtraData = GetExtraData(96);
    if (pExtraData)
        return static_cast<ExtraMultiBoundRef *>(pExtraData)->pBoundRef;
    return 0;
}

void ExtraDataList::SetMultiBoundRef(TESObjectREFR *apRef) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11200);
    if (apRef) {
        BSExtraData *extra = GetExtraData(EXTRA_MULTIBOUND_REF);
        if (extra) {
            static_cast<ExtraMultiBoundRef *>(extra)->pBoundRef = apRef;
        } else {
            extra = new ExtraMultiBoundRef;
            static_cast<ExtraMultiBoundRef *>(extra)->pBoundRef = apRef;
            AddExtra(extra);
        }
    } else {
        RemoveExtra(EXTRA_MULTIBOUND_REF);
    }
}

MultiBoundMarkerData *ExtraDataList::GetMultiBoundData() const {
    BSExtraData *pExtraData = GetExtraData(95);
    if (pExtraData)
        return static_cast<ExtraMultiBoundData *>(pExtraData)->pBound;
    return 0;
}

void ExtraDataList::SetMultiBound(BSMultiBound *apBound) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11267);
    if (apBound) {
        BSExtraData *pExtra = GetExtraData(EXTRA_MULTIBOUND);
        if (pExtra) {
            static_cast<ExtraMultiBound *>(pExtra)->spBound = apBound;
        } else {
            pExtra = new ExtraMultiBound;
            static_cast<ExtraMultiBound *>(pExtra)->spBound = apBound;
            AddExtra(pExtra);
        }
    } else {
        RemoveExtra(EXTRA_MULTIBOUND);
    }
}

BSOcclusionShape *ExtraDataList::GetOcclusionShape() {
    BSExtraData *pExtraData = GetExtraData(109);
    if (pExtraData)
        return static_cast<ExtraOcclusionShape *>(pExtraData)->spShape;
    return 0;
}

void ExtraDataList::SetOcclusionShape(BSOcclusionShape *apPlane) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11302);
    if (apPlane) {
        ExtraOcclusionShape *pextra = static_cast<ExtraOcclusionShape *>(GetExtraData(EXTRA_OCCLUSION_SHAPE));
        if (pextra) {
            pextra->spShape = apPlane;
        } else {
            ExtraOcclusionShape *pNew = new ExtraOcclusionShape;
            pNew->spShape = apPlane;
            AddExtra(pNew);
        }
    } else {
        RemoveExtra(EXTRA_OCCLUSION_SHAPE);
    }
}

float ExtraDataList::GetRadius() const {
    BSExtraData *pExtraData = GetExtraData(89);
    if (pExtraData)
        return static_cast<ExtraRadius *>(pExtraData)->fRadius;
    return 0.0f;
}

unsigned int ExtraDataList::GetModRank() const {
    BSExtraData *pExtraData = GetExtraData(201);
    if (pExtraData)
        return static_cast<ExtraModRank *>(pExtraData)->uiRank;
    return 0xFFFFFFFF;
}

void ExtraDataList::SetModRank(unsigned int auiRank) {
    if (auiRank == 0xFFFFFFFF) {
        RemoveExtra(EXTRA_MODRANK);
        return;
    }
    BSExtraData *extra = GetExtraData(EXTRA_MODRANK);
    if (!extra) {
        extra = new ExtraModRank;
        AddExtra(extra);
    }
    static_cast<ExtraModRank *>(extra)->uiRank = auiRank;
}

ExtraTextDisplayData *ExtraDataList::GetTextData() const {
    return static_cast<ExtraTextDisplayData *>(GetExtraData(153));
}

ExtraTextDisplayData *ExtraDataList::UnlinkTextData() {
    return static_cast<ExtraTextDisplayData *>(UnlinkExtra(153));
}

void ExtraDataList::SetActivateText(BGSMessage *apText) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11462);
    if (apText) {
        BSExtraData *extra = GetExtraData(EXTRA_ACTIVATE_TEXT);
        if (!extra) {
            extra = new ExtraActivateText;
            AddExtra(extra);
        }
        static_cast<ExtraActivateText *>(extra)->pActivateText = apText;
    } else {
        RemoveExtra(EXTRA_ACTIVATE_TEXT);
    }
}

ExtraFollower *ExtraDataList::GetFollowerExtra() {
    return static_cast<ExtraFollower *>(GetExtraData(29));
}

void ExtraDataList::RemoveFollowerExtra() {
    RemoveExtra(29);
}

int ExtraDataList::AddFriendHit() {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11583);
    BSExtraData *extra = GetExtraData(EXTRA_FRIEND_HITS);
    if (!extra) {
        extra = new ExtraFriendHits;
        AddExtra(extra);
    }
    static_cast<ExtraFriendHits *>(extra)->AddHit();
    return static_cast<ExtraFriendHits *>(extra)->GetHitCount();
}

int ExtraDataList::GetFriendHitCount() {
    BSExtraData *pExtraData = GetExtraData(68);
    if (pExtraData)
        return static_cast<ExtraFriendHits *>(pExtraData)->GetHitCount();
    return 0;
}

void ExtraDataList::RemoveFriendHitsExtra() {
    RemoveExtra(68);
}

ExtraRefractionProperty *ExtraDataList::GetRefractionPropertyExtra() {
    return static_cast<ExtraRefractionProperty *>(GetExtraData(71));
}

void ExtraDataList::SetLastFinishedSequence(const char *apSequenceName) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 11686);
    if (apSequenceName) {
        ExtraLastFinishedSequence *plast = static_cast<ExtraLastFinishedSequence *>(GetExtraData(EXTRA_LASTFINISHEDSEQUENCE));
        if (!plast)
            AddExtra(new ExtraLastFinishedSequence(apSequenceName));
        else
            plast->ReplaceSequenceName(apSequenceName);
    } else {
        RemoveExtra(EXTRA_LASTFINISHEDSEQUENCE);
    }
}

const char *ExtraDataList::GetLastFinishedSequence() const {
    BSExtraData *pExtraData = GetExtraData(64);
    if (pExtraData)
        return static_cast<ExtraLastFinishedSequence *>(pExtraData)->LastSequenceName.QString();
    return 0;
}

void ExtraDataList::RemoveLastFinishedSequence() {
    RemoveExtra(64);
}

BGSLoadGameSubBuffer *ExtraDataList::GetSavedAnimation() const {
    BSExtraData *pExtraData = GetExtraData(65);
    if (pExtraData)
        return &static_cast<ExtraSavedAnimation *>(pExtraData)->AnimationBuffer;
    return 0;
}

bool ExtraDataList::RestoreSavedAnimation(TESObjectREFR *apRef) {
    AutoMemContext memContext(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);
    ExtraSavedAnimation *pExtraData = static_cast<ExtraSavedAnimation *>(GetExtraData(EXTRA_SAVED_ANIMATION));
    bool bResult = pExtraData != 0;
    if (bResult) {
        pExtraData->AnimationBuffer.LoadAnimation(apRef);
        RemoveExtra(EXTRA_SAVED_ANIMATION);
    }
    return bResult;
}

void ExtraDataList::RemoveSavedAnimation() {
    RemoveExtra(65);
}

const BGSLoadGameSubBuffer &ExtraDataList::GetSavedHavokData() const {
    BSExtraData *pExtraData = GetExtraData(60);
    if (pExtraData)
        return static_cast<ExtraSavedHavokData *>(pExtraData)->HavokBuffer;
    return EmptySubBuffer;
}

bool ExtraDataList::RestoreSavedHavokData(TESObjectREFR *apRef) {
    AutoMemContext memContext(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);
    ExtraSavedHavokData *pExtraData = static_cast<ExtraSavedHavokData *>(GetExtraData(EXTRA_SAVED_HAVOK_DATA));
    bool bResult = pExtraData != 0;
    if (bResult) {
        pExtraData->HavokBuffer.LoadHavokData(apRef);
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(ExtraRWLock);
        if (pExtraData)
            delete ExtraData.UnlinkExtra(pExtraData->GetExtraType());
    }
    return bResult;
}

void ExtraDataList::RemoveSavedHavokData() {
    RemoveExtra(60);
}

void ExtraDataList::RevertUnsavedExtra(BGSLoadFormBuffer *apLoadGameBuffer) {
    RemoveExtra(EXTRA_SAVED_ANIMATION);
    RemoveExtra(EXTRA_SAVED_HAVOK_DATA);
    RemoveExtra(EXTRA_LASTFINISHEDSEQUENCE);
    if (apLoadGameBuffer->GetOldChangeFlags().CheckFlags(0x80000000))
        RemoveExtra(EXTRA_USEDMARKERS);
}

char ExtraDataList::GetQuickkeyIndex() const {
    ExtraFavorite *pExtraData = static_cast<ExtraFavorite *>(GetExtraData(EXTRA_FAVORITE));
    if (pExtraData)
        return pExtraData->cQuickkeyIndex;
    return -2;
}

bool ExtraDataList::IsFavorite() const {
    unsigned char v = 254;
    ExtraFavorite *pfavData = static_cast<ExtraFavorite *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_FAVORITE));
    if (pfavData)
        v = pfavData->cQuickkeyIndex;
    return v != 254;
}

void ExtraDataList::ClearFavorite() {
    RemoveExtra(73);
}

bool ExtraDataList::GetFromAlias() const {
    unsigned char fromAliasType = 149;
    return const_cast<ExtraDataList *>(this)->HasExtra(fromAliasType);
}

void ExtraDataList::SetFromAlias(TESQuest *apQuest, unsigned int auiAliasID) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (apQuest) {
        BSExtraData *extra = GetExtraData(EXTRA_FROMALIAS);
        if (!extra) {
            extra = new ExtraFromAlias;
            AddExtra(extra);
        }
        static_cast<ExtraFromAlias *>(extra)->pQuest = apQuest;
        static_cast<ExtraFromAlias *>(extra)->uiAliasID = auiAliasID;
    } else {
        RemoveExtra(EXTRA_FROMALIAS);
    }
}

ExtraCanTalkToPlayer *ExtraDataList::GetTalkToPlayer() const {
    return static_cast<ExtraCanTalkToPlayer *>(GetExtraData(84));
}

void ExtraDataList::RemoveTalkToPlayer() {
    RemoveExtra(84);
}

TESModel *ExtraDataList::GetModelSwap() const {
    BSExtraData *pExtraData = GetExtraData(88);
    if (pExtraData)
        return static_cast<ExtraModelSwap *>(pExtraData)->pModelSwap;
    return 0;
}

void ExtraDataList::RemoveModelSwap() {
    RemoveExtra(88);
}

ExtraNavMeshPortal *ExtraDataList::GetNavMeshPortal() {
    return static_cast<ExtraNavMeshPortal *>(GetExtraData(87));
}

void ExtraDataList::SetNavMeshPortal(ExtraNavMeshPortal *apPortal) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 14466);
    if (!GetExtraData(EXTRA_NAVMESH_PORTAL)) {
        ExtraNavMeshPortal *pextra = new ExtraNavMeshPortal(apPortal->Portal);
        AddExtra(pextra);
    }
}

void ExtraDataList::RemoveNavMeshPortal() {
    RemoveExtra(87);
}

void ExtraDataList::AddFactionChangesExtra(const ExtraFactionChanges &arCopyFrom) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 14502);
    ExtraFactionChanges *pextra = static_cast<ExtraFactionChanges *>(GetExtraData(EXTRA_FACTION_CHANGES));
    if (!pextra) {
        AddExtra(new ExtraFactionChanges(arCopyFrom));
    } else {
        pextra->AddFactionChanges(arCopyFrom.QFactionChanges());
        pextra->SetCrimeFaction(arCopyFrom.QCrimeFaction());
    }
}

ExtraFactionChanges *ExtraDataList::GetFactionChangesExtra() const {
    return static_cast<ExtraFactionChanges *>(GetExtraData(91));
}

void ExtraDataList::RemoveFactionChangesExtra() {
    RemoveExtra(91);
}

void ExtraDataList::AddCrimeFaction(TESFaction *apFaction) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 14531);
    BSExtraData *pExtra = GetExtraData(EXTRA_FACTION_CHANGES);
    if (!pExtra) {
        pExtra = new ExtraFactionChanges;
        AddExtra(pExtra);
    }
    if (!apFaction)
        static_cast<ExtraFactionChanges *>(pExtra)->ClearCrimeFaction();
    static_cast<ExtraFactionChanges *>(pExtra)->SetCrimeFaction(apFaction);
}

ExtraDismemberedLimbs *ExtraDataList::GetDismembermentExtra() {
    return static_cast<ExtraDismemberedLimbs *>(GetExtraData(92));
}

void ExtraDataList::RemoveDismembermentExtra() {
    RemoveExtra(92);
}

ExtraActorCause *ExtraDataList::GetActorCauseExtra() const {
    return static_cast<ExtraActorCause *>(GetExtraData(93));
}

TESCombatStyle *ExtraDataList::GetCombatStyle() const {
    BSExtraData *pExtraData = GetExtraData(101);
    if (pExtraData)
        return static_cast<ExtraCombatStyle *>(pExtraData)->pCombatStyle;
    return 0;
}

EnchantmentItem *ExtraDataList::GetEnchantment() const {
    BSExtraData *pExtraData = GetExtraData(155);
    if (pExtraData)
        return static_cast<ExtraEnchantment *>(pExtraData)->pEnchantment;
    return 0;
}

unsigned short ExtraDataList::GetBaseCharge() const {
    ExtraEnchantment *pExtraData = static_cast<ExtraEnchantment *>(GetExtraData(EXTRA_ENCHANTMENT));
    if (pExtraData)
        return pExtraData->usCharge;
    return 0;
}

bool ExtraDataList::GetRemoveEnchantmentOnUnequip() const {
    BSExtraData *pExtraData = GetExtraData(155);
    if (pExtraData)
        return static_cast<ExtraEnchantment *>(pExtraData)->bRemoveOnUnequip;
    return false;
}

void ExtraDataList::SetEnchantmentData(EnchantmentItem *apEnchantment, unsigned short ausCharge, bool abRemoveOnUnequip) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    if (!apEnchantment) {
        RemoveExtra(EXTRA_ENCHANTMENT);
    } else {
        BSExtraData *extra = GetExtraData(EXTRA_ENCHANTMENT);
        if (extra) {
            static_cast<ExtraEnchantment *>(extra)->pEnchantment = apEnchantment;
            static_cast<ExtraEnchantment *>(extra)->usCharge = ausCharge;
            static_cast<ExtraEnchantment *>(extra)->bRemoveOnUnequip = abRemoveOnUnequip;
        } else {
            extra = new ExtraEnchantment(apEnchantment, ausCharge, abRemoveOnUnequip);
            AddExtra(extra);
        }
    }
}

unsigned int ExtraDataList::GetAmmoCount() const {
    ExtraAmmo *pExtraData = static_cast<ExtraAmmo *>(GetExtraData(EXTRA_AMMO));
    if (pExtraData)
        return pExtraData->uiCount;
    return 0;
}

void ExtraDataList::SetAmmoCount(unsigned int auiCount) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 14681);
    if (auiCount) {
        ExtraAmmo *pextra = static_cast<ExtraAmmo *>(GetExtraData(EXTRA_AMMO));
        if (pextra)
            pextra->uiCount = auiCount;
        else
            AddExtra(new ExtraAmmo(auiCount));
    } else {
        RemoveExtra(EXTRA_AMMO);
    }
}

TESTopic *ExtraDataList::GetExtraSayToTopic() {
    BSExtraData *pExtraData = GetExtraData(113);
    if (pExtraData)
        return static_cast<ExtraSayToTopicInfo *>(pExtraData)->pTopic;
    return 0;
}

DialogueItem *ExtraDataList::GetExtraSayToTopicDialogueItem() {
    BSExtraData *pExtraData = GetExtraData(113);
    if (pExtraData)
        return static_cast<ExtraSayToTopicInfo *>(pExtraData)->pItem;
    return 0;
}

void ExtraDataList::RemoveSayToInfoExtra() {
    RemoveExtra(113);
}

ExtraSayToTopicInfo *ExtraDataList::GetSayToExtra() const {
    return static_cast<ExtraSayToTopicInfo *>(GetExtraData(113));
}

void ExtraDataList::RemoveExtraSayToInfoExtra() {
    RemoveExtra(113);
}

void ExtraDataList::SetExtraSayToTopicSoundID(unsigned int aSoundID) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 14767);
    ExtraSayToTopicInfo *pextra = static_cast<ExtraSayToTopicInfo *>(GetExtraData(EXTRA_SAY_TO_TOPIC_INFO));
    if (!pextra) {
        ExtraSayToTopicInfo *added = new ExtraSayToTopicInfo;
        AddExtra(added);
        added->SetSoundID(aSoundID);
    } else {
        pextra->SetSoundID(aSoundID);
    }
}

void ExtraDataList::SetExtraSayToTopicOnExtra(TESTopic *apTopic) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 14780);
    if (!apTopic) {
        RemoveExtra(EXTRA_SAY_TO_TOPIC_INFO);
    } else {
        BSExtraData *extra = GetExtraData(EXTRA_SAY_TO_TOPIC_INFO);
        if (!extra) {
            extra = new ExtraSayToTopicInfo;
            AddExtra(extra);
        }
        static_cast<ExtraSayToTopicInfo *>(extra)->SetTopic(apTopic);
    }
}

TESTopicInfo *ExtraDataList::GetExtraSayToTopicInfo() {
    BSExtraData *pExtraData = GetExtraData(113);
    if (pExtraData && static_cast<ExtraSayToTopicInfo *>(pExtraData)->pItem)
        return static_cast<ExtraSayToTopicInfo *>(pExtraData)->pItem->GetInfo();
    return 0;
}

ExtraSayTopicInfoOnceADay *ExtraDataList::GetExtraSayTopicInfoOnceADayExtra() {
    return static_cast<ExtraSayTopicInfoOnceADay *>(GetExtraData(111));
}

void ExtraDataList::RemoveExtraSayTopicInfoOnceADayExtra() {
    RemoveExtra(111);
}

void ExtraDataList::SetIgnoredBySandbox(bool abVal) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 14888);
    if (abVal) {
        if (!GetExtraData(EXTRA_IGNORED_BY_SANDBOX))
            AddExtra(new ExtraIgnoredBySandbox);
    } else {
        RemoveExtra(EXTRA_IGNORED_BY_SANDBOX);
    }
}

bool ExtraDataList::GetIgnoredBySandbox() const {
    unsigned char ignoredBySandboxType = 124;
    return const_cast<ExtraDataList *>(this)->HasExtra(ignoredBySandboxType);
}

ExtraFollowerSwimBreadcrumbs *ExtraDataList::GetOrCreateExtraFollowerSwimBreadcrumbs() {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 14968);
    BSExtraData *pExtraData = GetExtraData(EXTRA_FOLLOWER_SWIM_BREADCRUMBS);
    if (!pExtraData) {
        ExtraFollowerSwimBreadcrumbs *pextra = new ExtraFollowerSwimBreadcrumbs;
        AddExtra(pextra);
        pExtraData = pextra;
    }
    return static_cast<ExtraFollowerSwimBreadcrumbs *>(pExtraData);
}

ExtraFollowerSwimBreadcrumbs *ExtraDataList::GetExtraFollowerSwimBreadcrumbs() {
    return static_cast<ExtraFollowerSwimBreadcrumbs *>(GetExtraData(135));
}

void ExtraDataList::RemoveFollowerSwimBreadcrumbs() {
    if (GetExtraData(135))
        RemoveExtra(29);
}

ExtraAliasInstanceArray *ExtraDataList::GetExtraAliasInstanceArray() const {
    return static_cast<ExtraAliasInstanceArray *>(GetExtraData(136));
}

void ExtraDataList::RemoveExtraAliasInstanceArray() {
    RemoveExtra(136);
}

unsigned int ExtraDataList::GetAliasID(TESQuest *apQuest) const {
    BSExtraData *pExtraData = GetExtraData(136);
    if (pExtraData)
        return static_cast<ExtraAliasInstanceArray *>(pExtraData)->GetAliasID(apQuest);
    return 0xFFFFFFFF;
}

bool ExtraDataList::IsInAlias(const BGSRefAlias *apAlias) const {
    bool bretval = false;
    ExtraAliasInstanceArray *pextra = static_cast<ExtraAliasInstanceArray *>(GetExtraData(EXTRA_ALIAS_INSTANCE_ARRAY));
    if (pextra) {
        bretval = IsInArray(pextra->QAliasArray(), apAlias, [](const BGSRefAliasInstanceData &arData, const BGSRefAlias *apAlias) -> bool {
            return arData.pAlias == apAlias;
        });
    }
    return bretval;
}

namespace {

VoiceTypeFinder::VoiceTypeFinder() : pForced(0) {}

BSContainer::ForEachResult VoiceTypeFinder::operator()(const BGSRefAlias &arRefAlias) {
    BGSVoiceType *pForcedVoiceType = arRefAlias.GetForcedVoiceType();
    pForced = pForcedVoiceType;
    return static_cast<BSContainer::ForEachResult>(!pForcedVoiceType);
}

BGSVoiceType *VoiceTypeFinder::QForcedVoice() const {
    return pForced;
}

}  // namespace

TESPackage *ExtraDataList::GetCurrentAliasPackage(Actor *apActor) {
    BSExtraData *pExtraData = GetExtraData(136);
    if (pExtraData)
        return static_cast<ExtraAliasInstanceArray *>(pExtraData)->FindCurrentPackage(apActor);
    return 0;
}

void ExtraDataList::PrinttoDebugTextAliasInstancePackageLists(IDebugText *apDebugText) {
    BSExtraData *pExtraData = GetExtraData(136);
    if (pExtraData)
        static_cast<ExtraAliasInstanceArray *>(pExtraData)->PrinttoDebugtxtPackageList(apDebugText);
}

bool ExtraDataList::IsEssentialFromAlias() const {
    BSExtraData *pExtraData = GetExtraData(136);
    if (pExtraData)
        return static_cast<ExtraAliasInstanceArray *>(pExtraData)->IsEssential();
    return false;
}

bool ExtraDataList::IsProtectedFromAlias() const {
    BSExtraData *pExtraData = GetExtraData(136);
    if (pExtraData)
        return static_cast<ExtraAliasInstanceArray *>(pExtraData)->IsProtected();
    return false;
}

bool ExtraDataList::IsPromotedRefOwner(TESForm *apOwner) const {
    BSExtraData *pExtraData = GetExtraData(140);
    return pExtraData && static_cast<ExtraPromotedRef *>(pExtraData)->IsOwner(apOwner);
}

float ExtraDataList::GetLightFOV() const {
    ExtraLightData *pExtraData = static_cast<ExtraLightData *>(GetExtraData(EXTRA_LIGHT_DATA));
    if (pExtraData)
        return pExtraData->Data.fFOV;
    return 0.0f;
}

float ExtraDataList::GetLightFade() const {
    ExtraLightData *pExtraData = static_cast<ExtraLightData *>(GetExtraData(EXTRA_LIGHT_DATA));
    if (pExtraData)
        return pExtraData->Data.fFade;
    return 0.0f;
}

float ExtraDataList::GetLightEndDistanceCap() const {
    ExtraLightData *pExtraData = static_cast<ExtraLightData *>(GetExtraData(EXTRA_LIGHT_DATA));
    if (pExtraData)
        return pExtraData->Data.fEndDistanceCap;
    return 0.0f;
}

float ExtraDataList::GetLightShadowDepthBias() const {
    ExtraLightData *pExtraData = static_cast<ExtraLightData *>(GetExtraData(EXTRA_LIGHT_DATA));
    if (pExtraData)
        return pExtraData->Data.fShadowDepthBias;
    return 1.0f;
}

float ExtraDataList::GetLightSpotNearClip() const {
    BSExtraData *pExtraData = GetExtraData(145);
    if (pExtraData)
        return static_cast<ExtraActivateRefChildren *>(pExtraData)->fActivateChildrenTimer;
    return 0.0f;
}

float ExtraDataList::GetLightVolumetricIntensity() const {
    ExtraLightData *pExtraData = static_cast<ExtraLightData *>(GetExtraData(EXTRA_LIGHT_DATA));
    if (pExtraData)
        return pExtraData->Data.fVolumetricLightIntensity;
    return 0.0f;
}

void ExtraDataList::AddBadPositionExtra() {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 15715);
    if (!GetExtraData(EXTRA_BAD_POSITION)) {
        ExtraBadPosition *pextra = new ExtraBadPosition;
        AddExtra(pextra);
    }
}

void ExtraDataList::RemoveBadPositionExtra() {
    RemoveExtra(147);
}

bool ExtraDataList::HasBadPosition() {
    unsigned char badPositionType = 147;
    return HasExtra(badPositionType);
}

void ExtraDataList::SetHeadTrackingWeight(float afWeight) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 15739);
    if (afWeight == 1.0f) {
        RemoveExtra(EXTRA_HEADTRACKING_WEIGHT);
    } else {
        BSExtraData *pExtra = GetExtraData(EXTRA_HEADTRACKING_WEIGHT);
        if (!pExtra) {
            pExtra = new ExtraHeadTrackingWeight;
            AddExtra(pExtra);
        }
        static_cast<ExtraHeadTrackingWeight *>(pExtra)->fWeight = afWeight;
    }
}

float ExtraDataList::GetHeadTrackingWeight() const {
    BSExtraData *pExtraData = GetExtraData(148);
    if (pExtraData)
        return static_cast<ExtraHeadTrackingWeight *>(pExtraData)->fWeight;
    return 1.0f;
}

void ExtraDataList::SetFavorCost(float afCost) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 15769);
    if (afCost != 0.0f) {
        BSExtraData *extra = GetExtraData(EXTRA_FAVOR_COST);
        if (!extra) {
            extra = new ExtraFavorCost;
            AddExtra(extra);
        }
        static_cast<ExtraFavorCost *>(extra)->fCost = afCost;
    } else {
        RemoveExtra(EXTRA_FAVOR_COST);
    }
}

float ExtraDataList::GetFavorCost() const {
    BSExtraData *pExtraData = GetExtraData(151);
    if (pExtraData)
        return static_cast<ExtraFavorCost *>(pExtraData)->fCost;
    return 0.0f;
}

SettingT<GameSettingCollection> iMaxAttachedArrows("iMaxAttachedArrows", 3);

void ExtraDataList::AddAttachedArrow3D(NiPointer<NiAVObject> &arsp3D, BGSProjectile *apSource) {
    AutoMemContext memContext(MC_GAME_EXTRADATA, true, __FILE__, __LINE__);
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(ExtraRWLock);
    BSExtraData *pExtraData = GetExtraData(152);
    ExtraAttachedArrows3D *pExtraAttachedArrows3D = static_cast<ExtraAttachedArrows3D *>(pExtraData);
    if (!pExtraData) {
        ExtraAttachedArrows3D *pExtraAttachedArrows3D2 = new ExtraAttachedArrows3D(iMaxAttachedArrows.Int());
        ExtraData.AddExtra(pExtraAttachedArrows3D2);
        pExtraAttachedArrows3D = pExtraAttachedArrows3D2;
    }
    pExtraAttachedArrows3D->Add(arsp3D, apSource);
}

void ExtraDataList::RemoveAttachedArrow3D() {
    RemoveExtra(152);
}

void ExtraDataList::SetAlphaCutoff(unsigned char aucCutoff, unsigned char aucOriginalCutoff) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSExtraData *extra = GetExtraData(EXTRA_ALPHA_CUTOFF);
    if (!extra) {
        extra = new ExtraAlphaCutoff;
        AddExtra(extra);
    }
    static_cast<ExtraAlphaCutoff *>(extra)->ucCutoff = aucCutoff;
    static_cast<ExtraAlphaCutoff *>(extra)->ucOriginalCutoff = aucOriginalCutoff;
}

unsigned char ExtraDataList::GetAlphaCutoffOriginal() const {
    BSExtraData *pExtraData = GetExtraData(154);
    if (pExtraData)
        return static_cast<ExtraAlphaCutoff *>(pExtraData)->ucOriginalCutoff;
    return 0;
}

unsigned char ExtraDataList::GetAlphaCutoff() const {
    BSExtraData *pExtraData = GetExtraData(154);
    if (pExtraData)
        return static_cast<ExtraAlphaCutoff *>(pExtraData)->ucCutoff;
    return 0;
}

void ExtraDataList::SetHorse(BSPointerHandle<TESObjectREFR> ahRef) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 15851);
    if (ahRef == BSUntypedPointerHandle<>::hNull) {
        RemoveExtra(EXTRA_HORSE);
    } else {
        ExtraHorse *pextra = static_cast<ExtraHorse *>(GetExtraData(EXTRA_HORSE));
        if (!pextra) {
            ExtraHorse *pNew = new ExtraHorse(ahRef);
            AddExtra(pNew);
        } else {
            pextra->hHorseRef = ahRef;
        }
    }
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetHorse() const {
    ExtraHorse *pextra = static_cast<ExtraHorse *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_HORSE));
    return BSPointerHandle<TESObjectREFR>(pextra ? pextra->hHorseRef : BSUntypedPointerHandle<>::hNull);
}

void ExtraDataList::SetForcedLandingMarker(BSPointerHandle<TESObjectREFR> ahRef) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 15882);
    if (ahRef == BSUntypedPointerHandle<>::hNull) {
        RemoveExtra(EXTRA_FORCED_LANDING_MARKER);
    } else {
        ExtraForcedLandingMarker *pextra = static_cast<ExtraForcedLandingMarker *>(GetExtraData(EXTRA_FORCED_LANDING_MARKER));
        if (!pextra) {
            ExtraForcedLandingMarker *pNew = new ExtraForcedLandingMarker(ahRef);
            AddExtra(pNew);
        } else {
            pextra->hLandingMarker = ahRef;
        }
    }
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetForcedLandingMarker() {
    ExtraForcedLandingMarker *pextra = static_cast<ExtraForcedLandingMarker *>(GetExtraData(EXTRA_FORCED_LANDING_MARKER));
    return BSPointerHandle<TESObjectREFR>(pextra ? pextra->hLandingMarker : BSUntypedPointerHandle<>::hNull);
}

void ExtraDataList::SetForcedTarget(BSPointerHandle<TESObjectREFR> ahRef) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 15912);
    if (ahRef == BSUntypedPointerHandle<>::hNull) {
        RemoveExtra(EXTRA_FORCED_TARGET);
    } else {
        ExtraForcedTarget *pextra = static_cast<ExtraForcedTarget *>(GetExtraData(EXTRA_FORCED_TARGET));
        if (!pextra) {
            ExtraForcedTarget *created = new ExtraForcedTarget(ahRef);
            AddExtra(created);
        } else {
            pextra->hTarget = ahRef;
        }
    }
}

BSPointerHandle<TESObjectREFR> ExtraDataList::GetForcedTarget() {
    ExtraForcedTarget *pextra = static_cast<ExtraForcedTarget *>(GetExtraData(EXTRA_FORCED_TARGET));
    return BSPointerHandle<TESObjectREFR>(pextra ? pextra->hTarget : BSUntypedPointerHandle<>::hNull);
}

void ExtraDataList::CleanUpLinkedRefs(TESObjectREFR *apOwner, bool abRemoveFromChildren) {
    ExtraLinkedRef *pextra = static_cast<ExtraLinkedRef *>(GetExtraData(EXTRA_LINKED_REF));
    if (pextra && apOwner) {
        pextra->ForEachPair([apOwner](BGSKeyword *apKeyword, TESObjectREFR *apRef) -> BSContainer::ForEachResult {
            if (apRef) {
                if (!ExtraLinkedRef::IsTransientLinkedRefKeyword(apKeyword))
                    apRef->QExtra().RemoveLinkedRefChild(apOwner->GetHandle(), nullptr);

                apRef->QExtra().RemovePromotedRefOwner(apOwner);
            }
            return BSContainer::Continue;
        }, false);
        RemoveExtra(pextra, true);
    }

    if (abRemoveFromChildren) {
        ExtraLinkedRefChildren *pextraChildren = static_cast<ExtraLinkedRefChildren *>(GetExtraData(EXTRA_LINKED_REF_CHILDREN));
        if (pextraChildren) {
            pextraChildren->LinkedChildrenA.ForEach([&](const ExtraLinkedRefChildren::LinkedRefChild &arLink) -> BSContainer::ForEachResult {
                TESObjectREFRPtr spref(arLink.hREFR);
                if (spref) {
                    if (!ExtraLinkedRef::IsTransientLinkedRefKeyword(arLink.pKeyword))
                        spref->QExtra().SetLinkedRefData(nullptr, arLink.pKeyword, false);

                    spref->QExtra().RemovePromotedRefOwner(apOwner);
                }
                return BSContainer::Continue;
            });
            RemoveExtra(pextraChildren, true);
        }
    }
}

void ExtraDataList::AddLinkedRefChildren(TESObjectREFR *apOwner) {
    ExtraLinkedRef *pextra = static_cast<ExtraLinkedRef *>(GetExtraData(EXTRA_LINKED_REF));
    if (pextra && apOwner) {
        pextra->ForEachPair([apOwner](BGSKeyword *apKey, TESObjectREFR *apRef) -> BSContainer::ForEachResult {
            if (apRef)
                apRef->QExtra().AddLinkedRefChild(apOwner->GetHandle(), apKey);
            return BSContainer::Continue;
        }, false);
    }
}

void ExtraDataList::SetUniqueID(unsigned short ausUniqueID, unsigned int auiBaseID) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 16018);
    if (!ausUniqueID && !auiBaseID) {
        RemoveExtra(EXTRA_UNIQUE_ID);
    } else {
        BSExtraData *pExtra = GetExtraData(EXTRA_UNIQUE_ID);
        if (!pExtra) {
            pExtra = new ExtraUniqueID;
            AddExtra(pExtra);
        }
        static_cast<ExtraUniqueID *>(pExtra)->usUniqueID = ausUniqueID;
        static_cast<ExtraUniqueID *>(pExtra)->uiBaseID = auiBaseID;
    }
}

void ExtraDataList::GetUniqueID(unsigned short &ausOutUniqueID, unsigned int &auiOutBaseID) const {
    ExtraUniqueID *pextra = static_cast<ExtraUniqueID *>(GetExtraData(EXTRA_UNIQUE_ID));
    if (pextra) {
        ausOutUniqueID = pextra->usUniqueID;
        auiOutBaseID = pextra->uiBaseID;
    } else {
        ausOutUniqueID = 0;
        auiOutBaseID = 0;
    }
}

void ExtraDataList::RemoveWaterEnvMap() {
    RemoveExtra(166);
}

bool ExtraDataList::GetGIDBuffer(unsigned char *&arpOutBuffer, unsigned int &arOutBufferSize) {
    BSExtraData *pExtraData = GetExtraData(178);
    if (pExtraData) {
        arpOutBuffer = static_cast<ExtraGIDBuffer *>(pExtraData)->pBuffer;
        arOutBufferSize = static_cast<ExtraGIDBuffer *>(pExtraData)->uiBufferSize;
    } else {
        arpOutBuffer = 0;
        arOutBufferSize = 0;
    }
    return arpOutBuffer && arOutBufferSize != 0;
}

void ExtraDataList::FreeGIDBuffer() {
    RemoveExtra(178);
}

BSTArray<CellGrassData *> *ExtraDataList::GetGrassHandleArray(bool abMustExist) {
    BSExtraData *data = GetExtraData(EXTRA_CELL_GRASS_DATA);
    if (!data) {
        if (abMustExist) {
            data = new ExtraCellGrassData;
            AddExtra(data);
        }
        if (!data)
            return 0;
    }
    return &static_cast<ExtraCellGrassData *>(data)->GrassHandleA;
}

void ExtraDataList::ClearGrassHandleArray() {
    BSExtraData *pGrassData = GetExtraData(EXTRA_CELL_GRASS_DATA);
    if (pGrassData) {
        static_cast<ExtraCellGrassData *>(pGrassData)->GrassHandleA.Clear(true);
        if (!static_cast<ExtraCellGrassData *>(pGrassData)->spAddGrassTask)
            RemoveExtra(pGrassData, EXTRA_HAVOK);
    }
}

void ExtraDataList::RemoveAddGrassTask() {
    ExtraCellGrassData *pExtraData = static_cast<ExtraCellGrassData *>(GetExtraData(EXTRA_CELL_GRASS_DATA));
    if (pExtraData) {
        pExtraData->spAddGrassTask = 0;
        if (pExtraData->GrassHandleA.QSize() == 0) {
            BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(ExtraRWLock);
            delete ExtraData.UnlinkExtra(pExtraData->GetExtraType());
        }
    }
}

BSSpinLock ExtraInteraction::Lock;

void ExtraDataList::SetInteraction(const BSTSmartPointer<RefrInteraction> &arspInteraction) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    BSAutoLock<BSSpinLock> autolock(ExtraInteraction::Lock);
    if (arspInteraction.GetPtr()) {
        if (!GetExtraData(EXTRA_ACTOR_INTERACTION))
            AddExtra(new ExtraInteraction(arspInteraction));
    } else {
        RemoveExtra(EXTRA_ACTOR_INTERACTION);
    }
}

void ExtraDataList::RevertInteraction(Actor *apActor) {
    ExtraInteraction *pinterExtra = static_cast<ExtraInteraction *>(GetExtraData(EXTRA_ACTOR_INTERACTION));
    if (apActor && pinterExtra) {
        pinterExtra->InteractionsA.ForEach([&](BSTSmartPointer<RefrInteraction> aspInteraction) -> BSContainer::ForEachResult {
            if (aspInteraction && aspInteraction->QActorHandle() == apActor->GetActorHandle())
                aspInteraction->Revert();
            return BSContainer::Continue;
        });
    }
}

void ExtraDataList::RemoveInteractionByRider(const BSPointerHandle<Actor> &arRiderHandle) {
    BSAutoLock<BSSpinLock, BSAutoLockDefaultPolicy> autolock(ExtraInteraction::Lock);
    ExtraInteraction *pinterExtra = static_cast<ExtraInteraction *>(GetExtraData(EXTRA_ACTOR_INTERACTION));
    if (pinterExtra) {
        pinterExtra->InteractionsA.ConditionalRemove([&](const BSTSmartPointer<RefrInteraction> &aspInteraction, bool &arRemove) -> BSContainer::ForEachResult {
            arRemove = aspInteraction->QActorHandle() == arRiderHandle;
            return arRemove ? BSContainer::Stop : BSContainer::Continue;
        });
        if (pinterExtra->InteractionsA.QEmpty())
            RemoveExtra(pinterExtra, true);
    }
}

void ExtraDataList::CreatePowerArmorExtraData() {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 16355);
    ExtraPowerArmor *pextra = static_cast<ExtraPowerArmor *>(GetExtraData(EXTRA_POWER_ARMOR));
    if (pextra) {
        pextra->hArmorFurniture = BSUntypedPointerHandle<>::hNull;
        pextra->uiArmorFurnitureCollisionGroup = -1;
        pextra->pArmorRace = 0;
        pextra->cState = '\0';
        pextra->bAllowExit = true;
    } else {
        AddExtra(new ExtraPowerArmor);
    }
}

void ExtraDataList::DestroyPowerArmorExtraData() {
    RemoveExtra(187);
}

bool ExtraDataList::GetPowerArmorHandle(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arPowerArmorFurnitureHandle) const {
    bool bResult = false;
    ExtraPowerArmor *pExtraData = static_cast<ExtraPowerArmor *>(GetExtraData(EXTRA_POWER_ARMOR));
    if (pExtraData) {
        arPowerArmorFurnitureHandle = pExtraData->hArmorFurniture;
        bResult = true;
    } else {
        arPowerArmorFurnitureHandle = BSUntypedPointerHandle<21, 5>::hNull;
    }
    return bResult;
}

bool ExtraDataList::SetPowerArmorHandle(const BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arPowerArmorFurnitureHandle) {
    bool bResult = false;
    ExtraPowerArmor *pExtraData = static_cast<ExtraPowerArmor *>(GetExtraData(EXTRA_POWER_ARMOR));
    if (pExtraData) {
        pExtraData->hArmorFurniture = arPowerArmorFurnitureHandle;
        bResult = true;
    }
    return bResult;
}

bool ExtraDataList::GetPowerArmorCollisionGroup(unsigned int &arArmorCollisionGroup) const {
    ExtraPowerArmor *pExtraData = static_cast<ExtraPowerArmor *>(GetExtraData(EXTRA_POWER_ARMOR));
    if (pExtraData) {
        arArmorCollisionGroup = pExtraData->uiArmorFurnitureCollisionGroup;
        return true;
    }
    return false;
}

void ExtraDataList::SetPowerArmorCollisionGroup(unsigned int auiPowerArmorCollisionGroup) {
    ExtraPowerArmor *pExtraData = static_cast<ExtraPowerArmor *>(GetExtraData(EXTRA_POWER_ARMOR));
    if (pExtraData)
        pExtraData->uiArmorFurnitureCollisionGroup = auiPowerArmorCollisionGroup;
}

TESRace *ExtraDataList::GetPowerArmorRace() const {
    BSExtraData *pExtraData = GetExtraData(187);
    if (pExtraData)
        return static_cast<ExtraPowerArmor *>(pExtraData)->pArmorRace;
    return 0;
}

void ExtraDataList::SetPowerArmorRace(TESRace *pRace) {
    ExtraPowerArmor *pExtraData = static_cast<ExtraPowerArmor *>(GetExtraData(EXTRA_POWER_ARMOR));
    if (pExtraData)
        pExtraData->pArmorRace = pRace;
}

char ExtraDataList::GetPowerArmorState() const {
    BSExtraData *pExtraData = GetExtraData(187);
    return pExtraData ? static_cast<ExtraPowerArmor *>(pExtraData)->cState : 7;
}

void ExtraDataList::SetPowerArmorState(char acNewState) {
    ExtraPowerArmor *pExtraData = static_cast<ExtraPowerArmor *>(GetExtraData(EXTRA_POWER_ARMOR));
    if (pExtraData)
        pExtraData->cState = acNewState;
}

bool ExtraDataList::GetCanExitPowerArmor() const {
    ExtraPowerArmor *pExtraData = static_cast<ExtraPowerArmor *>(GetExtraData(EXTRA_POWER_ARMOR));
    if (pExtraData)
        return pExtraData->bAllowExit;
    return true;
}

void ExtraDataList::SetCanExitPowerArmor(bool abCanExit) {
    ExtraPowerArmor *pExtraData = static_cast<ExtraPowerArmor *>(GetExtraData(EXTRA_POWER_ARMOR));
    if (pExtraData)
        pExtraData->bAllowExit = abCanExit;
}

BGSWaterCollisionManager::BGSWaterUpdateI *ExtraDataList::GetWater() const {
    ExtraWaterData *pextra = static_cast<ExtraWaterData *>(const_cast<ExtraDataList *>(this)->GetExtraData(EXTRA_WATER_DATA));
    if (pextra)
        return pextra->spWater.GetPtr();
    return 0;
}

BSCurrent::ActionArray *ExtraDataList::GetWaterCurrentActionArray(bool abCreate, unsigned int auiCreateSize) {
    BSExtraData *water = GetExtraData(EXTRA_WATER_DATA);
    if (abCreate && !water) {
        do {
        } while (0);
        water = new ExtraWaterData(0);
        AddExtra(water);
    }
    if (water) {
        if (!static_cast<ExtraWaterData *>(water)->pCurrentArray && abCreate) {
            do {
            } while (0);
            static_cast<ExtraWaterData *>(water)->pCurrentArray = new BSCurrent::ActionArray(auiCreateSize);
        }
    }
    return water ? static_cast<ExtraWaterData *>(water)->pCurrentArray : 0;
}

void ExtraDataList::ClearWaterCurrentActionArray() {
    ExtraWaterData *pExtraData = static_cast<ExtraWaterData *>(GetExtraData(EXTRA_WATER_DATA));
    if (pExtraData) {
        BSCurrent::ActionArray *pCurrentArray = pExtraData->pCurrentArray;
        delete pCurrentArray;
        pExtraData->pCurrentArray = 0;
    }
}

void ExtraDataList::SetWaterCurrentZoneAngularVelocity(const NiPoint3 &arVelocity) {
    BSExtraData *obj = GetExtraData(EXTRA_WATER_CURRENT_ZONE_DATA);
    if (!obj) {
        if (NiPoint3::ZERO == arVelocity)
            return;
        obj = new ExtraWaterCurrentZoneData;
        AddExtra(obj);
        if (!obj)
            return;
    }
    static_cast<ExtraWaterCurrentZoneData *>(obj)->kAngularVelocity = arVelocity;
}

void ExtraDataList::GetWaterCurrentZoneLinearVelocity(NiPoint3 &arVelocity) const {
    ExtraWaterCurrentZoneData *pExtraData = static_cast<ExtraWaterCurrentZoneData *>(GetExtraData(EXTRA_WATER_CURRENT_ZONE_DATA));
    if (pExtraData)
        arVelocity = pExtraData->kLinearVelocity;
    else
        arVelocity = NiPoint3::ZERO;
}

void ExtraDataList::GetWaterCurrentZoneAngularVelocity(NiPoint3 &arVelocity) const {
    ExtraWaterCurrentZoneData *pExtraData = static_cast<ExtraWaterCurrentZoneData *>(GetExtraData(EXTRA_WATER_CURRENT_ZONE_DATA));
    if (pExtraData)
        arVelocity = pExtraData->kAngularVelocity;
    else
        arVelocity = NiPoint3::ZERO;
}

void ExtraDataList::AddGroupConstraint(int aiConstraintType, BSPointerHandle<TESObjectREFR> ahEntityB,
    const BSFixedString &arAttachNodeNameA, const BSFixedString &arAttachNodeNameB, const NiPoint3 &arConstraintOffsetA,
    const NiPoint3 &arConstraintOffsetB, unsigned int auiOriginalCollisionGroupB, float afDynamicMassScaleB) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, false, __FILE__, __LINE__);
    ExtraGroupConstraint *pextra = static_cast<ExtraGroupConstraint *>(GetExtraData(EXTRA_GROUP_CONSTRAINT));
    if (!pextra) {
        AddExtra(new ExtraGroupConstraint(aiConstraintType, ahEntityB, arAttachNodeNameA, arAttachNodeNameB, arConstraintOffsetA,
            arConstraintOffsetB, auiOriginalCollisionGroupB, afDynamicMassScaleB));
    } else {
        pextra->iConstraintType = aiConstraintType;
        pextra->hEntityB = ahEntityB;
        pextra->AttachNodeNameA = arAttachNodeNameA;
        pextra->AttachNodeNameB = arAttachNodeNameB;
        pextra->ConstraintOffsetA = arConstraintOffsetA;
        pextra->ConstraintOffsetB = arConstraintOffsetB;
        pextra->uiOriginalCollisionGroupB = auiOriginalCollisionGroupB;
        pextra->fDynamicMassScaleB = afDynamicMassScaleB;
    }
}

bool ExtraDataList::ApplyKeywordOverrides(const BGSKeyword &arKeyword, bool aAlreadyFound) const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(ExtraRWLock);
    ExtraKeywords *pkeywords = static_cast<ExtraKeywords *>(ExtraData.GetExtraData(EXTRA_KEYWORDS));
    if (pkeywords) {
        if (pkeywords->ApplyOverrides(arKeyword, aAlreadyFound))
            return true;
    } else if (aAlreadyFound)
        return true;
    return false;
}

void ExtraDataList::SetMaterialSwap(BGSMaterialSwap *apSwap) {
    if (apSwap) {
        BSExtraData *pExtra = GetExtraData(EXTRA_MATERIAL_SWAP);
        if (!pExtra) {
            pExtra = new ExtraMaterialSwap;
            AddExtra(pExtra);
        }
        static_cast<ExtraMaterialSwap *>(pExtra)->pSwap = apSwap;
    } else {
        RemoveExtra(EXTRA_MATERIAL_SWAP);
    }
}

BGSMaterialSwap *ExtraDataList::GetMaterialSwap() const {
    BSExtraData *pExtraData = GetExtraData(185);
    if (pExtraData)
        return static_cast<ExtraMaterialSwap *>(pExtraData)->pSwap;
    return 0;
}

void ExtraDataList::SetInputEnableLayer(const BSTSmartPointer<BSInputEnableLayer> &apLayer) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 17104);
    if (apLayer.GetPtr()) {
        BSExtraData *extra = GetExtraData(EXTRA_INPUT_ENABLE_LAYER);
        if (!extra) {
            extra = new ExtraInputEnableLayer;
            AddExtra(extra);
        }
        static_cast<ExtraInputEnableLayer *>(extra)->pLayer = apLayer;
    } else {
        RemoveExtra(EXTRA_INPUT_ENABLE_LAYER);
    }
}

void ExtraDataList::GetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer> &arpLayer) const {
    ExtraInputEnableLayer *pextra = static_cast<ExtraInputEnableLayer *>(GetExtraData(EXTRA_INPUT_ENABLE_LAYER));
    arpLayer = pextra ? pextra->pLayer : BSTSmartPointer<BSInputEnableLayer>();
}

void ExtraDataList::SetDirectAtTarget(BSPointerHandle<TESObjectREFR> ahTarget) {
    AutoMemContext tempMemContext(MC_GAME_EXTRADATA, true, BS_FILE, 17133);
    if (ahTarget != BSUntypedPointerHandle<>::hNull) {
        BSExtraData *extra = GetExtraData(EXTRA_DIRECT_AT_TARGET);
        if (!extra) {
            extra = new ExtraDirectAtTarget;
            AddExtra(extra);
        }
        static_cast<ExtraDirectAtTarget *>(extra)->hTarget = ahTarget;
    } else {
        RemoveExtra(EXTRA_DIRECT_AT_TARGET);
    }
}

void ExtraDataList::GetDirectAtTarget(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > &arhTarget) const {
    BSExtraData *pExtraData = GetExtraData(195);
    if (pExtraData)
        arhTarget = static_cast<ExtraDirectAtTarget *>(pExtraData)->hTarget;
    else
        arhTarget = BSUntypedPointerHandle<21, 5>::hNull;
}

TBO_InstanceData *ExtraDataList::GetInstanceData() const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> locker(ExtraRWLock);
    ExtraInstanceData *pretextra = static_cast<ExtraInstanceData *>(ExtraData.GetExtraData(EXTRA_INSTANCE_DATA));
    if (pretextra)
        return pretextra->spData.GetPtr();
    return 0;
}

float ExtraDataList::GetProjectedDecalWidthScale() const {
    ExtraProjectedDecalData *pExtraData = static_cast<ExtraProjectedDecalData *>(GetExtraData(EXTRA_PROJECTED_DECAL_DATA));
    if (pExtraData)
        return pExtraData->Data.fWidthScale;
    return 1.0f;
}

float ExtraDataList::GetProjectedDecalHeightScale() const {
    ExtraProjectedDecalData *pExtraData = static_cast<ExtraProjectedDecalData *>(GetExtraData(EXTRA_PROJECTED_DECAL_DATA));
    if (pExtraData)
        return pExtraData->Data.fHeightScale;
    return 1.0f;
}

bool ExtraDataList::GetSavedDynamicIdles(BSFixedString &arProjectName,
                                         BSTObjectArena<BSFixedString, BSTObjectArenaScrapAlloc, 32> &arSavedIdleFilenameA) const {
    ExtraObjectSavedDynamicIdles *pExtraData = static_cast<ExtraObjectSavedDynamicIdles *>(GetExtraData(EXTRA_SAVED_DYNAMIC_IDLES));
    if (pExtraData) {
        arProjectName = pExtraData->QProjectName();
        pExtraData->QSavedIdleA().CopyTo(arSavedIdleFilenameA);
        return true;
    }
    return false;
}

void ExtraDataList::SetSavedUnrecoverableSubgraphs(const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc,
    32> &arSavedActiveButReleasedSubgraphAC, const BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc,
    32> &arLoadedButToBeReplacedBehaviorRootAC) {
    BSExtraData *pExtra = GetExtraData(EXTRA_SAVED_UNRECOVERABLE_SUBGRAPHS);
    if (pExtra) {
        if (arSavedActiveButReleasedSubgraphAC.QEmpty() && arLoadedButToBeReplacedBehaviorRootAC.QEmpty()) {
            ExtraRWLock.LockForWrite();
            delete ExtraData.UnlinkExtra(pExtra->GetExtraType());
            if (&ExtraRWLock)
                ExtraRWLock.UnlockWrite();
            return;
        }
        static_cast<ExtraObjectSavedUnrecoverableSubgraphs *>(pExtra)->StoreSavedUnrecoverableSubgraphs(arSavedActiveButReleasedSubgraphAC, arLoadedButToBeReplacedBehaviorRootAC);
        return;
    }
    if (arSavedActiveButReleasedSubgraphAC.QEmpty() && arLoadedButToBeReplacedBehaviorRootAC.QEmpty())
        return;
    ExtraObjectSavedUnrecoverableSubgraphs *pextra = new ExtraObjectSavedUnrecoverableSubgraphs;
    pextra->StoreSavedUnrecoverableSubgraphs(arSavedActiveButReleasedSubgraphAC, arLoadedButToBeReplacedBehaviorRootAC);
    AddExtra(pextra);
}

bool ExtraDataList::GetSavedUnrecoverableSubgraphs(BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc,
                                                   32> &arSavedActiveButReleasedSubgraphA,
                                                   BSTObjectArena<SubGraphData, BSTObjectArenaScrapAlloc,
                                                   32> &arLoadedButToBeReplacedBehaviorRootA) const {
    ExtraObjectSavedUnrecoverableSubgraphs *pExtraData =
        static_cast<ExtraObjectSavedUnrecoverableSubgraphs *>(GetExtraData(EXTRA_SAVED_UNRECOVERABLE_SUBGRAPHS));
    if (pExtraData) {
        arSavedActiveButReleasedSubgraphA.Clear(false);
        pExtraData->QSavedActiveButReleasedSubgraphs().AppendTo(arSavedActiveButReleasedSubgraphA);
        arLoadedButToBeReplacedBehaviorRootA.Clear(false);
        pExtraData->QSavedLoadedButToBeReplacedSubgraphs().AppendTo(arLoadedButToBeReplacedBehaviorRootA);
        return true;
    }
    return false;
}

void ExtraDataList::SetSavedActiveButReleasedSubgraphHandles(const BSTObjectArena<SubgraphHandle, BSTObjectArenaScrapAlloc,
                                                             32> &arSavedActiveButReleasedSubgraphHandleAC) {
    BSExtraData *pExtraData = GetExtraData(209);
    if (pExtraData)
        static_cast<ExtraObjectSavedUnrecoverableSubgraphs *>(pExtraData)->StoreSavedActiveButReleasedSubgraphHandles(arSavedActiveButReleasedSubgraphHandleAC);
}

bool ExtraDataList::GetSavedActiveButReleasedSubgraphHandles(BSTSmallArray<SubgraphHandle,
                                                             2> &arSavedActiveButReleasedSubgraphHandleA) const {
    ExtraObjectSavedUnrecoverableSubgraphs *pExtraData =
        static_cast<ExtraObjectSavedUnrecoverableSubgraphs *>(GetExtraData(EXTRA_SAVED_UNRECOVERABLE_SUBGRAPHS));
    if (pExtraData) {
        pExtraData->QSavedActiveButReleasedSubgraphHandles().CopyTo(arSavedActiveButReleasedSubgraphHandleA);
        return true;
    }
    return false;
}

void ExtraDataList::ClearUnrecoverableSubgraphs() {
    BSExtraData *pExtraData = GetExtraData(209);
    if (pExtraData) {
        BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> autoLock(ExtraRWLock);
        delete ExtraData.UnlinkExtra(pExtraData->GetExtraType());
    }
}

void ExtraDataList::RemoveOverrideRangeExtra() {
    RemoveExtra(38);
}

ExtraRangedDistOverride *ExtraDataList::GetOverrideRangeExtra() {
    return static_cast<ExtraRangedDistOverride *>(GetExtraData(38));
}

float ExtraDataList::GetOverrideRangeMaxDistance() {
    ExtraRangedDistOverride *pExtraData = static_cast<ExtraRangedDistOverride *>(GetExtraData(EXTRA_RANGEDISTOVERRIDE));
    if (pExtraData)
        return pExtraData->fMaxDistance;
    return 0.0f;
}

float ExtraDataList::GetOverrideRangeMinDistance() {
    ExtraRangedDistOverride *pExtraData = static_cast<ExtraRangedDistOverride *>(GetExtraData(EXTRA_RANGEDISTOVERRIDE));
    if (pExtraData)
        return pExtraData->fMinDistance;
    return 0.0f;
}

void ExtraDataList::AddSoundOutputOverrideExtra(BGSSoundOutput *apSound) {
    ExtraSoundOutputOverride *pextra = static_cast<ExtraSoundOutputOverride *>(GetExtraData(EXTRA_SOUND_OUTPUT));
    if (!pextra) {
        ExtraSoundOutputOverride *pExtraSoundOutputOverride = new ExtraSoundOutputOverride;
        AddExtra(pExtraSoundOutputOverride);
        pExtraSoundOutputOverride->pOutputModel = apSound;
    } else {
        pextra->pOutputModel = apSound;
    }
}

void ExtraDataList::RemoveSoundOutputOverrideExtra() {
    RemoveExtra(158);
}

ExtraRangedDistOverride *ExtraDataList::GetSoundOutputOverrideExtra() {
    return static_cast<ExtraRangedDistOverride *>(GetExtraData(158));
}

BGSSoundOutput *ExtraDataList::GetSoundOutputOverride() {
    BSExtraData *pExtraData = GetExtraData(158);
    if (pExtraData)
        return static_cast<ExtraSoundOutputOverride *>(pExtraData)->pOutputModel;
    return 0;
}

void ExtraDataList::SetDisplayNameFromInstanceData(BGSObjectInstanceExtra *pinstextra, TESBoundObject *apObject,
    const BSTSmartPointer<TBO_InstanceData> &spdata) {
    BSExtraData *pExtra = GetExtraData(EXTRA_TEXTDISPLAY_DATA);
    if (pExtra && (pExtra->GetFlags(1) || static_cast<ExtraTextDisplayData *>(pExtra)->pDisplayNameText
        || static_cast<ExtraTextDisplayData *>(pExtra)->pOwnerQuest))
        return;
    BSStringT<char, -1, DynamicMemoryManagementPol> strgeneratedName;
    if (pinstextra->GenerateName(*apObject, spdata.GetPtr(), strgeneratedName)) {
        if (!pExtra) {
            pExtra = new ExtraTextDisplayData;
            AddExtra(pExtra);
        }
        static_cast<ExtraTextDisplayData *>(pExtra)->SetCustomName(strgeneratedName.QString());
    } else {
        RemoveExtra(EXTRA_TEXTDISPLAY_DATA);
    }
}

BGSMod::Attachment::Mod *ExtraDataList::GetLegendaryMod() const {
    BGSMod::Attachment::Mod *pretmod = nullptr;
    BGSObjectInstanceExtra *pinstextra = static_cast<BGSObjectInstanceExtra *>(GetExtraData(EXTRA_OBJECTINSTANCE));
    if (pinstextra) {
        pinstextra->ForEachAttachmentAndIndex([&](BGSMod::Attachment::Mod &arMod, unsigned char) -> BSContainer::ForEachResult {
            if (arMod.QLegendaryMod())
                pretmod = &arMod;
            return pretmod ? BSContainer::Stop : BSContainer::Continue;
        }, true);
    }
    return pretmod;
}

unsigned int ExtraDataList::IncTransCellCount() {
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(ExtraRWLock);
    BSExtraData *pCount = ExtraData.GetExtraData(EXTRA_CELL_TRANSCOUNT);
    if (!pCount) {
        pCount = new ExtraTransitionCellCount;
        ExtraData.AddExtra(pCount);
    }
    return static_cast<ExtraTransitionCellCount *>(pCount)->uiCount++;
}

unsigned int ExtraDataList::DecTransCellCount() {
    BSReadWriteLock *outer = &ExtraRWLock;
    BSAutoLock<BSReadWriteLock, BSAutoLockWriteLockPolicy> l(*outer);
    BSExtraData *entry = GetExtraData(EXTRA_CELL_TRANSCOUNT);
    unsigned int uiretval = 0;
    if (entry) {
        unsigned int count = static_cast<ExtraTransitionCellCount *>(entry)->uiCount;
        if (count) {
            uiretval = count - 1;
            static_cast<ExtraTransitionCellCount *>(entry)->uiCount = uiretval;
        }
        if (!count || !uiretval) {
            BSReadWriteLock *inner = &ExtraRWLock;
            inner->LockForWrite();
            BSExtraData *handler = ExtraData.UnlinkExtra(entry->GetExtraType());
            delete handler;
            if (inner)
                inner->UnlockWrite();
        }
    }
    if (outer)
        ;
    return uiretval;
}

unsigned int ExtraDataList::GetTransCellCount() const {
    BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> autoLock(ExtraRWLock);
    ExtraTransitionCellCount *pExtraData = static_cast<ExtraTransitionCellCount *>(GetExtraData(EXTRA_CELL_TRANSCOUNT));
    return pExtraData ? pExtraData->uiCount : 0;
}

void ExtraDataList::AddIgnoredAttractionKeyword(const BGSKeyword *apKeyword) {
    if (!apKeyword)
        return;
    BSExtraData *extraData = GetExtraData(EXTRA_IGNORED_ATTRACT_KEYWORDS);
    if (!extraData) {
        extraData = new ExtraIgnoredAttractKeywords;
        AddExtra(extraData);
    }
    AddUnique(static_cast<ExtraIgnoredAttractKeywords *>(extraData)->IgnoredKeywordsA,
        *reinterpret_cast<BGSKeyword const *const *>(&apKeyword));
}

void ExtraDataList::ClearIgnoredAttractionKeywords() {
    RemoveExtra(200);
}

TESWorldSpace *ExtraDataList::GetInteriorLODWorldSpace() const {
    BSExtraData *pExtraData = GetExtraData(202);
    if (pExtraData)
        return static_cast<ExtraInteriorLODWorldspace *>(pExtraData)->pWorldSpace;
    return 0;
}

void ExtraDataList::GetInteriorLODWorldSpaceOffset(NiPoint3 &arkOffset) const {
    ExtraInteriorLODWorldspace *pExtraData = static_cast<ExtraInteriorLODWorldspace *>(GetExtraData(EXTRA_INTERIOR_LOD_WORLDSPACE));
    if (pExtraData)
        arkOffset = pExtraData->kOffset;
    else
        arkOffset = NiPoint3::ZERO;
}

void ExtraDataList::SetInteriorLODWorldSpaceOffset(const NiPoint3 &arkOffset) {
    ExtraInteriorLODWorldspace *pExtraData = static_cast<ExtraInteriorLODWorldspace *>(GetExtraData(EXTRA_INTERIOR_LOD_WORLDSPACE));
    if (pExtraData)
        pExtraData->kOffset = arkOffset;
}

bool ExtraDataList::IsUsingAnimPreloadData() const {
    BSExtraData *pExtraData = GetExtraData(206);
    return pExtraData && static_cast<ExtraAnimGraphPreload *>(pExtraData)->bUse;
}

BSTHashMap<BSFixedString, NiPoint3, BSTDefaultScatterTable> *ExtraDataList::GetBoneScaleMap() const {
    BSExtraData *pExtraData = GetExtraData(203);
    if (pExtraData)
        return static_cast<ExtraBoneScaleMap *>(pExtraData)->pMap;
    return 0;
}

void ExtraDataList::OverrideEssential(bool aEssential) {
    BSExtraData *extra = GetExtraData(EXTRA_ESSENTIAL_PROTECTED);
    if (!extra) {
        extra = new ExtraEssentialProtected;
        AddExtra(extra);
    }
    static_cast<ExtraEssentialProtected *>(extra)->SetEssential(static_cast<ExtraEssentialProtected::Status>(aEssential ? 1 : 2));
}

void ExtraDataList::OverrideProtected(bool aProtected) {
    BSExtraData *ed = GetExtraData(EXTRA_ESSENTIAL_PROTECTED);
    if (!ed) {
        ed = new ExtraEssentialProtected;
        AddExtra(ed);
    }
    static_cast<ExtraEssentialProtected *>(ed)->SetProtected(static_cast<ExtraEssentialProtected::Status>(aProtected ? 1 : 2));
}

unsigned int ExtraDataList::GetExtraInvestedGold() const {
    BSExtraData *pExtraData = GetExtraData(211);
    if (pExtraData)
        return static_cast<ExtraInvestedGold *>(pExtraData)->QAmount();
    return 0;
}

void ExtraDataList::AddExtraInvestedGold(unsigned int aInvestment) {
    if (aInvestment) {
        BSExtraData *entry = GetExtraData(EXTRA_REF_INVESTED_GOLD);
        if (!entry) {
            entry = new ExtraInvestedGold;
            AddExtra(entry);
        }
        static_cast<ExtraInvestedGold *>(entry)->AddInvestment(aInvestment);
    }
}

BGSVoiceType *ExtraDataList::GetOverrideVoiceType() const {
    BSExtraData *pExtraData = GetExtraData(213);
    if (pExtraData)
        return static_cast<ExtraVoiceType *>(pExtraData)->QVoiceType();
    return 0;
}
