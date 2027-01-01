#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bsdevices/xprefsettings.h"
#include "bsmain/xinisetting.h"
#include "bsresource/bsresourceentrydb.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "shared/distantterrain/bgsdistantobjectblock.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"
#include "shared/distantterrain/bgsterrainchunk.h"
#include "shared/distantterrain/bgsterrainmanager.h"
#include "shared/distantterrain/bgsterrainnode.h"
#include "shared/distantterrain/bgsterrainupdatemanager.h"
#include "shared/fileio/tes.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"
#include "shared/tesforms/world/tesworldspace.h"
#ifdef BETAVERSION
#include "bsmain/bscullingprocess.h"
#endif

extern TES *tes;

SettingT<INISettingCollection> bUseNewTerrainSystem("bUseNewTerrainSystem:TerrainManager", true);
SettingT<INIPrefSettingCollection> bShowLODInEditor("bShowLODInEditor:TerrainManager", false);
SettingT<INISettingCollection> bDisplayCloudLOD("bDisplayCloudLOD:TerrainManager", true);
NiPointer<NiNode> BGSTerrainManager::spLODLandRootPerLevel[4];
NiPointer<NiNode> BGSTerrainManager::spLODObjectRootPerLevel[4];
SettingT<INISettingCollection> fCameraAboveMaxHeightThreshold("fCameraAboveMaxHeightThreshold:TerrainManager", 2048.0f);

NiNode *BGSTerrainManager::GetLODLandRootForLevel(unsigned int auiLevel) {
    switch (auiLevel) {
    case 4:
        return spLODLandRootPerLevel[0];
    case 8:
        return spLODLandRootPerLevel[1];
    case 16:
        return spLODLandRootPerLevel[2];
    case 32:
        return spLODLandRootPerLevel[3];
    default:
        return 0;
    }
}

NiNode *BGSTerrainManager::GetLODObjectRootForLevel(unsigned int auiLevel) {
    switch (auiLevel) {
    case 4:
        return spLODObjectRootPerLevel[0];
    case 8:
        return spLODObjectRootPerLevel[1];
    case 16:
        return spLODObjectRootPerLevel[2];
    case 32:
        return spLODObjectRootPerLevel[3];
    default:
        return 0;
    }
}

BSSpinLock cameraTerrainLock;

NiTexture *BGSTerrainManager::GetDiffuseTextureForPoint(const NiPoint3 &aPoint) {
    BGSTerrainNode *node = pRootNode;
    if (node) {
        BGSTerrainChunk *pchunk = node->GetChunkForPoint(aPoint, false);
        if (pchunk)
            return pchunk->GetTexture(BGSTerrainChunk::CHUNK_TEXTURE_DIFFUSE);
    }
    return 0;
}

NiTexture *BGSTerrainManager::GetNormalTextureForPoint(const NiPoint3 &aPoint) {
    BGSTerrainNode *pTerrainNode = pRootNode;
    if (pTerrainNode) {
        BGSTerrainChunk *pchunk = pTerrainNode->GetChunkForPoint(aPoint, false);
        if (pchunk)
            return pchunk->GetTexture(BGSTerrainChunk::CHUNK_TEXTURE_NORMAL);
    }
    return 0;
}

BGSTerrainChunk *BGSTerrainManager::GetChunkForPoint(const NiPoint3 &aPoint, bool abMapChunk) {
    BGSTerrainNode *pTerrainNode = pRootNode;
    if (pTerrainNode)
        return pTerrainNode->GetChunkForPoint(aPoint, abMapChunk);
    return 0;
}

BGSTerrainNode *BGSTerrainManager::GetNodeForPoint(const NiPoint3 &aPoint, const unsigned int &auiLevel) {
    BGSTerrainNode *pTerrainNode = pRootNode;
    if (pTerrainNode)
        return pTerrainNode->GetNodeForPoint(aPoint, auiLevel);
    return 0;
}

bool BGSTerrainManager::GetCurrentWorldHasLOD() {
    TESWorldSpace *pWorldSpace = tes->GetWorldSpace();
    return pWorldSpace && pWorldSpace->GetTerrainManager(false) && pWorldSpace->GetTerrainManager(false)->bHasLOD;
}

#ifdef BETAVERSION
void BGSTerrainManager::AddMultiBoundDebugLines(BSCullingProcess *apCullingProcess) {
    if (pRootNode)
        pRootNode->AddMultiBoundDebugLines(apCullingProcess);
}
#endif

BGSDistantTreeBlock *BGSTerrainManager::GetTreeBlockForPoint(const NiPoint3 &aPoint) {
    BGSTerrainNode *pTerrainNode = pRootNode;
    if (pTerrainNode)
        return pTerrainNode->GetTreeBlockForPoint(aPoint);
    return 0;
}

bool BGSTerrainManager::QPendingLoads() const {
    return pUpdateManager->QPendingLoads();
}

void BGSTerrainManager::FinishAllLoads() {
    BSResource::EntryDB<BGSBtrDB::DBTraits>::QInstance().FlushLoads(0, 7);
    BSResource::EntryDB<BGSBtoDB::DBTraits>::QInstance().FlushLoads(0, 7);
    BSResource::EntryDB<BGSBttDB::DBTraits>::QInstance().FlushLoads(0, 7);
    BSResource::EntryDB<BGSBtrDB::DBTraits>::QInstance().FlushReleases();
    BSResource::EntryDB<BGSBttDB::DBTraits>::QInstance().FlushReleases();
    BSResource::EntryDB<BGSBtoDB::DBTraits>::QInstance().FlushReleases();
}

void BGSTerrainManager::RunUpdate_CellGridShift(BGSTerrainNode *apNode, const NiPoint3 &aViewPos, TESObjectCELL *apCurrentCell) {
    if (bLoadScreen)
        return;
    apNode->Update(aViewPos, apCurrentCell, 226);
    tes->InitDistantTextureBlending();
}

void BGSTerrainManager::UpdateTreeLOD(TESObjectREFR *apTreeRef) {
    UpdateTreeLOD(apTreeRef->GetParentCell());
}

void BGSTerrainManager::LoadMap() {
    BGSTerrainNode::RefreshSettings();
    BGSTerrainChunk::AllocateStaticData();
    if (pRootNode)
        pRootNode->LoadMapData();
}

void BGSTerrainManager::RestoreCullState() {
    ActiveCullState = SavedCullState;
    SetupActiveCullState();
    bCullActive = false;
}

unsigned char *BGSTerrainManager::AllotChildNodes() {
    unsigned char *pcurr = 0;
    if (&pChildNodeBufferCurr[320] <= pChildNodeBufferEnd) {
        pcurr = pChildNodeBufferCurr;
        pChildNodeBufferCurr = &pChildNodeBufferCurr[320];
    }
    return pcurr;
}

unsigned char *BGSTerrainManager::InitChildNodeBuffer() {
    unsigned int uitotal = iRootLevel;
    unsigned int uilevel = iMinLevel;
    unsigned int uifourToI = 4;
    unsigned int uiend = uifourToI - 3;
    if (uitotal > uilevel) {
        do {
            uiend += uifourToI;
            uitotal >>= 1;
            uifourToI <<= 2;
        } while (uitotal > uilevel);
    }
    uiTotalChildNodes = uiend;
    unsigned int bytes = uiend * 5 * 16;
    unsigned char *pbuffer = new unsigned char[bytes];
    pChildNodeBufferStart = pbuffer;
    pChildNodeBufferCurr = &pbuffer[80];
    pChildNodeBufferEnd = &pbuffer[bytes];
    return pbuffer;
}
