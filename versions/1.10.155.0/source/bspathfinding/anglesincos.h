#pragma once
#include "bspathfinding/bsnavmeshdef.h"

class NiPoint2;
class NiPoint3;
struct AngleSinCos;
struct AngleSinCosArc;

struct AngleSinCos {
    AngleSinCos(const AngleSinCos & arSinCos);
    AngleSinCos(float afCos, float afSin);
    AngleSinCos(float arSinCos);
    AngleSinCos();
    AngleSinCos & operator=(const AngleSinCos & arSinCos) {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }
    AngleSinCos operator+(const AngleSinCos & arSinCos) const;
    AngleSinCos operator-(const AngleSinCos & arSinCos) const;
    AngleSinCos & operator+=(const AngleSinCos & arSinCos);
    AngleSinCos & operator-=(const AngleSinCos & arSinCos);
    bool Invariant() const;
    void SetAngle(float);
    float GetAngle() const;
    void MultiplyBy2();
    void DivideBy2();
    NiPoint2 ComputePoint2(float) const;
    NiPoint3 ComputePoint3(float afRadius) const;
    static bool WithinTolerance(const AngleSinCos & arAngle1, const AngleSinCos & arAngle2, float afSinCosTolerance);
    static ANGLE_DIRECTION GetDirection(const AngleSinCos &, const AngleSinCos &);
    int QQuadrant() const;
    bool operator<(const AngleSinCos & arAngle) const;
    bool operator>(const AngleSinCos & arAngle) const;
    bool operator<=(const AngleSinCos & arAngle) const;
    bool operator>=(const AngleSinCos &) const;
    static const float fAngleSinCosDefaultToleranceC;
    static const AngleSinCos AngleSinCos0;
    static const AngleSinCos AngleSinCosPI2;
    static const AngleSinCos AngleSinCosPI;
    float fCos;  // 0x0
    float fSin;  // 0x4
};

struct AngleSinCosArc {
    AngleSinCosArc(const AngleSinCosArc & arRange);
    AngleSinCosArc(const AngleSinCos & arStart, const AngleSinCos & arEnd, ANGLE_DIRECTION aeDir);
    AngleSinCosArc();
    bool Invariant() const;
    bool WithinRange(const AngleSinCos & arAngle) const;
    float GetAngleLength() const;
    float GetLength(float afRadius) const;
    void GetMidAngle(AngleSinCos & arOutMidAngle) const;
    AngleSinCos Start;  // 0x0
    AngleSinCos End;  // 0x8
    ANGLE_DIRECTION Dir;  // 0x10
};
