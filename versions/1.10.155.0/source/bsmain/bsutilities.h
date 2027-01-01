#pragma once
#include <directxmath.h>
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSMain/BSUtilities.h"

class BSFixedString;
class BSFlattenedBoneTree;
class NiAVObject;
class NiCamera;
class NiControllerSequence;
class NiMatrix3;
class NiObjectNET;
class NiPlane;
class NiPoint3;
class NiPoint3A;
class NiTexture;
class NiTransform;
class ScrapHeap;
struct _D3DMATRIX;
template <class T, class U> class BSTPoint2;
template <class T> class BSTPointDefaultOps;

// The whole part, toward zero.
inline float FloatTrim(float afValue) { return static_cast<float>(static_cast<int>(afValue)); }

// Whether the two are less than afEpsilon apart.
inline bool FloatEQ(float afLhs, float afRhs, float afEpsilon) {
    if (afEpsilon < 0.0f)
        return false;
    return afLhs > afRhs ? afLhs - afRhs < afEpsilon : afRhs - afLhs < afEpsilon;
}

inline float FloatFloor(float afValue) {
    float ftrimmed = FloatTrim(afValue);
    return afValue - ftrimmed < 0.0f ? ftrimmed - 1.0f : ftrimmed;
}

inline float FloatCeil(float afValue) {
    float ftrimmed = FloatTrim(afValue);
    if (ftrimmed - afValue < 0.0f)
        ftrimmed += 1.0f;
    return ftrimmed;
}

inline int FloatToIntFloor(float afValue) { return static_cast<int>(FloatFloor(afValue)); }
inline int FloatToIntCeil(float afValue) { return static_cast<int>(FloatCeil(afValue)); }
inline int FloatToIntTruncate(float afValue) { return static_cast<int>(afValue); }
inline int FloatToInt(float afValue) { return static_cast<int>(afValue); }

template <class T>
inline bool BSIsBetween(T aValue, T aMin, T aMax) {
    return aValue >= aMin && aValue <= aMax;
}

// From x1 to x2, as value goes from y1 to y2.
inline float FLerp(float x1, float x2, float y1, float y2, float value) {
    BSASSERT(223, y1 != y2, "FLerp: y1 must not equal y2");
    return x1 + (x2 - x1) * ((value - y1) / (y2 - y1));
}

inline float FLerp(float x1, float x2, float value) { return x1 + (x2 - x1) * value; }

// Where value is between y1 and y2, from 0 to 1.
inline float FLerp01(float y1, float y2, float value) {
    BSASSERT(244, y1 != y2, "FLerp: y1 must not equal y2");
    float fresult = (value - y1) / (y2 - y1);
    if (fresult > 0.0f) {
        if (fresult >= 1.0f)
            return 1.0f;
    } else {
        fresult = 0.0f;
    }
    return fresult;
}

class BSUtilities {
public:
    static void SetAlwaysDraw(NiAVObject *apObject);
    static NiAVObject *GetObjectByName(NiAVObject *apScene, const BSFixedString &aName) {
        return GetObjectByName(apScene, aName, true, true);
    }
    static NiAVObject *GetObjectByName(NiAVObject *apScene, const BSFixedString &aName, bool bTestScenegraph, bool abDefer);
    static void ProcessSelectiveUpdate(NiAVObject *apObject);
    static void GetRotationZToVector(const NiPoint3A &apVector, NiMatrix3 &arResult);
    static void GetRotationZToVectorTranspose(const NiPoint3A &apVector, NiMatrix3 &arResult);
    static const char *GetTextureName(NiTexture *apTexture);
    static void SetSequenceFileName(NiControllerSequence *apSequence, const char *apName);
    static const char *GetSequenceFileName(NiControllerSequence *apSequence);
    static void ReflectCameraAboutArbitraryPlane(NiCamera *apCamera, NiPlane *apPlane, NiCamera *apReflectedCamera);
    static bool HasMorpherController(NiObjectNET *apObj);
    static bool HasParticleSystem(NiObjectNET *apObj);
    static unsigned short ConvertFloatToHalf(float afValue);
    static float ConvertHalfToFloat(unsigned short afValue);
    static void RotateVector(const NiPoint3 &arVector, float afAngle, NiPoint3 &arRotatedVector, unsigned int auiAxis);
    static void RotateVector(NiPoint3 &arVector, float afAngle, unsigned int auiAxis);
    static void GenerateConvexHull2D(ScrapHeap *apScrapHeap, unsigned int auiInCount, const BSTPoint2<int, BSTPointDefaultOps<int> > *apIn, unsigned int &auiOutCount, unsigned int *apOut);
    static void GetInverseWorldMatrix(const NiTransform &aWorld, bool abSkinned, DirectX::XMMATRIX &aOut);
    static void GetInverseWorldMatrix(const NiTransform &aWorld, bool abSkinned, _D3DMATRIX &aOut);
    static BSFlattenedBoneTree *GetFlattenedBoneTree(NiAVObject *apObj);
    static void NonUniformScaleAVObject(NiMatrix3 &arRot, float afXMult, float afYMult, float afZMult);
    static void ApplyTransformToVerticesAndNormals(const NiTransform &aTrans, unsigned int aiVertCount, NiPoint3 *apInVerts, NiPoint3 *apOutVerts, NiPoint3 *apInNorms, NiPoint3 *apOutNorms);
    static const char * GetLocalAppDataPath() { return &*BSUtilities::pLocalAppDataPath; }
    static const char * GetPersonalPath() { return &*BSUtilities::pPersonalPath; }
    static void SetLocalAppDataPath(const char *apPath);
    static void SetPersonalPath(const char *apPath);
protected:
    static char pLocalAppDataPath[260];
    static char pPersonalPath[260];
};
