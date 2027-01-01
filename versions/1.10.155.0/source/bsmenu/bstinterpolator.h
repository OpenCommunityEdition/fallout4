#pragma once
#include "bscore/bscoremath.h"
#include "bscore/bstimer.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/niquaternion.h"

extern BSTimer appTimer;

// Moves a value from a start to a finish in a time. InterpFunc bends the time, CurrFunc makes the value of it.
template <class T, class InterpFunc, template <class> class CurrFunc>
class BSTInterpolator {
public:
    BSTInterpolator() : fDuration(0.0f), fStartTime(0.0f), bFinished(true) {}

    void StartInterpolation(T aStart, T aFinish, float afMilliseconds, float afStartPercent);
    void StartInterpolation(InterpFunc &aInterpFunc, CurrFunc<T> &aCurrFunc, T aStart, T aFinish, float afMilliseconds,
                            float afStartPercent);
    void GetCurrent(T &aCurrent);
    float GetPercent();

    bool QFinished() const { return bFinished; }
    T QFinishValue() const { return Finish; }
    bool GetInitialized() const { return fStartTime != 0.0f; }

protected:
    float GetInterpolationValue();

    InterpFunc Interpolate;
    CurrFunc<T> GetCurr;
    T Start;
    T Finish;
    float fDuration;
    float fStartTime;
    bool bFinished;
};

class EaseInEaseOutInterpolator {
public:
    EaseInEaseOutInterpolator() {}

    float operator()(float afPercent) const {
        float fPercent = (1.0f - BSSin(afPercent * 3.1415927f + 1.5707964f)) * 0.5f;
        BSClamp(fPercent, 0.0f, 1.0f);
        return fPercent;
    }
};

class EaseOutInterpolator {
public:
    EaseOutInterpolator() {}

    float operator()(float afPercent) const {
        float fPercent = BSCos((3.1415927f - afPercent * 3.1415927f) * 0.5f);
        BSClamp(fPercent, 0.0f, 1.0f);
        return fPercent;
    }
};

class LinearInterpolator {
public:
    LinearInterpolator() {}
    float operator()(float afPercent) const { return afPercent; }
};

template <class T>
class GetCurrentPositionFunctor {
public:
    GetCurrentPositionFunctor() {}

    template <class U>
    void operator()(U &aCurrent, U aStart, U aFinish, float afPercent) const {
        aCurrent = aStart + (aFinish - aStart) * afPercent;
    }
};

struct RotationPositionInfo {
    NiPoint3 Position;
    NiQuaternion Rotation;
};

template <class T>
class GetCurrentRotationPositionFunctor {
public:
    GetCurrentRotationPositionFunctor() {}

    template <class U>
    void operator()(U &aCurrent, U aStart, U aFinish, float afPercent) const {
        aCurrent.Rotation.Slerp(afPercent, aStart.Rotation, aFinish.Rotation);
        aCurrent.Position = aStart.Position + (aFinish.Position - aStart.Position) * afPercent;
    }
};

#include "bsmenu/bstinterpolator.inl"
