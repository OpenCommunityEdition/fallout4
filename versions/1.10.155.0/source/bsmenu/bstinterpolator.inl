#pragma once

template <class T, class InterpFunc, template <class> class CurrFunc>
void BSTInterpolator<T, InterpFunc, CurrFunc>::StartInterpolation(InterpFunc &aInterpFunc, CurrFunc<T> &aCurrFunc, T aStart, T aFinish,
                                                                  float afMilliseconds, float afStartPercent) {
    Interpolate = aInterpFunc;
    GetCurr = aCurrFunc;
    Start = aStart;
    Finish = aFinish;
    fDuration = afMilliseconds;
    float fStartMillis = static_cast<float>(appTimer.QTimeMS());
    fStartTime = fStartMillis - afMilliseconds * afStartPercent;
    bFinished = false;
}

template <class T, class InterpFunc, template <class> class CurrFunc>
void BSTInterpolator<T, InterpFunc, CurrFunc>::StartInterpolation(T aStart, T aFinish, float afMilliseconds, float afStartPercent) {
    StartInterpolation(Interpolate, GetCurr, aStart, aFinish, afMilliseconds, afStartPercent);
}

template <class T, class InterpFunc, template <class> class CurrFunc>
void BSTInterpolator<T, InterpFunc, CurrFunc>::GetCurrent(T &aCurrent) {
    GetCurr(aCurrent, Start, Finish, GetInterpolationValue());
}

template <class T, class InterpFunc, template <class> class CurrFunc>
float BSTInterpolator<T, InterpFunc, CurrFunc>::GetPercent() {
    float fPercent = 1.0f;
    if (!bFinished) {
        float fCurrentTime = static_cast<float>(appTimer.QTimeMS());
        if (fCurrentTime < fStartTime + fDuration)
            fPercent = (fCurrentTime - fStartTime) / (fStartTime + fDuration - fStartTime);
        bFinished = fCurrentTime >= fStartTime + fDuration;
    }
    return fPercent;
}

template <class T, class InterpFunc, template <class> class CurrFunc>
float BSTInterpolator<T, InterpFunc, CurrFunc>::GetInterpolationValue() {
    return bFinished ? 1.0f : Interpolate(GetPercent());
}
