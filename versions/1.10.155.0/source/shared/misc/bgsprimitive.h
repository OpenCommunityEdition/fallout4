#pragma once
#include "gamebryo/corelibs/nimain/nicolor.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#ifdef BETAVERSION
#include "gamebryo/corelibs/nimain/bsgeometry.h"
#include "gamebryo/corelibs/nimain/bslines.h"
#endif

class BGSPrimitive;
class BGSPrimitiveBox;
class BGSPrimitiveEllipsoid;
class BGSPrimitiveLine;
class BGSPrimitivePlane;
class BGSPrimitiveSphere;
class BSFadeNode;
class BSMultiBoundShape;
class BSOcclusionBox;
class BSOcclusionPlane;
class BSPortal;
class NiColorA;
class NiPoint2;
class NiPoint3;

class BGSPrimitive {
public:
    enum PRIMITIVE_TYPE {
        PRIMITIVE_NONE,
        PRIMITIVE_BOX,
        PRIMITIVE_SPHERE,
        PRIMITIVE_PLANE,
        PRIMITIVE_LINE,
        PRIMITIVE_ELLIPSOID,
    };
    virtual ~BGSPrimitive();
#ifdef BETAVERSION
    virtual void Build() = 0;
#endif
    virtual void SetColor(const NiColorA &) = 0;
    virtual void SetRadii(const NiPoint3 &) = 0;
    virtual bool IsInside(const NiPoint3 &) const = 0;
    virtual BSMultiBoundShape *MakeMultiBoundShape(const NiPoint3 &) const { return 0; }
    static BGSPrimitive * Copy(const BGSPrimitive * apCopy);
    static BGSPrimitive * CreateAbstract(BGSPrimitive::PRIMITIVE_TYPE eType, const NiPoint3 & aRadii, const NiColorA & aColor);
    static BGSPrimitivePlane * CreatePlane(const NiPoint2 & aSize, const NiColorA & aColor);
    static BGSPrimitiveBox * CreateBox(const NiPoint3 & aSize, const NiColorA & aColor);
    static BGSPrimitiveSphere * CreateSphere(float afRadius, const NiColorA & aColor);
    static BGSPrimitiveLine * CreateLine(float fLength, const NiColorA & aColor);
    static BGSPrimitiveEllipsoid * CreateEllipsoid(const NiPoint3 & aSize, const NiColorA & aColor);
#ifndef BETAVERSION
    void Build();
#endif
    void ClearGeometryData();
#ifdef BETAVERSION
    BSGeometry *GetGeometry() const { return spGeometry; }
#endif
    bool Compare(BGSPrimitive * apCopy) const;
    BSFadeNode *GetNode() const { return spNode; }
    NiPoint3 GetRadii() const { return Radii; }
    const NiPoint3 &QRadii() const { return Radii; }
    BGSPrimitive::PRIMITIVE_TYPE GetType() const { return eType; }
    NiColorA GetColor() const { return Color; }
protected:
    BGSPrimitive();
#ifndef BETAVERSION
    static NiColorA Color;
#endif
    BGSPrimitive::PRIMITIVE_TYPE eType;  // 0x8
    NiPoint3 Radii;  // 0xc
#ifdef BETAVERSION
    NiColorA Color;  // 0x18
    NiPointer<BSGeometry> spGeometry;  // 0x28
    NiPointer<BSLines> spFrame;  // 0x30
#endif
    NiPointer<BSFadeNode> spNode;  // 0x18
#ifdef BETAVERSION
public:
    NiPoint3 GetBoundMin() const;
    NiPoint3 GetBoundMax() const;
#endif
};

class BGSPrimitivePlane : public BGSPrimitive {
public:
    virtual BSOcclusionPlane * MakeOcclusionPlane() const;
    virtual BSPortal * MakePortal() const;
    BGSPrimitivePlane();
#ifdef BETAVERSION
    virtual void Build();
#endif
    virtual void SetColor(const NiColorA & aColor);
    virtual void SetRadii(const NiPoint3 & aRadii);
    virtual bool IsInside(const NiPoint3 & aPoint) const;
};

class BGSPrimitiveBox : public BGSPrimitive {
public:
    virtual BSOcclusionBox * MakeOcclusionBox(const NiPoint3 & akAngle) const;
    BGSPrimitiveBox();
#ifdef BETAVERSION
    virtual void Build();
#endif
    virtual void SetColor(const NiColorA & aColor);
    virtual void SetRadii(const NiPoint3 & aRadii);
    virtual bool IsInside(const NiPoint3 & aPoint) const;
    virtual BSMultiBoundShape * MakeMultiBoundShape(const NiPoint3 & akAngle) const;
};

class BGSPrimitiveLine : public BGSPrimitiveBox {
public:
    BGSPrimitiveLine();
    virtual void SetRadii(const NiPoint3 & aRadii);
};

class BGSPrimitiveSphere : public BGSPrimitive {
public:
    BGSPrimitiveSphere();
#ifdef BETAVERSION
    virtual void Build();
#endif
    virtual void SetColor(const NiColorA & aColor);
#ifdef BETAVERSION
    virtual void SetRadii(const NiPoint3 &aRadii) { SetRadius(aRadii.x); }
#else
    virtual void SetRadii(const NiPoint3 &aRadii) { Radii.x = Radii.y = Radii.z = fabs(aRadii.x); }
#endif
    void SetRadius(float fRadius);
    float GetRadius() const;
    virtual bool IsInside(const NiPoint3 & aPoint) const;
    virtual BSMultiBoundShape * MakeMultiBoundShape(const NiPoint3 &) const;
};

class BGSPrimitiveEllipsoid : public BGSPrimitiveSphere {
public:
    BGSPrimitiveEllipsoid();
#ifdef BETAVERSION
    virtual void Build();
#endif
    virtual void SetRadii(const NiPoint3 & aRadii);
};
