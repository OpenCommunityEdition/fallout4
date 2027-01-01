#pragma once
#include "gamebryo/corelibs/nimain/nitconvertingstrideiterator.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiColorA;
class NiPoint2;
class NiPoint3;
struct NiBlendIndices;
struct NiBlendWeights;

class NiGeometryDataIteratorNiColorA : public NiTConvertingStrideIterator<NiColorA> {
public:
    NiGeometryDataIteratorNiColorA(void *, unsigned __int64, __int64, bool);
    NiGeometryDataIteratorNiColorA();
    void Get(__int64, NiColorA &) const;
    void Set(__int64, const NiColorA &);
};

struct NiBlendWeights {
    NiBlendWeights(float f0, float f1, float f2, float f3) {
        fWeights[0] = f0;
        fWeights[1] = f1;
        fWeights[3] = f3;
        fWeights[2] = f2;
    }
    NiBlendWeights();
    const float &operator[](int) const;
    float &operator[](int);
    bool operator!=(const NiBlendWeights &);
    bool operator==(const NiBlendWeights &);
    static const NiBlendWeights ZERO;
    float fWeights[4];
};

class NiGeometryDataIteratorNiBlendWeights : public NiTConvertingStrideIterator<NiBlendWeights> {
public:
    NiGeometryDataIteratorNiBlendWeights(void *, unsigned __int64, __int64, bool);
    NiGeometryDataIteratorNiBlendWeights();
    void Get(__int64, NiBlendWeights &) const;
    void Set(__int64, const NiBlendWeights &);
};

struct NiBlendIndices {
    const unsigned char &operator[](int) const;
    unsigned char &operator[](int);
    unsigned char Indices[4];
};

class NiGeometryDataIteratorNiBlendIndices : public NiTConvertingStrideIterator<NiBlendIndices> {
public:
    NiGeometryDataIteratorNiBlendIndices(void *, unsigned __int64, __int64, bool);
    NiGeometryDataIteratorNiBlendIndices();
    void Get(__int64, NiBlendIndices &) const;
    void Set(__int64, const NiBlendIndices &);
};

class NiGeometryDataIteratorNiPoint2 : public NiTConvertingStrideIterator<NiPoint2> {
public:
    NiGeometryDataIteratorNiPoint2(void *, unsigned __int64, __int64, bool);
    NiGeometryDataIteratorNiPoint2();
    void Get(__int64, NiPoint2 &) const;
    void Set(__int64, const NiPoint2 &);
};

class NiGeometryDataIteratorNiPoint3 : public NiTConvertingStrideIterator<NiPoint3> {
public:
    NiGeometryDataIteratorNiPoint3(void *, unsigned __int64, __int64, bool);
    NiGeometryDataIteratorNiPoint3() {}
    void Get(NiPoint3 &kValue) { kValue = *(const NiPoint3 *)m_pvCurrentPosition; }
    void Get(__int64 iIndex, NiPoint3 &kValue) const { kValue = *(const NiPoint3 *)((const char *)m_pvCurrentPosition + m_iStride * iIndex); }
    void Set(const NiPoint3 &);
    void Set(__int64, const NiPoint3 &);
};
