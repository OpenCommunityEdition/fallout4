#pragma once
#include "bscore/bstarray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class BSBezierCurve;
class BSTArrayHeapAllocator;
class NiNode;
template <class T> class BSScrapArray;
template <class T> class NiPointer;

class BSBezierCurve {
public:
    class Sample {
    public:
        Sample() : Position(NiPoint3::ZERO), fApproximateDistance(0.0f) {}
        const BSBezierCurve::Sample & operator=(const BSBezierCurve::Sample &);
        void SetPosition(const NiPoint3 &arPos) {
            Position.x = arPos.x;
            Position.y = arPos.y;
            Position.z = arPos.z;
        }
        void SetApproximateDistance(float afApprox) { fApproximateDistance = afApprox; }
        const NiPoint3 &QPosition() const { return Position; }
        float QApproximateDistance() const { return fApproximateDistance; }
    protected:
        NiPoint3 Position;
        float fApproximateDistance;
    };
    typedef BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator> SampleArray;
private:
    BSBezierCurve(const BSBezierCurve &);
public:
    BSBezierCurve();
    void GenerateCurve(const BSScrapArray<NiPoint3> &aPointsA, unsigned int auiNumSamples);
    void GenerateCurve(const BSTArray<NiPoint3, BSTArrayHeapAllocator> &aPointsA, unsigned int auiNumSamples);
    void Clear();
    NiPoint3 GetPosition(float afTime) const;
    void GetPositionAtDistance(float afDistance, NiPoint3 &arPosition) const;
    void GetTangentAtDistance(float afDistance, NiPoint3 &arTangent) const;
    float QApproximateLength() const;
    void AddSamplePoint(const NiPoint3 &arPoint);
    unsigned int QNumPoints() const { return PointsA.QSize(); }
    const NiPoint3 &QPoint(unsigned int auiIndex) const { return PointsA[auiIndex]; }
    const BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator> & QSamples() const { return SamplesA; }
    void GenerateDebugGeometry(NiPointer<NiNode> &arspNode, float afControlPointGeometryRadius, unsigned int auiNumDisplaySamples, float afSampleGeometryRadius) const;
protected:
    float GetBernsteinValue(unsigned int auiN, unsigned int auiI, float afTime) const;
private:
    BSBezierCurve & operator=(const BSBezierCurve &);
public:
    static const unsigned int stMaxPointsS;
protected:
    static float stFactorialTableS[16];
    BSTArray<NiPoint3, BSTArrayHeapAllocator> PointsA;
    BSTArray<BSBezierCurve::Sample, BSTArrayHeapAllocator> SamplesA;
};
