#include "gamebryo/corelibs/nianimation/niinterpscalar.h"

float NiInterpScalar::Linear(float fTime, float fP, float fQ) {
    return (1.0f - fTime) * fP + fTime * fQ;
}

float NiInterpScalar::Bezier(float fTime, float fP, float fDP, float fQ, float fDQ) {
    float A = 2.0f;
    float B = 3.0f;
    float fValue = 2.0f;
    return (((fDP + fDQ - (fQ - fP) * fValue) * fTime + ((fQ - fP) * B - (fDP * A + fDQ))) * fTime + fDP) * fTime + fP;
}

float NiInterpScalar::TCB(float fTime, float fP, float fPDD, float fQ, float fQDS) {
    float A = 2.0f;
    float B = 3.0f;
    float fValue = 2.0f;
    return (((fPDD + fQDS - (fQ - fP) * fValue) * fTime + ((fQ - fP) * B - (fPDD * A + fQDS))) * fTime + fPDD) * fTime + fP;
}

void NiInterpScalar::AdjustBezier(float fLastValue, float fLastTime, float &fLastOut, float fNextValue, float fNextTime,
    float &fNextIn, float fNewTime, float fNewValue, float &fNewIn, float &fNewOut) {
    float t = fNextValue - fLastValue;
    float fOldDeltaX = fNextTime - fLastTime;
    float b = fNewTime - fLastTime;
    float fOldDeltaT = fNextTime - fNewTime;
    float a = b / fOldDeltaX;
    float fNewDeltaTB = -2.0f * t + fLastOut + fNextIn;
    float fNewDeltaTA = 3.0f * t - 2.0f * fLastOut - fNextIn;
    fNewIn = ((3.0f * fNewDeltaTB * a + 2.0f *fNewDeltaTA) * a + fLastOut) / fOldDeltaX;
    fNewOut = fNewIn * fOldDeltaT;
    fNewIn *= b;
    fLastOut *= b / fOldDeltaX;
    fNextIn *= fOldDeltaT / fOldDeltaX;
}
