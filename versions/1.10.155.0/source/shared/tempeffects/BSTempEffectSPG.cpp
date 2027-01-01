#include "bsmain/setting.h"
#include "game/savegame/buffers/bgssavegamebuffer.h"
#include "game/savegame/buffers/bgssaveloadbuffer.h"
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/nirtti.h"
#include "shared/misc/xgamesetting.h"
#include "shared/sky/sky.h"
#include "shared/tempeffects/bstempeffect.h"
#include "shared/tempeffects/bstempeffectspg.h"
#include "shared/tesforms/world/bgsshaderparticlegeometrydata.h"

extern SettingT<GameSettingCollection> fPrecipWindMult;

const NiRTTI BSTempEffectSPG::ms_RTTI("BSTempEffectSPG", &BSTempEffect::ms_RTTI);

namespace {

ConcreteTempEffectFactory<BSTempEffectSPG, 6> sSPGTempEffectFactory;

}  // namespace

BSTempEffectSPG::BSTempEffectSPG() : BSTempEffect(0, 0.0f), pSPGData(0), fTotalFadeTime(0.0f), fFadeTime(0.0f), bFadeIn(false) {}

void BSTempEffectSPG::Detach() {
    if (spGeometry && spGeometry->GetParent())
        spGeometry->GetParent()->DetachChild(spGeometry);
}

void BSTempEffectSPG::CreateGeometry() {
    if (pSPGData && !spGeometry)
        pSPGData->CreateShaderGeometry(Sky::GetInstance()->GetWindSpeed() * fPrecipWindMult.Float(), Sky::GetInstance()->GetWindAngle(),
            spGeometry);
}

void BSTempEffectSPG::SaveGame(BGSSaveGameBuffer *apSaveGameBuffer) {
    BSTempEffect::SaveGame(apSaveGameBuffer);
    apSaveGameBuffer->SaveFormID(pSPGData, 0);
    apSaveGameBuffer->SaveData(&fTotalFadeTime, 4, 0);
    apSaveGameBuffer->SaveData(&fFadeTime, 4, 0);
    apSaveGameBuffer->SaveData(&bFadeIn, 1, 0);
}
