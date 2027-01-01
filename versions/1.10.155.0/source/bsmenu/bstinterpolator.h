#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

template <class T, class U, template <class> class V>
class BSTInterpolator {
    // TODO BSTInterpolator: its parameters differ between instantiations
public:
    void StartInterpolation(T aStart, T aFinish, float afMilliseconds, float afStartPercent);
    void StartInterpolation(U & aInterpFunc, V<T> & aCurrFunc, T aStart, T aFinish, float afMilliseconds, float afStartPercent);
    void GetCurrent(T & aCurrent);
    float GetPercent();
    bool QFinished() const;
    T QFinishValue() const;
    bool GetInitialized() const;
protected:
    float GetInterpolationValue();
    U Interpolate;
    V<T> GetCurr;
    T Start;
    T Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;
};

class EaseInEaseOutInterpolator {
public:
    EaseInEaseOutInterpolator();
    float operator()(float afPercent) const;
};

class EaseOutInterpolator {
public:
    EaseOutInterpolator();
    float operator()(float afPercent) const;
};

class LinearInterpolator {
public:
    LinearInterpolator();
    float operator()(float) const;
};

template <class T>
class GetCurrentPositionFunctor {
public:
    GetCurrentPositionFunctor();
};

struct RotationPositionInfo {
    NiPoint3 Position;  // 0x0
    NiQuaternion Rotation;  // 0xc
};

template <class T>
class GetCurrentRotationPositionFunctor {
    // TODO GetCurrentRotationPositionFunctor: DEPENDENT GetCurrentRotationPositionFunctor()
};
