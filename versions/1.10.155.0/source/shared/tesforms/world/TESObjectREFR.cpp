#include <float.h>
#include "bsaudio/bsaudiomanager.h"
#include "bsaudio/bssoundhandle.h"
#include "bscore/bsassert.h"
#include "bscore/bsautolock.h"
#include "bscore/bscoretypes.h"
#include "bscore/bsreadwritelock.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsspinlock.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstsmallarray.h"
#include "bscore/bsttuple.h"
#include "bscore/memorymanager.h"
#include "bsdevices/bsinputenablemanager.h"
#include "bsdevices/xprefsettings.h"
#include "bshavok/bhknpcollisionobject.h"
#include "bshavok/bhkworld.h"
#include "bshavok/bsconnectpoint.h"
#include "bsmain/bsnodevisitation.h"
#include "bsmain/bspointerhandle.h"
#include "bsmain/bspointerhandlemanager.h"
#include "bsmain/bspointerhandlesmartpointer.h"
#include "bsmain/bsutilities.h"
#include "bsmain/bsvaluenode.h"
#include "bsmain/iomanagerdef.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bslight.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/bsshaderproperty.h"
#include "bsshader/shadowscenenode.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/actorvaluestorage.h"
#include "game/ai/aiprocess.h"
#include "game/ai/combat/hazard.h"
#include "game/ai/playercharacter.h"
#include "game/magic/magictarget.h"
#include "game/magic/magicutilities.h"
#include "game/misc/taskqueueinterface.h"
#include "game/savegame/bgschangeflags.h"
#include "game/savegame/bgssaveloadgame.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "game/savegame/buffers/bgsloadgamesubbuffer.h"
#include "game/savegame/buffers/bgssaveformbuffer.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nicollision/nicollisiongroup.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/nialphaproperty.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nibillboardnode.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nilight.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "gamebryo/gamebryoenums.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics/physics/dynamics/body/hknpbody.h"
#include "shared/ai/actorvalue.h"
#include "shared/ai/package.h"
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/extradata/extradatalist.h"
#include "shared/extradata/extradataobjects.h"
#include "shared/fileio/tes.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsdestructibleobjectform.h"
#include "shared/formcomponents/bgsequiptype.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/ikeywordformbase.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/formcomponents/tesweightform.h"
#include "shared/havok/bgszonetargetlistener.h"
#include "shared/havok/testraplistener.h"
#include "shared/misc/bgsanimationsequencer.h"
#include "shared/misc/bgsdecalmanager.h"
#include "shared/misc/bgsinventoryitem.h"
#include "shared/misc/bgsinventorylist.h"
#include "shared/misc/bipedanim.h"
#include "shared/misc/bipedanimdef.h"
#include "shared/misc/globalfunc.h"
#include "shared/misc/handlemanager.h"
#include "shared/misc/xgamesetting.h"
#include "shared/radiant_story/bgsstoryteller.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/bgsbodypart.h"
#include "shared/tesforms/character/bgsbodypartdata.h"
#include "shared/tesforms/character/bgsbodypartdefs.h"
#include "shared/tesforms/character/bgsdialoguebranch.h"
#include "shared/tesforms/character/bgsequipindex.h"
#include "shared/tesforms/character/bgsequipslot.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/character/bgsrefalias.h"
#include "shared/tesforms/character/bgsscene.h"
#include "shared/tesforms/character/bgsvoicetype.h"
#include "shared/tesforms/character/tesactorbase.h"
#include "shared/tesforms/character/tesnpc.h"
#include "shared/tesforms/character/tesquest.h"
#include "shared/tesforms/character/tesrace.h"
#include "shared/tesforms/character/testopic.h"
#include "shared/tesforms/character/testopicinfo.h"
#include "shared/tesforms/gameplay/bgscomponent.h"
#include "shared/tesforms/gameplay/bgsdamagetype.h"
#include "shared/tesforms/gameplay/bgsdefaultobject.h"
#include "shared/tesforms/gameplay/bgslistform.h"
#include "shared/tesforms/gameplay/bgsmessage.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/bgssoundoutput.h"
#include "shared/tesforms/objects/bgsaddonnode.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsobjectinstance.h"
#include "shared/tesforms/objects/bgsoutfit.h"
#include "shared/tesforms/objects/tesammo.h"
#include "shared/tesforms/objects/teslight.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectacti.h"
#include "shared/tesforms/objects/tesobjectarmo.h"
#include "shared/tesforms/objects/tesobjectdoor.h"
#include "shared/tesforms/objects/tesobjectmisc.h"
#include "shared/tesforms/objects/tesobjectweap.h"
#include "shared/tesforms/world/bgslocation.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesobjectrefr.local.h"
#include "shared/tesforms/world/tesobjectrefrdef.h"
#include "shared/tesforms/world/tesworldspace.h"
#include "shared/water/teswater.h"
#ifdef BETAVERSION
#include "bscore/bscoremessage.h"
#endif

namespace BSPreCulledObjects { void UpdateIDto3DMap(unsigned int auiID, NiAVObject *ap3D); }
extern SettingT<INISettingCollection> bPreventHavokAddAll;
extern SettingT<INISettingCollection> bPreventHavokAddClutter;
namespace Activation { namespace { BSTEventSource<Activation::Event> &QEventSource(); } }
extern SettingT<GameSettingCollection> fSubtitleSpeechDelay;
extern TESObjectDOOR *pJailMarker;
namespace TESObjectREFR_Events { void SendUniqueIDChange(unsigned short ausOldUniqueID, unsigned int auiOldBaseID, unsigned short ausNewUniqueID, unsigned int auiNewBaseID, unsigned int auiObjectID); }
namespace ActorUtils { bool IsImmobile(const TESObjectREFR &arRef); }
namespace TESAudio { void RegisterRepeaterRef(TESObjectREFR &arMarkerRef); }
namespace TESAudio { void UnregisterRepeaterRef(TESObjectREFR &arMarkerRef); }
namespace { extern SettingT<INISettingCollection> uiParentedMarkerSoundFadeTimeMS; }
namespace { void StartLoopingSoundOnRefr(TESObjectREFR &arRef, unsigned short aFadeMS); }
namespace { void StopLoopingSoundOnRefr(TESObjectREFR &arRef, unsigned short aFadeMS); }
namespace BSPreCulledObjects { bool QEnabled(); }
extern BGSDefaultObject IsAshPile_DO;
namespace { bool DoAttachedModsHavePhysicsRec(NiAVObject &, bool); }
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\World\\TESObjectREFR.cpp"
namespace DeferTransChange { extern __declspec(thread) BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>, unsigned int> > *pCallbackCmdA; }
extern BGSSaveLoadGame *pSaveLoadGame;
void CullChildMarkersOn3D(NiAVObject *, bool);
extern TES *tes;
extern BGSDefaultObject WNPC_Command_KW;
extern BGSDefaultObject WNPC_Caravan_KW;
extern BGSDefaultObject WNPC_Move_KW;
namespace TESAudio { void LockAcousticSpace(bool); }
namespace TESObjectREFR_Events { void SendContainerChanged(unsigned int, unsigned int, unsigned int, int, unsigned int, unsigned short); }
namespace PowerArmor { bool QActorInPowerArmor(const Actor &); }
namespace PowerArmor { void ResetActorInPowerArmor(Actor &, bool); }
extern BGSDefaultObject FlightAvoidAreaObjDO;
namespace { ActorValueStorage *CreateActorValueStorage(TESObjectREFR &); }
namespace AnimationUtils { bool CullBoneHelper(TESObjectREFR &, const BSFixedString &, bool, BSFixedString &); }
namespace  {
extern SettingT<INISettingCollection> uiDefaultReferenceSoundFadeTimeMS;
}
namespace  {
void StartLoopingSoundOnRefr(TESObjectREFR &arRef, unsigned short aFadeMS);
}
namespace BGSInventoryItemUtils {
int GetInventoryValue(TESBoundObject *apObject, const ExtraDataList &arExtra);
}
extern TESObjectSTAT *pPlaneMarker;
extern TESObjectSTAT *pPortalMarker;
extern TESObjectSTAT *pCollisionMarker;
extern TESObjectSTAT *pWaterCurrentZoneMarker;
extern TESObjectSTAT *pLightBoxMarker;
extern TESObjectSTAT *pLODClipVolume;
extern SettingT<INISettingCollection> fPrimitiveAlphaActivator;
extern SettingT<INISettingCollection> fPrimitiveAlphaMultibound;
extern SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace;
extern SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter;
extern SettingT<INISettingCollection> fPrimitiveAlphaOcclusion;
extern SettingT<INISettingCollection> fPrimitiveAlphaPortal;
extern SettingT<INISettingCollection> fPrimitiveAlphaRoom;
extern SettingT<INISettingCollection> fPrimitiveAlphaCollision;
extern SettingT<INISettingCollection> fPrimitiveAlphaCurrent;
extern SettingT<INISettingCollection> fPrimitiveAlphaLight;
extern SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume;
extern SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume;
extern SettingT<INISettingCollection> fPrimitiveAlphaMultiplier;
extern BGSDefaultObject LODLinkDO;
namespace TESHavokUtilities {
bool Should3DRagDoll(const TESObjectREFR *apRef, NiAVObject *ap3D);
}
namespace Workshop {
bool HasRecipe(const TESObjectREFR &arRef);
}
namespace Workshop {
TESObjectREFR *FindNearestValidWorkshop(const TESObjectREFR &arRef);
}

const char *TESObjectREFRFactory::GetFormName() const {
    return "Reference";
}

ENUM_FORM_ID TESObjectREFRFactory::GetFormID() const {
    return REFR_ID;
}

namespace {

SettingT<INISettingCollection> uiDefaultReferenceSoundFadeTimeMS("uiDefaultReferenceSoundFadeTimeMS:Audio", 1000u);
SettingT<INISettingCollection> uiParentedMarkerSoundFadeTimeMS("uiParentedMarkerSoundFadeTimeMS:Audio", 500u);

}  // namespace

namespace Activation {

void RegisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().RegisterSink(apSink);
}

void UnregisterSink(BSTEventSink<Event> *apSink) {
    QEventSource().UnregisterSink(apSink);
}

}  // namespace Activation

SettingT<INISettingCollection> fPrimitiveAlphaActivator("fPrimitiveAlphaActivator:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaMultibound("fPrimitiveAlphaMultibound:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaAcousticSpace("fPrimitiveAlphaAcousticSpace:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaSoundEmitter("fPrimitiveAlphaSoundEmitter:Graphics", 1.0f);
SettingT<INISettingCollection> fPrimitiveAlphaOcclusion("fPrimitiveAlphaOcclusion:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaPortal("fPrimitiveAlphaPortal:Graphics", 0.25f);
SettingT<INISettingCollection> fPrimitiveAlphaRoom("fPrimitiveAlphaRoom:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaCollision("fPrimitiveAlphaCollision:Graphics", 0.15f);
SettingT<INISettingCollection> fPrimitiveAlphaCurrent("fPrimitiveAlphaCurrent:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaLight("fPrimitiveAlphaLight:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaLODClipVolume("fPrimitiveAlphaLODClipVolume:Graphics", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaDecalVolume("fPrimitiveAlphaDecalVolume:General", 0.2f);
SettingT<INISettingCollection> fPrimitiveAlphaMultiplier("fPrimitiveAlphaMultiplier:General", 2.0f);
SettingT<INISettingCollection> bPreventHavokAddClutter("bPreventHavokAddClutter:HAVOK", false);
SettingT<INISettingCollection> bPreventHavokAddAll("bPreventHavokAddAll:HAVOK", false);
SettingT<INISettingCollection> TESObjectREFR::bPrimitivesOn("bPrimitivesOn", false);
SettingT<INISettingCollection> fDefaultWaterfallCurrentVelocity("fDefaultWaterfallCurrentVelocity:HAVOK", 6.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotX("fDogmeatAttachWEAPRotX", 0.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotY("fDogmeatAttachWEAPRotY", 90.0f);
SettingT<GameSettingCollection> fDogmeatAttachWEAPRotZ("fDogmeatAttachWEAPRotZ", 90.0f);
SettingT<GameSettingCollection> bDogmeatDropNonCarryItem("bDogmeatDropNonCarryItem", true);

LOADED_REF_DATA::LOADED_REF_DATA()
    : pCurrentWaterType(nullptr), fRelevantWaterHeight(-FLT_MAX), fCachedRadius(-1.0f), iFlags(0), iUnderwaterCount(0) {}

void TESObjectREFR::PreModelLoaderQueueing() {
}

TESContainer *TESObjectREFR::HasContainer() const {
    TESContainer *pcont = nullptr;
    if (GetObjectReference())
        pcont = GetObjectReference()->GetFormComponentT<TESContainer>();
    return pcont;
}

bool TESObjectREFR::MakeInventoryChanges() {
    if (!pInventoryList) {
        TESContainer *pcont = HasContainer();
        if (pcont)
            CreateInventoryList(pcont);
    }
    return pInventoryList != nullptr;
}

void TESObjectREFR::RemoveInventoryChanges() {
    DestroyInventoryList();
}

void TESObjectREFR::DestroyInventoryList() {
    if (pInventoryList) {
        pInventoryList->UnregisterSink(this);
        delete pInventoryList;
        pInventoryList = 0;
    }
}

bool TESObjectREFR::GetIsOfType(TESBoundObject *apObj) {
    TESBoundObject *pbase = spExtraList->GetLevCreaOriginalBase();
    TESBoundObject *ptemplate = spExtraList->GetLevCreaTemplate(0);
    if (data.pObjectReference != apObj) {
        if (pbase != apObj) {
            if (ptemplate != apObj)
                return false;
        }
    }
    return true;
}

void TESObjectREFR::SetAltered(bool altered) {
    unsigned char bit = GetFormFlags() >> 14;
    if (!(bit & 1) && altered) {
        TESObjectCELL *pCell = GetSaveParentCell();
        if (pCell)
            pCell->SetAltered(true);
    }
    TESForm::SetAltered(altered);
}

const char *TESObjectREFR::GetFormEditorID() const {
    if (!GetFormEditorIDLength() && data.pObjectReference && &TESDataHandler::QInstance()
        && !TESDataHandler::QInstance().GetClearingData()) {
        const char *pbaseid = data.pObjectReference->GetFormEditorID();
        if (!pbaseid || !*pbaseid) {
            TESActorBase *pbase = spExtraList->GetLevCreaOriginalBase();
            if (pbase)
                pbaseid = pbase->GetFormEditorID();
        }
        return pbaseid;
    }
    return "";
}

FindTextDataFunctor::FindTextDataFunctor(TESObjectREFR &arExtraRef)
    : rExtraRef(arExtraRef), pExtraTextDisplayData(nullptr), eResult(BSContainer::Continue) {}

BSContainer::ForEachResult FindTextDataFunctor::operator()(const ExtraDataList &arExtra) {
    if (arExtra.GetOriginalReferenceHandle() == rExtraRef.GetHandle()) {
        pExtraTextDisplayData = arExtra.GetTextData();
        eResult = BSContainer::Stop;
    }
    return eResult;
}

BSContainer::ForEachResult FindTextDataFunctor::operator()(const BGSInventoryItem &arItem) {
    arItem.ForEachExtraList(*this);
    return eResult;
}

ExtraTextDisplayData *FindTextDataFunctor::QExtra() const {
    return pExtraTextDisplayData;
}

bool TESObjectREFR::GetActivateText(BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString) {
    ExtraActivateText *pExtraData = static_cast<ExtraActivateText *>(spExtraList->GetExtraData(EXTRA_ACTIVATE_TEXT));
    if (pExtraData && pExtraData->pActivateText) {
        arstrResultString.SPrintF("%s\n%s", GetDisplayFullName(), pExtraData->pActivateText->GetFullName());
        return true;
    }
    return data.pObjectReference->GetActivateText(this, arstrResultString);
}

const char *TESObjectREFR::GetBaseFullName() const {
    return TESFullName::GetFullName(data.pObjectReference);
}

void TESObjectREFR::SetNoCollision(bool abNoCollide) {
    LOADED_REF_DATA *pLOADED_REF_DATA = pLoadedData;
    if (pLOADED_REF_DATA) {
        if (abNoCollide) {
            pLOADED_REF_DATA->iFlags |= 2048;
            return;
        }
        pLOADED_REF_DATA->iFlags &= 0xF7FF;
    }
}

void TESObjectREFR::UpdateCachedAttractFormFlag() {
    bool battract = false;
    BSScrapArray<const BGSKeyword *> keywordA(32);
    CollectAllKeywords(keywordA, nullptr);
    keywordA.ForEach([&battract](const BGSKeyword *apKey) -> BSContainer::ForEachResult {
        battract = apKey && apKey->CheckInGameFormFlags(32);
        return battract ? BSContainer::Stop : BSContainer::Continue;
    });
    if (CheckInGameFormFlags(32) != battract)
        SetInGameFormFlags(32, battract);
}

bool TESObjectREFR::BelongsInGroup(FORM *apGroupFORM, bool abAllowParentGroups, bool abCurrentOnly) {
    bool bretval = false;
    if (apGroupFORM && apGroupFORM->form == formEnumString[2].iFormString) {
        TESObjectCELL *pparentcell = GetSaveParentCell();
        switch (apGroupFORM->iFormID) {
        case 6:
            if (!abAllowParentGroups) {
                bretval = false;
                break;
            }
        case 8:
        case 9:
            if (pparentcell->FormIDMatchesWithoutIndex(apGroupFORM->flags)) {
                if (!abCurrentOnly || apGroupFORM->iFormID == 6) {
                    bretval = true;
                } else if (CheckFormFlags(0x400)) {
                    if (apGroupFORM->iFormID == 8)
                        bretval = true;
                } else if (apGroupFORM->iFormID == 9)
                    bretval = true;
            }
            break;
        default:
            if (abAllowParentGroups)
                bretval = pparentcell->BelongsInGroup(apGroupFORM, abAllowParentGroups, abCurrentOnly);
            break;
        }
    }
    return bretval;
}

bool TESObjectREFR::MoveToEditorLocation(TESForm *apLocationForm, bool abAllowUnloadedMove) {
    NiPoint3 editorLoc;
    NiPoint3 editorAngle;
    TESForm *peditorLocationForm = 0;
    if (GetEditorLocation(editorLoc, editorAngle, peditorLocationForm, apLocationForm)) {
        TESObjectCELL *pcell = 0;
        TESWorldSpace *pworld = 0;
        GetLocationCellOrWorld(peditorLocationForm, pcell, pworld);
        if (pworld)
            pcell = pworld->GetCellFromWorldCoord(editorLoc);
        if (abAllowUnloadedMove || CheckFormFlags(0x400) || (pcell && tes->IsCellLoaded(pcell, false))) {
            SetLocationOnReference(editorLoc);
            SetAngleOnReference(editorAngle);
            if (pParentCell ? pParentCell->IsSkyCell() : false) {
                TESObjectREFR *pActor = GetFormTypeAsChar() == ACHR_ID ? this : 0;
                if (pActor) {
                    TESWorldSpace *pworldSpace = GetWorldSpace();
                    if (pworldSpace)
                        pworldSpace->RemoveFromSky(this);
                }
            }
            if (pcell && pcell->GetInterior())
                MoveRefToNewSpace(this, pcell, 0);
            else
                MoveRefToNewSpace(this, 0, pworld);
            Update3DPosition(true);
            return true;
        }
    }
    return false;
}

void TESObjectREFR::SaveGame(BGSSaveFormBuffer *apSaveGameBuffer) {
    // The changes that the extra data of a reference saves.
    const int iextraFlags = CHANGE_REFR_EXTRA_OWNERSHIP | CHANGE_REFR_EXTRA_LINK_REF | CHANGE_REFR_EXTRA_WORKSHOP | CHANGE_REFR_EXTRA_GAME_ONLY |
                            CHANGE_REFR_EXTRA_ENCOUNTER_ZONE | CHANGE_REFR_EXTRA_ACTIVATING_CHILDREN | CHANGE_REFR_PROMOTED;
    const int iactorExtraFlags = iextraFlags | CHANGE_ACTOR_EXTRA_PACKAGE_DATA | CHANGE_ACTOR_EXTRA_MERCHANT_CONTAINER |
                                 CHANGE_ACTOR_EXTRA_LEVELED_ACTOR | CHANGE_ACTOR_EXTRA_DISMEMBERED_LIMBS;
    const int iobjectExtraFlags = iextraFlags | CHANGE_OBJECT_EXTRA_ITEM_DATA | CHANGE_OBJECT_EXTRA_AMMO | CHANGE_OBJECT_EXTRA_LOCK |
                                  CHANGE_DOOR_EXTRA_TELEPORT;

    TESForm::SaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_BASEOBJECT))
        apSaveGameBuffer->SaveFormID(data.pObjectReference, 0);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_SCALE)) {
        float fscale = ConvertScale(usRefScale);
        apSaveGameBuffer->SaveData(&fscale, sizeof(fscale), 0);
    }

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(IsActor() ? iactorExtraFlags : iobjectExtraFlags))
        QExtra().SaveGame(apSaveGameBuffer);

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_INVENTORY | CHANGE_REFR_LEVELED_INVENTORY)) {
        BSASSERT(2542, pInventoryList, "Should not be possible for inventory flags to be set but have no inventory");
        pInventoryList->SaveGame(apSaveGameBuffer);
    }

    if (apSaveGameBuffer->GetChangeFlags().CheckFlags(CHANGE_REFR_ANIMATION)) {
        BGSLoadGameSubBuffer *psavedAnimation = QExtra().GetSavedAnimation();
        if (!psavedAnimation) {
            BSASSERT(2551, Get3D(), "Should be impossible for CHANGE_REFR_ANIMATION to be set, but have no 3d and no saved animation.");
            unsigned char ucversion = apSaveGameBuffer->GetVersion();
            apSaveGameBuffer->SaveData(&ucversion, sizeof(ucversion), 0);
            unsigned int isizePosition = apSaveGameBuffer->StartVariableSizedValue();
            unsigned int iposition1 = apSaveGameBuffer->GetBufferPosition();
            SaveAnimation(apSaveGameBuffer);
            apSaveGameBuffer->SaveVariableSizedValue(apSaveGameBuffer->GetBufferPosition() - iposition1, isizePosition);
        } else {
            psavedAnimation->SaveGame(apSaveGameBuffer);
        }
    }
}

void TESObjectREFR::UnregisterInventoryEventSink(BSTEventSink<BGSInventoryListEvent::Event> *apSink) {
    if (pInventoryList)
        pInventoryList->UnregisterSink(apSink);
}

namespace {

ColObjSaveLoad::ColObjSaveLoad(bhkNPCollisionObject &arColObj)
    : LinVel(NiPoint3::ZERO), AngVel(NiPoint3::ZERO), pColObj(&arColObj), ActiveBody(false), RestoreSetLocal(false), PrevSetLocal(false),
      ForceNoSync(false) {}

void GatherHavokSaveData(const TESObjectREFR &arRefr, BGSHavokSaveData &arHavokSaveData) {
    NiAVObject *pobj3D = arRefr.Get3D();
    if (pobj3D) {
        arHavokSaveData.pRef = &arRefr;
        arHavokSaveData.pObj3D = pobj3D;
        arHavokSaveData.pCollisionRoot = bhkNPCollisionObject::GetbhkNPCollisionObject(pobj3D);
        NiAVObject *pdismemberedLimbsRoot = nullptr;
        unsigned int numPhysicsBodiesBehaviorTargets = 0;

        auto gatherColObjSaveData = [&](bhkNPCollisionObject &arColObj) {
            if (arColObj.GetBodyId().isValid()) {
                arHavokSaveData.TraversedCollisionObjectsA.Add(&arColObj);
                const hknpBody *pbody = arColObj.GetBody();
                if (&arColObj == arHavokSaveData.pCollisionRoot)
                    arHavokSaveData.Flags |= HAVOK_DATA_SKIPPED_ROOT_POSITION;
                if (pbody->isActive())
                    ++arHavokSaveData.ActiveBodyCount;
                else
                    ++arHavokSaveData.InactiveBodyCount;
                if (pbody->isKeyframed())
                    ++arHavokSaveData.KeyframedBodyCount;
                if (arColObj.QAnimTargeted())
                    ++numPhysicsBodiesBehaviorTargets;
            }
        };

        BSVisit::TraverseScenegraphAVObjects(pobj3D, [&](NiAVObject *apObj) -> BSVisit::BSVisitControl {
            BSVisit::BSVisitControl econtrol = BSVisit::Continue;
            if (apObj->GetName() == FixedStrings::QSeveredLimbsNode()) {
                pdismemberedLimbsRoot = apObj;
                econtrol = BSVisit::SkipChildren;
            } else {
                bhkNPCollisionObject *pcolObj = bhkNPCollisionObject::GetbhkNPCollisionObject(apObj);
                if (pcolObj)
                    gatherColObjSaveData(*pcolObj);
            }
            return econtrol;
        });

        BSVisit::TraverseScenegraphNPCollision(pdismemberedLimbsRoot, [&](bhkNPCollisionObject *apColObj) -> BSVisit::BSVisitControl {
            if (apColObj) {
                gatherColObjSaveData(*apColObj);
                ++arHavokSaveData.DismemberedBodyCount;
            }
            return BSVisit::Continue;
        });

        if (arHavokSaveData.ActiveBodyCount && arHavokSaveData.InactiveBodyCount)
            arHavokSaveData.Flags |= HAVOK_DATA_SAVED_BONE_FLAGS;
        else if (arHavokSaveData.ActiveBodyCount)
            arHavokSaveData.Flags |= HAVOK_DATA_SAVED_VELOCITIES;

        if (arHavokSaveData.KeyframedBodyCount || numPhysicsBodiesBehaviorTargets)
            arHavokSaveData.Flags |= HAVOK_DATA_SAVED_BONE_FLAGS;

        if (arHavokSaveData.DismemberedBodyCount > 0)
            arHavokSaveData.Flags |= HAVOK_DATA_CONTAINS_DISMEMBERED_BODIES;

        const Actor *pact = static_cast<const Actor *>(arRefr.IsActor());
        if (pact && pact->GetCharController())
            arHavokSaveData.Flags |= HAVOK_DATA_PITCH_ROLL_SAVED;
    }
}

void SequenceLoadGame(NiControllerSequence &arSequence, BGSLoadGameBuffer *apLoadGameBuffer, float afTime) {
    float foffset = 0.0f;
    apLoadGameBuffer->LoadData(&foffset, 4);
    unsigned char cstate = 0;
    arSequence.SetOffset(foffset - afTime);
    apLoadGameBuffer->LoadData(&cstate, 1);
    float fweightedLastTime;
    apLoadGameBuffer->LoadData(&fweightedLastTime, 4);
    float flastTime;
    apLoadGameBuffer->LoadData(&flastTime, 4);
    float fdestFrame;
    apLoadGameBuffer->LoadData(&fdestFrame, 4);
    if (afTime > -FLT_MAX) {
        NiControllerSequence::AnimState state = static_cast<NiControllerSequence::AnimState>(cstate);
        arSequence.SetupSequenceFromLoadedData(afTime, fweightedLastTime, flastTime, fdestFrame, state);
    }
}

}  // namespace

ENUM_FORM_ID TESObjectREFR::GetSavedFormType() const {
    return GetRefSavedFormTypeForBaseObject(data.pObjectReference);
}

bool TESObjectREFR::IsReferenceFormType(ENUM_FORM_ID aeFormType) {
    switch (aeFormType) {
    case REFR_ID:
    case ACHR_ID:
    case PMIS_ID:
    case PARW_ID:
    case PGRE_ID:
    case PBEA_ID:
    case PFLA_ID:
    case PCON_ID:
    case PBAR_ID:
    case PHZD_ID:
        return true;
    default:
        return false;
    }
}

namespace {

ClearOriginalReferenceFunctor::ClearOriginalReferenceFunctor() {}

void ClearOriginalReferenceFunctor::WriteDataImpl(TESBoundObject &, BGSInventoryItem::Stack &arStack) {
    arStack.QExtra().SetOriginalReferenceHandle(BSPointerHandle<TESObjectREFR>(BSUntypedPointerHandle<>::hNull));
}

}  // namespace

void TESObjectREFR::SetDelete(bool abDeleted) {
    if (abDeleted && TESDataHandler::QInitialized() && !GetPersistentFlag() && !TESDataHandler::QInstance().GetClearingData() &&
        TESDataHandler::QInstance().IsFormIDCreated(GetFormID()) && !GetTemporary() && !pSaveLoadGame->GetSaveGameLoading()) {
        pSaveLoadGame->RemoveChanges(this);

        // The item that stands for this reference in a container forgets it.
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spcontref(
            spExtraList->GetContainerReferenceHandle());
        if (spcontref && spcontref->HasInventoryChanges()) {
            BSPointerHandle<TESObjectREFR> hthis = GetHandle();
            unsigned int foundstack = 0xFFFFFFFF;
            spcontref->ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
                if (arItem.QObject() == GetObjectReference()) {
                    unsigned int stackindex = 0;
                    arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult {
                        if (arStack.QExtra().GetOriginalReferenceHandle() == hthis)
                            foundstack = stackindex;
                        else
                            ++stackindex;
                        return foundstack == 0xFFFFFFFF ? BSContainer::Continue : BSContainer::Stop;
                    });
                }
                return foundstack == 0xFFFFFFFF ? BSContainer::Continue : BSContainer::Stop;
            });

            if (foundstack != 0xFFFFFFFF) {
                BGSInventoryItem::CheckStackIDFunctor comparefunc(foundstack);
                ClearOriginalReferenceFunctor writefunc;
                spcontref->pInventoryList->FindAndWriteStackDataForItem(GetObjectReference(), comparefunc, writefunc,
                                                                          &BGSInventoryList::StandardObjectCompareCallbackFn, false);
            }
        }
    }
    TESForm::SetDelete(abDeleted);
}

bool TESObjectREFR::GetCastShadows() const {
    if (data.pObjectReference->GetFormTypeAsChar() != LIGH_ID)
        return false;
    return CheckFormFlags(0x200);
}

bool TESObjectREFR::GetNeverFades() const {
    TESBoundObject *baseObject = data.pObjectReference;
    unsigned char light = 34;
    if (baseObject->GetFormTypeAsChar() == light)
        return CheckFormFlags(0x10000);
    return false;
}

bool TESObjectREFR::GetVolumetric() const {
    if (data.pObjectReference->GetFormTypeAsChar() == LIGH_ID)
        return CheckFormFlags(0x40000);
    return false;
}

bool TESObjectREFR::GetMotionBlur() const {
    if (data.pObjectReference->GetFormTypeAsChar() != MSTT_ID)
        return false;
    return CheckFormFlags(0x200);
}

bool TESObjectREFR::GetEditorDead() const {
    bool hasFlag = false;
    const TESObjectREFR *typed = GetFormTypeAsChar() == ACHR_ID ? this : 0;
    if (typed)
        hasFlag = CheckFormFlags(0x200);
    return hasFlag;
}

bool TESObjectREFR::GetDangerous() const {
    return GetObjectReference()->GetDangerous();
}

bool TESObjectREFR::GetObstacle() const {
    bool bObstacle = true;
    if (!GetNoAIAcquire()) {
        if (!data.pObjectReference || !data.pObjectReference->GetObstacle())
            bObstacle = false;
    }
    return bObstacle;
}

bool TESObjectREFR::GetTargeted() {
    return (GetFormFlags() & 0x40000) ? true : false;
}

void TESObjectREFR::SetTargeted(bool abVal) {
    unsigned int mask = 0x40000;
    SetFormFlags(mask, abVal);
}

bool TESObjectREFR::HasTemp3D() {
    return CheckFormFlags(0x80000);
}

bool TESObjectREFR::IsPromoted() const {
    ExtraPromotedRef *pExtraData = static_cast<ExtraPromotedRef *>(spExtraList->GetExtraData(EXTRA_PROMOTED_REF));
    return pExtraData && pExtraData->QOwnerCount() != 0;
}

bool TESObjectREFR::GetAllowPromoteToPersistent() const {
    return true;
}

bool TESObjectREFR::IsSelectableJailRef(TESObjectREFR *apRef, __int64) {
    bool aflag = false;
    if (apRef) {
        unsigned int f = apRef->GetFormFlags();
        if (!apRef->CheckFormFlags(0x20) && !apRef->GetTemporary()) {
            if (apRef->data.pObjectReference == pJailMarker)
                aflag = true;
        }
    }
    return aflag;
}

bool TESObjectREFR::IsContainerRef(TESObjectREFR *apRef, __int64) {
    bool bresult = false;
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        if (apRef->GetObjectReference()->GetFormType() == CONT_ID)
            bresult = true;
    }
    return bresult;
}

bool TESObjectREFR::IsActorRef(TESObjectREFR *apRef, __int64) {
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        TESBoundObject *pobject = apRef->GetObjectReference();
        if (pobject) {
            switch (pobject->GetFormType()) {
            case TACT_ID:
            case NPC__ID:
                return true;
            }
        }
    }
    return false;
}

bool TESObjectREFR::IsRefType(TESObjectREFR *apRef, __int64 aiFilterData) {
    bool bresult = false;
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        if (apRef->GetObjectReference() && apRef->GetObjectReference()->GetFormType() == static_cast<ENUM_FORM_ID>(aiFilterData)) {
            switch (apRef->GetObjectReference()->GetFormType()) {
            case TREE_ID:
            case FLOR_ID:
                break;
            default:
                bresult = true;
                break;
            }
        }
    }
    return bresult;
}

bool TESObjectREFR::IsNonContainerRef(TESObjectREFR *apRef, __int64) {
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        TESBoundObject *pobject = apRef->GetObjectReference();
        if (!pobject || pobject->GetFormType() != CONT_ID) {
            switch (pobject->GetFormType()) {
            case TREE_ID:
            case FLOR_ID:
                return false;
            default:
                return true;
            }
        }
    }
    return false;
}

bool TESObjectREFR::IsNotMultiBoundRef(TESObjectREFR *apRef, __int64) {
    if (!apRef || apRef->GetDelete() || apRef->GetTemporary())
        return false;
    switch (apRef->GetObjectReference()->GetFormType()) {
    case TREE_ID:
    case FLOR_ID:
        return false;
    }
    return !apRef->IsMultiBoundRef();
}

bool TESObjectREFR::IsWater() const {
    if (data.pObjectReference)
        return data.pObjectReference->IsWater();
    return false;
}

bool TESObjectREFR::IsSpline() const {
    TESBoundObject *target = data.pObjectReference;
    if (target) {
        if (target->GetFormTypeAsChar() == BNDS_ID)
            return true;
    }
    return false;
}

bool TESObjectREFR::IsNotWaterRef(TESObjectREFR *apRef, __int64 aiFilterData) {
    if (!apRef || apRef->GetDelete())
        return false;
    if (apRef->GetParentCell() != reinterpret_cast<TESObjectCELL *>(aiFilterData))
        return false;
    TESBoundObject *pobject = apRef->GetObjectReference();
    if (pobject && pobject->GetFormType() == ACTI_ID && static_cast<TESObjectACTI *>(pobject)->GetWaterType())
        return false;
    return true;
}

bool TESObjectREFR::GetRefPersists() const {
    return CheckFormFlags(0x400);
}

bool TESObjectREFR::GetPersistFlagValue() const {
    return CheckFormFlags(0x400);
}

bool TESObjectREFR::GetPermanentlyPersistent() const {
    return GetRefOriginalPersistent();
}

void TESObjectREFR::SetRefPersists(bool abVal) {
    TESObjectCELL *pcell = GetSaveParentCell();
    SetPersistentFlag(abVal);
    if (abVal) {
        if (pcell && !pcell->GetInterior() && !pcell->GetPersistentCell())
            pcell->GetWorldSpace()->AddPersistentRef(this);
    } else if (pcell && pcell->GetPersistentCell()) {
        pcell->GetWorldSpace()->RemovePersistentRef(this);
        SetAltered(true);
    }
}

bool TESObjectREFR::IsMultiBoundRef(TESObjectREFR *apRef, __int64 aiFilterData) {
    if (apRef && !apRef->GetDelete() && !apRef->GetTemporary()) {
        if (apRef->IsMultiBoundRef()) {
            if (apRef != reinterpret_cast<TESObjectREFR *>(aiFilterData))
                return true;
        }
    }
    return false;
}

namespace {

bool CheckTimeControllers(NiTimeController *apCont, bool abExcludeManagerControlled) {
    bool bvalid = false;
    if (apCont) {
        if (abExcludeManagerControlled && (apCont->GetManagerControlledBit() || apCont->IsNiControllerManager()))
            bvalid = CheckTimeControllers(apCont->GetNext(), abExcludeManagerControlled);
        else
            bvalid = true;
    }
    return bvalid;
}

}  // namespace

bool TESObjectREFR::HasTimeControllers(NiAVObject *ap3D, bool abExcludeManagerControlled) {
    bool bretval = false;
    if (ap3D) {
        if (CheckTimeControllers(ap3D->GetControllers(), abExcludeManagerControlled))
            bretval = true;
        else if (NiIsExactKindOf(NiBillboardNode, ap3D))
            bretval = true;

        BSGeometry *pgeom = ap3D->IsGeometry();
        if (!bretval && pgeom) {
            if (pgeom->QShaderProperty())
                bretval = CheckTimeControllers(pgeom->QShaderProperty()->GetControllers(), abExcludeManagerControlled);
            if (!bretval && pgeom->QAlphaProperty())
                bretval = CheckTimeControllers(pgeom->QAlphaProperty()->GetControllers(), abExcludeManagerControlled);
        }

        if (!bretval) {
            NiNode *pnode = ap3D->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount; ++i) {
                    if (HasTimeControllers(pnode->GetAt(i), false)) {
                        bretval = true;
                        break;
                    }
                }
            }
        }
    }
    return bretval;
}

bool TESObjectREFR::IsHavokStillActive(NiAVObject *ap3D) {
    bool bActive = false;
    if (ap3D) {
        bhkNPCollisionObject *pcol = bhkNPCollisionObject::GetbhkNPCollisionObject(ap3D);
        if (pcol && pcol->IsActive()) {
            bActive = true;
        } else {
            NiNode *pnode = ap3D->IsNode();
            if (pnode) {
                unsigned int icount = pnode->GetArrayCount();
                for (unsigned int i = 0; i < icount; ++i) {
                    if (IsHavokStillActive(pnode->GetAt(i))) {
                        bActive = true;
                        break;
                    }
                }
            }
        }
    }
    return bActive;
}

bool TESObjectREFR::GetQuestObject() const {
    return spExtraList->HasQuestObjectAlias();
}

bool TESObjectREFR::IsEditorMarker() const {
    return false;
}

float TESObjectREFR::GetScale() const {
    float fscale = usRefScale * 0.01f;
    TESBoundObject *pbobj = GetObjectReference();
    if (pbobj && pbobj->IsActorBase())
        fscale *= static_cast<TESNPC *>(pbobj)->GetHeight(*this, const_cast<TESObjectREFR *>(this)->GetVisualsRace());
    return fscale;
}

void TESObjectREFR::AdjustQueuePriority(IO_TASK_PRIORITY &aerPriority) {
}

namespace {

BSTextureExtra::BSTextureExtra(NiTexture *apTexture) : spTexture(apTexture) {}

}  // namespace

bool BSTextureExtra::IsStreamable() const {
    return false;
}

bool BSTextureExtra::IsCloneable() const {
    return false;
}

void TESObjectREFR::AttachEmbeddedWeapons(NiAVObject *apRef3D) {
    if (IsActor() && apRef3D && MakeInventoryChanges()) {
        QInventoryList()->ForEach([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (arItem.QObject()->GetFormType() == WEAP_ID) {
                TESObjectWEAP *pweap = static_cast<TESObjectWEAP *>(arItem.QObject());
                if (pweap->IsEmbeddedWeapon() && pweap->QEmbeddedWeaponMod())
                    AttachEmbeddedWeapon(pweap, apRef3D);
            }
            return BSContainer::Continue;
        });
    }
}

static const char *GetNodeSuffix(const char *apNodeName) {
    const char *psuffix = strrchr(apNodeName, '|');
    if (psuffix) {
        ++psuffix;
        if (psuffix && psuffix[0] && !psuffix[1]) {
            char *pend = nullptr;
            _strtoui64(psuffix, &pend, 10);
            if (!pend || *pend)
                psuffix = nullptr;
        }
    }
    return psuffix;
}

void TESObjectREFR::AttachEmbeddedWeapon(TESObjectWEAP *apWeapon, NiAVObject *apRef3D) {
    if (IsActor()) {
        BGSBodyPartData *ppartdata = static_cast<TESNPC *>(GetObjectReference())->GetFormRace()->GetBodyPartData();
        if (ppartdata && apWeapon && apWeapon->QEmbeddedWeaponMod() && apRef3D) {
            BGSBodyPart *ppart = ppartdata->GetBodyPart(apWeapon->GetEquipSlot(nullptr));
            BSFadeNode *pfn = apRef3D->QTopFadeNode() ? apRef3D->IsFadeNode() : nullptr;
            if (pfn) {
                BGSMod::Attachment::Mod &rmod = *apWeapon->QEmbeddedWeaponMod();
                const char *psuffix = ppart ? GetNodeSuffix(ppart->GetNodeName()) : nullptr;
                if (!BGSObjectInstanceExtra::AlreadyAttached(*pfn, rmod, psuffix))
                    rmod.TryAttach3DRecurse(pfn, psuffix, nullptr);
            }
        }
    }
}

void TESObjectREFR::DetachEmbeddedWeapon(TESObjectWEAP *apWeapon, NiAVObject *apRef3D) {
    if (IsActor()) {
        BGSBodyPartData *ppartdata = static_cast<TESNPC *>(GetObjectReference())->GetRace()->GetBodyPartData();
        if (ppartdata && apWeapon && apWeapon->QEmbeddedWeaponMod() && apRef3D) {
            BGSBodyPart *ppart = ppartdata->GetBodyPart(apWeapon->GetEquipSlot(nullptr));
            const char *psuffix = ppart ? GetNodeSuffix(ppart->GetNodeName()) : nullptr;
            unsigned char ucattachmentIndex = psuffix ? static_cast<unsigned char>(atoi(psuffix)) : 0xFF;

            apRef3D->IsNode()->ForEachChild([&](NiAVObject *apObject) -> BSContainer::ForEachResult {
                BSContainer::ForEachResult eresult = BSContainer::Continue;
                if (apObject && apObject->IsGeometry()) {
                    const BSConnectPoint::ChildOrigin *porigin = BSConnectPoint::ChildOrigin::Find(apObject);
                    if (porigin && porigin->QID() && (ucattachmentIndex == 0xFF || porigin->QIndex() == ucattachmentIndex)) {
                        BGSMod::Attachment::Mod *pmod = BGSObjectInstanceExtra::GetModFromID(porigin->QID());
                        if (pmod == apWeapon->QEmbeddedWeaponMod()) {
                            TaskQueueInterface::GetInstance()->QueueBiped3DDetach(GetHandle(), apObject, true);
                            apRef3D->SetWorldBoundChange(false);
                            eresult = BSContainer::Stop;
                        }
                    }
                }
                return eresult;
            });
        }
    }
}

namespace {

CurrentPlaneCollector::CurrentPlaneCollector(NiAVObject *apObject) : spRoot(apObject) {}

BSVisit::BSVisitControl CurrentPlaneCollector::operator()(NiAVObject *apObject) {
    if (apObject->GetName() == cCurrentPlaneID) {
        PlanesA.Add(apObject);
        return BSVisit::SkipChildren;
    }
    return BSVisit::Continue;
}

}  // namespace

NiAVObject *TESObjectREFR::Get3D() const {
    if (this == pBackgroundLoadingRef)
        return pBackgroundLoading3D;
    if (pLoadedData)
        return pLoadedData->m_spData3D;
    return 0;
}

bool TESObjectREFR::Get3D(BSScrapArray<NiAVObject *> &ar3DA) const {
    return PopulateGraphNodesToTarget(ar3DA);
}

bool TESObjectREFR::GetRandomAnim() const {
    return GetObjectReference()->GetRandomAnim();
}

void TESObjectREFR::InitCollisionObject(NiNode *apNode, bool abValue, NiCollisionGroup *apCollisionGroup) {
    if (data.pObjectReference->GetFormTypeAsChar() == 34) {
        TESModel *pTESModel = GetTESModel();
        if (pTESModel)
            pTESModel->QModelAsFixedString().QLength();
    }
}

TESObjectREFR *TESObjectREFR::FindReferenceFor3D(NiAVObject *apAVObjectIn) {
    TESObjectREFR *pretref = 0;
    NiAVObject *p1stPerson = 0;
    if (pPlayer)
        p1stPerson = pPlayer->Get3D(true);
    for (; apAVObjectIn && !pretref; apAVObjectIn = apAVObjectIn->GetParent()) {
        if (apAVObjectIn == p1stPerson)
            return pPlayer;
        if (apAVObjectIn->QTopFadeNode()) {
            BSFadeNode *pfadenode = apAVObjectIn->IsFadeNode();
            if (pfadenode) {
                pretref = reinterpret_cast<TESObjectREFR *>(pfadenode->QUserData());
                if (pretref) {
                    if (pretref->GetObjectReference() && pretref->GetObjectReference()->GetFormTypeAsChar() == AMMO_ID) {
                        TESObjectREFR *pparentref = FindReferenceFor3D(apAVObjectIn->GetParent());
                        if (pparentref)
                            pretref = pparentref;
                    }
                    return pretref;
                }
            }
        }
    }
    return pretref;
}

NiMatrix3 &TESObjectREFR::GetOrientation(NiMatrix3 &arRot) const {
    if (GetFormTypeAsChar() == ACHR_ID ? this : 0) {
        bool bUseFull = ActorUtils::IsImmobile(*this);
        if (!bUseFull) {
            const TESObjectREFR *pActor = GetFormTypeAsChar() == ACHR_ID ? this : 0;
            if (pActor)
                bUseFull = CheckFormFlags(0x200);
        }
        if (bUseFull)
            arRot.FromEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
        else
            arRot.FromEulerAnglesZXY(data.Angle.z, 0.0f, 0.0f);
    } else {
        arRot.FromEulerAnglesXYZ(data.Angle.x, data.Angle.y, data.Angle.z);
    }
    return arRot;
}

void TESObjectREFR::SetOrientation(const NiMatrix3 &arRot) {
    if (GetFormTypeAsChar() == 65 ? this : 0)
        arRot.ToEulerAnglesZXY(data.Angle.z, data.Angle.x, data.Angle.y);
    else
        arRot.ToEulerAnglesXYZ(data.Angle.x, data.Angle.y, data.Angle.z);
}

void TESObjectREFR::SetOrientationSlow(const NiMatrix3 &arRot) {
    if (GetFormTypeAsChar() == 65 ? this : 0)
        arRot.SlowToEulerAngleZXY(data.Angle);
    else
        arRot.SlowToEulerAngleXYZ(data.Angle);
}

void TESObjectREFR::GetTransform(NiTransform &arOutTransform) const {
    GetOrientation(arOutTransform.m_Rotate);
    arOutTransform.m_Translate.x = data.Location.x;
    arOutTransform.m_Translate.y = data.Location.y;
    arOutTransform.m_Translate.z = data.Location.z;
    arOutTransform.m_fScale = GetScale();
}

void TESObjectREFR::SetWantsDelete(bool abVal) {
    SetInGameFormFlags(1, abVal);
    if (abVal && IsCreated())
        BGSLocation::ClearCreatedRef(*this);
}

bool TESObjectREFR::ShouldBackgroundClone() const {
    return tes->IsCellLoaded(pParentCell, false);
}

bool TESObjectREFR::IsReadyForAttach(const IO_TASK_PRIORITY &arIO_TASK_PRIORITY) const {
    return true;
}

unsigned int TESObjectREFR::GetModelLength() const {
    TESModel *pTESModel = GetTESModel();
    if (pTESModel)
        return pTESModel->QModelAsFixedString().QLength();
    return 0;
}

float TESObjectREFR::GetModelBoundSize() const {
    if (data.pObjectReference)
        return data.pObjectReference->GetBoundSize();
    return 1.0f;
}

float TESObjectREFR::GetModelBoundXYSize() const {
    if (data.pObjectReference)
        return data.pObjectReference->GetBoundXYSize();
    return 1.0f;
}

TESRace *TESObjectREFR::GetVisualsRace() const {
    TESBoundObject *pBoundObject = data.pObjectReference;
    if (pBoundObject) {
        if (pBoundObject->GetFormTypeAsChar() == 45)
            return reinterpret_cast<TESRace *>(static_cast<TESObjectLIGH *>(pBoundObject)->QGodRays());
        return 0;
    }
    return 0;
}

void TESObjectREFR::RemoveWeapon(const BGSObjectInstanceT<TESObjectWEAP> &arObjectInstanceT, BGSEquipIndex aEquipIndex, bool abValue) {}

void TESObjectREFR::MarkAsDeleted() {
    SetDelete(true);
    SetAltered(true);
    Set3D(0, true);
}

bool TESObjectREFR::Is3DCritical() const {
    return (!(GetFormTypeAsChar() == 65 ? this : 0)) ? true : false;
}

bool TESObjectREFR::IsWorkshopNPC() const {
    return HasKeyword(static_cast<const BGSKeyword *>(WNPC_Command_KW.QForm()), 0) ||
        HasKeyword(static_cast<const BGSKeyword *>(WNPC_Caravan_KW.QForm()), 0) ||
        HasKeyword(static_cast<const BGSKeyword *>(WNPC_Move_KW.QForm()), 0);
}

bool TESObjectREFR::HasKeyword(const BGSKeyword *apKeyword, const TBO_InstanceData *apData) const {
    bool bHasKeywordHelper = HasKeywordHelper(apKeyword, apData);
    if (apKeyword)
        return spExtraList->ApplyKeywordOverrides(*apKeyword, bHasKeywordHelper);
    return bHasKeywordHelper;
}

void TESObjectREFR::CollectAllKeywords(BSScrapArray<const BGSKeyword *> &arOutKeywordA, const TBO_InstanceData *apData) const {
    auto collectorfunc = [&arOutKeywordA](const BGSKeyword *apKeyword) -> BSContainer::ForEachResult {
        if (apKeyword)
            AddUnique(arOutKeywordA, apKeyword);
        return BSContainer::Continue;
    };

    const TBO_InstanceData *pdata = apData ? apData : GetInstanceData();
    BGSKeywordForm *pbasekeywords = pdata ? pdata->GetKeywordData() : nullptr;
    if (!pbasekeywords)
        pbasekeywords = BGSKeywordForm::GetFormAsKeywordForm(GetObjectReference());
    if (pbasekeywords)
        pbasekeywords->ForEachKeyword(collectorfunc);

    ExtraAliasInstanceArray *pextra = static_cast<ExtraAliasInstanceArray *>(QExtra().GetExtraData(EXTRA_ALIAS_INSTANCE_ARRAY));
    if (pextra) {
        unsigned int uicount = pextra->QAliasArray().QSize();
        for (unsigned int i = 0; i < uicount; ++i) {
            const BGSRefAlias *palias = pextra->QAliasArray().GetAt(i).pAlias;
            if (palias)
                palias->ForEachKeyword(collectorfunc);
        }
    }

    QExtra().ApplyKeywordOverrides(arOutKeywordA);
}

void TESObjectREFR::ModifyKeyword(const BGSKeyword *apKeyword, bool aAddKeyword) {
    if (aAddKeyword)
        AddKeyword(apKeyword);
    else
        RemoveKeyword(apKeyword);
}

const BGSKeyword *TESObjectREFR::CheckKeywordAttraction(const TESObjectREFR &arCheckRef) const {
    const BGSKeyword *pattractKeyword = nullptr;
    if (CheckInGameFormFlags(32) && arCheckRef.CheckInGameFormFlags(32)) {
        BSScrapArray<const BGSKeyword *> keywordA;
        CollectAllKeywords(keywordA, nullptr);
        keywordA.ForEach([&](const BGSKeyword *apKey) -> BSContainer::ForEachResult {
            BSContainer::ForEachResult eresult = BSContainer::Continue;
            if (apKey && apKey->CheckInGameFormFlags(32) && !QExtra().QAttractionKeywordIgnored(apKey) && arCheckRef.HasKeyword(apKey, nullptr)) {
                eresult = BSContainer::Stop;
                pattractKeyword = apKey;
            }
            return eresult;
        });
    }
    return pattractKeyword;
}

bool TESObjectREFR::HasEffectKeyword(BGSKeyword *apKeyword) {
    MagicTarget *pMagicTarget = GetMagicTarget();
    if (pMagicTarget)
        return pMagicTarget->HasEffectWithKeyword(apKeyword, 0);
    return false;
}

bool TESObjectREFR::DoesFloat() const {
    return false;
}

bool TESObjectREFR::GetLight(REFR_LIGHT &arLightOut) const {
    return spExtraList->GetLight(arLightOut);
}

bool TESObjectREFR::HasLight() const {
    return spExtraList->HasExtra(41);
}

void TESObjectREFR::SetLightState(NiAVObject *apObj, bool abStateOn) {
    if (apObj) {
        NiAVObject *pObjectByName = BSUtilities::GetObjectByName(apObj, FixedStrings::strLightOff, true, true);
        if (pObjectByName)
            pObjectByName->SetAppCulled(abStateOn);
        NiAVObject *pObjectByName2 = BSUtilities::GetObjectByName(apObj, FixedStrings::strLightOn, true, true);
        if (pObjectByName2)
            pObjectByName2->SetAppCulled(!abStateOn);
        if (apObj->QTopFadeNode()) {
            BSFadeNode *pFadeNode = apObj->IsFadeNode();
            if (pFadeNode)
                pFadeNode->UpdateGeomArray(0xFFFFFFFF);
        }
    }
}

bool TESObjectREFR::GetSpellEffectLight(REFR_LIGHT &arLightData) const {
    return spExtraList->GetSpellEffectLight(arLightData);
}

bool TESObjectREFR::HasSpellEffectLight() const {
    return spExtraList->HasExtra(63);
}

NiPoint3 TESObjectREFR::GetStartingAngle() {
    return spExtraList->GetStartingAngle(this);
}

NiPoint3 TESObjectREFR::GetStartingLocation() {
    return spExtraList->GetStartingLocation(this);
}

unsigned int TESObjectREFR::GetActionFlag() {
    return spExtraList->GetActionFlag();
}

bool TESObjectREFR::GetAction(OBJECT_ACTION type) const {
    return spExtraList->GetAction(type);
}

void TESObjectREFR::SetActionFlag(OBJECT_ACTION type) {
    spExtraList->SetActionFlag(type);
}

void TESObjectREFR::SetActionRef(TESObjectREFR *apRefIn) {
    spExtraList->SetActionRef(apRefIn);
}

TESObjectREFR *TESObjectREFR::GetActionRef() {
    return spExtraList->GetActionRef();
}

void TESObjectREFR::SetDismembered(BGSBodyPartDefs::LIMB_ENUM aeLimb, const BGSObjectInstance &arDeathObject,
                                   BGSBodyPartDefs::CAUSE_OF_DEATH aeDeath, BGSBodyPartDefs::LIMB_ENUM aeLastHitLimb, bool abExplodedLimb,
                                   const BSFixedString &arSeverRoot, float afOffset) {
    ExtraDismemberedLimbs *pAddDismembermentExtra = spExtraList->AddDismembermentExtra();
    if (aeLimb != BGSBodyPartDefs::LIMB_NONE)
        pAddDismembermentExtra->Dismember(this, aeLimb, abExplodedLimb, arSeverRoot, afOffset);
    pAddDismembermentExtra->eCauseofDeath = aeDeath;
    pAddDismembermentExtra->pDeathObject = arDeathObject.QObject();
    pAddDismembermentExtra->eLastHitLimb = aeLimb == BGSBodyPartDefs::LIMB_NONE ? aeLastHitLimb : aeLimb;
    AddChange(0x20000);
}

void TESObjectREFR::SetLimbRemoved(BGSBodyPartDefs::LIMB_ENUM aeLimb, bool abRemoved) {
    ExtraDismemberedLimbs *pDismembermentExtra = spExtraList->GetDismembermentExtra();
    if (pDismembermentExtra)
        pDismembermentExtra->RemoveLimb(aeLimb, abRemoved);
}

void TESObjectREFR::SetDismembermentAppliedTo3D(BGSBodyPartDefs::LIMB_ENUM aeLimb) {
    ExtraDismemberedLimbs *pDismembermentExtra = spExtraList->GetDismembermentExtra();
    if (pDismembermentExtra && aeLimb != BGSBodyPartDefs::LIMB_NONE)
        pDismembermentExtra->AppliedTo3D |= 1 << aeLimb;
}

BGSBodyPartDefs::CAUSE_OF_DEATH TESObjectREFR::GetCauseofDeath() {
    ExtraDismemberedLimbs *pDismembermentExtra = spExtraList->GetDismembermentExtra();
    if (pDismembermentExtra)
        return pDismembermentExtra->eCauseofDeath;
    return BGSBodyPartDefs::CAUSE_OF_DEATH_NONE;
}

TESForm *TESObjectREFR::GetDeathObject() {
    ExtraDismemberedLimbs *pDismembermentExtra = spExtraList->GetDismembermentExtra();
    if (pDismembermentExtra)
        return pDismembermentExtra->pDeathObject;
    return 0;
}

BGSBodyPartDefs::LIMB_ENUM TESObjectREFR::GetLastHitLimb() {
    ExtraDismemberedLimbs *pDismembermentExtra = spExtraList->GetDismembermentExtra();
    if (pDismembermentExtra)
        return pDismembermentExtra->eLastHitLimb;
    return BGSBodyPartDefs::LIMB_NONE;
}

const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &TESObjectREFR::GetCurrentBiped() const {
    return GetBiped();
}

void TESObjectREFR::SetBiped(const BSTSmartPointer<BipedAnim, BSTSmartPointerIntrusiveRefCount> &aspBiped) {}

void TESObjectREFR::AddWornOutfit(BGSOutfit *apOutfit, bool abQueueItem) {
    AddWornOutfitImpl(apOutfit, abQueueItem);
}

void TESObjectREFR::DoTrap(TrapEntry *apTrapEntry, TargetEntry *apTargetEntry) {}

void TESObjectREFR::DoTrap(TrapData &arTrapData) {}

TESBoundObject *TESObjectREFR::GetOriginalObjectReference() const {
    TESActorBase *pLevCreaOriginalBase = spExtraList->GetLevCreaOriginalBase();
    if (!pLevCreaOriginalBase)
        return data.pObjectReference;
    return pLevCreaOriginalBase;
}

void TESObjectREFR::SetObjectReference(TESBoundObject *apObject) {
    data.pObjectReference = apObject;
    SetDestructible(BGSDestructibleObjectForm::IsDestructible(apObject));
}

void TESObjectREFR::SetAngleOnReferenceX(float afx) {
    if (afx == data.Angle.x)
        return;
    EnsureStartingPosition();
    LOADED_REF_DATA *pLOADED_REF_DATA = pLoadedData;
    data.Angle.x = afx;
    if (!pLOADED_REF_DATA) {
        AddChange(2);
        return;
    }
    unsigned char flag = pLOADED_REF_DATA->iFlags >> 4;
    if (flag & 1)
        return;
    if (!AddChange(2))
        return;
    pLoadedData->iFlags |= 0x10;
}

void TESObjectREFR::SetLocationOnReferenceZ(float afZ) {
    NiPoint3 kPoint3(data.Location.x, data.Location.y, afZ);
    SetLocationOnReference(kPoint3);
}

void TESObjectREFR::MoveToStartingLocation() {
    ExtraStartingPosition *pExtraData = static_cast<ExtraStartingPosition *>(spExtraList->GetExtraData(EXTRA_STARTINGPOSITION));
    if (pExtraData) {
        SetAngleOnReference(pExtraData->startPosition.rot);
        SetLocationOnReference(pExtraData->startPosition.pos);
    }
}

void TESObjectREFR::GetStartingPosition(NiPoint3 &arOutLoc) const {
    BSExtraData *pExtraData = spExtraList->GetExtraData(14);
    if (pExtraData)
        arOutLoc = static_cast<ExtraStartingPosition *>(pExtraData)->startPosition.pos;
}

void TESObjectREFR::ForceEditorLocation(BGSLocation *apLocation) {
    spExtraList->SetEditorLocation(apLocation);
}

void TESObjectREFR::QuickRelease(const MagicUtilities::QuickReleaseParameters &arParams) {
    TaskQueueInterface::GetInstance()->QueueQuickRelease(this, arParams);
}

bool TESObjectREFR::ClampToGround() {
    if (pParentCell) {
        NiPoint3 kPoint3(data.Location.x, data.Location.y, data.Location.z);
        float fValue;
        if (pParentCell->GetLandHeight(kPoint3, fValue)) {
            kPoint3.z = fValue;
            SetLocationOnReference(kPoint3);
            return true;
        }
        return false;
    }
    return false;
}

void TESObjectREFR::FilteredAddObject(bhkNPCollisionObject *apCollision, bhkWorldNS::ObjectRecData &arData) {
    if (!bPreventHavokAddAll.uValue.b) {
        bool badd = true;
        if (bPreventHavokAddClutter.uValue.b && apCollision) {
            NiAVObject *p3D = apCollision->GetSceneGraphObject();
            NiPointer<TESObjectREFR> spref(FindReferenceFor3D(p3D));
            if (spref && spref->GetObjectReference() && TESContainer::ContainerCanHoldType(spref->GetObjectReference()->GetFormType())) {
                badd = false;
                TESBoundObject *light = 0;
                if (spref->GetObjectReference()->GetFormType() == LIGH_ID)
                    light = spref->GetObjectReference();
                if (light && !static_cast<TESObjectLIGH *>(light)->GetCanCarry())
                    badd = true;
                if (!badd) {
                    p3D->SetFlags(p3D->QFlags() & ~0x6);
                    p3D->SetFlags(p3D->QFlags() | 0x10);
                    arData.bRecurse = false;
                }
            }
        }
        if (badd)
            bhkWorld::AddObject(apCollision, arData);
    } else {
        NiAVObject *sceneObject = apCollision->GetSceneGraphObject();
        sceneObject->SetFlags(sceneObject->QFlags() & ~0x6);
        sceneObject->SetFlags(sceneObject->QFlags() | 0x10);
        arData.bRecurse = false;
    }
}

namespace {

bool DoAttachedModsHavePhysicsRec(NiAVObject &arObj, const bool aUnderModChild) {
    const bool underModChildren = aUnderModChild || BSConnectPoint::Children::Find(&arObj) != nullptr;
    bhkNPCollisionObject *pcolObj = bhkNPCollisionObject::GetbhkNPCollisionObject(&arObj);
    if (underModChildren && pcolObj && !pcolObj->IsCompoundBody())
        return true;

    bool bfoundPhysicsUnderChild = false;
    NiNode *pnode = arObj.IsNode();
    if (pnode) {
        pnode->ForEachChild([&](NiAVObject *apChild) -> BSContainer::ForEachResult {
            if (apChild)
                bfoundPhysicsUnderChild = DoAttachedModsHavePhysicsRec(*apChild, underModChildren);
            return bfoundPhysicsUnderChild ? BSContainer::Stop : BSContainer::Continue;
        });
    }
    return bfoundPhysicsUnderChild;
}

bool DoAttachedModsHavePhysics(NiAVObject &arRoot) {
    return DoAttachedModsHavePhysicsRec(arRoot, false);
}

}  // namespace

bool TESObjectREFR::CheckAndAddHavokChangeFlag(NiAVObject *) {
    return false;
}

void TESObjectREFR::SaveRagDollData() {
    if (Get3D())
        spExtraList->SetRagDollData(this);
}

NiAVObject *TESObjectREFR::GetFullyLoaded3D() const {
    if (pLoadedData)
        return pLoadedData->m_spData3D;
    return 0;
}

void TESObjectREFR::BeginDeferredTransChangeCallback(BSScrapArray<BSTTuple<NiPointer<bhkNPCollisionObjectBase>,
                                                     unsigned int> > &arDeferredCallbacksA) {
    BSASSERT(0x331B, !DeferTransChange::pCallbackCmdA,
        "Command array already set.  FinishDeferredTransChangeCallback needs to matched with every call to Begin.");
    DeferTransChange::pCallbackCmdA = &arDeferredCallbacksA;
}

bool TESObjectREFR::HasNonStartsEnabledAlias() const {
    BSExtraData *pExtraData = spExtraList->GetExtraData(136);
    return pExtraData && static_cast<ExtraAliasInstanceArray *>(pExtraData)->HasNonStartsEnabledAlias();
}

bool TESObjectREFR::RemoveSounds(NiNode *apNode) {
    bool breturnVal = false;
    if (!apNode)
        return false;
    if (apNode->QHasMovingSound()) {
        BSAudioManager::QInstance().StopMovingSounds(apNode, 0.0f, 0);
        breturnVal = true;
    }
    for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
        NiAVObject *pobj = apNode->GetAt(n);
        if (pobj) {
            NiNode *pnode = pobj->IsNode();
            if (pnode)
                RemoveSounds(pnode);
        }
    }
    return breturnVal;
}

bool TESObjectREFR::RemoveAddonNodes(NiNode *apNode) {
    if (!apNode)
        return false;

    bool baddonRemoved = false;
    if (NiIsKindOf(BSValueNode, apNode)) {
        bhkWorld::RemoveObjects(apNode, true, true);

        BGSAddonNode *paddonNode = TESDataHandler::QInstance().GetAddonNode(static_cast<BSValueNode *>(apNode)->QValue());
        if (paddonNode) {
            if (paddonNode->GetLight()) {
                BSVisit::TraverseScenegraphAVObjects(apNode, [](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                    if (apObj) {
                        NiLight *ptestLight = apObj->IsLight();
                        if (ptestLight)
                            BSShaderManager::GetShadowSceneNode(0)->RemoveLight(ptestLight);
                    }
                    return BSVisit::Continue;
                });
            }
            if (paddonNode->GetModelLength() && apNode->GetChildCount()) {
                TaskQueueInterface::GetInstance()->QueueNodeRemoveAllChildren(apNode);
                baddonRemoved = true;
            }
        }
    }

    for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
        NiAVObject *pobj = apNode->GetAt(n);
        if (pobj) {
            NiNode *pnode = pobj->IsNode();
            if (pnode)
                RemoveAddonNodes(pnode);
        }
    }
    return baddonRemoved;
}

bool TESObjectREFR::HasAddonNodes(NiNode *apNode) {
    if (!apNode)
        return false;
    for (const NiRTTI *pkTmp = apNode->GetRTTI(); pkTmp; pkTmp = pkTmp->GetBaseRTTI()) {
        if (pkTmp == &BSValueNode::ms_RTTI) {
            if (apNode->GetChildCount())
                return true;
            break;
        }
    }
    for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
        NiAVObject *pobj = apNode->GetAt(n);
        if (!pobj)
            continue;
        NiNode *pnode = pobj->IsNode();
        if (!pnode)
            continue;
        if (HasAddonNodes(pnode))
            return true;
    }
    return false;
}

CullAddonsFunctor::CullAddonsFunctor(bool abCull) : bCull(abCull) {}

BSVisit::BSVisitControl CullAddonsFunctor::operator()(NiNode *apNode) {
    if (apNode && NiIsKindOf(BSValueNode, apNode)) {
        apNode->SetAppCulled(bCull);
        return BSVisit::SkipChildren;
    }
    return BSVisit::Continue;
}

void TESObjectREFR::CullAddonNodes(NiNode *apNode, bool abCull) {
    CullAddonsFunctor cullAddons(abCull);
    BSVisit::TraverseScenegraphNodes(apNode, cullAddons);
}

// The lights of addons that are off until something switches them on, such as an effect.
void TESObjectREFR::ShowDefaultOffAddonLights(NiNode *apNode, bool abShow, bool abForceShadowsOff) {
    if (apNode) {
        if (NiIsKindOf(BSValueNode, apNode)) {
            BGSAddonNode *paddonNode = TESDataHandler::QInstance().GetAddonNode(static_cast<BSValueNode *>(apNode)->QValue());
            if (paddonNode) {
                TESObjectLIGH *plightForm = paddonNode->GetLight();
                if (plightForm && plightForm->GetOffByDefault() && !plightForm->GetModelLength()) {
                    NiLight *ptestLight = nullptr;
                    if (abShow) {
                        BSVisit::TraverseScenegraphAVObjects(apNode, [&ptestLight](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                            ptestLight = apObj ? apObj->IsLight() : nullptr;
                            return ptestLight ? BSVisit::Stop : BSVisit::Continue;
                        });
                        if (!ptestLight) {
                            plightForm->GenDynamic(nullptr, apNode, true, true, false, nullptr, 0.0f, abForceShadowsOff);
                            BSVisit::TraverseScenegraphAVObjects(apNode, [](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                                apObj->SetAppCulled(false);
                                return BSVisit::Continue;
                            });
                        }
                    } else {
                        BSVisit::TraverseScenegraphAVObjects(apNode, [&ptestLight](NiAVObject *apObj) -> BSVisit::BSVisitControl {
                            ptestLight = apObj ? apObj->IsLight() : nullptr;
                            return ptestLight ? BSVisit::Stop : BSVisit::Continue;
                        });
                        if (ptestLight) {
                            ShadowSceneNode *pnode = BSShaderManager::GetShadowSceneNode(0);
                            if (pnode)
                                pnode->RemoveLight(ptestLight);
                            TaskQueueInterface::GetInstance()->QueueNodeDetach(ptestLight);
                        }
                        BSVisit::TraverseScenegraphNodes(apNode, [](NiNode *apUnderNode) -> BSVisit::BSVisitControl {
                            apUnderNode->SetAppCulled(true);
                            return BSVisit::Continue;
                        });
                    }
                }
            }
        }

        for (unsigned int n = 0; n < apNode->GetArrayCount(); ++n) {
            NiAVObject *pobj = apNode->GetAt(n);
            if (pobj) {
                NiNode *pnode = pobj->IsNode();
                if (pnode)
                    ShowDefaultOffAddonLights(pnode, abShow, abForceShadowsOff);
            }
        }
    }
}

void TESObjectREFR::MoveHavok(bool abForceRec) {
    bhkNPCollisionObject::ResetSim(Get3D(), abForceRec);
}

void TESObjectREFR::SetLastFinishedSequence(const char *apSequenceName) {
    if (!pSaveLoadGame->GetSaveGameLoading() || !spExtraList->GetLastFinishedSequence())
        spExtraList->SetLastFinishedSequence(apSequenceName);
}

BGSVoiceType *TESObjectREFR::GetVoiceType() const {
    BGSVoiceType *pForcedVoiceType = spExtraList->GetForcedVoiceType();
    if (!pForcedVoiceType) {
        BGSVoiceType *pOverrideVoiceType = spExtraList->GetOverrideVoiceType();
        if (!pOverrideVoiceType)
            return data.pObjectReference->GetObjectVoiceType();
        return pOverrideVoiceType;
    }
    return pForcedVoiceType;
}

void TESObjectREFR::PauseCurrentDialogue() {
    ExtraSayToTopicInfo *psayextra = spExtraList->GetSayToExtra();
    if (psayextra) {
        BSSoundHandle handle = psayextra->SoundHandle;
        if (handle.IsValid() || psayextra->fVoiceTimer > 0.0f)
            handle.Pause();
        psayextra->bVoicePaused = true;
    }
}

void TESObjectREFR::ResumeCurrentDialogue() {
    ExtraSayToTopicInfo *psayextra = spExtraList->GetSayToExtra();
    if (psayextra) {
        BSSoundHandle handle = psayextra->SoundHandle;
        if (handle.IsValid() || psayextra->fVoiceTimer > 0.0f)
            handle.Play();
        psayextra->bVoicePaused = false;
    }
}

TESTopicInfo *TESObjectREFR::GetTopicInfoForPlayerGreeting() {
    TESTopicInfo *aptopicinfo = 0;
    BGSDialogueBranch *pbranch = GetExclusiveBranch();
    if (!pbranch) {
        TESTopicInfo *pplayergreetinfo = BGSStoryTeller::QInstance().GetRunningQuestTopicInfo(DT_MISCELLANEOUS, DST_MISC_GREETING, this,
            pPlayer, 0, 0, 0);
        TESTopicInfo *pgreetinfo = BGSStoryTeller::QInstance().GetRunningQuestTopicInfo(DT_MISCELLANEOUS, DST_MISC_GREETING, pPlayer,
            this, 0, 0, 0);
        if (pplayergreetinfo && (!pgreetinfo
            || pgreetinfo->pParentTopic->GetOwnerQuest()->GetPriority() <= pplayergreetinfo->pParentTopic->GetOwnerQuest()->GetPriority()))
            aptopicinfo = pplayergreetinfo;
        else
            aptopicinfo = BGSStoryTeller::QInstance().GetRunningQuestTopicInfo(DT_MISCELLANEOUS, DST_MISC_HELLO, this, pPlayer, 0, 0, 0);
    } else {
        TESTopic *ptopic = pbranch->QStartingTopic();
        bool bDispositionFailure = false;
        if (ptopic)
            aptopicinfo = ptopic->GetMatchingInfo(bDispositionFailure, this, pPlayer, false, 0, 0, 0);
    }
    return aptopicinfo;
}

void TESObjectREFR::SayToCallBack(void *apRef, bool abSucceeded) {
    TESForm *pform = GetFormByNumericID(reinterpret_cast<unsigned int>(apRef));
    if (!pform)
        return;
    TESObjectREFR *pref = static_cast<TESObjectREFR *>(pform->IsReference());
    if (!pref)
        return;
    void *c = pref->spExtraList->GetSayToExtra();
    if (!c)
        return;
    ExtraSayToTopicInfo *psayextra = static_cast<ExtraSayToTopicInfo *>(c);
    if (abSucceeded)
        psayextra->bVoiceDone = true;
    else
        psayextra->fVoiceTimer = fSubtitleSpeechDelay.uValue.f;
}

void TESObjectREFR::DamageObject(const BGSDamageType &arDamageType, float afDamage, bool abSelfDamage) {
    DamageObject(arDamageType.QResistance(), afDamage, abSelfDamage);
}

namespace {

void StopLoopingSoundOnRefr(TESObjectREFR &arRef, unsigned short aFadeMS) {
    BSSoundHandle handle;
    if (arRef.QExtra().GetSound(handle)) {
        if (handle.IsValid()) {
            if (handle.IsEnvelopeLoop())
                handle.Release(false);
            else
                handle.FadeOutAndRelease(aFadeMS);
        }
        arRef.QExtra().RemoveExtra(EXTRA_SOUND);
    }
}

}  // namespace

namespace RefrAudioUtils {

void ControlParentedMarkers(TESObjectREFR &arRef, bool aActivate, bool aImmediate) {
    unsigned short uiValue;
    if (aImmediate)
        uiValue = 0;
    else
        uiValue = uiParentedMarkerSoundFadeTimeMS.uValue.i;
    if (aActivate) {
        StartLoopingSoundOnRefr(arRef, uiValue);
        TESAudio::RegisterRepeaterRef(arRef);
    } else {
        StopLoopingSoundOnRefr(arRef, uiValue);
        TESAudio::UnregisterRepeaterRef(arRef);
    }
}

RefrLoopingSoundEntry::RefrLoopingSoundEntry(const BGSSoundDescriptorForm *apSound, float aMaxDistSq, bool aActive) : pSound(apSound),
                                             MaxDistSq(aMaxDistSq), Active(aActive) {}

}  // namespace RefrAudioUtils

void RefrAudioUtils::UpdateRefrLoopingSounds() {
    BSAutoLock<BSSpinLock> l(RefrLoopLock);
    RefrLoopingSoundMap.ConditionalRemove([](BSPointerHandle<TESObjectREFR> aRefHndl, const BSTSmartPointer<RefrLoopingSoundEntry> &arEntry, bool &arRemove) -> BSContainer::ForEachResult {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(aRefHndl);
        if (spref) {
            float fdistSq = BSAudioManager::QInstance().GetListenerDistanceSq(spref->GetLocationOnReference());
            if (arEntry->Active && fdistSq > arEntry->MaxDistSq) {
                StopLoopingSoundOnRefr(*spref, static_cast<unsigned short>(uiDefaultReferenceSoundFadeTimeMS.UInt()));
                arEntry->Active = false;
            } else if (!arEntry->Active && fdistSq <= arEntry->MaxDistSq) {
                StartLoopingSoundOnRefr(*spref, 0);
                arEntry->Active = true;
            }
        } else {
            arRemove = true;
        }
        return BSContainer::Continue;
    });
}

void RefrAudioUtils::RevertRefrLoopingSounds() {
    BSAutoLock<BSSpinLock> l(RefrLoopLock);
    RefrLoopingSoundMap.ClearEach([](BSPointerHandle<TESObjectREFR> aRefHndl, const BSTSmartPointer<RefrLoopingSoundEntry> &) -> BSContainer::ForEachResult {
        BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(aRefHndl);
        if (spref)
            StopLoopingSoundOnRefr(*spref, 0);
        return BSContainer::Continue;
    }, true);
}

void TESObjectREFR::ReleasePhantom() {}

void TESObjectREFR::CullChildMarkers(bool abCull) {
    CullChildMarkersOn3D(Get3D(), abCull);
}

void TESObjectREFR::AddWaterRefToWaterSystem() {
    if (!IsWater() || !Get3D())
        return;
    bool bAdded = pLoadedData ? pLoadedData->iFlags & 8 ? true : false : false;
    if (bAdded)
        return;
    TESBoundObject *pBase = GetObjectReference();
    bool bFlag = IsWater() ? static_cast<TESObjectACTI *>(GetObjectReference())->QIsProceduralWater() : false;
    TESWaterSystem::QInstance().AddWaterRecurse(Get3D(), pBase->GetWaterType(), FLT_MAX, 0,
        static_cast<TESObjectACTI *>(pBase)->QNoDisplacement(), bFlag);
    if (pLoadedData)
        pLoadedData->iFlags |= 8;
    if (UsesStaticVisibility(0)) {
        unsigned int uiID = GetFormID();
        BSPreCulledObjects::UpdateIDto3DMap(uiID, Get3D());
    }
}

void TESObjectREFR::RemoveWaterRefFromWaterSystem() {
    if (IsWater() && (pLoadedData ? pLoadedData->iFlags & 8 ? true : false : false)) {
        TESWaterSystem::QInstance().RemoveWaterRecurse(Get3D());
        if (pLoadedData)
            pLoadedData->iFlags &= ~0x8;
        BSPreCulledObjects::UpdateIDto3DMap(GetFormID(), 0);
    }
}

void TESObjectREFR::SetUnderwater(bool abVal) {
    if (pLoadedData) {
        pLoadedData->iUnderwaterCount += abVal ? 1 : -1;
        if (pLoadedData->iUnderwaterCount < 0)
            pLoadedData->iUnderwaterCount = 0;
        if (!(GetFormTypeAsChar() == 65 ? this : 0) && data.pObjectReference->GetFormTypeAsChar() != 32 &&
            pLoadedData->iUnderwaterCount < 2)
            SetInPlaceableWater(pLoadedData->iUnderwaterCount != 0);
    }
}

bool TESObjectREFR::GetInaccessible() const {
    bool bResult = false;
    if (data.pObjectReference->GetFormTypeAsChar() == 32 && (GetFormFlags() & 0x100) != 0)
        bResult = true;
    return bResult;
}

bool TESObjectREFR::GetIsHiddenDoor() {
    bool bResult = false;
    if (data.pObjectReference->GetFormTypeAsChar() == 32 && (GetFormFlags() & 0x40) != 0)
        bResult = true;
    return bResult;
}

bool TESObjectREFR::GetIgnoredBySandbox() const {
    return data.pObjectReference->GetIgnoredBySandbox() || spExtraList->GetIgnoredBySandbox();
}

void TESObjectREFR::SetIgnoredBySandbox(bool abVal) {
    spExtraList->SetIgnoredBySandbox(abVal);
}

bool TESObjectREFR::IsChild() const {
    return false;
}

bool TESObjectREFR::IsCellLoaded() const {
    if (!pParentCell)
        return false;
    return tes->IsCellLoaded(pParentCell, false);
}

bool TESObjectREFR::IsCellAttached() const {
    if (!pParentCell)
        return false;
    return tes->IsCellLoaded(pParentCell, true);
}

bool TESObjectREFR::HasAlias() const {
    return spExtraList->GetExtraAliasInstanceArray() != 0;
}

void TESObjectREFR::AddQuestAlias(TESQuest *apQuest, const BGSRefAlias *apAlias,
                                  const BSTArray<TESPackage *, BSTArrayHeapAllocator> *apPackArrayA) {
    AddChange(-2147483648);
    spExtraList->AddAliasToExtraInstanceArray(apQuest, apAlias, apPackArrayA);
}

void TESObjectREFR::ForEachAlias(TESObjectREFRDef::IAliasFunctor &arkFunctor) const {
    spExtraList->ForEachAliasInExtraInstanceArray(arkFunctor);
}

BGSAnimationSequencer *TESObjectREFR::GetSequencer() const {
    BSExtraData *pExtraData = spExtraList->GetExtraData(141);
    if (pExtraData)
        return static_cast<ExtraAnimationSequencer *>(pExtraData)->QSequencer();
    return 0;
}

BSPointerHandle<TESObjectREFR> TESObjectREFR::GetHandle() {
    return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetHandle(this);
}

void TESObjectREFR::SaveGameTest() {
    if (GetLock())
        UnLock();
}

BGSDialogueBranch *TESObjectREFR::GetExclusiveBranch() const {
    ExtraSayToTopicInfo *pSayToExtra = spExtraList->GetSayToExtra();
    if (pSayToExtra)
        return pSayToExtra->pExclusiveBranch;
    return 0;
}

void TESObjectREFR::SetExclusiveBranch(BGSDialogueBranch *apExclusiveBranch) {
    ExtraSayToTopicInfo *pSayToExtra = spExtraList->GetSayToExtra();
    if (pSayToExtra)
        pSayToExtra->pExclusiveBranch = apExclusiveBranch;
}

void TESObjectREFR::Speak(TESTopic *apTopic, BGSSoundOutput *apOutputModel) {
    BSSoundHandle hSoundHandle;
    VoiceSoundFunction(hSoundHandle, apTopic, 0, apOutputModel, 0);
}

void TESObjectREFR::SetCurrentSceneActionComplete(SCENE_ACTION_TYPE aeType) {
    BGSScene *pCurrentScene = GetCurrentScene();
    if (pCurrentScene)
        pCurrentScene->SetCurrentActionComplete(this, aeType);
}

void TESObjectREFR::SetSceneDialogueActionsComplete() {
    BGSScene *pCurrentScene = GetCurrentScene();
    if (pCurrentScene)
        pCurrentScene->SetCurrentActionComplete(this, SAT_DIALOGUE);
    BGSScene *pCurrentScene2 = GetCurrentScene();
    if (pCurrentScene2)
        pCurrentScene2->SetCurrentActionComplete(this, SAT_NPC_RESPONSE_DIALOGUE);
    BGSScene *pCurrentScene3 = GetCurrentScene();
    if (pCurrentScene3)
        pCurrentScene3->SetCurrentActionComplete(this, SAT_RADIO);
    BGSScene *pCurrentScene4 = GetCurrentScene();
    if (pCurrentScene4)
        pCurrentScene4->SetCurrentActionComplete(this, SAT_PLAYER_DIALOGUE);
}

BGSScene *TESObjectREFR::GetCurrentScene() const {
    return spExtraList->GetSceneExtra();
}

BIPED_OBJECT TESObjectREFR::GetBodyObject() {
    if (data.pObjectReference && data.pObjectReference->GetFormTypeAsChar() == 45) {
        TESRace *pVisualsRace = GetVisualsRace();
        if (pVisualsRace)
            return pVisualsRace->QBodyObject();
        return BO_NONE;
    }
    return BO_NONE;
}

void TESObjectREFR::AdvanceDialogueMenu() {}

void TESObjectREFR::UpdateDecal() {
    BGSDecalGroup *pDecalGroup = GetDecalGroup();
    if (pDecalGroup) {
        pDecalGroup->RemoveAllDecals();
        spExtraList->SetDecalGroup(0);
    }
    ApplyDecal();
}

void TESObjectREFR::RemoveDecal() {
    BGSDecalGroup *pDecalGroup = GetDecalGroup();
    if (pDecalGroup) {
        pDecalGroup->RemoveAllDecals();
        spExtraList->SetDecalGroup(0);
    }
}

BSContainer::ForEachResult TESObjectREFR::CullOrShowReferencesFunctor::operator()(TESObjectREFR *apRef) {
    if (apRef && apRef->Get3D())
        apRef->Get3D()->SetAppCulled(!bShow);
    return BSContainer::Continue;
}

BGSDecalGroup *TESObjectREFR::GetDecalGroup() const {
    return spExtraList->GetDecalGroup();
}

ExtraInteraction *TESObjectREFR::GetInteractionExtra() const {
    return static_cast<ExtraInteraction *>(spExtraList->GetExtraData(169));
}

bool TESObjectREFR::ApplyCurrent(float afValue, const hkVector4f &arVector4f, const hkVector4f &arVector4f2) {
    return false;
}

bool TESObjectREFR::OnAddCellPerformQueueReference(TESObjectCELL &arCELL) const {
    return true;
}

Hazard *TESObjectREFR::IsHazard() {
    if (data.pObjectReference)
        return static_cast<Hazard *>(data.pObjectReference->GetFormTypeAsChar() == 52 ? this : 0);
    return 0;
}

const Hazard *TESObjectREFR::IsHazard() const {
    if (data.pObjectReference)
        return static_cast<const Hazard *>(data.pObjectReference->GetFormTypeAsChar() == 52 ? this : 0);
    return 0;
}

NiAVObject *TESObjectREFR::GetActorBone(NiAVObject *apRoot, const char *apSearch) {
    return BSUtilities::GetObjectByName(apRoot, BSFixedString(apSearch), true, true);
}

NiAVObject *TESObjectREFR::GetActorBone(NiAVObject *apRoot, BSFixedString &apSearch) {
    return BSUtilities::GetObjectByName(apRoot, apSearch, true, true);
}

NiAVObject *TESObjectREFR::GetLookAtNode() const {
    NiAVObject *pGet3D = Get3D();
    if (pGet3D)
        return BSUtilities::GetObjectByName(pGet3D, FixedStrings::strLookAtNode, true, true);
    return 0;
}

TESObjectREFR::TESAudioAcousticSpaceAutoLocker::TESAudioAcousticSpaceAutoLocker() {
    TESAudio::LockAcousticSpace(true);
}

TESObjectREFR::TESAudioAcousticSpaceAutoLocker::~TESAudioAcousticSpaceAutoLocker() {
    TESAudio::LockAcousticSpace(false);
}

void TESObjectREFR::HandleOutfitItemsFunctor::HandleCollectedItems() {
    OutfitObjectCollectionA.ForEach(*this);
}

RemoveOutfitItemsFunctor::RemoveOutfitItemsFunctor(unsigned int auiOutfitID, TESObjectREFR &arInventoryOwner) :
                                                   TESObjectREFR::HandleOutfitItemsFunctor(auiOutfitID, arInventoryOwner) {}

AddCalcedObjectToInventoryFunctor::AddCalcedObjectToInventoryFunctor(TESObjectREFR &arRef, bool abSilent, TESForm *apLevItemSource)
    : rRef(arRef), pLevItemSource(apLevItemSource), bSilent(abSilent) {}

FindOutfitFunctor::FindOutfitFunctor(const BGSOutfit &arOutfit, TESBoundObject *apTargetObj) : rOutfit(arOutfit), pTargetObj(apTargetObj),
                                     bFound(false) {}

bool FindOutfitFunctor::QFound() const {
    return bFound;
}

void TESObjectREFR::UnequipArmorFromSlot(BIPED_OBJECT aeBIPED_OBJECT, bool abValue) {}

BSContainer::ForEachResult TESObjectREFR::FindLeveledItemObjectFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if (arStack.QExtra().GetExtraLevelItemFormID() == iLevItemFormID) {
        const BGSInventoryItem *pInventoryItem = pCurrentItem;
        pFoundObj = pInventoryItem->QObject();
        uiCount = arStack.QCount();
        return BSContainer::Stop;
    }
    pFoundObj = 0;
    ++uiStackID;
    uiCount = 0;
    return BSContainer::Continue;
}

void TESObjectREFR::SetItemOwnership(TESBoundObject *apObject, unsigned int auiStackID, TESForm *apOwner) {
    if (pInventoryList)
        pInventoryList->SetItemOwnership(apObject, auiStackID, apOwner);
}

void TESObjectREFR::SetItemOriginalReference(BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5> > ahOriginalRef,
                                             bool abOverwrite, TESForm *apSpecificForm) {
    if (pInventoryList)
        pInventoryList->SetItemOriginalReference(ahOriginalRef, abOverwrite, apSpecificForm);
}

unsigned int TESObjectREFR::FindInventoryItemIndex(TESBoundObject *apObject) const {
    if (pInventoryList)
        return pInventoryList->FindItemIndex(apObject);
    return 0xFFFFFFFF;
}

int TESObjectREFR::GetInventoryValue() const {
    int ivalue = 0;
    ForEachInventoryItem([&ivalue](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        ivalue += arItem.GetInventoryValue(true);
        return BSContainer::Continue;
    });
    return ivalue;
}

void TESObjectREFR::NotifyInventoryItemAdded(TESBoundObject *apObject) {
    if (apObject->GetFormTypeAsChar() == WEAP_ID && static_cast<TESObjectWEAP *>(apObject)->QEmbeddedWeaponMod() && Has3D())
        AttachEmbeddedWeapon(static_cast<TESObjectWEAP *>(apObject), Get3D());
}

void TESObjectREFR::NotifyInventoryItemRemoved(TESBoundObject *apObject) {
    if (apObject->GetFormTypeAsChar() == WEAP_ID && static_cast<TESObjectWEAP *>(apObject)->QEmbeddedWeaponMod() && Has3D())
        DetachEmbeddedWeapon(static_cast<TESObjectWEAP *>(apObject), Get3D());
}

FindEquippedObjectFunctor::FindEquippedObjectFunctor(TESBoundObject *apObject, BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType)
    : pObject(apObject), eBodyPart(aeBodyPart), eFormType(aeFormType), Object(nullptr, nullptr) {}

BSContainer::ForEachResult FindEquippedObjectFunctor::operator()(const BGSInventoryItem &arItem) {
    if ((!pObject || arItem.QObject() == pObject) && arItem.IsEquipped(eBodyPart) &&
        (eFormType == NO_FORM || arItem.QObject()->GetFormType() == eFormType))
        Object = BGSObjectInstance(arItem.QObject(), arItem.GetInstanceData(0));
    return Object.QObject() ? BSContainer::Stop : BSContainer::Continue;
}

const BGSObjectInstance &FindEquippedObjectFunctor::QObject() const {
    return Object;
}

BGSObjectInstance TESObjectREFR::GetEquippedObject(BIPED_OBJECT aeBodyPart, ENUM_FORM_ID aeFormType) const {
    FindEquippedObjectFunctor findIt(nullptr, aeBodyPart, aeFormType);
    ForEachEquippedItem(findIt);
    return findIt.QObject();
}

BGSObjectInstance TESObjectREFR::GetEquippedObject(TESBoundObject *apObject) const {
    FindEquippedObjectFunctor findIt(apObject, static_cast<BIPED_OBJECT>(-1), NO_FORM);
    ForEachEquippedItem(findIt);
    return findIt.QObject();
}

BGSEquipIndex TESObjectREFR::GetEquipIndex(const BGSEquipSlot *apEquipSlot) const {
    BGSEquipIndex equipIndex = BGSEquipIndex::DEFAULT;
    if (apEquipSlot) {
        TESRace *prace = GetVisualsRace();
        equipIndex = prace ? prace->GetEquipIndex(apEquipSlot->GetBaseSlot(0)) : BGSEquipIndex::DEFAULT;
    }
    return equipIndex;
}

void TESObjectREFR::InitDefaultWorn(bool abWeapon, bool abAllowChanges) {
    InitDefaultWornImpl(abWeapon, abAllowChanges);
}

CompletelyRemoveWornFunctor::CompletelyRemoveWornFunctor(TESObjectREFR &arRef) : rRef(arRef) {}

void CompletelyRemoveWornFunctor::operator()(TESBoundObject *apPreviouslyWornObject, const BGSEquipSlot *apEquipSlot) {
    BGSObjectInstance object(apPreviouslyWornObject, nullptr);
    rRef.PostRemoveWornObject(object, apEquipSlot);
}

void TESObjectREFR::RemoveAllObjectsWorn() {
    if (HasInventoryChanges()) {
        CompletelyRemoveWornFunctor completelyRemoveWorn(*this);
        pInventoryList->UnequipAll(completelyRemoveWorn);
        pInventoryList->SetCachedWeightDirty();
    }
}

void TESObjectREFR::PostRemoveWornObject(const BGSObjectInstance &arObjectInstance, const BGSEquipSlot *apEquipSlot) {
    AddChange(32);
}

GetWornMaskVisitor::GetWornMaskVisitor() : uiMask(0) {}

unsigned int GetWornMaskVisitor::QMask() const {
    return uiMask;
}

BSContainer::ForEachResult GetWornMaskVisitor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject() && arItem.IsEquipped(0)) {
        switch (arItem.QObject()->GetFormType()) {
        case LIGH_ID:
        case WEAP_ID:
        case AMMO_ID:
            break;
        default:
            uiMask |= arItem.QObject()->GetFilledSlots();
            break;
        }
    }
    return BSContainer::Continue;
}

void TESObjectREFR::SetTorchTimer(float afTime) const {
    if (pInventoryList)
        pInventoryList->SetTorchTimer(afTime);
}

InitWornFunctor::InitWornFunctor(TESObjectREFR &arRef, const BSTSmartPointer<BipedAnim> &arspBipedAnim)
    : rRef(arRef), rspBipedAnim(arspBipedAnim), eTargetFormType(NO_FORM), eCurrentFormType(NO_FORM), pCurrentObj(nullptr), bFavorites(false),
      bOK(false) {}

InitWornFunctor::InitWornFunctor(TESObjectREFR &arRef, const BSTSmartPointer<BipedAnim> &arspBipedAnim, ENUM_FORM_ID aeFormType)
    : rRef(arRef), rspBipedAnim(arspBipedAnim), eTargetFormType(aeFormType), eCurrentFormType(NO_FORM), pCurrentObj(nullptr), bFavorites(true),
      bOK(false) {}

bool InitWornFunctor::ItemQualifies(const BGSInventoryItem &arItem) {
    bool bresult = false;
    if (bFavorites) {
        if ((eTargetFormType == NO_FORM || eTargetFormType == arItem.QObject()->GetFormType()) &&
            GetShouldAttemptVisitFavorite(arItem.QObject()) && arItem.HasExtra(EXTRA_FAVORITE))
            bresult = true;
    } else {
        if (arItem.IsEquipped(0) && (arItem.QObject()->GetFilledSlots() || arItem.QObject()->GetFormType() == LIGH_ID))
            bresult = true;
    }
    return bresult;
}

BSContainer::ForEachResult InitWornFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    BGSObjectInstance currentObject(pCurrentObj, arStack.QExtra().GetInstanceData());
    switch (eCurrentFormType) {
    case LIGH_ID:
        arStack.GetEquipSlots().ForEachEquipSlotIndex([&](BGSInventoryEquipSlotIndex aSlotIndex) -> BSContainer::ForEachResult {
            const BGSEquipSlot *pequipSlot = BGSEquipType::GetEquipSlot(currentObject, aSlotIndex.QIndex());
            BGSEquipIndex equipIndex = rRef.GetEquipIndex(pequipSlot);
            rspBipedAnim->SetBipedTorch(static_cast<TESObjectLIGH *>(currentObject.QObject()), equipIndex);
            bOK = true;

            Actor *pactor = rRef.IsActor();
            if (pactor && pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetEquippedItem(pequipSlot) != currentObject)
                pactor->GetCurrentAIProcess()->SetEquippedItem(pactor, currentObject, pequipSlot);
            return BSContainer::Continue;
        });
        break;
    case WEAP_ID:
        arStack.GetEquipSlots().ForEachEquipSlotIndex([&](BGSInventoryEquipSlotIndex aSlotIndex) -> BSContainer::ForEachResult {
            const BGSEquipSlot *pequipSlot = BGSEquipType::GetEquipSlot(currentObject, aSlotIndex.QIndex());
            BGSEquipIndex equipIndex = rRef.GetEquipIndex(pequipSlot);
            rspBipedAnim->SetBipedWeapon(static_cast<const BGSObjectInstanceT<TESObjectWEAP> &>(currentObject), equipIndex);
            bOK = true;

            Actor *pactor = rRef.IsActor();
            if (pactor && pactor->GetCurrentAIProcess() && pactor->GetCurrentAIProcess()->GetEquippedItem(pequipSlot) != currentObject)
                pactor->GetCurrentAIProcess()->SetEquippedItem(pactor, currentObject, pequipSlot);
            return BSContainer::Continue;
        });
        break;
    case ARMO_ID:
        if (arStack.IsEquipped()) {
            TESNPC *pnpc = static_cast<TESNPC *>(rRef.GetObjectReference());
            BGSObjectInstanceT<TESObjectARMO> armor(static_cast<TESObjectARMO *>(pCurrentObj), arStack.QExtra().GetInstanceData());
            TESObjectARMO::AddToBiped(armor, pnpc->GetFormRace(), rspBipedAnim, static_cast<SEX>(*pnpc->GetFlags() & 1),
                                      armor->GetArmorAddonIndex(armor.QInstanceData()));
            bOK = true;
        }
        break;
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult InitWornFunctor::operator()(const BGSInventoryItem &arItem) {
    if (ItemQualifies(arItem)) {
        bOK = false;
        pCurrentObj = arItem.QObject();
        if (pCurrentObj) {
            switch (pCurrentObj->GetFormType()) {
            case AMMO_ID:
                rspBipedAnim->SetBipedAmmo(static_cast<TESAmmo *>(pCurrentObj));
                bOK = true;
                break;
            case ARMO_ID:
            case LIGH_ID:
            case WEAP_ID:
                eCurrentFormType = pCurrentObj->GetFormType();
                arItem.ForEachStack(*this);
                break;
            }
        }
        if (!bOK)
            BSWARNING(WARN_MODELS, "Need to add support for BipedObject object name '%s' in TESNPC::InitWornObject.",
                      TESFullName::GetFullName(pCurrentObj));
    }
    return BSContainer::Continue;
}

// A weapon has to have a free place on the body.
bool InitWornFunctor::GetShouldAttemptVisitFavorite(TESBoundObject *apObj) const {
    bool bresult = true;
    if (apObj->GetFormType() == WEAP_ID) {
        if (rspBipedAnim) {
            TESObjectWEAP *pweap = static_cast<TESObjectWEAP *>(apObj);
            BIPOBJECT *pbipedObject = rspBipedAnim->GetBipObject(weaponToBipedObject[pweap->QWeaponType()]);
            if ((pbipedObject && pbipedObject->Parent.QObject()) || pweap->QWeaponType() == WEAPON_STAFF)
                bresult = false;
        }
    }
    return bresult;
}

CopyToListFunctor::CopyToListFunctor(BGSInventoryList &arTargetCopy) : bWornItems(true), rTargetCopy(arTargetCopy) {}

BSContainer::ForEachResult CopyToListFunctor::operator()(const BGSInventoryItem &arItem) {
    if (bWornItems || !arItem.IsEquipped(0))
        rTargetCopy.AddItem(arItem);
    return BSContainer::Continue;
}

void TESObjectREFR::Set3DUpdateFlag(RESET_3D_FLAGS aeRESET_3D_FLAGS) {}

void TESObjectREFR::ClearAll3DUpdateFlags() {}

void TESObjectREFR::FindAndWriteStackDataForInventoryItem(TESBoundObject *apObject,
                                                          BGSInventoryItem::StackDataCompareFunctor &arCompareFunc,
                                                          BGSInventoryItem::StackDataWriteFunctor &arWriteFunc,
                                                          bool (*apfObjCompFn)(TESBoundObject *, TESBoundObject *), bool abAlwaysContinue) {
    if (pInventoryList)
        pInventoryList->FindAndWriteStackDataForItem(apObject, arCompareFunc, arWriteFunc, apfObjCompFn, abAlwaysContinue);
}

void TESObjectREFR::FindAndWriteStackDataForInventoryItem(BGSInventoryItem::StackDataCompareFunctor &arCompareFunc,
                                                          BGSInventoryItem::StackDataWriteFunctor &arWriteFunc, bool abAlwaysContinue) {
    if (pInventoryList)
        pInventoryList->FindAndWriteStackDataForItem(arCompareFunc, arWriteFunc, abAlwaysContinue);
}

unsigned int TESObjectREFR::GetInventoryObjectCount(const TESBoundObject *apObject) const {
    unsigned int uicount = 0;
    if (apObject) {
        if (HasInventoryChanges()) {
            uicount = QInventoryList()->GetCount(apObject);
        } else {
            TESContainer *pcont = HasContainer();
            if (pcont)
                uicount = pcont->GetObjectCount(apObject);
        }
    }
    return uicount;
}

BSContainer::ForEachResult TESObjectREFR::IsObjectStackEquippedFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    BSContainer::ForEachResult eValue = BSContainer::Continue;
    bool banyStack = uiStackID == 0xFFFFFFFF;
    if (!banyStack && uiStackID) {
        --uiStackID;
    } else {
        bEquipped = arStack.IsEquipped();
        if (bEquipped || !banyStack)
            eValue = BSContainer::Stop;
    }
    return eValue;
}

void TESObjectREFR::SetEquipStateLocked(TESBoundObject *apObject, bool abLock) {
    if (pInventoryList)
        pInventoryList->SetEquipStateLocked(apObject, abLock);
}

void TESObjectREFR::SendContainerChangedEvent(const TESObjectREFR *apOldContainer, const TESObjectREFR *apNewContainer,
                                              const TESBoundObject *apBaseObject, int aiCount, unsigned int auiReferenceFormID,
                                              unsigned short ausUniqueID) const {
    TESObjectREFR_Events::SendContainerChanged(apOldContainer ? apOldContainer->GetFormID() : 0,
        apNewContainer ? apNewContainer->GetFormID() : 0, apBaseObject ? apBaseObject->GetFormID() : 0, aiCount, auiReferenceFormID,
        ausUniqueID);
}

void TESObjectREFR::RemoveTemporaryInventoryItems() {
    if (pInventoryList)
        pInventoryList->RemoveTemporaryItems();
}

void TESObjectREFR::RemoveAllOutfitItems() {
    BSScrapArray<TESBoundObject *> removeItemsA;
    ForEachInventoryItem([&](const BGSInventoryItem aeItem) -> BSContainer::ForEachResult {
        if (aeItem.HasExtra(EXTRA_OUTFIT_ITEM))
            removeItemsA.Add(aeItem.QObject());
        return BSContainer::Continue;
    }, true);

    removeItemsA.ForEach([this](TESBoundObject *apObject) -> BSContainer::ForEachResult {
        RemoveItemData data(apObject, 1, IRR_NONE, 0xFFFFFFFF, nullptr, nullptr, nullptr);
        RemoveItem(data);
        return BSContainer::Continue;
    });
}

void TESObjectREFR::AddWornOutfitImpl(BGSOutfit *apOutfit, bool abValue) {}

void TESObjectREFR::AddAliasInventory(TESContainer *apContainer, TESQuest *apQuest, unsigned int auiAliasID) {
    AddAliasContainerToInventory(apContainer, apQuest, auiAliasID);
    InitLeveledItems();
    InitFromContainerExtra();
    InitScripts();
}

FindEquippedObjFunctor::FindEquippedObjFunctor(TESBoundObject *apObj) : pObj(apObj), uiFoundStack(NoStack()), uiCurrentStack(0) {}

BSContainer::ForEachResult FindEquippedObjFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if (arStack.IsEquipped())
        uiFoundStack = uiCurrentStack;
    else
        ++uiCurrentStack;
    return QFound() ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindEquippedObjFunctor::operator()(const BGSInventoryItem &arItem) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    if (arItem.QObject() == pObj) {
        arItem.ForEachStack(*this);
        eresult = BSContainer::Stop;
    }
    return eresult;
}

bool FindEquippedObjFunctor::QFound() const {
    return uiFoundStack != NoStack();
}

unsigned int FindEquippedObjFunctor::QFoundStack() const {
    return uiFoundStack;
}

unsigned int FindEquippedObjFunctor::NoStack() {
    return 0xFFFFFFFF;
}

void TESObjectREFR::UniqueIDUpdate(TESObjectREFR *apDroppedRef, int aiNumberDropped) const {
    if (!apDroppedRef)
        return;
    unsigned int uioldbaseID = apDroppedRef->data.pObjectReference->GetFormID();
    unsigned int uireferenceFormID = apDroppedRef->GetFormID();
    unsigned short uioldID = 0;
    unsigned int uibaseObjFormID = 0;
    apDroppedRef->spExtraList->GetUniqueID(uioldID, uibaseObjFormID);
    if (uioldID) {
        apDroppedRef->spExtraList->SetUniqueID(0, 0);
        apDroppedRef->SetFormRetainsID(true);
        TESObjectREFR_Events::SendUniqueIDChange(uioldID, uibaseObjFormID, 0, uireferenceFormID, uioldbaseID);
    }
    const_cast<TESObjectREFR *>(this)->SendContainerChangedEvent(this, 0, apDroppedRef->data.pObjectReference, aiNumberDropped,
        uireferenceFormID, 0);
}

FindFormIDFunctor::FindFormIDFunctor(unsigned int auiID, bool abSkipRefHandleCheck)
    : uiSearchForID(auiID), bSkipRefHandleCheck(abSkipRefHandleCheck), bFound(false) {}

BSContainer::ForEachResult FindFormIDFunctor::operator()(const ExtraDataList &arExtra) {
    BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<TESObjectREFR, HandleManager> > spref(arExtra.GetOriginalReferenceHandle());
    if (spref && spref->GetFormID() == uiSearchForID)
        bFound = true;
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}

BSContainer::ForEachResult FindFormIDFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject()->GetFormID() == uiSearchForID)
        bFound = true;
    else if (!bSkipRefHandleCheck)
        arItem.ForEachExtraList(*this);
    return bFound ? BSContainer::Stop : BSContainer::Continue;
}

bool FindFormIDFunctor::QFound() const {
    return bFound;
}

bool TESObjectREFR::HasObjectId(unsigned int aId, bool abSkipRefHandleCheck) const {
    FindFormIDFunctor findFormID(aId, abSkipRefHandleCheck);
    ForEachInventoryItem(findFormID);
    return findFormID.QFound();
}

const char *TESObjectREFR::GetInventoryDisplayFullName(TESBoundObject *apObject, unsigned int auiStackID) const {
    return pInventoryList->GetDisplayFullName(apObject, auiStackID);
}

CountInventoryFunctor::CountInventoryFunctor(bool abOnlyCountPlayable, bool abOnlyCountEquipped)
    : pObject(nullptr), uiCount(0), bOnlyCountPlayable(abOnlyCountPlayable), bOnlyCountEquipped(abOnlyCountEquipped) {}

BSContainer::ForEachResult CountInventoryFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if ((!bOnlyCountPlayable || IsPlayable(pObject, arStack.QExtra().GetInstanceData())) && (!bOnlyCountEquipped || arStack.IsEquipped()))
        uiCount += BSMAX(1u, arStack.QCount());
    return BSContainer::Continue;
}

BSContainer::ForEachResult CountInventoryFunctor::operator()(const BGSInventoryItem &arItem) {
    if (arItem.QObject()->GetFormType() != LVLI_ID) {
        pObject = arItem.QObject();
        arItem.ForEachStack(*this);
        pObject = nullptr;
    }
    return BSContainer::Continue;
}

unsigned int CountInventoryFunctor::QCount() const {
    return uiCount;
}

int TESObjectREFR::GetInventoryCount(bool abPlayableCount, bool abEquippedCount) const {
    int icount = -1;
    if (HasContainer()) {
        CountInventoryFunctor countInventory(abPlayableCount, abEquippedCount);
        ForEachInventoryItem(countInventory);
        icount = countInventory.QCount();
    }
    return icount;
}

CalcContainerWeight::CalcContainerWeight(TESObjectREFR &arRef) : rRef(arRef), pCurrObj(nullptr) {}

float CalcContainerWeight::CalcItemWeight(const BGSInventoryItem &arItem) {
    pCurrObj = arItem.QObject();
    fItemWeight = 0.0f;
    arItem.ForEachStack(*this);
    return fItemWeight;
}

BSContainer::ForEachResult CalcContainerWeight::operator()(const BGSInventoryItem::Stack &arStack) {
    float fstackWeight = 0.0f;
    if (!arStack.QExtra().HasQuestObjectAlias()) {
        float fweight = BSMAX(0.0f, TESWeightForm::GetFormWeight(pCurrObj, arStack.QExtra().GetInstanceData()));
        unsigned int uinumAdjusted = 0;
        float fadjustedWeight = 0.0f;
        if (pCurrObj && arStack.QCount() > 0) {
            bool bmodifyWholeStack = false;
            fadjustedWeight = rRef.AdjustItemWeight(*pCurrObj, arStack, fweight, &bmodifyWholeStack);
            uinumAdjusted = bmodifyWholeStack ? arStack.QCount() : 1;
        }
        fstackWeight = (arStack.QCount() - uinumAdjusted) * fweight + uinumAdjusted * fadjustedWeight;
    }
    fItemWeight += fstackWeight;
    return BSContainer::Continue;
}

BSContainer::ForEachResult CalcContainerWeight::operator()(const BGSInventoryItem &arItem) {
    return InventoryWeightFunctor::operator()(arItem);
}

float TESObjectREFR::AdjustItemWeight(TESBoundObject &arBoundObject, const BGSInventoryItem::Stack &arStack, float afValue, bool *apValue) {
    return afValue;
}

HasQuestObjectFunctor::HasQuestObjectFunctor() : bFound(false) {}

BSContainer::ForEachResult HasQuestObjectFunctor::operator()(const ExtraDataList &arItem) {
    if (arItem.HasQuestObjectAlias()) {
        bFound = true;
        return BSContainer::Stop;
    }
    return BSContainer::Continue;
}

bool HasQuestObjectFunctor::QFound() const {
    return bFound;
}

HasAliasedObjectFunctor::HasAliasedObjectFunctor() : bFound(false) {}

BSContainer::ForEachResult HasAliasedObjectFunctor::operator()(const BGSInventoryItem &arItem) {
    BSContainer::ForEachResult eresult = BSContainer::Continue;
    if (arItem.HasExtra(EXTRA_ALIAS_INSTANCE_ARRAY)) {
        bFound = true;
        eresult = BSContainer::Stop;
    }
    return eresult;
}

bool HasAliasedObjectFunctor::QFound() const {
    return bFound;
}

bool TESObjectREFR::HasAliasedObject() const {
    HasAliasedObjectFunctor hasAliasedObject;
    ForEachInventoryItem(hasAliasedObject, true);
    return hasAliasedObject.QFound();
}

void TESObjectREFR::RemoveQuestAlias(const BGSRefAlias *apRefAlias) {
    if (apRefAlias) {
        spExtraList->RemoveAliasFromExtraInstanceArray(apRefAlias);
        if (pInventoryList)
            pInventoryList->RemoveQuestAlias(spExtraList->GetOriginalReferenceHandle(), *apRefAlias);
    }
}

AddAliasContainerListFunctor::AddAliasContainerListFunctor(TESObjectREFR &arRef, TESQuest *apQuest, unsigned int auiAliasID)
    : rRef(arRef), pQuest(apQuest), uiAliasID(auiAliasID) {}

BSContainer::ForEachResult AddAliasContainerListFunctor::operator()(ContainerObject *apContainerObj) {
    AddAliasContainerObject(apContainerObj->pObj, apContainerObj->i_count, apContainerObj->pItemExtra, pQuest, uiAliasID, 0);
    return BSContainer::Continue;
}

void TESObjectREFR::RemoveNonAliasInventoryItems() {
    if (pInventoryList) {
        TESObjectREFR *pREFR = GetFormTypeAsChar() == 65 ? this : 0;
        if (pREFR && PowerArmor::QActorInPowerArmor(*static_cast<const Actor *>(pREFR)))
            PowerArmor::ResetActorInPowerArmor(*static_cast<Actor *>(pREFR), true);
        pInventoryList->RemoveNonAliasItems();
        if (pInventoryList->QItemCount() == 0)
            DestroyInventoryList();
    }
}

InventoryScoringFunctor::InventoryScoringFunctor(const TESForm *apUser)
    : pUser(apUser), BestCandidate(nullptr, nullptr), uiBestCandidateCount(0), fBestScore(-FLT_MAX) {}

BSContainer::ForEachResult InventoryScoringFunctor::operator()(const BGSInventoryItem &arItem) {
    BSTSmallArray<TBO_InstanceData *, 64> instanceDataArray;
    arItem.ForEachStack([&](const BGSInventoryItem::Stack &arStack) -> BSContainer::ForEachResult { AddUnique(instanceDataArray, arStack.QExtra().GetInstanceData()); return BSContainer::Continue; });
    return instanceDataArray.ForEach([&](TBO_InstanceData *apInstanceData) -> BSContainer::ForEachResult { return EvaluateObject(arItem, BGSObjectInstance(arItem.QObject(), apInstanceData)); });
}

BSContainer::ForEachResult InventoryScoringFunctor::EvaluateObject(const BGSInventoryItem &arItem, const BGSObjectInstance &arObject) {
    if (ItemQualifies(arObject)) {
        float fcandidateScore = arObject->GetDesirability(arObject.QInstanceDataPtr().GetPtr(), pUser);
        if (fcandidateScore > fBestScore) {
            BestCandidate = arObject;
            fBestScore = fcandidateScore;
            uiBestCandidateCount = arItem.SumStackCounts();
        }
    }
    return BSContainer::Continue;
}

BGSObjectInstance InventoryScoringFunctor::QBestCandidate() const {
    return BestCandidate;
}

unsigned int InventoryScoringFunctor::QBestCandidateCount() const {
    return uiBestCandidateCount;
}

float InventoryScoringFunctor::QBestScore() const {
    return fBestScore;
}

BSContainer::ForEachResult GetBestWeaponFunctor::EvaluateObject(const BGSInventoryItem &arItem, const BGSObjectInstance &arObject) {
    if (eBipedObject != BO_NONE && arItem.IsAnyStackFlagged(BGSInventoryItem::Stack::INV_EQUIP_STATE_LOCKED) &&
        arItem.IsEquipped(eBipedObject)) {
        BestCandidate = arObject;
        return BSContainer::Stop;
    }
    return InventoryScoringFunctor::EvaluateObject(arItem, arObject);
}

bool GetBestAmmoFunctor::ItemQualifies(const BGSObjectInstance &arObject) const {
    return arObject.QObject() && arObject.QObject()->GetFormTypeAsChar() == 44;
}

BSContainer::ForEachResult GetBestArmorFunctor::EvaluateObject(const BGSInventoryItem &arItem, const BGSObjectInstance &arObject) {
    if (bUseCannotWear && arItem.IsAnyStackFlagged(BGSInventoryItem::Stack::INV_EQUIP_STATE_LOCKED) && arItem.IsEquipped(eBipedObject)) {
        BestCandidate = arObject;
        return BSContainer::Stop;
    }
    return InventoryScoringFunctor::EvaluateObject(arItem, arObject);
}

bool GetBestLightFunctor::ItemQualifies(const BGSObjectInstance &arObject) const {
    return arObject.QObject() && arObject.QObject()->GetFormTypeAsChar() == 34;
}

namespace {

GetKeywordItemCountFunctor::GetKeywordItemCountFunctor(const BGSKeyword *apKeyword, ENUM_FORM_ID aeFormType, bool abEquippedOnly,
                                                       BSScrapArray<TESForm *> *apOutObjectsA)
    : pOutObjectsA(apOutObjectsA), pBaseKeywords(nullptr), pKeyword(apKeyword), pCurrObject(nullptr), uiCount(0), eFormType(aeFormType),
      bEquippedOnly(abEquippedOnly) {}

BSContainer::ForEachResult GetKeywordItemCountFunctor::operator()(const BGSInventoryItem::Stack &arStack) {
    if ((!bEquippedOnly || arStack.IsEquipped()) && arStack.HasKeyword(pKeyword, pBaseKeywords)) {
        uiCount += arStack.QCount();
        if (pOutObjectsA)
            AddUnique(*pOutObjectsA, pCurrObject);
    }
    return BSContainer::Continue;
}

BSContainer::ForEachResult GetKeywordItemCountFunctor::operator()(const BGSInventoryItem &arItem) {
    pBaseKeywords = arItem.QObject() ? BGSKeywordForm::GetFormAsKeywordForm(arItem.QObject()) : nullptr;
    if (eFormType == NO_FORM || (arItem.QObject() && arItem.QObject()->GetFormType() == eFormType)) {
        pCurrObject = arItem.QObject();
        arItem.ForEachStack(*this);
    }
    return BSContainer::Continue;
}

unsigned int GetKeywordItemCountFunctor::QCount() const {
    return uiCount;
}

}  // namespace

unsigned int TESObjectREFR::GetKeywordItemCount(const BGSKeyword *apKeyword, ENUM_FORM_ID aeFilterType, bool abEquippedOnly,
                                                BSScrapArray<TESForm *> *apOutObjects) const {
    GetKeywordItemCountFunctor func(apKeyword, aeFilterType, abEquippedOnly, apOutObjects);
    ForEachInventoryItem(func);
    return func.QCount();
}

void TESObjectREFR::GetComponentItems(BGSComponent *apComponent, BSScrapArray<TESForm *> &arOutObjects) const {
    ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        TESObjectMISC *pmisc = arItem.QObject() && arItem.QObject()->GetFormType() == MISC_ID ? static_cast<TESObjectMISC *>(arItem.QObject()) : nullptr;
        if (pmisc && BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), apComponent))
            AddUnique(arOutObjects, static_cast<TESForm *>(arItem.QObject()));
        return BSContainer::Continue;
    });
}

bool TESObjectREFR::GetItemCount(unsigned int &arRetVal, TESForm *apItem, bool abCountComponents) {
    bool bresult = true;
    if (apItem) {
        if (apItem->GetFormType() == KYWD_ID) {
            arRetVal = GetKeywordItemCount(static_cast<BGSKeyword *>(apItem), NO_FORM, false, nullptr);
        } else if (apItem->GetFormType() == CMPO_ID) {
            arRetVal = GetComponentItemCount(static_cast<BGSComponent *>(apItem), abCountComponents);
        } else if (apItem->IsBoundObject()) {
            arRetVal = GetInventoryObjectCount(static_cast<TESBoundObject *>(apItem));
        } else if (apItem->GetFormType() == FLST_ID) {
            unsigned int uicount = 0;
            static_cast<BGSListForm *>(apItem)->ForEachInList([&](TESForm *apForm) -> BSContainer::ForEachResult {
                if (apForm->GetFormType() == KYWD_ID)
                    uicount += GetKeywordItemCount(static_cast<BGSKeyword *>(apForm), NO_FORM, false, nullptr);
                else if (apForm->GetFormType() == CMPO_ID)
                    uicount += GetComponentItemCount(static_cast<BGSComponent *>(apForm), abCountComponents);
                else if (apForm->IsBoundObject())
                    uicount += GetInventoryObjectCount(static_cast<TESBoundObject *>(apForm));
                return BSContainer::Continue;
            });
            arRetVal += uicount;
        } else if (apItem->IsReference()) {
            arRetVal = static_cast<TESObjectREFR *>(apItem)->QExtra().GetContainerReferenceHandle() == GetHandle() ? 1 : 0;
        } else {
            bresult = false;
        }
    } else {
        unsigned int uicount = 0;
        ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
            if (HasInventoryChanges() || arItem.QObject()->GetFormType() != LVLI_ID)
                uicount += arItem.SumStackCounts();
            return BSContainer::Continue;
        });
        arRetVal = uicount;
    }
    return bresult;
}

unsigned int TESObjectREFR::GetComponentItemCount(BGSComponent *apComponent, bool abCountComponents) const {
    unsigned int uicount = 0;
    ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        TESObjectMISC *pmisc = arItem.QObject() && arItem.QObject()->GetFormType() == MISC_ID ? static_cast<TESObjectMISC *>(arItem.QObject()) : nullptr;
        if (pmisc) {
            unsigned int uivalue = BGSTypedFormValuePair::GetFormValue(pmisc->QComponentData(), apComponent);
            if (!abCountComponents)
                uivalue = BSMIN(uivalue, 1u);
            uicount += uivalue * arItem.SumStackCounts();
        }
        return BSContainer::Continue;
    });
    return uicount;
}

bool TESObjectREFR::WornHasKeyword(BGSKeyword *apKeyword) const {
    return GetKeywordItemCount(apKeyword, NO_FORM, true, 0) != 0;
}

void TESObjectREFR::GetPhysicsTransform(NiTransform &arOutTransform) const {
    GetOrientation(arOutTransform.m_Rotate);
    arOutTransform.m_Translate.x = data.Location.x;
    arOutTransform.m_Translate.y = data.Location.y;
    arOutTransform.m_Translate.z = data.Location.z;
    arOutTransform.m_fScale = GetScale();
}

float TESObjectREFR::GetPrimitiveAlpha() const {
    float falpha = 0.0f;
    if (GetObjectReference() == pBoundMarker)
        falpha = fPrimitiveAlphaMultibound.Float();
    else if (GetObjectReference() == pPlaneMarker)
        falpha = fPrimitiveAlphaOcclusion.Float();
    else if (GetObjectReference() == pPortalMarker)
        falpha = fPrimitiveAlphaPortal.Float();
    else if (GetObjectReference() == pRoomMarker)
        falpha = fPrimitiveAlphaRoom.Float();
    else if (GetObjectReference() == pCollisionMarker)
        falpha = fPrimitiveAlphaCollision.Float();
    else if (GetObjectReference() == pWaterCurrentZoneMarker)
        falpha = fPrimitiveAlphaCurrent.Float();
    else if (GetObjectReference() == pLightBoxMarker)
        falpha = fPrimitiveAlphaLight.Float();
    else if (GetObjectReference() == pLODClipVolume)
        falpha = fPrimitiveAlphaLODClipVolume.Float();
    else if (GetObjectReference()->GetFormType() == ACTI_ID)
        falpha = fPrimitiveAlphaActivator.Float();
    else if (GetObjectReference()->GetFormType() == ASPC_ID)
        falpha = fPrimitiveAlphaAcousticSpace.Float();
    else if (GetObjectReference()->GetFormType() == SOUN_ID)
        falpha = fPrimitiveAlphaSoundEmitter.Float();
    else if (GetObjectReference()->GetFormType() == LIGH_ID)
        falpha = fPrimitiveAlphaLight.Float();
    else if (GetObjectReference()->GetFormType() == TXST_ID)
        falpha = fPrimitiveAlphaDecalVolume.Float();

    falpha *= fPrimitiveAlphaMultiplier.Float();
    if (falpha > 1.0f)
        falpha = 1.0f;
    return falpha;
}

SettingT<INISettingCollection> bLeveledCreaturesAreMarkers("bLeveledCreaturesAreMarkers:General", true);

bool TESObjectREFR::IsMarker() const {
    return data.pObjectReference && data.pObjectReference->IsMarker();
}

bool TESObjectREFR::IsFlightAvoidanceArea() const {
    return FlightAvoidAreaObjDO.QForm() == data.pObjectReference;
}

void TESObjectREFR::SetBaseActorValue(const ActorValueInfo &arInfo, float afValue) {
    CreateActorValueStorage(*this)->SetBaseActorValue(arInfo, afValue);
    CheckActorValueStorage(arInfo);
    AddChange(-2147483648);
    ActorValueEvents::ActorValueChangedEvent kActorValueChangedEvent(arInfo, this);
    Notify(kActorValueChangedEvent);
}

void TESObjectREFR::ModBaseActorValue(const ActorValueInfo &arInfo, float afDelta) {
    if (afDelta != 0.0f) {
        ActorValueStorage *pCreateActorValueStorage = CreateActorValueStorage(*this);
        pCreateActorValueStorage->SetBaseActorValue(arInfo, pCreateActorValueStorage->GetBaseActorValue(arInfo) + afDelta);
        CheckActorValueStorage(arInfo);
        AddChange(-2147483648);
        ActorValueEvents::ActorValueChangedEvent kActorValueChangedEvent(arInfo, this);
        Notify(kActorValueChangedEvent);
    }
}

float TESObjectREFR::GetModifier(ACTOR_VALUE_MODIFIER aeModifier, const ActorValueInfo &arInfo) const {
    ExtraActorValueStorage *pExtraData = static_cast<ExtraActorValueStorage *>(spExtraList->GetExtraData(EXTRA_ACTOR_VALUE_STORAGE));
    if (pExtraData) {
        ActorValueStorage *pActorValueStorage = &pExtraData->kStorage;
        if (pActorValueStorage) {
            const Modifiers *pModifiers = pActorValueStorage->GetModifiers(arInfo);
            if (pModifiers)
                return pModifiers->fModifiers[aeModifier];
            return 0.0f;
        }
        return 0.0f;
    }
    return 0.0f;
}

bool TESObjectREFR::SetBoneCulled(const BSFixedString &arBoneNameC, bool abCull) {
    BSFixedString kFixedString;
    bool bCullBoneHelper = AnimationUtils::CullBoneHelper(*this, arBoneNameC, abCull, kFixedString);
    if (bCullBoneHelper) {
        if (abCull) {
            spExtraList->AddCulledBone(arBoneNameC, kFixedString);
            AddChange(-2147483648);
        } else {
            spExtraList->RemoveCulledBone(arBoneNameC);
        }
    }
    return bCullBoneHelper;
}

namespace {

#ifdef BETAVERSION
SettingT<INISettingCollection> bOutputCollectObjectFailure("bOutputCollectObjectFailure:General", false);

void OutputFailReason(const TESObjectREFR &arRef, const char *apReason) {
    BSWARNING(WARN_DEFAULT, "Failed to collect ref\t%s\t%08X\t%s", arRef.GetFormEditorID(), arRef.GetFormID(), apReason);
}
#endif

// Collected objects have no reference of their own any more, so links other than those to a LOD object would be lost.
bool HasSafeLinkData(const ExtraDataList &arExtra) {
    bool bretval = true;
    if (arExtra.HasExtra(EXTRA_LINKED_REF) || arExtra.HasExtra(EXTRA_LINKED_REF_CHILDREN)) {
        BGSKeyword *plodlink = LODLinkDO.QFormT<BGSKeyword>();
        if (plodlink) {
            arExtra.ForEachLinkedRef([&](BGSKeyword *apKey, TESObjectREFR *) -> BSContainer::ForEachResult {
                bretval = apKey == plodlink;
                return bretval ? BSContainer::Continue : BSContainer::Stop;
            });

            if (bretval) {
                ExtraLinkedRefChildren *plinkchildextra = static_cast<ExtraLinkedRefChildren *>(arExtra.GetExtraData(EXTRA_LINKED_REF_CHILDREN));
                if (plinkchildextra) {
                    for (const ExtraLinkedRefChildren::LinkedRefChild &child : plinkchildextra->LinkedChildrenA) {
                        if (child.pKeyword != plodlink) {
                            bretval = false;
                            break;
                        }
                    }
                }
            }
        } else {
            bretval = false;
        }
    }
    return bretval;
}

}  // namespace

bool TESObjectREFR::CanCollectObject() const {
    bool bcollectable = false;
    switch (GetObjectReference()->GetFormType()) {
    case STAT_ID:
    case SCOL_ID:
        if (Get3D() && !GetInitiallyDisabled() && !HasAnimationGraphManager() && !IsSkyStaticRef() && !IsMarker()) {
            bcollectable = !QFormRetainsID() && !GetObjectReference()->QFormRetainsID();
            bcollectable = bcollectable && !QExtra().GetExtraData(EXTRA_OCCLUSION_SHAPE);
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_LOCATIONREFTYPE) && !GetBaseLocationRefType();
            bcollectable = bcollectable && HasSafeLinkData(QExtra());
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_ENABLESTATEPARENT);
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_ATTACH_REF) && !QExtra().HasExtra(EXTRA_ATTACH_REF_CHILDREN);
            bcollectable = bcollectable && !QExtra().HasExtra(EXTRA_EMITTANCE_SOURCE);
            bcollectable = bcollectable && !BGSDestructibleObjectForm::IsDestructible(GetObjectReference());
            bcollectable = bcollectable && !(Workshop::HasRecipe(*this) && Workshop::FindNearestValidWorkshop(*this));
            bcollectable = bcollectable && !TESHavokUtilities::Should3DRagDoll(this, Get3D());

            if (bcollectable) {
                bool bfoundtrishape = false;
                BSVisit::TraverseScenegraphAVObjects(Get3D(), [&](NiAVObject *ap3D) -> BSVisit::BSVisitControl {
                    bcollectable = bcollectable && !ap3D->IsParticlesGeom();
                    bcollectable = bcollectable && !ap3D->IsSwitchNode();
                    bcollectable = bcollectable && !NiIsKindOf(NiBillboardNode, ap3D);
                    bcollectable = bcollectable && !ap3D->GetControllers();

                    BSGeometry *pgeom = ap3D->IsTriShape();
                    if (bcollectable && pgeom) {
                        bfoundtrishape |= true;
                        if (pgeom->QShaderProperty())
                            bcollectable = !CheckTimeControllers(pgeom->QShaderProperty()->GetControllers(), false);
                        if (bcollectable && pgeom->QAlphaProperty())
                            bcollectable = !CheckTimeControllers(pgeom->QAlphaProperty()->GetControllers(), false);
                    }
                    bfoundtrishape = bfoundtrishape || ap3D->IsTriShape();
                    return bcollectable ? BSVisit::Continue : BSVisit::Stop;
                });
                bcollectable = bcollectable && bfoundtrishape;
            }
        }
        break;
    }
    return bcollectable;
}

namespace {

void UpdateLightVisibility(void *apLight, bool abShow) {
    if (!apLight)
        return;
    if (BSPreCulledObjects::QEnabled()) {
        if (static_cast<BSLight *>(apLight)->QOccluded() == abShow) {
            static_cast<BSLight *>(apLight)->ClearRenderPasses();
            static_cast<BSLight *>(apLight)->SetOccluded(!abShow);
        }
    }
}

}  // namespace

bool TESObjectREFR::InvalidatesPreCalcDataForCell(TESObjectCELL *apCell) const {
    if (apCell && ((apCell->GetFormID() ^ GetFormID()) & ~0xFFFFFF) == 0)
        return apCell->IsCombinedObjectRef(*this);
    return false;
}

bool TESObjectREFR::IsAshPile(const TESForm &arForm) {
    const BGSKeywordForm *pkeys;
    if (arForm.IsReference()) {
        pkeys = BGSKeywordForm::GetFormAsKeywordFormConst(static_cast<const TESObjectREFR &>(arForm).data.pObjectReference);
    } else if (arForm.IsBoundObject())
        pkeys = BGSKeywordForm::GetFormAsKeywordFormConst(&arForm);
    else
        return false;
    if (!pkeys)
        return false;
    return pkeys->HasKeyword(static_cast<const BGSKeyword *>(IsAshPile_DO.QForm()), 0);
}

unsigned int TESObjectREFR::GetGoldAmount() const {
    unsigned int uiamount = 0;
    ForEachInventoryItem([&](const BGSInventoryItem &arItem) -> BSContainer::ForEachResult {
        BSContainer::ForEachResult eresult = BSContainer::Continue;
        if (TESContainer::IsGold(arItem.QObject())) {
            uiamount = arItem.SumStackCounts();
            eresult = BSContainer::Stop;
        }
        return eresult;
    });
    return uiamount;
}

TESObjectREFR *TESObjectREFR::GetWorldLocationMarkerRef() const {
    TESObjectREFR *pworldLocMarker = 0;
    if (pParentCell) {
        BGSLocation *pparentLoc = pParentCell->GetLocation();
        if (pparentLoc && pparentLoc->CheckFormFlags(0x800)) {
            NiPointer<TESObjectREFR> spMarker;
            BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer(pparentLoc->QWorldLocaMarkerRef(), spMarker);
            pworldLocMarker = spMarker;
        }
    }
    return pworldLocMarker;
}

void TESObjectREFR::DisableInputForPlayer(const char *astrDisableReason, unsigned int auiDisableFlags) {
    BSTSmartPointer<BSInputEnableLayer> penableLayer;
    spExtraList->GetInputEnableLayer(penableLayer);
    if (!penableLayer) {
        BSInputEnableManager::QInstance().AllocateNewLayer(penableLayer, [&](BSFixedString &arsStringOut) {
            BSStaticStringT<256> buffer;
            buffer.SPrintF("%s on %s (%08X)", astrDisableReason, GetFormEditorID(), GetFormID());
            arsStringOut << buffer;
        });
        if (penableLayer) {
            AddChange(0x80000000);
            spExtraList->SetInputEnableLayer(penableLayer);
        }
    }
    if (penableLayer)
        penableLayer->EnableUserEvent(auiDisableFlags, false, UserEvents::SENDER_GAMEPLAY);
}

void TESObjectREFR::ReenableInputForPlayer() {
    BSTSmartPointer<BSInputEnableLayer> penableLayer;
    spExtraList->GetInputEnableLayer(penableLayer);
    if (penableLayer) {
        AddChange(0x80000000);
        spExtraList->SetInputEnableLayer(BSTSmartPointer<BSInputEnableLayer>());
    }
}
