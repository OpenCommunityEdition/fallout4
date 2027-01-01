#pragma once
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiColorA;
class NiPoint3;
template <class T> class BSScrapArray;

class BSShapeConstructor {
public:
    typedef BSScrapArray<NiPoint3> VertexArray;
    typedef BSScrapArray<NiColorA> ColorArray;
    typedef BSScrapArray<unsigned short> IndicesArray;
    typedef BSScrapArray<unsigned char> BoolArray;
    virtual ~BSShapeConstructor();
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &, BSScrapArray<NiColorA> &, BSScrapArray<unsigned short> &);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned char> & arBoolArray);
};

class BSBoxConstructor : public BSShapeConstructor {
public:
    BSBoxConstructor(const NiPoint3 & arExtents);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned char> & arBoolArray);
protected:
    NiPoint3 Extents;  // 0x8
};

class BSOrientedBoxConstructor : public BSShapeConstructor {
public:
    BSOrientedBoxConstructor(const NiPoint3 & arLeftVertex, const NiPoint3 & arRightVertex, float afDepth, float afHeight);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned char> & arBoolArray);
protected:
    NiPoint3 LeftVertex;  // 0x8
    NiPoint3 RightVertex;  // 0x14
    float fDepth;  // 0x20
    float fHeight;  // 0x24
};

class BSSphereConstructor : public BSShapeConstructor {
public:
    BSSphereConstructor(float afRadius, unsigned int auiIterations);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
    void CreateVertexArray(BSScrapArray<NiPoint3> & arVertexArray);
protected:
    float fRadius;  // 0x8
    unsigned int uiIterations;  // 0xc
};

class BSCylinderConstructor : public BSShapeConstructor {
public:
    BSCylinderConstructor(float afTopRadius, float afBottomRadius, float afHeight, bool abTube, unsigned int auiSlices);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned char> & arBoolArray);
protected:
    float fTopRadius;  // 0x8
    float fBottomRadius;  // 0xc
    float fHeight;  // 0x10
    unsigned int uiSlices;  // 0x14
    bool bTube;  // 0x18
};

class BSCapsuleConstructor : public BSShapeConstructor {
public:
    BSCapsuleConstructor(float afRadius, float afHeight, unsigned int auiSlices);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned char> & arBoolArray);
protected:
    float fRadius;  // 0x8
    float fHeight;  // 0xc
    unsigned int uiSlices;  // 0x10
};

class BSArrowConstructor : public BSShapeConstructor {
public:
    BSArrowConstructor(float afSize, const NiPoint3 & arVector);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
protected:
    float fSize;  // 0x8
    NiPoint3 Vector;  // 0xc
};

class BSCircleConstructor : public BSShapeConstructor {
public:
    BSCircleConstructor(float afRadius, unsigned int auiSlices);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned char> & arBoolArray);
protected:
    float fRadius;  // 0x8
    unsigned int uiSlices;  // 0xc
};

class BSRingConstructor : public BSShapeConstructor {
public:
    BSRingConstructor(float afInnerRadius, float afOuterRadius, unsigned int auiSlices);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
protected:
    float fOuterRadius;  // 0x8
    float fInnerRadius;  // 0xc
    unsigned int uiSlices;  // 0x10
};

class BSFlatArrowConstructor : public BSShapeConstructor {
public:
    BSFlatArrowConstructor(float, float, float);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
protected:
    float fLength;  // 0x8
    float fWidth;  // 0xc
    float fRatio;  // 0x10
};

class BSFlatQuadConstructor : public BSShapeConstructor {
public:
    BSFlatQuadConstructor(float afLength, float afWidth);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
protected:
    float fLength;  // 0x8
    float fWidth;  // 0xc
};

class BSDiskConstructor : public BSShapeConstructor {
public:
    BSDiskConstructor(float afRadius, float afStartAngle, float afEndAngle, unsigned int auiSlices);
    BSDiskConstructor(float afRadius, unsigned int auiSlices);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> & arVertexArray, BSScrapArray<NiColorA> & arColorArray, BSScrapArray<unsigned short> & arIndicesArray);
protected:
    float fRadius;  // 0x8
    float fStartAngle;  // 0xc
    float fEndAngle;  // 0x10
    unsigned int uiSlices;  // 0x14
};

template <class T>
class BSSupportedShapeConstructor : public BSShapeConstructor {
    // TODO BSSupportedShapeConstructor: DEPENDENT BSSupportedShapeConstructor(const T &)
    // TODO CreateTriangleData: DEPENDENT CreateTriangleData(BSScrapArray<NiPoint3> &, BSScrapArray<NiColorA> &, BSScrapArray<DEPENDENT> &)
    // TODO CreateWireData: DEPENDENT CreateWireData(BSScrapArray<NiPoint3> &, BSScrapArray<NiColorA> &, BSScrapArray<DEPENDENT> &)
    // TODO CreateVertexArray: DEPENDENT CreateVertexArray(BSScrapArray<NiPoint3> &)
    // TODO operator=: DEPENDENT operator=(const BSSupportedShapeConstructor<T> &)
protected:
    const T & rFunctor;
};

class BSRoundedConeSupportFunctor {
public:
    BSRoundedConeSupportFunctor(float afHeight, float afAngle);
    void operator()(NiPoint3 & arVertex) const;
protected:
    float fHeight;  // 0x0
    float fAngle;  // 0x4
};
