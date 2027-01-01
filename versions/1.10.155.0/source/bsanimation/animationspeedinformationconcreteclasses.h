#pragma once
#include "bsanimation/animationspeedinformation.h"
#include "bsanimation/bsanimationenums.h"
#include "bsanimation/bsspeedsampledata.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#ifdef BETAVERSION
class AnimationSpeedContour;
class NiPoint3;
struct BSSpeedSampleStateData;
#endif

class BSFixedString;
class BSTArrayHeapAllocator;
class NiBinaryStream;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> class BSTArray;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AnimationSpeedInformationTypes { struct AnimationStateAdjustment; struct GraphSpeedInput; struct RequestedSpeed; }

class IndividualClipAnimationSpeedContour : public AnimationSpeedContour {
public:
    IndividualClipAnimationSpeedContour();
    virtual ~IndividualClipAnimationSpeedContour();
    static const BSFixedString & GetContourClassName();
private:
    virtual AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionImpl(const AnimationSpeedInformationTypes::RequestedSpeed &, const float, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &, AnimationSpeedInformationTypes::GraphSpeedInput &, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &) const;
    virtual bool GetOptimalSpeedsForDirectionImpl(const float afDirectionC, BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed> & arOptimalSpeedA) const;
    virtual bool CreateDirectionalMinAndMaxArraysImpl(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & arDirectionMinA, BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & arDirectionMaxA) const;
    virtual const BSFixedString & GetContourTypeImpl() const;
    virtual void LoadBinaryImpl(NiBinaryStream &, const unsigned int);
#ifdef BETAVERSION
    virtual void GetDebugInfoStringImpl(const unsigned int, BSStaticStringT<260> &) const;
    virtual void SaveBinaryImpl(NiBinaryStream &) const;
#endif
    NiPoint3 MovementDirection;  // 0x58
    BSFixedString PlaybackSpeedVariable;  // 0x68
    float fSpeed;  // 0x70
#ifdef BETAVERSION
public:
    bool InitializeContour(const BSFixedString &arEventToReachNodeC, const BSFixedString &arStateVariableToSetC, const int aiStateToSetC, const NiPoint3 &arMovementVector, const float afDurationC, const BSFixedString &arPlaybackSpeedVariable);
#endif
};

class SpeedSampledAnimationSpeedContour : public AnimationSpeedContour {
public:
    SpeedSampledAnimationSpeedContour();
    virtual ~SpeedSampledAnimationSpeedContour();
    static const BSFixedString & GetContourClassName();
private:
    virtual AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionImpl(const AnimationSpeedInformationTypes::RequestedSpeed &, const float, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &, AnimationSpeedInformationTypes::GraphSpeedInput &, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &) const;
    virtual bool GetOptimalSpeedsForDirectionImpl(const float afDirectionC, BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed> & arOptimalSpeedA) const;
    virtual bool CreateDirectionalMinAndMaxArraysImpl(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & arDirectionMinA, BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & arDirectionMaxA) const;
    virtual const BSFixedString & GetContourTypeImpl() const;
    virtual void LoadBinaryImpl(NiBinaryStream & arStream, const unsigned int auiStreamVersionC);
#ifdef BETAVERSION
    virtual void GetDebugInfoStringImpl(const unsigned int, BSStaticStringT<260> &) const;
    virtual void SaveBinaryImpl(NiBinaryStream &) const;
#endif
    BSSpeedSampleStateData StoredSpeedData;  // 0x58
    BSTArray<BSTTuple<float, float>, BSTArrayHeapAllocator> OptimalDirectionAndSpeedA;  // 0x88
    bool DataZeroCentered;  // 0xa0
#ifdef BETAVERSION
public:
    bool InitializeContour(const BSFixedString &arEventToReachNodeC, const BSFixedString &arStateVariableToSetC, const int aiStateToSetC, const BSSpeedSampleStateData &arSpeedSampleDataC, const BSScrapArray<BSTTuple<float, float> > &arOptimalDirectionAndSpeedAC, const bool aDataZeroCenteredC);
    const BSSpeedSampleStateData &QSpeedData() const { return StoredSpeedData; }
#endif
};

class CollectionAnimationSpeedContour : public AnimationSpeedContour {
public:
    CollectionAnimationSpeedContour();
    virtual ~CollectionAnimationSpeedContour();
    static const BSFixedString & GetContourClassName();
private:
    virtual AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionImpl(const AnimationSpeedInformationTypes::RequestedSpeed & arRequestedSpeed, const float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arLastStateAdjustementMadeAC, AnimationSpeedInformationTypes::GraphSpeedInput & arGraphSpeedInput, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arStateAdjustementToMakeA) const;
    virtual bool GetOptimalSpeedsForDirectionImpl(const float afDirectionC, BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed> & arOptimalSpeedA) const;
    virtual bool CreateDirectionalMinAndMaxArraysImpl(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & arDirectionMinA, BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & arDirectionMaxA) const;
    virtual const BSFixedString & GetContourTypeImpl() const;
    virtual void LoadBinaryImpl(NiBinaryStream & arStream, const unsigned int auiStreamVersionC);
#ifdef BETAVERSION
    virtual void GetDebugInfoStringImpl(const unsigned int, BSStaticStringT<260> &) const;
    virtual void SaveBinaryImpl(NiBinaryStream &) const;
    virtual void PostPrintDebugInfoImpl(const unsigned int) const;
#endif
    AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionForSpeedContourHelper(const AnimationSpeedInformationTypes::RequestedSpeed & arRequestedSpeedC, const float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arLastStateAdjustementMadeAC, AnimationSpeedInformationTypes::GraphSpeedInput & arGraphSpeedInput, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arStateAdjustementToMakeA) const;
    AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionForDirectionContourHelper(const AnimationSpeedInformationTypes::RequestedSpeed & arRequestedSpeedC, const float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arLastStateAdjustementMadeAC, AnimationSpeedInformationTypes::GraphSpeedInput & arGraphSpeedInput, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arStateAdjustementToMakeA) const;
    BSTArray<BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, BSTArrayHeapAllocator> ContourA;  // 0x58
    bool bDirectionCollection;  // 0x70
#ifdef BETAVERSION
public:
    bool InitializeContour(const BSFixedString &arEventToReachNodeC, const BSFixedString &arStateVariableToSetC, const int aiStateToSetC, const BSScrapArray<BSTSmartPointer<AnimationSpeedContour> > &arContourA, const bool abDirectionCollectionC);
#endif
};
