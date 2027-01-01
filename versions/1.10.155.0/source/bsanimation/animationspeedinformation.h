#pragma once
#ifdef BETAVERSION
#include <windows.h>
#include "bscore/bsstring.h"
#endif
#include "bsanimation/bsanimationenums.h"
#include "bscore/bscoremath.h"
#include "bscore/bstarray.h"
#include "bscore/bsthashmap.h"
#include "bscore/bsttuple.h"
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

    RequestedSpeed &operator=(const RequestedSpeed &arRequestedSpeedC) {
        fRequestedSpeed = arRequestedSpeedC.fRequestedSpeed;
        return *this;
    }

    bool operator==(const RequestedSpeed &arRequestedSpeedC) const { return fRequestedSpeed == arRequestedSpeedC.fRequestedSpeed; }
    operator const float() const { return fRequestedSpeed; }
    operator float() { return fRequestedSpeed; }
private:
    float fRequestedSpeed;  // 0x0
};

struct GraphSpeedInput {
    GraphSpeedInput(const float afGraphSpeedInputC);
    GraphSpeedInput();

    GraphSpeedInput &operator=(const GraphSpeedInput &arGraphSpeedInputC) {
        fGraphSpeedInput = arGraphSpeedInputC.fGraphSpeedInput;
        return *this;
    }

    bool operator==(const GraphSpeedInput &arGraphSpeedInputC) const { return fGraphSpeedInput == arGraphSpeedInputC.fGraphSpeedInput; }
    operator const float() const { return fGraphSpeedInput; }
    operator float() { return fGraphSpeedInput; }
private:
    float fGraphSpeedInput;  // 0x0
};

struct AnimationStateAdjustment {
    union Variable {
        Variable(const float aiVariableValueC) : fVariableValue(aiVariableValueC) {}
        Variable(const int aiVariableValueC) : iVariableValue(aiVariableValueC) {}
        float fVariableValue;
        int iVariableValue;
    };
    AnimationStateAdjustment();

    AnimationStateAdjustment(const BSFixedString &arVariableNameC, const float aiVariableValueC)
        : AdjustmentName(arVariableNameC), AdjustmentVariable(aiVariableValueC), bUseFloat(true), bIsVariable(true) {}

    AnimationStateAdjustment(const BSFixedString &arVariableNameC, const int aiVariableValueC)
        : AdjustmentName(arVariableNameC), AdjustmentVariable(aiVariableValueC), bUseFloat(false), bIsVariable(true) {}

    AnimationStateAdjustment(const BSFixedString &arEventNameC)
        : AdjustmentName(arEventNameC), AdjustmentVariable(0), bUseFloat(false), bIsVariable(false) {}

    bool operator==(const AnimationStateAdjustment &arStateAdjustmentC) const {
        return AdjustmentName == arStateAdjustmentC.AdjustmentName && bIsVariable == arStateAdjustmentC.bIsVariable &&
               bUseFloat == arStateAdjustmentC.bUseFloat &&
               (bUseFloat ? AdjustmentVariable.fVariableValue == arStateAdjustmentC.AdjustmentVariable.fVariableValue
                          : AdjustmentVariable.iVariableValue == arStateAdjustmentC.AdjustmentVariable.iVariableValue);
    }

    static const unsigned int uiMaxExpectedStateAdjustmentsSC;
    BSFixedString AdjustmentName;  // 0x0
    AnimationSpeedInformationTypes::AnimationStateAdjustment::Variable AdjustmentVariable;  // 0x8
    bool bUseFloat;  // 0xc
    bool bIsVariable;  // 0xd
};

}  // namespace AnimationSpeedInformationTypes

namespace AnimationSpeedInformationConstants {
const float fMaxDirectionAngleDifferenceToDetermineAlignedSC = DEG_15;
}

class AnimationSpeedContour : public BSIntrusiveRefCounted {
public:
    virtual ~AnimationSpeedContour();
private:
    virtual AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirectionImpl(const AnimationSpeedInformationTypes::RequestedSpeed &, const float, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &, AnimationSpeedInformationTypes::GraphSpeedInput &, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> &) const = 0;
    virtual bool GetOptimalSpeedsForDirectionImpl(const float, BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed> &) const = 0;
    virtual bool CreateDirectionalMinAndMaxArraysImpl(BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> &, BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> &) const = 0;
    virtual const BSFixedString & GetContourTypeImpl() const = 0;
    virtual void LoadBinaryImpl(NiBinaryStream &, const unsigned int) = 0;
#ifdef BETAVERSION
    virtual void GetDebugInfoStringImpl(const unsigned int, BSStaticStringT<260> &) const = 0;
    virtual void SaveBinaryImpl(NiBinaryStream &) const = 0;
    virtual void PostPrintDebugInfoImpl(const unsigned int) const;
#endif
    AnimationSpeedContour(const AnimationSpeedContour &);
public:
    AnimationSpeedContour();
    float CompareSpeedToContour(const AnimationSpeedInformationTypes::RequestedSpeed & arRequestedSpeed, float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arLastStateAdjustementMadeAC) const;
    AnimationSpeedInformationTypes::GraphSpeedInputResponse GetGraphSpeedForRequestedSpeedAndDirection(const AnimationSpeedInformationTypes::RequestedSpeed & arRequestedSpeedC, const float afDirectionC, const BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arLastStateAdjustementMadeAC, AnimationSpeedInformationTypes::GraphSpeedInput & arGraphSpeedInput, BSTObjectArena<AnimationSpeedInformationTypes::AnimationStateAdjustment, BSTObjectArenaScrapAlloc, 16> & arStateAdjustementToMakeA) const;

    bool GetOptimalSpeedsForDirection(const float afDirectionC, BSScrapArray<AnimationSpeedInformationTypes::RequestedSpeed> &arOptimalSpeedA) const {
        return GetOptimalSpeedsForDirectionImpl(afDirectionC, arOptimalSpeedA);
    }

    const BSFixedString & GetContourType() const { return GetContourTypeImpl(); }
    const BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & QDirectionMin() const { return DirectionMinA; }
    const BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> & QDirectionMax() const { return DirectionMaxA; }
    float QMoveStopDistanceSpeedFactor() const { return fMoveStopDistanceSpeedFactor; }
    static bool LoadBinary(NiBinaryStream & arStream, const unsigned int auiStreamVersionC, BSTSmartPointer<AnimationSpeedContour, BSTSmartPointerIntrusiveRefCount> & aspContourLoaded);
protected:
    bool CreateDirectionalMinAndMaxArrays() { return CreateDirectionalMinAndMaxArraysImpl(DirectionMinA, DirectionMaxA); }
    bool AreDirectionsCloseEnoughToUseAsBin(const float afDirection1C, const float afDirection2C) const;
private:
    AnimationSpeedContour & operator=(const AnimationSpeedContour &);
    BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> DirectionMinA;  // 0x10
    BSTArray<BSTTuple<float, AnimationSpeedInformationTypes::RequestedSpeed>, BSTArrayHeapAllocator> DirectionMaxA;  // 0x28
    BSFixedString EventToReachNode;  // 0x40
    BSFixedString StateVariableToSet;  // 0x48
    int iStateToSet;  // 0x50
    float fMoveStopDistanceSpeedFactor;  // 0x54
#ifdef BETAVERSION
public:
    void GetDebugInfoString(BSStaticStringT<260> &arDebugInfo, const unsigned int auiIndentC) const;
    void SetMoveStopDistanceSpeedFactor(const float afMoveStopDistanceSpeedFactorC);
    void SaveBinary(NiBinaryStream &arStream) const;
    void PrintDebugInfo(const unsigned int auiIndentC) const;
protected:
    void SetBaseContourInformation(const BSFixedString &arEventToReachNodeC, const BSFixedString &arStateVariableToSetC, const int aiStateToSetC);
#endif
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
#ifdef BETAVERSION
    _FILETIME ModifyTime;
#endif
#ifdef BETAVERSION
public:
    void SaveBinary(NiBinaryStream &arStream) const;
    bool AddSpeedContour(const BSFixedString &arContourNameC, BSTSmartPointer<AnimationSpeedContour> &aspSpeedContour);
    void SetModifyTime(const _FILETIME &arModifyTime);
    const _FILETIME &QModifyTime() const { return ModifyTime; }
#endif
};
