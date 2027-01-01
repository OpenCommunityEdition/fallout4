#include "bsmain/bstexturestreamer.h"
#include "bsmain/xinisetting.h"
#include "game/ai/playercharacter.h"
#include "game/misc/main.h"
#include "game/misc/texturemanager.local.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"
#include "gamebryo/gamebryoenums.h"

namespace BSTextureStreamer { void CreateTextureModifyBatchNoLimit(TextureModifyBatch *&); }
extern volatile unsigned int LocalTag;
extern unsigned int LocalTagValue;
namespace BSTextureStreamer { void ReleaseBatch(TextureModifyBatch &); }
namespace { void ResetAllToggles(); }
namespace BSTextureStreamer { bool SubmitBatch(TextureModifyBatch &); }
namespace BSTextureStreamer { bool TryAddToBatch(TextureModifyBatch &, NiTexture *, volatile unsigned int *, unsigned int &, unsigned int); }
extern NiPointer<PlayerCharacter> pPlayer;

namespace {

SettingT<INISettingCollection> fUpdateTextureTime("fUpdateTextureTime:General", 1.5f);
SettingT<INISettingCollection> bForceUpdateDiffuseOnly("bForceUpdateDiffuseOnly:General", true);
SettingT<INISettingCollection> iTextureDegradeDistance0("iTextureDegradeDistance0:General", 800);
SettingT<INISettingCollection> iTextureDegradeDistance1("iTextureDegradeDistance1:General", 1500);
SettingT<INISettingCollection> iTextureUpgradeDistance0("iTextureUpgradeDistance0:General", 600);
SettingT<INISettingCollection> iTextureUpgradeDistance1("iTextureUpgradeDistance1:General", 1200);
SettingT<INISettingCollection> fTextureUpgradeDisabledMinSpeed("fTextureUpgradeDisabledMinSpeed:General", 600.0f);
SettingT<INISettingCollection> bDegradeDetachedTextures("bDegradeDetachedTextures:General", true);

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

void TextureUpdateStage::SetEnabled(bool abTF) {
    bEnabledS = abTF;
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

void TextureUpdateStage::AddFrame() {
    ++uiFrameS;
}

void TextureUpdateStage::ResetFrame() {}

SettingT<INISettingCollection> TextureUpdateStage::bUseTextureUpgrade("bUseTextureUpgrade:LOD", true);

ProcessObjects::~ProcessObjects() {}

void ProcessObjects::ResetFrame() {
    uiWantState = 0;
    pPlayer3d = pPlayer->Get3D(false);
    pPlayer3d1stPerson = pPlayer->Get3D(true);
}

ProcessObjects1::~ProcessObjects1() {}

BSVisit::BSVisitControl ProcessObjects1::Run() {
    return UpdateRec(Main::ObjectLODNode());
}

ProcessObjects2::~ProcessObjects2() {}

ProcessObjects3::~ProcessObjects3() {}

ProcessObjects4::~ProcessObjects4() {}

ProcessObjectsLOD::~ProcessObjectsLOD() {}

ProcessObjectsGrass::~ProcessObjectsGrass() {}

void TextureUpdateStage::NextStage() {
    ++uiUpdateStageS;
    if (uiFuncCountS != 0 && uiUpdateStageS >= uiFuncCountS)
        uiUpdateStageS %= uiFuncCountS;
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
