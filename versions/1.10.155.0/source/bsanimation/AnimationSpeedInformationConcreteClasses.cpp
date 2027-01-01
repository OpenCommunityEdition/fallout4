#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationspeedinformationconcreteclasses.h"
#include "bsanimation/bsanimationenums.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

extern BSFixedString IndividualClipAnimationSpeedContourNameSC;
extern BSFixedString SpeedSampledAnimationSpeedContourNameSC;
extern BSFixedString CollectionAnimationSpeedContourNameSC;
namespace SaveLoadBinaryHelpers { bool LoadContourArray(NiBinaryStream &, unsigned int, BSTArray<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &); }

#ifdef BETAVERSION
namespace SaveLoadBinaryHelpers { void SaveContourArray(NiBinaryStream &, const BSTArray<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &); }
#endif

namespace {

SettingT<INISettingCollection> fMaxSpeedAdjustmentPercentS("fMaxSpeedAdjustmentPercent:Animation", 2.0f);

}  // namespace

IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour() : MovementDirection(NiPoint3::ZERO), fSpeed(0.0f) {}

IndividualClipAnimationSpeedContour::~IndividualClipAnimationSpeedContour() {}

const BSFixedString &IndividualClipAnimationSpeedContour::GetContourClassName() {
    return IndividualClipAnimationSpeedContourNameSC;
}

const BSFixedString &IndividualClipAnimationSpeedContour::GetContourTypeImpl() const {
    return IndividualClipAnimationSpeedContourNameSC;
}

SpeedSampledAnimationSpeedContour::SpeedSampledAnimationSpeedContour() : DataZeroCentered(true) {}

SpeedSampledAnimationSpeedContour::~SpeedSampledAnimationSpeedContour() {}

const BSFixedString &SpeedSampledAnimationSpeedContour::GetContourClassName() {
    return SpeedSampledAnimationSpeedContourNameSC;
}

const BSFixedString &SpeedSampledAnimationSpeedContour::GetContourTypeImpl() const {
    return SpeedSampledAnimationSpeedContourNameSC;
}

CollectionAnimationSpeedContour::CollectionAnimationSpeedContour() : bDirectionCollection(false) {}

CollectionAnimationSpeedContour::~CollectionAnimationSpeedContour() {}

const BSFixedString &CollectionAnimationSpeedContour::GetContourClassName() {
    return CollectionAnimationSpeedContourNameSC;
}

AnimationSpeedInformationTypes::GraphSpeedInputResponse CollectionAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionImpl(const AnimationSpeedInformationTypes::RequestedSpeed &arRequestedSpeed, float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &arLastStateAdjustementMadeAC, AnimationSpeedInformationTypes::GraphSpeedInput &arGraphSpeedInput, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &arStateAdjustementToMakeA) const {
    if (bDirectionCollection)
        return GetGraphSpeedForRequestedSpeedAndDirectionForDirectionContourHelper(arRequestedSpeed, afDirectionC,
            arLastStateAdjustementMadeAC, arGraphSpeedInput, arStateAdjustementToMakeA);
    return GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(arRequestedSpeed, afDirectionC, arLastStateAdjustementMadeAC,
        arGraphSpeedInput, arStateAdjustementToMakeA);
}

const BSFixedString &CollectionAnimationSpeedContour::GetContourTypeImpl() const {
    return CollectionAnimationSpeedContourNameSC;
}

void CollectionAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream &arStream, unsigned int auiStreamVersionC) {
    SaveLoadBinaryHelpers::LoadContourArray(arStream, auiStreamVersionC, ContourA);
    if (auiStreamVersionC >= 2)
        NiStreamLoadBinary(arStream, bDirectionCollection);
}

#ifdef BETAVERSION
void CollectionAnimationSpeedContour::SaveBinaryImpl(NiBinaryStream &arStream) const {
    SaveLoadBinaryHelpers::SaveContourArray(arStream, ContourA);
    NiStreamSaveBinary(arStream, bDirectionCollection);
}
#endif
