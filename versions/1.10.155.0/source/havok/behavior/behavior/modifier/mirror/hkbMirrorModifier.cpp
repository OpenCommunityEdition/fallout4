#include "havok/behavior/behavior/modifier/mirror/hkbmirrormodifier.h"
#include "havok/source/animation/animation/rig/hkaskeleton.h"
#include "havok/source/behavior/behavior/character/hkbcharacter.h"
#include "havok/source/behavior/behavior/character/hkbcharactersetup.h"
#include "havok/source/behavior/behavior/context/hkbcontext.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratoroutput.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorpartitioninfo.h"
#include "havok/source/behavior/behavior/generator/hkbgeneratorsyncinfo.h"

void hkbMirrorModifier::modifySyncInfo(const hkbContext &arHkbContext, hkbGeneratorSyncInfo &arHkbGeneratorSyncInfo) {
    arHkbGeneratorSyncInfo.mirrorSyncInfo(arHkbContext);
}

void hkbMirrorModifier::modifyPartitionInfo(const hkbContext &arHkbContext, hkbGeneratorPartitionInfo &arHkbGeneratorPartitionInfo) {
    arHkbGeneratorPartitionInfo.mirror(*arHkbContext.m_character->getSetup()->m_animationSkeleton,
        *arHkbContext.m_character->getSetup()->getMirroredSkeleton());
}

void hkbMirrorModifier::predictiveModify(const hkbContext &arHkbContext, hkbGeneratorOutput &arHkbGeneratorOutput, float afValue) {
    modify(arHkbContext, arHkbGeneratorOutput);
}
