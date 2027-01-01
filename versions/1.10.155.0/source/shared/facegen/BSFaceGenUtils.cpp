#include <math.h>
#include <stdlib.h>
#include <string.h>
#include "bsmain/xinisetting.h"
#include "game/ai/actor.h"
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "shared/facegen/bsfacegenutils.h"
#include "shared/facegen/bsfacegenutils.local.h"
#include "shared/tesforms/character/bgsheadpart.h"
#include "shared/tesforms/character/tesnpc.h"

namespace BSFaceGenUtils {

CopyToBackBufferFunctor::CopyToBackBufferFunctor(bool abCopyBaseVerts) : bCopyBaseVerts(abCopyBaseVerts) {}

DoUpdateBodyTint::DoUpdateBodyTint(const NiColorA &arTintColor) : rTintColor(arTintColor) {}

UpdateFaceCustomizationTexturesFunctor::UpdateFaceCustomizationTexturesFunctor(TESNPC *apNPC, bool abForceNewTextures,
                                                                               bool abUpdateTextureFilenamesOnly) : pNPC(apNPC),
                                                                               bForceNewTextures(abForceNewTextures),
                                                                               bUpdateTextureFilenamesOnly(abUpdateTextureFilenamesOnly) {}

UpdateHairColorFunctor::UpdateHairColorFunctor(const NiColor &arTintColor) : rTintColor(arTintColor) {}

RemoveHeadPartFromNodeFunctor::RemoveHeadPartFromNodeFunctor(TESNPC *apNPC, NiNode *apNode, BGSHeadPart *apHeadPart) : pNPC(apNPC),
                                                             pNode(apNode), pHeadPartToRemove(apHeadPart) {}

AddHeadPartOnActorFunctor::AddHeadPartOnActorFunctor(Actor *apActor) : pActor(apActor) {}

RemoveHeadPartOnActorFunctor::RemoveHeadPartOnActorFunctor(Actor *apActor) : pActor(apActor) {}

unsigned int QCustomizationBufferSize() {
    return 0x1400;
}

unsigned int QBlendOpShaderFlag(unsigned int auiBlendOp) {
    switch (auiBlendOp) {
    case 4:
        return 2048;
    case 3:
        return 1024;
    case 2:
        return 512;
    case 1:
        return 256;
    }
    return 128;
}

SettingT<INISettingCollection> fGeneticBlendFactorSkinTone("fGeneticBlendFactorSkinTone:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorWeight("fGeneticBlendFactorWeight:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorBodyMorphRegions("fGeneticBlendFactorBodyMorphRegions:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorFacialBoneRegions("fGeneticBlendFactorFacialBoneRegions:Facegen", 0.5f);
SettingT<INISettingCollection> fGeneticBlendFactorMorphSliders("fGeneticBlendFactorMorphSliders:Facegen", 0.5f);

void FaceGenData::IncrementStamp() {
    ++Stamp;
    if (Stamp == 0)
        memset(LRU, 0, 512);
}

void FaceGenData::StampLayer(unsigned int aLayer) {
    LRU[aLayer] = Stamp;
}

}  // namespace BSFaceGenUtils
