#include <float.h>
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsmain/nishortpoint3.h"
#include "bssystem/bsfixedstring.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsblockbashdata.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern TESObjectSTAT *pBoundMarker;
extern TESObjectSTAT *pPlaneMarker;
extern TESObjectSTAT *pRoomMarker;
extern TESObjectSTAT *pPortalMarker;
extern TESObjectSTAT *pCollisionMarker;
extern TESObjectSTAT *pWaterCurrentMarker;
extern TESObjectSTAT *pWaterCurrentZoneMarker;
extern TESObjectSTAT *pSplineEndpointMarker;
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern NiPointer<PlayerCharacter> pPlayer;
int BSsprintf(char *, unsigned __int64, const char *, ...);

TESBoundObject::~TESBoundObject() {}

NiPoint3 TESBoundObject::GetBoundMin() const {
    return NiPoint3(static_cast<float>(BoundData.BoundMin.x), static_cast<float>(BoundData.BoundMin.y),
        static_cast<float>(BoundData.BoundMin.z));
}

NiPoint3 TESBoundObject::GetBoundMax() const {
    return NiPoint3(static_cast<float>(BoundData.BoundMax.x), static_cast<float>(BoundData.BoundMax.y),
        static_cast<float>(BoundData.BoundMax.z));
}

void TESBoundObject::LoadObjectBound(TESFile *apFile) {
    if (apFile && apFile->GetTESChunk() == OBND_ID)
        apFile->GetChunkData(&BoundData, 12);
}

void TESBoundObject::LoadPreviewTransform(TESFile *apFile) {
    if (apFile)
        PreviewTransform.Load(apFile);
}

void TESBoundObject::Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d) {
    Clone3D(apRequester, arsp3d, false);
}

void TESBoundObject::Clone3D(TESObjectREFR *apRequester, NiPointer<NiAVObject> &arsp3d, bool aDeepCopy) {
    AutoMemContext memContext(MC_GAME_REF, true, __FILE__, __LINE__);
    CloneLoadedGraphics(apRequester, LoadGraphics(apRequester), arsp3d, aDeepCopy);
}

bool TESBoundObject::Activate(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, TESBoundObject *apBoundObject, int aiValue) {
    Actor *pActor = dynamic_cast<Actor *>(apREFR2);
    if (pActor && apREFR) {
        pActor->PickUpObject(apREFR, aiValue, true);
        return true;
    }
    return false;
}

COMMAND_REFUSAL_TYPE TESBoundObject::CalculateDoFavor(Actor *apActor, bool abValue, TESObjectREFR *apREFR, float afValue) const {
    if (abValue && afValue > 2.0f) {
        apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_MORALITY_REFUSE, pPlayer, 0, false, false, true, false);
        return COMMAND_REFUSAL_MORAL;
    }
    return COMMAND_REFUSAL_NONE;
}

TESBoundAnimObject::TESBoundAnimObject() {}

TESBoundAnimObject::~TESBoundAnimObject() {}

TESObject::TESObject() {}

TESObject::~TESObject() {}

bool TESObject::IsOcclusionMarker() {
    return GetFormTypeAsChar() == 36 && (pRoomMarker == this || pPlaneMarker == this || pPortalMarker == this);
}

unsigned int TESObject::GetModelCount() {
    return 0;
}

void TESObject::Clone3D(TESObjectREFR *apREFR, NiPointer<NiAVObject> &arPointer, bool abValue) {}

void TESObject::UnClone3D(TESObjectREFR *apRequester) {
    AutoMemContext memContext(MC_GAME_REF, true, __FILE__, __LINE__);
    if (apRequester && apRequester->GetLoadedData())
        apRequester->GetLoadedData()->HandleList.Clear();
}

void TESObject::ClearRequesterHandle(TESObjectREFR *apRequester) {
    if (apRequester && apRequester->GetLoadedData())
        apRequester->GetLoadedData()->HandleList.Clear();
}

void TESObject::GetScaledModelFileName(TESObjectREFR *apRef, char *apScaledFileName) {
    const char *pModelFileName = GetModelFileName(apRef);
    BSsprintf(apScaledFileName, 260, "%s.%.2f", pModelFileName, apRef->GetScale());
}

bool TESObject::ReplaceModel() {
    AutoMemContext memContext(MC_GAME_REF, true, __FILE__, __LINE__);
    NiAVObject *pLoadGraphics = LoadGraphics(0);
    NiUpdateData kUpdateData;
    pLoadGraphics->Update(kUpdateData);
    return true;
}

TBO_InstanceData::~TBO_InstanceData() {}

BGSKeywordForm *TBO_InstanceData::GetKeywordData() const {
    return 0;
}

void TBO_InstanceData::CreateKeywordData() {}

void TBO_InstanceData::DeleteKeywordData() {}

BGSBlockBashData *TBO_InstanceData::GetBlockBashData() const {
    return 0;
}

void TBO_InstanceData::CreateBlockBashData() {}

void TBO_InstanceData::DeleteBlockBashData() {}

BSTArray<EnchantmentItem *, BSTArrayHeapAllocator> *TBO_InstanceData::GetEnchantmentArray() const {
    return 0;
}

void TBO_InstanceData::CreateEnchantmentArray() {}

void TBO_InstanceData::DeleteEnchantmentArray() {}

BSTArray<BGSMaterialSwap *, BSTArrayHeapAllocator> *TBO_InstanceData::GetMaterialSwapArray() const {
    return 0;
}

void TBO_InstanceData::CreateMaterialSwapArray() {}

void TBO_InstanceData::DeleteMaterialSwapArray() {}

float TBO_InstanceData::GetWeight() const {
    return -1.0f;
}

int TBO_InstanceData::GetValue() const {
    return -1;
}

unsigned int TBO_InstanceData::GetHealth() const {
    return 0;
}

float TBO_InstanceData::GetColorRemappingIndex() const {
    return FLT_MAX;
}

void TBO_InstanceData::PostApplyMods(const TESBoundObject *apBoundObject) {}

bool TESBoundObject::GetRequiresHelperObject() const {
    return this == pBoundMarker || this == pPlaneMarker || this == pRoomMarker || this == pPortalMarker || this == pCollisionMarker ||
        this == pWaterCurrentMarker || this == pWaterCurrentZoneMarker || this == pSplineEndpointMarker;
}

bool TESBoundObject::GetAttachedMarkersVisible(NiAVObject *apAVObject) const {
    return false;
}

void TESBoundObject::SetAttachedMarkersVisible(NiAVObject *apAVObject, bool abValue) {}

BGSSoundTagComponent *TESBoundObject::GetSoundTagComponent() {
    return &SoundTagComponent;
}

BGSSoundDescriptorForm *TESBoundObject::GetSoundForTag(const BSFixedString &arTag) const {
    return SoundTagComponent.LookupTag(arTag);
}
