#pragma once

class NiInterpScalar {
public:
    static float Linear(float fTime, float fP, float fQ);
    static float Bezier(float fTime, float fP, float fDP, float fQ, float fDQ);
    static float TCB(float fTime, float fP, float fPDD, float fQ, float fQDS);
    static void AdjustBezier(float fLastValue, float fLastTime, float & fLastOut, float fNextValue, float fNextTime, float & fNextIn, float fNewTime, float fNewValue, float & fNewIn, float & fNewOut);
};
