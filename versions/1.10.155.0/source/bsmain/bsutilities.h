#pragma once
#include <directxmath.h>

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

class BSUtilities {
public:
    static void SetAlwaysDraw(NiAVObject * apObject);
    static NiAVObject * GetObjectByName(NiAVObject * apScene, const BSFixedString & aName) {
        return GetObjectByName(apScene, aName, true, true);
    }
    static NiAVObject * GetObjectByName(NiAVObject * apScene, const BSFixedString & aName, bool bTestScenegraph, bool abDefer);
    static void ProcessSelectiveUpdate(NiAVObject * apObject);
    static void GetRotationZToVector(const NiPoint3A & apVector, NiMatrix3 & arResult);
    static void GetRotationZToVectorTranspose(const NiPoint3A & apVector, NiMatrix3 & arResult);
    static const char * GetTextureName(NiTexture * apTexture);
    static void SetSequenceFileName(NiControllerSequence * apSequence, const char * apName);
    static const char * GetSequenceFileName(NiControllerSequence * apSequence);
    static void ReflectCameraAboutArbitraryPlane(NiCamera * apCamera, NiPlane * apPlane, NiCamera * apReflectedCamera);
    static bool HasMorpherController(NiObjectNET * apObj);
    static bool HasParticleSystem(NiObjectNET * apObj);
    static unsigned short ConvertFloatToHalf(float afValue);
    static float ConvertHalfToFloat(unsigned short afValue);
    static void RotateVector(const NiPoint3 & arVector, float afAngle, NiPoint3 & arRotatedVector, unsigned int auiAxis);
    static void RotateVector(NiPoint3 & arVector, float afAngle, unsigned int auiAxis);
    static void GenerateConvexHull2D(ScrapHeap * apScrapHeap, unsigned int auiInCount, const BSTPoint2<int, BSTPointDefaultOps<int> > * apIn, unsigned int & auiOutCount, unsigned int * apOut);
    static void GetInverseWorldMatrix(const NiTransform & aWorld, bool abSkinned, DirectX::XMMATRIX & aOut);
    static void GetInverseWorldMatrix(const NiTransform & aWorld, bool abSkinned, _D3DMATRIX & aOut);
    static BSFlattenedBoneTree * GetFlattenedBoneTree(NiAVObject * apObj);
    static void NonUniformScaleAVObject(NiMatrix3 & arRot, float afXMult, float afYMult, float afZMult);
    static void ApplyTransformToVerticesAndNormals(const NiTransform & aTrans, unsigned int aiVertCount, NiPoint3 * apInVerts, NiPoint3 * apOutVerts, NiPoint3 * apInNorms, NiPoint3 * apOutNorms);
    static const char * GetLocalAppDataPath() { return &*BSUtilities::pLocalAppDataPath; }
    static const char * GetPersonalPath() { return &*BSUtilities::pPersonalPath; }
    static void SetLocalAppDataPath(const char * apPath);
    static void SetPersonalPath(const char * apPath);
protected:
    static char pLocalAppDataPath[260];
    static char pPersonalPath[260];
};
