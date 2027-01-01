#pragma once
#include "bsanimation/bsanimationenums.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstsmartpointer.h"

class AnimationSpeedContour;
class AnimationSpeedInformation;
class BSFixedString;
class BSTArrayHeapAllocator;
class NiBinaryStream;
struct BSTObjectArenaScrapAlloc;
template <class T, class U, int V> class BSTObjectArena;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T, class U> struct BSTTuple;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> class BSScrapArray;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace AnimationSpeedInformationTypes { struct AnimationStateAdjustment; struct GraphSpeedInput; struct RequestedSpeed; }

namespace AnimationSpeedInformationTypes {

struct RequestedSpeed {
    RequestedSpeed(const float afRequestedSpeedC);
    RequestedSpeed();
    AnimationSpeedInformationTypes::RequestedSpeed & operator=(const AnimationSpeedInformationTypes::RequestedSpeed & arRequestedSpeedC);
    bool operator==(const AnimationSpeedInformationTypes::RequestedSpeed & arRequestedSpeedC) const;
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
private:
    float fRequestedSpeed;  // 0x0
};

struct GraphSpeedInput {
    GraphSpeedInput(const float afGraphSpeedInputC);
    GraphSpeedInput();
    AnimationSpeedInformationTypes::GraphSpeedInput & operator=(const AnimationSpeedInformationTypes::GraphSpeedInput & arGraphSpeedInputC);
    bool operator==(const AnimationSpeedInformationTypes::GraphSpeedInput &) const;
    // TODO operator <type>: its parameters differ between instantiations
    // TODO operator <type>: its parameters differ between instantiations
private:
    float fGraphSpeedInput;  // 0x0
};

struct AnimationStateAdjustment {
    union Variable {
        Variable(const int aiVariableValueC);
        Variable(const float aiVariableValueC);
        union {
            float fVariableValue;  // 0x0
            int iVariableValue;  // 0x0
        };
    };
    AnimationStateAdjustment();
    AnimationStateAdjustment(const BSFixedString & arEventNameC);
    AnimationStateAdjustment(const BSFixedString & arVariableNameC, const int aiVariableValueC);
    AnimationStateAdjustment(const BSFixedString & arVariableNameC, const float aiVariableValueC);
    bool operator==(const AnimationSpeedInformationTypes::AnimationStateAdjustment & arStateAdjustmentC) const;
    static const unsigned int uiMaxExpectedStateAdjustmentsSC;
    BSFixedString AdjustmentName;  // 0x0
    AnimationSpeedInformationTypes::AnimationStateAdjustment::Variable AdjustmentVariable;  // 0x8
    bool bUseFloat;  // 0xc
    bool bIsVariable;  // 0xd
};

}  // namespace AnimationSpeedInformationTypes

class AnimationSpeedContour : public BSIntrusiveRefCounted {
public:
    virtual ~AnimationSpeedContour();
private:
    virtual AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionImpl(const AnimationSpeedInformationTypes::RequestedSpeed &, const float, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &, AnimationSpeedInformationTypes::GraphSpeedInput &, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &) const = 0;
    virtual bool GetOptimalSpeedsForDirectionImpl(const float, BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed> &) const = 0;
    virtual bool CreateDirectionalMinAndMaxArraysImpl(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> &, BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> &) const = 0;
    virtual const BSFixedString & GetContourTypeImpl() const = 0;
    virtual void LoadBinaryImpl(NiBinaryStream &, const unsigned int) = 0;
    AnimationSpeedContour(const AnimationSpeedContour &);
public:
    AnimationSpeedContour();
    float CompareSpeedToContour(const AnimationSpeedInformationTypes::RequestedSpeed & arRequestedSpeed, float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arLastStateAdjustementMadeAC) const;
    AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirection(const AnimationSpeedInformationTypes::RequestedSpeed & arRequestedSpeedC, const float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arLastStateAdjustementMadeAC, AnimationSpeedInformationTypes::GraphSpeedInput & arGraphSpeedInput, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arStateAdjustementToMakeA) const;
    bool GetOptimalSpeedsForDirection(const float afDirectionC, BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed> & arOptimalSpeedA) const;
    const BSFixedString & GetContourType() const;
    const BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & QDirectionMin() const;
    const BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & QDirectionMax() const;
    float QMoveStopDistanceSpeedFactor() const;
    static bool LoadBinary(NiBinaryStream & arStream, const unsigned int auiStreamVersionC, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> & aspContourLoaded);
protected:
    bool CreateDirectionalMinAndMaxArrays();
    bool AreDirectionsCloseEnoughToUseAsBin(const float afDirection1C, const float afDirection2C) const;
private:
    AnimationSpeedContour & operator=(const AnimationSpeedContour &);
    BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> DirectionMinA;  // 0x10
    BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> DirectionMaxA;  // 0x28
    BSFixedString EventToReachNode;  // 0x40
    BSFixedString StateVariableToSet;  // 0x48
    int iStateToSet;  // 0x50
    float fMoveStopDistanceSpeedFactor;  // 0x54
};

class AnimationSpeedInformation {
    AnimationSpeedInformation(const AnimationSpeedInformation &);
public:
    AnimationSpeedInformation();
    ~AnimationSpeedInformation();
    bool LoadBinary(NiBinaryStream & arStream);
    bool GetContourForStateMachine(const BSFixedString & arBehaviorPrependedStateMachineNameC, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> & aspSpeedContour) const;
private:
    AnimationSpeedInformation & operator=(const AnimationSpeedInformation &);
    BSTHashMap<BSFixedString, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> SpeedCountours;  // 0x0
};
