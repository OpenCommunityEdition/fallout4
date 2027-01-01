#include <float.h>
#include <math.h>
#include <string.h>
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bscore/win32/bscoremath_win32.inl"
#include "bscore/win32/bsstring_win32.h"
#include "bsmain/nishortpoint3.h"
#include "bsmain/setting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "game/ai/actor.h"
#include "game/ai/aiprocess.h"
#include "game/ai/playercharacter.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/nimatrix3.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/extradata/extradatalist.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsblockbashdata.h"
#include "shared/formcomponents/bgskeywordform.h"
#include "shared/formcomponents/bgssoundtagcomponent.h"
#include "shared/formcomponents/tescontainer.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/formcomponents/tesmodel.h"
#include "shared/magic/enchantmentitem.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sharedenums.h"
#include "shared/tesforms/character/testopicdef.h"
#include "shared/tesforms/gameplay/bgsmaterialswap.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesobject.h"
#include "shared/tesforms/objects/tesobjectstat.h"
#include "shared/tesforms/world/tesobjectrefr.h"

extern SettingT<GameSettingCollection> sSteal;
extern SettingT<GameSettingCollection> sTake;
namespace TESModelDB { bool ExistsIn(const char *apNameText); }
extern TESObjectSTAT *pBoundMarker;
extern TESObjectSTAT *pPlaneMarker;
extern TESObjectSTAT *pRoomMarker;
extern TESObjectSTAT *pPortalMarker;
extern TESObjectSTAT *pCollisionMarker;
extern TESObjectSTAT *pWaterCurrentMarker;
extern TESObjectSTAT *pWaterCurrentZoneMarker;
extern TESObjectSTAT *pSplineEndpointMarker;
#undef BS_FILE
#define BS_FILE "..\\Shared\\TESForms\\Objects\\TESObject.cpp"
extern __declspec(thread) MEM_CONTEXT etMemContextS;
extern NiPointer<PlayerCharacter> pPlayer;
int BSsprintf(char *, unsigned __int64, const char *, ...);

TESBoundObject::TESBoundObject() {
    BoundData.BoundMin = NiNPShortPoint3::GetZERO();
    BoundData.BoundMax = NiNPShortPoint3::GetZERO();
}

TESBoundObject::~TESBoundObject() {}

bool TESBoundObject::CalcBoundingBox(NiAVObject *pObject, NiPoint3 *pMin, NiPoint3 *pMax, const NiPoint3 &rPos, const NiMatrix3 &rRot,
    const float &rfScale) {
    bool bincludemarkers = GetAttachedMarkersVisible(pObject);
    if (bincludemarkers)
        SetAttachedMarkersVisible(pObject, false);
    bool bpart = false;
    bool badditionalMarkersVisible = false;
    bool btri = IsMarker();
    CalcBoundingBoxRecursive(pObject, pMin, pMax, bpart, badditionalMarkersVisible, rPos, rRot, rfScale, btri);
    if (!bpart && badditionalMarkersVisible) {
        if (!btri)
            CalcBoundingBoxRecursive(pObject, pMin, pMax, bpart, badditionalMarkersVisible, rPos, rRot, rfScale, true);
        if (!bpart && badditionalMarkersVisible) {
            pMin->x = -32768.0f;
            pMin->y = -32768.0f;
            pMin->z = -32768.0f;
            pMax->x = 32767.0f;
            pMax->y = 32767.0f;
            pMax->z = 32767.0f;
        }
    }
    if (bincludemarkers)
        SetAttachedMarkersVisible(pObject, true);
    return bpart || badditionalMarkersVisible;
}

NiPoint3 TESBoundObject::GetBoundMin() const {
    return NiPoint3(static_cast<float>(BoundData.BoundMin.x), static_cast<float>(BoundData.BoundMin.y),
        static_cast<float>(BoundData.BoundMin.z));
}

NiPoint3 TESBoundObject::GetBoundMax() const {
    return NiPoint3(static_cast<float>(BoundData.BoundMax.x), static_cast<float>(BoundData.BoundMax.y),
        static_cast<float>(BoundData.BoundMax.z));
}

float TESBoundObject::GetBoundSize() const {
    short deltaX = BoundData.BoundMin.x - BoundData.BoundMax.x;
    short deltaY = BoundData.BoundMin.y - BoundData.BoundMax.y;
    short deltaZ = BoundData.BoundMin.z - BoundData.BoundMax.z;
    int squaredDistance = deltaX * deltaX + deltaY * deltaY + deltaZ * deltaZ;
    return BSSqrt(squaredDistance) * 0.5f;
}

float TESBoundObject::GetBoundXYSize() const {
    short dx = BoundData.BoundMin.x - BoundData.BoundMax.x;
    short dy = BoundData.BoundMin.y - BoundData.BoundMax.y;
    int d = dx * dx + dy * dy;
    return BSSqrt(d) * 0.5f;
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
    AutoMemContext memContext(MC_GAME_REF, true, BS_FILE, 1707);
    CloneLoadedGraphics(apRequester, LoadGraphics(apRequester), arsp3d, aDeepCopy);
}

bool TESBoundObject::ReplaceModel() {
    return ReplaceModel(TESModel::GetModel(this));
}

bool TESBoundObject::Activate(TESObjectREFR *apREFR, TESObjectREFR *apREFR2, TESBoundObject *apBoundObject, int aiValue) {
    Actor *pActor = dynamic_cast<Actor *>(apREFR2);
    if (pActor && apREFR) {
        pActor->PickUpObject(apREFR, aiValue, true);
        return true;
    }
    return false;
}

bool TESBoundObject::GetActivateText(TESObjectREFR *apItemActivated, BSStringT<char, -1, DynamicMemoryManagementPol> &arstrResultString) {
    bool bretVal = TESContainer::ContainerCanHoldType(GetFormType());
    if (bretVal && apItemActivated) {
        int icount = apItemActivated->GetCount();
        bool crime = apItemActivated->IsCrimeToActivate();
        if (icount > 1)
            arstrResultString.SPrintF("%s\n%s (%i)", apItemActivated->GetDisplayFullName(),
                crime ? sSteal.uValue.str : sTake.uValue.str, icount);
        else
            arstrResultString.SPrintF("%s\n%s", apItemActivated->GetDisplayFullName(), crime ? sSteal.uValue.str : sTake.uValue.str);
    }
    return bretVal;
}

COMMAND_REFUSAL_TYPE TESBoundObject::CalculateDoFavor(Actor *apActor, bool abValue, TESObjectREFR *apREFR, float afValue) const {
    if (abValue && afValue > 2.0f) {
        apActor->GetCurrentAIProcess()->ProcessGreet(apActor, DT_FAVORS, DST_FAVOR_MORALITY_REFUSE, pPlayer, 0, false, false, true, false);
        return COMMAND_REFUSAL_MORAL;
    }
    return COMMAND_REFUSAL_NONE;
}

bool TESBoundObject::GetLODObjectExists(bool abWarn) {
    const char *pworldFilename = TESModel::GetModel(this);
    char pnewFileName[260];
    BSstrcpy(pnewFileName, 260, "Data\\Meshes\\");
    BSstrcat(pnewFileName, 260, pworldFilename);
    unsigned __int64 pathLength = BSstrlen(pnewFileName);
    BSstrcpy(&pnewFileName[pathLength - 4], 260 - pathLength, "_lod.NIF");
    return TESModelDB::ExistsIn(pnewFileName);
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
    AutoMemContext memContext(MC_GAME_REF, true, BS_FILE, 2223);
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

void TESObject::GetLODFlatFileName(TESObjectREFR *apRef, char *pnewFileName) {
    const char *pworldFilename = GetModelFileName(apRef);
    BSstrcpy(pnewFileName, 260, "Data\\Meshes\\");
    BSstrcat(pnewFileName, 260, pworldFilename);
    unsigned __int64 len = BSstrlen(pnewFileName);
    BSstrcpy(&pnewFileName[len - 4], 260 - BSstrlen(pnewFileName), "_lod_flat.NIF");
}

void TESObject::GetDirectionalMaterialFilename(TESObjectREFR *apRef, char *apDirMaterialFilename, bool abSinglePass) {
    const char *pworldFilename = GetModelFileName(apRef);
    BSstrcpy(apDirMaterialFilename, 260, "Data\\Meshes\\");
    BSstrcat(apDirMaterialFilename, 260, pworldFilename);
    if (!abSinglePass)
        BSstrcpy(&apDirMaterialFilename[BSstrlen(apDirMaterialFilename)], 260 - BSstrlen(apDirMaterialFilename), ".Dm");
    else
        BSstrcpy(&apDirMaterialFilename[BSstrlen(apDirMaterialFilename)], 260 - BSstrlen(apDirMaterialFilename), ".Ds");
}

void TESObject::GetScaledDirectionalMaterialFilename(TESObjectREFR *apRef, char *apScaledDirMaterialFilename, bool abSinglePass) {
    char pscaledFilename[260];
    const char *pworldFilename = GetModelFileName(apRef);
    float fScale = apRef->GetScale();
    BSsprintf(pscaledFilename, 260, "%s.%.2f", pworldFilename, fScale);
    BSstrcpy(apScaledDirMaterialFilename, 260, "Data\\Meshes\\");
    BSstrcat(apScaledDirMaterialFilename, 260, pscaledFilename);
    if (!abSinglePass)
        BSstrcpy(&apScaledDirMaterialFilename[BSstrlen(apScaledDirMaterialFilename)], 260 - BSstrlen(apScaledDirMaterialFilename), "Dm");
    else
        BSstrcpy(&apScaledDirMaterialFilename[BSstrlen(apScaledDirMaterialFilename)], 260 - BSstrlen(apScaledDirMaterialFilename), "Ds");
}

bool TESObject::ReplaceModel() {
    AutoMemContext memContext(MC_GAME_REF, true, BS_FILE, 2489);
    NiAVObject *pLoadGraphics = LoadGraphics(0);
    NiUpdateData kUpdateData;
    pLoadGraphics->Update(kUpdateData);
    return true;
}

NiAVObject *TESObject::FindGeometryByName(NiAVObject *pObject, const char *cpName) {
    if (pObject) {
        NiNode *pnode = pObject->IsNode();
        if (pnode) {
            unsigned int I = pnode->GetArrayCount();
            while (I) {
                --I;
                NiAVObject *found = FindGeometryByName(pnode->GetAt(I), cpName);
                if (found)
                    return found;
            }
        } else if (pObject->IsGeometry()) {
            const char *cptest = pObject->GetName().QString();
            if (cptest && !BSstricmp(cpName, cptest))
                return pObject;
        }
    }
    return 0;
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
