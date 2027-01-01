#include "bscore/bscoremath.h"
#include "bscore/bsspinlock.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bsmain/bstexturestreamer.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsshadermanager.h"
#include "bsshader/shadowscenenode.h"
#include "game/ai/playercharacter.h"
#include "game/misc/main.h"
#include "game/misc/texturemanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitarray.h"
#include "gamebryo/corelibs/nimain/nitcollection.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/gamebryoenums.h"
#include "shared/fileio/tes.h"
#include "shared/formcomponents/tesform.h"
#include "shared/misc/bgsgrassmanager.h"
#include "shared/tesforms/world/tesobjectcell.h"
#include "shared/tesforms/world/tesobjectrefr.h"

namespace BSTextureStreamer { bool SubmitBatch(BSTextureStreamer::TextureModifyBatch &arBatch); }
namespace BSTextureStreamer { void BeginBatch(BSTextureStreamer::TextureModifyBatch &arBatch); }
namespace BSTextureStreamer { void ReleaseBatch(BSTextureStreamer::TextureModifyBatch &arBatch); }
namespace { extern BSTArray<unsigned int> DetachedCellIDA[2]; }
namespace BSTextureStreamer { void CreateTextureModifyBatchNoLimit(TextureModifyBatch *&); }
extern volatile unsigned int LocalTag;
extern unsigned int LocalTagValue;
namespace BSTextureStreamer { void ReleaseBatch(TextureModifyBatch &); }
namespace { void ResetAllToggles(); }
namespace BSTextureStreamer { bool SubmitBatch(TextureModifyBatch &); }
namespace BSTextureStreamer { bool TryAddToBatch(TextureModifyBatch &, NiTexture *, volatile unsigned int *, unsigned int &, unsigned int); }
extern NiPointer<PlayerCharacter> pPlayer;
unsigned int GetDesiredDegradeLevel(const NiPoint3 &arLocation, float afAdditionalRadius);
namespace { extern float fLevelDistancesDegrade[]; }

#ifdef BETAVERSION
int BSsprintf(char *, unsigned __int64, const char *, ...);
#endif

namespace {

SettingT<INISettingCollection> fUpdateTextureTime("fUpdateTextureTime:General", 1.5f);
SettingT<INISettingCollection> bForceUpdateDiffuseOnly("bForceUpdateDiffuseOnly:General", true);
SettingT<INISettingCollection> iTextureDegradeDistance0("iTextureDegradeDistance0:General", 800);
SettingT<INISettingCollection> iTextureDegradeDistance1("iTextureDegradeDistance1:General", 1500);
SettingT<INISettingCollection> iTextureUpgradeDistance0("iTextureUpgradeDistance0:General", 600);
SettingT<INISettingCollection> iTextureUpgradeDistance1("iTextureUpgradeDistance1:General", 1200);
SettingT<INISettingCollection> fTextureUpgradeDisabledMinSpeed("fTextureUpgradeDisabledMinSpeed:General", 600.0f);
SettingT<INISettingCollection> bDegradeDetachedTextures("bDegradeDetachedTextures:General", true);
BSTArray<unsigned int, BSTArrayHeapAllocator> DetachedCellIDA[2];

}  // namespace

BSEventNotifyControl CellDetachWatcher::ProcessEvent(const CellAttachDetachEvent &arEvt, BSTEventSource<CellAttachDetachEvent> *) {
    if (arEvt.eType == CellAttachDetachEvent::POST_CELL_DETACH && arEvt.rCell.Get3D()) {
        unsigned int uielementIndex = arEvt.rCell.GetFormID();
        AddUnique(DetachedCellIDA[!arEvt.rCell.Get3D()->QAlreadyTraversed()], uielementIndex);
    }
    return Continue;
}

namespace {

BSSpinLock TextureUpdateInProgress;

}  // namespace

TextureUpdateStage::TextureUpdateStage(const char *apName) {}

bool TextureUpdateStage::QToggle() {
    return bRoundToggleS;
}

bool TextureUpdateStage::QNoUpgrade() {
    return bNoUpgradeS;
}

void TextureUpdateStage::ForceAllowUpgrade() {
    bNoUpgradeS = false;
}

const NiPoint3 &TextureUpdateStage::QWorldCenter() {
    return WorldCenter;
}

#ifdef BETAVERSION
unsigned int TextureUpdateStage::QIterTotal() const {
    return uiIterTotal;
}

unsigned int TextureUpdateStage::QProcessedCount() const {
    return uiProcessedCount;
}

unsigned int TextureUpdateStage::QFrameCount() const {
    return uiFrameCount;
}

const char *TextureUpdateStage::QStageName() const {
    return pStageName;
}

void TextureUpdateStage::GetDescription(char *apBuffer, unsigned int auiBufferSize) const {
    BSsprintf(apBuffer, auiBufferSize, "%s-F:%03u, C:%04u, P:%04u", pStageName, uiFrameCount, uiIterTotal, uiProcessedCount);
}
#endif

void TextureUpdateStage::SetEnabled(bool abTF) {
    bEnabledS = abTF;
}

bool TextureUpdateStage::QEnabled() {
    return bEnabledS && bUseTextureUpgrade.Bool();
}

void TextureUpdateStage::SetRestricted(bool abTF) {
    bRestrictedS = abTF;
}

void TextureUpdateStage::OutputTotals() {}

void TextureUpdateStage::EndBatch() {
    bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*pCurTextureBatch);
}

void TextureUpdateStage::SetRoundToggle(bool abToggle) {
    bRoundToggleS = abToggle;
}

void TextureUpdateStage::CreateTextureModifyBatchForce() {
    BSTextureStreamer::CreateTextureModifyBatchNoLimit(pTextureBatchForce);
}

void TextureUpdateStage::DestroyTextureModifyBatchForce() {
    delete pTextureBatchForce;
    pTextureBatchForce = 0;
}

void TextureUpdateStage::SetCurrentTextureModifyBatch(BSTextureStreamer::TextureModifyBatch &arTextureBatch) {
    pCurTextureBatch = &arTextureBatch;
}

BSTextureStreamer::TextureModifyBatch &TextureUpdateStage::QCurrentTextureModifyBatch() {
    return *pCurTextureBatch;
}

BSTextureStreamer::TextureModifyBatch &TextureUpdateStage::QTextureModifyBatch() {
    return TextureBatch;
}

BSTextureStreamer::TextureModifyBatch &TextureUpdateStage::QTextureModifyBatchForce() {
    return *pTextureBatchForce;
}

bool TextureUpdateStage::TryAddToBatch(NiTexture *apTexture, unsigned int aDegradeLevel) {
    return BSTextureStreamer::TryAddToBatch(*pCurTextureBatch, apTexture, &uiTextureBatchTag, uiTextureBatchTagValue, aDegradeLevel);
}

void TextureUpdateStage::ResetBatch() {
    BSTextureStreamer::ReleaseBatch(*pCurTextureBatch);
    uiTextureBatchTag = 0;
    uiTextureBatchTagValue = uiTextureBatchTag;
    bBatchSubmitted = false;
}

#ifdef BETAVERSION
void TextureUpdateStage::AddObjects(unsigned int auiObjects) {
    uiObjectTotalS += auiObjects;
}
#endif

void TextureUpdateStage::AddFrame() {
    ++uiFrameS;
}

void TextureUpdateStage::ResetFrame() {}

#ifdef BETAVERSION
void TextureUpdateStage::FinishStage() {
    uiIterTotal = 0;
    uiProcessedCount = 0;
    uiFrameCount = 0;
}
#endif

unsigned int GetDesiredDegradeLevel(const NiPoint3 &arLocation, float afAdditionalRadius) {
    unsigned int uiret = 0;
    if (pPlayer && pPlayer->QShouldUseHighSpeedLoading()) {
        uiret = 2;
    } else {
        NiPoint3 vector;
        vector = arLocation - TextureUpdateStage::QWorldCenter();
        const float fdistance = vector.Length() - afAdditionalRadius;
        for (; uiret < 2; ++uiret) {
            if (fdistance <= fLevelDistancesDegrade[uiret])
                break;
        }
    }
    return uiret;
}

SettingT<INISettingCollection> TextureUpdateStage::bUseTextureUpgrade("bUseTextureUpgrade:LOD", true);
BSTextureStreamer::TextureModifyBatch TextureUpdateStage::TextureBatch;

ProcessObjects::ProcessObjects(const char *apName, bool abDegradeAll)
    : TextureUpdateStage(apName), pPlayer3d(nullptr), pPlayer3d1stPerson(nullptr), uiWantState(0), bDegradeAll(abDegradeAll), bForceUpgrade(false),
      bNoUpgrade(false), bCalculateWantState(true), AdditionalDegrade(0) {}

ProcessObjects::~ProcessObjects() {}

bool ProcessObjects::Update() {
    uiWantState = 0;
    pPlayer3d = pPlayer->Get3D(false);
    pPlayer3d1stPerson = pPlayer->Get3D(true);
    bool btimeout = Run() == BSVisit::Stop;
    if (!btimeout) {
        unsigned int counter = ++uiUpdateStageS;
        if (uiFuncCountS && counter >= uiFuncCountS)
            uiUpdateStageS = counter % uiFuncCountS;
    }
    return btimeout;
}

void ProcessObjects::ResetFrame() {
    uiWantState = 0;
    pPlayer3d = pPlayer->Get3D(false);
    pPlayer3d1stPerson = pPlayer->Get3D(true);
}

void ProcessObjects::FinishStage() {
#ifdef BETAVERSION
    AddObjects(uiIterTotal);
#endif
    TextureUpdateStage::FinishStage();
    NextStage();
}

ProcessObjectsDetached::ProcessObjectsDetached() : ProcessObjects("Detached", true) {}

ProcessObjects1::ProcessObjects1() : ProcessObjects("Objects1", false) {}

ProcessObjects1::~ProcessObjects1() {}

BSVisit::BSVisitControl ProcessObjects1::Run() {
    return UpdateRec(Main::ObjectLODNode());
}

ProcessObjects2::ProcessObjects2() : ProcessObjects("Objects2", false) {}

ProcessObjects2::~ProcessObjects2() {}

BSVisit::BSVisitControl ProcessObjects2::Run() {
    ShadowSceneNode *psn = BSShaderManager::GetShadowSceneNode(0);
    if (psn) {
        if (psn->GetArrayCount() > 8)
            return UpdateRec(psn->GetAt(8));
        return BSVisit::Continue;
    }
    return BSVisit::Continue;
}

ProcessObjects3::ProcessObjects3() : ProcessObjects("Objects3", false) {}

ProcessObjects3::~ProcessObjects3() {}

BSVisit::BSVisitControl ProcessObjects3::Run() {
    ShadowSceneNode *psn = BSShaderManager::GetShadowSceneNode(0);
    if (psn) {
        if (psn->GetArrayCount() > 9)
            return UpdateRec(psn->GetAt(9));
        return BSVisit::Continue;
    }
    return BSVisit::Continue;
}

ProcessObjects4::ProcessObjects4() : ProcessObjects("Objects4", false) {}

ProcessObjects4::~ProcessObjects4() {}

ProcessObjectsLOD::ProcessObjectsLOD() : ProcessObjects("LOD", false) {
    bCalculateWantState = false;
}

ProcessObjectsLOD::~ProcessObjectsLOD() {}

ProcessObjectsGrass::ProcessObjectsGrass() : ProcessObjects("Grass", false) {
    bCalculateWantState = false;
}

ProcessObjectsGrass::~ProcessObjectsGrass() {}

BSVisit::BSVisitControl ProcessObjectsGrass::Run() {
    uiWantState = tes->GetInterior() ? 3 : 0;
    NiNode *proot = BGSGrassManager::QInstance().QGrassNode();
    for (unsigned int i = 0; i < proot->GetArrayCount(); ++i) {
        NiAVObject *pchild = proot->GetAt(i);
        if (pchild)
            UpdateRec(pchild);
    }
    return BSVisit::Continue;
}

ProcessObjectsDecals::ProcessObjectsDecals() : ProcessObjects("Decal", false) {}

TextureUpdateStart::TextureUpdateStart() : TextureUpdateStage("Start") {}

bool TextureUpdateStart::Update() {
    bool bResult = true;
    if (!(bBatchSubmitted && uiTextureBatchTag < uiTextureBatchTagValue)) {
        BSTextureStreamer::ReleaseBatch(*pCurTextureBatch);
        uiTextureBatchTag = 0;
        uiTextureBatchTagValue = uiTextureBatchTag;
        bBatchSubmitted = false;
        BSTextureStreamer::BeginBatch(*pCurTextureBatch);
        unsigned int uiNext = uiUpdateStageS + 1;
        uiUpdateStageS = uiNext;
        if (uiFuncCountS && uiNext >= uiFuncCountS)
            uiUpdateStageS = uiNext % uiFuncCountS;
        bResult = false;
    }
    return bResult;
}

TextureUpdateDone::TextureUpdateDone() : TextureUpdateStage("Done") {}

bool TextureUpdateDone::Update() {
    bBatchSubmitted |= BSTextureStreamer::SubmitBatch(*pCurTextureBatch);
    if (bBatchSubmitted) {
        StartOver();
        unsigned int count = uiUpdateStageS + 1;
        unsigned int limit = uiFuncCountS;
        uiUpdateStageS = count;
        if (limit && count >= limit)
            uiUpdateStageS = count % limit;
    }
    return true;
}

void TextureUpdateStage::NextStage() {
    ++uiUpdateStageS;
    BSWrap(uiUpdateStageS, 0, uiFuncCountS);
}

void TextureUpdateStage::Reset() {
    if (!bBatchSubmitted || uiTextureBatchTag >= uiTextureBatchTagValue) {
        BSTextureStreamer::ReleaseBatch(*pCurTextureBatch);
        uiTextureBatchTag = 0;
        uiTextureBatchTagValue = uiTextureBatchTag;
        bBatchSubmitted = false;
    }
    StartOver();
    ResetAllToggles();
    uiUpdateStageS = 0;
}

bool ProcessObjectsLocal::QDone() const {
    return LocalTag == LocalTagValue;
}

void ProcessObjectsLocal::SetRoot(NiAVObject *apRoot) {
    pRoot = apRoot;
}

NiAVObject *ProcessObjectsLocal::QRoot() const {
    return pRoot;
}

ProcessObjectsCheck::~ProcessObjectsCheck() {
    delete pProcess;
}

bool ProcessObjectsCheck::QReady() const {
    return !bRunning && pProcess && pProcess->pRoot;
}

void ProcessObjectsCheck::Run() {
    bRunning = true;
    pProcess->Run();
}

void ProcessObjectsCheck::Set(NiAVObject *apObject) {
    if (pProcess)
        pProcess->pRoot = apObject;
    bRunning = false;
}
