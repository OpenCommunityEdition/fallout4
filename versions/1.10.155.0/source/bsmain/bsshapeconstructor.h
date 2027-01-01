#pragma once
#include "bscore/bsscraparray.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiColorA;
class NiPoint3;

class BSShapeConstructor {
public:
    typedef BSScrapArray<NiPoint3> VertexArray;
    typedef BSScrapArray<NiColorA> ColorArray;
    typedef BSScrapArray<unsigned short> IndicesArray;
    typedef BSScrapArray<unsigned char> BoolArray;
    virtual ~BSShapeConstructor();
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &, BSScrapArray<NiColorA> &, BSScrapArray<unsigned short> &);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray);
};

class BSBoxConstructor : public BSShapeConstructor {
public:
    BSBoxConstructor(const NiPoint3 &arExtents) {
        Extents.x = arExtents.x;
        Extents.y = arExtents.y;
        Extents.z = arExtents.z;
    }
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray);
protected:
    NiPoint3 Extents;
};

class BSOrientedBoxConstructor : public BSShapeConstructor {
public:
    BSOrientedBoxConstructor(const NiPoint3 &arLeftVertex, const NiPoint3 &arRightVertex, float afDepth, float afHeight) :
        LeftVertex(arLeftVertex),
        RightVertex(arRightVertex),
        fDepth(afDepth),
        fHeight(afHeight) {
    }
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray);
protected:
    NiPoint3 LeftVertex;
    NiPoint3 RightVertex;
    float fDepth;
    float fHeight;
};

class BSSphereConstructor : public BSShapeConstructor {
public:
    BSSphereConstructor(float afRadius, unsigned int auiIterations) : fRadius(afRadius), uiIterations(auiIterations) {}
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
    void CreateVertexArray(BSScrapArray<NiPoint3> &arVertexArray);
protected:
    float fRadius;
    unsigned int uiIterations;
};

class BSCylinderConstructor : public BSShapeConstructor {
public:
    BSCylinderConstructor(float afTopRadius, float afBottomRadius, float afHeight, bool abTube, unsigned int auiSlices) :
        fTopRadius(afTopRadius),
        fBottomRadius(afBottomRadius),
        fHeight(afHeight),
        uiSlices(auiSlices),
        bTube(abTube) {
    }
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray);
protected:
    float fTopRadius;
    float fBottomRadius;
    float fHeight;
    unsigned int uiSlices;
    bool bTube;
};

class BSCapsuleConstructor : public BSShapeConstructor {
public:
    BSCapsuleConstructor(float afRadius, float afHeight, unsigned int auiSlices) :
        fRadius(afRadius),
        fHeight(afHeight),
        uiSlices(auiSlices) {
    }
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray);
protected:
    float fRadius;
    float fHeight;
    unsigned int uiSlices;
};

class BSArrowConstructor : public BSShapeConstructor {
public:
    BSArrowConstructor(float afSize, const NiPoint3 &arVector) : fSize(afSize), Vector(arVector) {}
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
protected:
    float fSize;
    NiPoint3 Vector;
};

class BSCircleConstructor : public BSShapeConstructor {
public:
    BSCircleConstructor(float afRadius, unsigned int auiSlices) : fRadius(afRadius), uiSlices(auiSlices) {}
    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray);
protected:
    float fRadius;
    unsigned int uiSlices;
};

class BSRingConstructor : public BSShapeConstructor {
public:
    BSRingConstructor(float afInnerRadius, float afOuterRadius, unsigned int auiSlices) :
        fOuterRadius(afOuterRadius),
        fInnerRadius(afInnerRadius),
        uiSlices(auiSlices) {
    }
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
protected:
    float fOuterRadius;
    float fInnerRadius;
    unsigned int uiSlices;
};

class BSFlatArrowConstructor : public BSShapeConstructor {
public:
    BSFlatArrowConstructor(float, float, float);
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
protected:
    float fLength;
    float fWidth;
    float fRatio;
};

class BSFlatQuadConstructor : public BSShapeConstructor {
public:
    BSFlatQuadConstructor(float afLength, float afWidth) : fLength(afLength), fWidth(afWidth) {}
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
protected:
    float fLength;
    float fWidth;
};

class BSDiskConstructor : public BSShapeConstructor {
public:
    BSDiskConstructor(float afRadius, float afStartAngle, float afEndAngle, unsigned int auiSlices) :
        fRadius(afRadius),
        fStartAngle(afStartAngle),
        fEndAngle(afEndAngle),
        uiSlices(auiSlices) {
    }
    BSDiskConstructor(float afRadius, unsigned int auiSlices) :
        fRadius(afRadius),
        fStartAngle(0.0f),
        fEndAngle(DEG_360),
        uiSlices(auiSlices) {
    }
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray);
protected:
    float fRadius;
    float fStartAngle;
    float fEndAngle;
    unsigned int uiSlices;
};

template <class T>
class BSSupportedShapeConstructor : public BSShapeConstructor {
public:
    BSSupportedShapeConstructor(const T &arFunctor) : rFunctor(arFunctor) {}

    // A sphere whose vertices the functor moves to the shape's surface.
    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray) {
        BSSphereConstructor Sphere(1.0f, 3);
        Sphere.CreateTriangleData(arVertexArray, arColorArray, arIndicesArray);
        for (unsigned int i = 0; i < arVertexArray.QSize(); ++i)
            rFunctor(arVertexArray[i]);
        return true;
    }

    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray) {
        BSSphereConstructor Sphere(1.0f, 3);
        Sphere.CreateWireData(arVertexArray, arColorArray, arBoolArray);
        for (unsigned int i = 0; i < arVertexArray.QSize(); ++i)
            rFunctor(arVertexArray[i]);
        return true;
    }

protected:
    const T &rFunctor;
};

class BSRoundedConeSupportFunctor {
public:
    BSRoundedConeSupportFunctor(float afHeight, float afAngle) : fHeight(afHeight), fAngle(afAngle) {}
    void operator()(NiPoint3 &arVertex) const;
protected:
    float fHeight;
    float fAngle;
};

#ifdef BETAVERSION
template <class T>
class BSSupported2DShapeConstructor : public BSShapeConstructor {
public:
    BSSupported2DShapeConstructor(const T &arFunctor) : rFunctor(arFunctor) {}

    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray) {
        BSDiskConstructor diskConstructor(1.0f, 90);
        diskConstructor.CreateTriangleData(arVertexArray, arColorArray, arIndicesArray);
        for (unsigned int i = 0; i < arVertexArray.QSize(); i++)
            rFunctor(arVertexArray[i]);
        return true;
    }

    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray) {
        BSCircleConstructor circleConstructor(1.0f, 90);
        circleConstructor.CreateWireData(arVertexArray, arColorArray, arBoolArray);
        for (unsigned int i = 0; i < arVertexArray.QSize(); i++)
            rFunctor(arVertexArray[i]);
        return true;
    }

protected:
    const T &rFunctor;
};
#endif

#ifdef BETAVERSION
template <class T, class U>
class BSModifiedShapeConstructor : public BSShapeConstructor {
public:
    BSModifiedShapeConstructor(T &arShapeConstructor, const U &arFunctor) : rShapeConstructor(arShapeConstructor), rFunctor(arFunctor) {}

    virtual bool CreateTriangleData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned short> &arIndicesArray) {
        rShapeConstructor.CreateTriangleData(arVertexArray, arColorArray, arIndicesArray);
        for (unsigned int i = 0; i < arVertexArray.QSize(); i++)
            rFunctor(arVertexArray[i]);
        return true;
    }

    virtual bool CreateWireData(BSScrapArray<NiPoint3> &arVertexArray, BSScrapArray<NiColorA> &arColorArray, BSScrapArray<unsigned char> &arBoolArray) {
        rShapeConstructor.CreateWireData(arVertexArray, arColorArray, arBoolArray);
        for (unsigned int i = 0; i < arVertexArray.QSize(); i++)
            rFunctor(arVertexArray[i]);
        return true;
    }

protected:
    void operator=(const BSModifiedShapeConstructor<T, U> &);
    BSShapeConstructor &rShapeConstructor;
    const U &rFunctor;
};
#endif
