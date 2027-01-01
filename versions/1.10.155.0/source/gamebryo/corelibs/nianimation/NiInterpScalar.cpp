#include "gamebryo/corelibs/nianimation/niinterpscalar.h"

float NiInterpScalar::Linear(float fTime, float fP, float fQ) {
    return (1.0f - fTime) * fP + fTime * fQ;
}

float NiInterpScalar::Bezier(float fTime, float fP, float fDP, float fQ, float fDQ) {
    return (((fDP + fDQ - (fQ - fP) * 2.0f) * fTime + ((fQ - fP) * 3.0f - (fDP * 2.0f + fDQ))) * fTime + fDP) * fTime + fP;
}

float NiInterpScalar::TCB(float fTime, float fP, float fPDD, float fQ, float fQDS) {
    return (((fPDD + fQDS - (fQ - fP) * 2.0f) * fTime + ((fQ - fP) * 3.0f - (fPDD * 2.0f + fQDS))) * fTime + fPDD) * fTime + fP;
}

void NiInterpScalar::AdjustBezier(float fLastValue, float fLastTime, float &fLastOut, float fNextValue, float fNextTime, float &fNextIn,
    float fNewTime, float fNewValue, float &fNewIn, float &fNewOut) {
    float t = fNextValue - fLastValue;
    float fOldDeltaX = fNextTime - fLastTime;
    float b = fNewTime - fLastTime;
    float fOldDeltaT = fNextTime - fNewTime;
    float a = b / fOldDeltaX;
    fNewIn = ((3.0f * (-2.0f * t + fLastOut + fNextIn) * a + 2.0f * (3.0f * t - 2.0f * fLastOut - fNextIn)) * a + fLastOut) / fOldDeltaX;
    fNewOut = fNewIn * fOldDeltaT;
    fNewIn *= b;
    fLastOut *= b / fOldDeltaX;
    fNextIn *= fOldDeltaT / fOldDeltaX;
}
