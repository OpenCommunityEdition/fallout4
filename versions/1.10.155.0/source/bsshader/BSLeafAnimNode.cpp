#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bsshader/bsfadenode.h"
#include "bsshader/bsleafanimnode.h"
#include "gamebryo/corelibs/nimain/nicloningprocess.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nistream.h"

extern SettingT<INISettingCollection> fDefaultLeafAmplitudeRef;
extern SettingT<INISettingCollection> fDefaultLeafFrequency;
namespace BSRandom { float FloatTwoPi(); }

SettingT<INISettingCollection> fDefaultLeafAmplitudeRef("fDefaultLeafAmplitudeRef:Graphics", 10.0f);
SettingT<INISettingCollection> fDefaultLeafFrequency("fDefaultLeafFrequency:Graphics", 4.0f);

BSLeafAnimNode::BSLeafAnimNode() : fSqrDistanceToCamera(0.0f), fLeafAmplitudeRefr(fDefaultLeafAmplitudeRef.Float()) {
    float fFloat = fDefaultLeafFrequency.Float();
    fPreviousTimer = 0.0f;
    fLeafFrequency = fFloat;
    fRunningTime = BSRandom::FloatTwoPi();
}

BSLeafAnimNode::BSLeafAnimNode(NiNode *apNode) : BSFadeNode(apNode), fSqrDistanceToCamera(0.0f),
                               fLeafAmplitudeRefr(fDefaultLeafAmplitudeRef.Float()) {
    float fFloat = fDefaultLeafFrequency.Float();
    fPreviousTimer = 0.0f;
    fLeafFrequency = fFloat;
    fRunningTime = BSRandom::FloatTwoPi();
}

BSLeafAnimNode::~BSLeafAnimNode() {}

void BSLeafAnimNode::LoadBinary(NiStream &arStream) {
    NiNode::LoadBinary(arStream);
}

void BSLeafAnimNode::LinkObject(NiStream &arStream) {
    NiNode::LinkObject(arStream);
}

void BSLeafAnimNode::SaveBinary(NiStream &arStream) {
    NiNode::SaveBinary(arStream);
}

bool BSLeafAnimNode::IsEqual(NiObject *apObject) {
    return NiNode::IsEqual(apObject);
}

void BSLeafAnimNode::CopyMembers(BSLeafAnimNode *pDest, NiCloningProcess &arCloneData) {
    BSFadeNode::CopyMembers(pDest, arCloneData);
}

float BSLeafAnimNode::GetAdjustedAmplitude() const {
    return fWindNoise * fLeafAmplitudeRefr;
}
