#pragma once
#include "bscore/bscoremath.h"
#include "bspathfinding/bsnavmeshdef.h"
#include "gamebryo/corelibs/nimain/nipoint2.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

// An angle as its cosine and sine. Sums and comparisons need no trigonometry.
struct AngleSinCos {
    AngleSinCos() {}
    AngleSinCos(float afAngle) : fCos(BSCos(afAngle)), fSin(BSSin(afAngle)) {}
    AngleSinCos(float afCos, float afSin) : fCos(afCos), fSin(afSin) {}
    AngleSinCos(const AngleSinCos &arSinCos) : fCos(arSinCos.fCos), fSin(arSinCos.fSin) {}

    AngleSinCos &operator=(const AngleSinCos &arSinCos) {
        fCos = arSinCos.fCos;
        fSin = arSinCos.fSin;
        return *this;
    }

    AngleSinCos operator+(const AngleSinCos &arSinCos) const {
        return AngleSinCos(fCos * arSinCos.fCos - fSin * arSinCos.fSin, fSin * arSinCos.fCos + fCos * arSinCos.fSin);
    }

    AngleSinCos operator-(const AngleSinCos &arSinCos) const {
        return AngleSinCos(fCos * arSinCos.fCos + fSin * arSinCos.fSin, fSin * arSinCos.fCos - fCos * arSinCos.fSin);
    }

    AngleSinCos &operator+=(const AngleSinCos &arSinCos) {
        float fOldCos = fCos;
        float fOldSin = fSin;
        fCos = fOldCos * arSinCos.fCos - fOldSin * arSinCos.fSin;
        fSin = fOldSin * arSinCos.fCos + fOldCos * arSinCos.fSin;
        return *this;
    }

    AngleSinCos &operator-=(const AngleSinCos &arSinCos) {
        float fOldCos = fCos;
        float fOldSin = fSin;
        fCos = fOldCos * arSinCos.fCos + fOldSin * arSinCos.fSin;
        fSin = fOldSin * arSinCos.fCos - fOldCos * arSinCos.fSin;
        return *this;
    }

    bool Invariant() const {
        return _isnan(static_cast<double>(fCos)) == 0 && _isnan(static_cast<double>(fSin)) == 0 &&
            fabsf(fCos * fCos + fSin * fSin - 1.0f) <= fAngleSinCosDefaultToleranceC;
    }

    void SetAngle(float afAngle) {
        fCos = BSCos(afAngle);
        fSin = BSSin(afAngle);
    }
    float GetAngle() const { return BSATan2(fSin, fCos); }

    void MultiplyBy2() { *this += *this; }

    void DivideBy2() {
        float fNewCos = fCos + 1.0f;
        float fNewSin = fSin;
        float fInvLength = BSFastInvSqrt(fNewCos * fNewCos + fNewSin * fNewSin);
        if (fInvLength >= fAngleSinCosDefaultToleranceC * fAngleSinCosDefaultToleranceC) {
            fCos = fNewCos * fInvLength;
            fSin = fNewSin * fInvLength;
        } else {
            fCos = 0.0f;
            fSin = 1.0f;
        }
    }

    NiPoint2 ComputePoint2(float afRadius) const { return NiPoint2(fCos * afRadius, fSin * afRadius); }
    NiPoint3 ComputePoint3(float afRadius) const { return NiPoint3(fCos * afRadius, fSin * afRadius, 0.0f); }

    static bool WithinTolerance(const AngleSinCos &arAngle1, const AngleSinCos &arAngle2, float afSinCosTolerance) {
        return BSAbs(arAngle1.fCos - arAngle2.fCos) <= afSinCosTolerance && BSAbs(arAngle1.fSin - arAngle2.fSin) <= afSinCosTolerance;
    }
    static ANGLE_DIRECTION GetDirection(const AngleSinCos &, const AngleSinCos &);

    // 0 to 3, counted from the positive x axis to the left.
    int QQuadrant() const {
        int iQuadrant = fSin < 0.0f ? 3 : 0;
        if (fCos < 0.0f)
            iQuadrant ^= 1;
        return iQuadrant;
    }

    bool operator<(const AngleSinCos &arAngle) const {
        int iQuadrant = QQuadrant();
        int iOtherQuadrant = arAngle.QQuadrant();
        return iQuadrant < iOtherQuadrant ||
               (iQuadrant == iOtherQuadrant && (((iQuadrant == 0 || iQuadrant == 3) && fSin < arAngle.fSin) ||
                                                ((iQuadrant == 1 || iQuadrant == 2) && fSin > arAngle.fSin)));
    }

    bool operator>(const AngleSinCos &arAngle) const {
        int iQuadrant = QQuadrant();
        int iOtherQuadrant = arAngle.QQuadrant();
        return iQuadrant > iOtherQuadrant ||
               (iQuadrant == iOtherQuadrant && (((iQuadrant == 0 || iQuadrant == 3) && fSin > arAngle.fSin) ||
                                                ((iQuadrant == 1 || iQuadrant == 2) && fSin < arAngle.fSin)));
    }

    bool operator<=(const AngleSinCos &arAngle) const {
        int iQuadrant = QQuadrant();
        int iOtherQuadrant = arAngle.QQuadrant();
        return iQuadrant < iOtherQuadrant ||
               (iQuadrant == iOtherQuadrant && (((iQuadrant == 0 || iQuadrant == 3) && fSin <= arAngle.fSin) ||
                                                ((iQuadrant == 1 || iQuadrant == 2) && fSin >= arAngle.fSin)));
    }

    bool operator>=(const AngleSinCos &arAngle) const {
        int iQuadrant = QQuadrant();
        int iOtherQuadrant = arAngle.QQuadrant();
        return iQuadrant > iOtherQuadrant ||
               (iQuadrant == iOtherQuadrant && (((iQuadrant == 0 || iQuadrant == 3) && fSin >= arAngle.fSin) ||
                                                ((iQuadrant == 1 || iQuadrant == 2) && fSin <= arAngle.fSin)));
    }

    static const float fAngleSinCosDefaultToleranceC;
    static const AngleSinCos AngleSinCos0;
    static const AngleSinCos AngleSinCosPI2;
    static const AngleSinCos AngleSinCosPI;

    float fCos;
    float fSin;
};

// The angles from a start to an end in a direction.
struct AngleSinCosArc {
    AngleSinCosArc() {}
    AngleSinCosArc(const AngleSinCos &arStart, const AngleSinCos &arEnd, ANGLE_DIRECTION aeDir) : Start(arStart), End(arEnd), Dir(aeDir) {}
    AngleSinCosArc(const AngleSinCosArc &arRange) : Start(arRange.Start), End(arRange.End), Dir(arRange.Dir) {}

    bool Invariant() const;

    bool WithinRange(const AngleSinCos &arAngle) const {
        const AngleSinCos &rFrom = Dir == AD_CCW ? Start : End;
        const AngleSinCos &rTo = Dir == AD_CCW ? End : Start;
        AngleSinCos Range = rTo - rFrom;
        AngleSinCos Delta = arAngle - rFrom;
        return Delta <= Range;
    }

    float GetAngleLength() const {
        AngleSinCos Delta = End - Start;
        float fAngle = Delta.GetAngle();
        if (Dir == AD_CCW) {
            if (fAngle < 0.0f)
                fAngle = DEG_360 + fAngle;
        } else {
            if (fAngle < 0.0f)
                fAngle = -fAngle;
            else
                fAngle = DEG_360 - fAngle;
        }
        return fAngle;
    }

    float GetLength(float afRadius) const { return GetAngleLength() * afRadius; }

    void GetMidAngle(AngleSinCos &arOutMidAngle) const {
        arOutMidAngle = End;
        arOutMidAngle -= Start;

        // Half of the angle is on the wrong side if the arc takes the long way.
        bool bOpposite = (arOutMidAngle.QQuadrant() >= 2) == (Dir == AD_CCW);
        arOutMidAngle.DivideBy2();
        if (bOpposite)
            arOutMidAngle += AngleSinCos::AngleSinCosPI;
        arOutMidAngle += Start;
    }

    AngleSinCos Start;
    AngleSinCos End;
    ANGLE_DIRECTION Dir;
};
