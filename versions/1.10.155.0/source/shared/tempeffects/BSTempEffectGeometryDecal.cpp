#include <intrin.h>
#include "bscore/bstimer.h"
#include "bscore/memorycontexttracker.h"
#include "bscore/memorydefs.h"
#include "bsgraphics/bsgraphicsrenderer.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceid.h"
#include "bsshader/bsfadenode.h"
#include "game/ai/playercharacter.h"
#include "game/ai/processlists.h"
#include "game/savegame/buffers/bgsloadgamebuffer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bstrishape.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsdecalnode.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectgeometrydecal.h"
#include "shared/tesforms/world/tesobjectcell.h"

#undef BS_FILE
#define BS_FILE "..\\Shared\\TempEffects\\BSTempEffectGeometryDecal.cpp"
bool BSLoadGameAVObject(BGSLoadGameBuffer *apLoadGameBuffer, NiAVObject *&aprObject, bool aIgnoreDecal, bool aIgnoreSkinnedDecal);
namespace BSTextureDB { BSResource::ErrorCode Request(const BSResource::ID &arID, BSResource::RHandleType<BSResource::Entry<NiPointer<NiTexture>, BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>, BSResource::EntryDB<BSTextureDB::DBTraits> > &arResult, bool abIsCubeMap, unsigned int auiLoadLevel, unsigned int auiPriority, bool abReplicateCubeMap, bool abIsSRGB, bool aAllowDegrade); }
namespace BSGraphics { extern Renderer gRenderer; }
void _NiAlignedFree(void *);

SettingT<INISettingCollection> bBackgroundInitializeGeometryDecals("bBackgroundInitializeGeometryDecals:Decals", true);
const NiRTTI BSTempEffectGeometryDecal::ms_RTTI("BSTempEffectGeometryDecal", &BSTempEffect::ms_RTTI);
ConcreteTempEffectFactory<BSTempEffectGeometryDecal, 3> sSkinnedDecalTempEffectFactory;

void BSTempEffectGeometryDecal::Setup() {
    Initialize();
}

void SkinnedDecalCSData::DeleteBuffers() {
    BSGraphics::gRenderer.DecRef(pSBOutputSkinnedData);
    _NiAlignedFree(pOutputSkinnedData);
    BSGraphics::gRenderer.DecRef(pSBOutputIndexData);
    _NiAlignedFree(pOutputIndexData);
    BSGraphics::gRenderer.DecRef(pSBOutputPackedData);
    _NiAlignedFree(pOutputPackedData);
}

bool BSTempEffectGeometryDecal::GetWaitingOnCSWrite() {
    return pCSData && BSGraphics::gRenderer.IsBufferWritePending(*pCSData->pSBOutputSkinnedData) &&
        BSGraphics::gRenderer.IsBufferWritePending(*pCSData->pSBOutputIndexData) &&
        BSGraphics::gRenderer.IsBufferWritePending(*pCSData->pSBOutputPackedData);
}

void BSTempEffectGeometryDecal::Attach() {
    if (!spParent)
        return;
    AutoMemContext tempMemContext(MC_RENDER_DECAL, true, BS_FILE, 997);
    if (spParent->GetRefCount() == 1 || !spParent->GetParent() || !iNumVerts || (spDecalParent && !spDecalParent->GetParent())) {
        if (spDecalParent && spDecalParent->GetRefCount() == 2 && spDecalParent->GetParent()) {
            spDecalParent->GetParent()->DetachChild(spDecalParent);
            BSFadeNode *pFade = BSFadeNode::FindParentFadeNode(spDecalParent->GetParent());
            NiPointer<BSFadeNode> spfade(pFade);
            if (pFade)
                pFade->SetFlags(pFade->QFlags() & ~0x40000000);
        }
        if (spDecalParent)
            spDecalParent = 0;
        if (spGeometry)
            spGeometry = 0;
        if (spParent)
            spParent = 0;
    } else if (spDecalParent) {
        NiNode *ptmp = spDecalParent->GetParent();
        NiAVObject *p3d = Get3D();
        spDecalParent->AttachChild(p3d, true);
        static_cast<BGSDecalNode *>(ptmp)->AddDecal(this);
        NiUpdateData UpdateData;
        ptmp->Update(UpdateData);
        if (!bDecalLoaded)
            ProcessLists::QInstance().AddTempEffect(this);
        if (spParent)
            spParent = 0;
    } else {
        spParent->AttachChild(spDecalGeometry, true);
        NiUpdateData kData(appTimer.GetTimeSeconds());
        spDecalGeometry->Update(kData);
        if (spParent)
            spParent = 0;
    }
}

void BSTempEffectGeometryDecal::StartFading() {
    fAge = 0.0f;
    fLifetime = 1.0f;
    bFading = true;
}

void BSTempEffectGeometryDecal::DetachFromWorld() {
    spDecalParent->DetachChild(spDecalGeometry);
    BSFadeNode *spFadeNode = BSFadeNode::FindParentFadeNode(spDecalParent);
    if (spFadeNode)
        spFadeNode->IncRefCount();
    NiNode *ptmp = spDecalParent;
    NiNode *pkParent = ptmp->GetParent();
    if (pkParent && !ptmp->GetChildCount())
        pkParent->DetachChild(ptmp);
    if (spFadeNode) {
        spFadeNode->SetFlags(spFadeNode->QFlags() & ~0x40000000);
        spFadeNode->AtomicUpdateGeomArray(false);
    }
    spDecalParent = 0;
    spDecalGeometry = 0;
    if (spFadeNode)
        long lCount = spFadeNode->DecRefCount();
}

NiAVObject *BSTempEffectGeometryDecal::Get3D() const {
    return spDecalGeometry;
}

void BSTempEffectGeometryDecal::LoadGame(BGSLoadGameBuffer *apLoadGameBuffer) {
    BSTempEffect::LoadGame(apLoadGameBuffer);
    unsigned int loadLevel = 0;
    bool validTexture = apLoadGameBuffer->LoadFormID(loadLevel);
    SetCell(dynamic_cast<TESObjectCELL *>(TESForm::GetFormByNumericID(loadLevel)));
    bInitialized = false;
    apLoadGameBuffer->LoadData(&pOrigin, 12);
    apLoadGameBuffer->LoadData(&pVector, 12);
    apLoadGameBuffer->LoadData(&fScale, 4);
    apLoadGameBuffer->LoadData(&kProjection, 48);
    apLoadGameBuffer->LoadData(&iBodyParts, 4);
    apLoadGameBuffer->LoadData(&fDecalRotation, 4);
    if (apLoadGameBuffer->GetVersion() >= 15)
        apLoadGameBuffer->LoadData(&SubTex, 1);
    bool isCubeMap;
    apLoadGameBuffer->LoadData(&isCubeMap, 1);
    if (isCubeMap) {
        unsigned int dir;
        unsigned int file;
        unsigned int ext;
        unsigned int iformID;
        bool isSRGB;
        bool bResult;
        apLoadGameBuffer->LoadData(&dir, 4);
        apLoadGameBuffer->LoadData(&file, 4);
        apLoadGameBuffer->LoadData(&ext, 4);
        apLoadGameBuffer->LoadData(&iformID, 4);
        apLoadGameBuffer->LoadData(&isSRGB, 1);
        apLoadGameBuffer->LoadData(&bResult, 1);
        BSResource::ID resource(dir, file, ext);
        BSTextureDB::Request(resource, hBaseTexture, bResult, iformID, 0, false, isSRGB, true);
    }
    BSTriShape *pobject = 0;
    NiAVObject *object = 0;
    bool bOtherResult = BSLoadGameAVObject(apLoadGameBuffer, object, true, true);
    pobject = dynamic_cast<BSTriShape *>(object);
    spGeometry = pobject;
    if (spGeometry)
        spParent = spGeometry->GetParent();
    NiNode *ptmp = 0;
    NiAVObject *pAVObject = 0;
    bool bNewResult = BSLoadGameAVObject(apLoadGameBuffer, pAVObject, true, false);
    ptmp = dynamic_cast<NiNode *>(pAVObject);
    NiNode *old = spDecalParent;
    spDecalParent = ptmp;
    if (spGeometry && spDecalParent)
        Initialize();
    bDecalLoaded = true;
}
