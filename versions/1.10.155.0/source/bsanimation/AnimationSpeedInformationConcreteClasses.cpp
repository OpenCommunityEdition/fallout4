#include <math.h>
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/animationspeedinformationconcreteclasses.h"
#include "bsanimation/bsanimationenums.h"
#include "bsanimation/bsspeedsampledata.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstobjectarena.h"
#include "bscore/bsttuple.h"
#include "bsmain/setting.h"
#include "bsmain/xinisetting.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nistream.h"
#include "gamebryo/corelibs/nisystem/nibinarystream.h"

namespace SaveLoadBinaryHelpers { void LoadFixedString(NiBinaryStream &arStream, BSFixedString &arFixedString); }
namespace { extern SettingT<INISettingCollection> fMaxSpeedAdjustmentPercentS; }
extern BSFixedString IndividualClipAnimationSpeedContourNameSC;
extern BSFixedString SpeedSampledAnimationSpeedContourNameSC;
extern BSFixedString CollectionAnimationSpeedContourNameSC;
namespace SaveLoadBinaryHelpers { bool LoadContourArray(NiBinaryStream &, unsigned int, BSTArray<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &); }
extern const float DEG_1;

#ifdef BETAVERSION
namespace SaveLoadBinaryHelpers { void SaveContourArray(NiBinaryStream &, const BSTArray<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> &); }
#endif

namespace {

const float fDirectionAngleDifferenceToUseBinForSC = DEG_1;
SettingT<INISettingCollection> fMaxSpeedAdjustmentPercentS("fMaxSpeedAdjustmentPercent:Animation", 2.0f);
BSFixedString IndividualClipAnimationSpeedContourNameSC("IndividualClipAnimationSpeedContour");
BSFixedString SpeedSampledAnimationSpeedContourNameSC("SpeedSampledAnimationSpeedContour");
BSFixedString CollectionAnimationSpeedContourNameSC("CollectionAnimationSpeedContourName");

}  // namespace

IndividualClipAnimationSpeedContour::IndividualClipAnimationSpeedContour() : MovementDirection(NiPoint3::ZERO), fSpeed(0.0f) {}

IndividualClipAnimationSpeedContour::~IndividualClipAnimationSpeedContour() {}



AnimationSpeedInformationTypes::GraphSpeedInputResponse IndividualClipAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionImpl(const AnimationSpeedInformationTypes::RequestedSpeed &arRequestedSpeed, float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &, AnimationSpeedInformationTypes::GraphSpeedInput &arGraphSpeedInput, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &arStateAdjustementToMakeA) const {
    if (QDirectionMin().QEmpty() || !AreDirectionsCloseEnoughToUseAsBin(afDirectionC, QDirectionMin().GetFirst().First))
        return AnimationSpeedInformationTypes::GSIR_NO_SPEED_INFO_AVAILABLE;
    arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(fSpeed);
    if (PlaybackSpeedVariable.QLength()) {
        float fRatio = (arRequestedSpeed - fSpeed) / fSpeed;
        float fMaxAdjustment = fMaxSpeedAdjustmentPercentS.uValue.f;
        if (fabsf(fRatio) < fMaxAdjustment) {
            arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(arRequestedSpeed);
            arStateAdjustementToMakeA.Add<BSFixedString const &, float>(PlaybackSpeedVariable, fRatio + 1.0f);
            return AnimationSpeedInformationTypes::GSIR_CAN_BE_REACHED;
        }
        arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(((fRatio > 0.0f ? 1.0f : -1.0f) * fMaxAdjustment + 1.0f) * fSpeed);
        arStateAdjustementToMakeA.Add<BSFixedString const &, float>(PlaybackSpeedVariable,
            fRatio < 1.0f ? 1.0f - fMaxAdjustment : fMaxAdjustment + 1.0f);
        return AnimationSpeedInformationTypes::GSIR_NEAREST_RETURNED;
    }
    if (fabsf(arRequestedSpeed - fSpeed) < 1.1920929e-07f) {
        arGraphSpeedInput = AnimationSpeedInformationTypes::GraphSpeedInput(fSpeed);
        return AnimationSpeedInformationTypes::GSIR_CAN_BE_REACHED;
    }
    return AnimationSpeedInformationTypes::GSIR_NO_SPEED_INFO_AVAILABLE;
}



void IndividualClipAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream &arStream, unsigned int) {
    arStream.Read(&MovementDirection, 4);
    arStream.Read(&MovementDirection.y, 4);
    arStream.Read(&MovementDirection.z, 4);
    SaveLoadBinaryHelpers::LoadFixedString(arStream, PlaybackSpeedVariable);
    arStream.Read(&fSpeed, 4);
}

SpeedSampledAnimationSpeedContour::SpeedSampledAnimationSpeedContour() : DataZeroCentered(true) {}

SpeedSampledAnimationSpeedContour::~SpeedSampledAnimationSpeedContour() {}





void SpeedSampledAnimationSpeedContour::LoadBinaryImpl(NiBinaryStream &arStream, unsigned int auiStreamVersionC) {
    StoredSpeedData.LoadBinary(arStream);
    if (auiStreamVersionC >= 3) {
        unsigned int uinumOptimalArray = 0;
        arStream.Read(&uinumOptimalArray, 4);
        OptimalDirectionAndSpeedA.SetSize(uinumOptimalArray);
        for (unsigned int ui = 0; ui < uinumOptimalArray; ++ui) {
            arStream.Read(&(&OptimalDirectionAndSpeedA.GetFirst())[ui], 4);
            arStream.Read(&(&OptimalDirectionAndSpeedA.GetFirst())[ui].Second, 4);
        }
    }
    if (auiStreamVersionC >= 6)
        arStream.Read(&DataZeroCentered, 1);
}

CollectionAnimationSpeedContour::CollectionAnimationSpeedContour() : bDirectionCollection(false) {}

CollectionAnimationSpeedContour::~CollectionAnimationSpeedContour() {}



AnimationSpeedInformationTypes::GraphSpeedInputResponse CollectionAnimationSpeedContour::GetGraphSpeedForRequestedSpeedAndDirectionImpl(const AnimationSpeedInformationTypes::RequestedSpeed &arRequestedSpeed, float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &arLastStateAdjustementMadeAC, AnimationSpeedInformationTypes::GraphSpeedInput &arGraphSpeedInput, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &arStateAdjustementToMakeA) const {
    if (bDirectionCollection)
        return GetGraphSpeedForRequestedSpeedAndDirectionForDirectionContourHelper(arRequestedSpeed, afDirectionC,
            arLastStateAdjustementMadeAC, arGraphSpeedInput, arStateAdjustementToMakeA);
    return GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(arRequestedSpeed, afDirectionC, arLastStateAdjustementMadeAC,
        arGraphSpeedInput, arStateAdjustementToMakeA);
}

bool CollectionAnimationSpeedContour::GetOptimalSpeedsForDirectionImpl(float afDirectionC,
    BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed> &arOptimalSpeedA) const {
    bool breturnVal = false;
    for (unsigned int ui = 0; ui < ContourA.QSize(); ++ui) {
        if (bDirectionCollection && breturnVal)
            break;
        AnimationSpeedContour *contour = ContourA[ui].GetPtr();
        if (contour) {
            if (contour->GetOptimalSpeedsForDirection(afDirectionC, arOptimalSpeedA) || breturnVal)
                breturnVal = true;
        }
    }
    return breturnVal;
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
