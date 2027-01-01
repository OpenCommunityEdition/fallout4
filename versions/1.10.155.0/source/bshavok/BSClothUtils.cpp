#include "bscore/bstarray.h"
#include "bscore/memorymanager.h"
#include "bshavok/bsclothutils.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niobjectnet.h"
#include "gamebryo/corelibs/nimain/nistringextradata.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/source/cloth/cloth/buffer/hclbuffer.h"
#include "havok/source/cloth/cloth/buffer/hclbufferdefinition.h"

namespace BSClothUtils { extern SettingT<INISettingCollection> bAnimClothLOD; }
extern BSFixedString CachedNameExtraDataNameSC;

namespace BSClothUtils {

SettingT<INISettingCollection> bLoadLocalSetupData("bLoadLocalSetupData:Cloth", false);
SettingT<INISettingCollection> bDrawClothDeformedBones("bDrawClothDeformedBones:Cloth", false);
SettingT<INISettingCollection> bDrawParticleStepPositions("bDrawParticleStepPositions:Cloth", false);
SettingT<INISettingCollection> bAnimClothLOD("bAnimClothLOD:Cloth", true);
SettingT<INISettingCollection> bEnablePrediction("bEnablePrediction:Cloth", true);
SettingT<INISettingCollection> bEnableScaling("bEnableScaling:Cloth", true);
SettingT<INISettingCollection> fMaxRootDistanceBeforeTeleport("fMaxRootDistanceBeforeTeleport:Cloth", 100.0f);
SettingT<INISettingCollection> fMaxRootAngleBeforeTeleport("fMaxRootAngleBeforeTeleport:Cloth", 1.5707964f);
SettingT<INISettingCollection> fMaxBoneSpeedBeforeDefaultStiffness("fMaxBoneSpeedBeforeDefaultStiffness", 50.0f);

void BSTransformSet::BeginFrame(float afPreviousFrameRemainder, float afCurrentFrameReminder, float afFrameDelta, float afStepLength,
                                unsigned int auiNumSteps) {
    fFrameDelta = afFrameDelta;
    uiStepCounter = 0;
    uiNumSteps = auiNumSteps;
    fPreviousFrameRemainder = afPreviousFrameRemainder;
    fCurrentFrameRemainder = afCurrentFrameReminder;
    fStepLength = afStepLength;
}

void BSTransformSet::ResetPrediction() {
    bFirstFrame = true;
    bFirstStep = true;
}

const NiTransform &BSTransformSet::GetRootTransform() const {
    if (uiRootIdx != 0xFFFFFFFF)
        return BoneMap[uiRootIdx]->GetWorldTransform();
    return NiTransform::IDENTITY;
}

bool BSTransformSet::QClothSupportsLOD() const {
    return SimulateStateIndex != -1 && AnimateStateIndex != -1 && bAnimClothLOD.Bool();
}

void CacheCurrentAVObjectName(NiAVObject &arObj) {
    NiStringExtraData *pStringExtraData = new NiStringExtraData(arObj.GetName());
    pStringExtraData->SetName(CachedNameExtraDataNameSC);
    arObj.AddExtraData(pStringExtraData);
}

hclBuffer *BSInstantiationUtil::getUserDisplayBuffer(const hclBufferDefinition *apBufferDefinition) {
    return instantiateBSTriShapeBuffer(apBufferDefinition);
}

hclBuffer *BSInstantiationUtil::getUserStaticBuffer(const hclBufferDefinition *apBufferDefinition) {
    return instantiateBSTriShapeBuffer(apBufferDefinition);
}

void BSInstantiationUtil::instantiate() {
    instantiateBuffers();
    instantiateTransformSet();
}

}  // namespace BSClothUtils
