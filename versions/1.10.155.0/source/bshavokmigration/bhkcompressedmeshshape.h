#pragma once
#include "bscore/bstarray.h"
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkshapecollection.h"
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/common/base/container/array/hkarray.h"
#include "havok/common/base/math/vector/hkvector4f.h"
#include "havok/physics2012/collide/shape/deprecated/compressedmesh/hkpcompressedmeshshape.h"
#include "havok/physics2012/collide/util/welding/hkpweldingutility.h"

class BSTArrayHeapAllocator;
class BSTriShape;
class NiAVObject;
class NiCloningProcess;
class NiColor;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkNiTriStripsShapeCinfo;
class hkQsTransformf;
class hkSerializableCinfo;
class hkpBSMaterial;
class hkpCompressedMeshShape;
class hkpNamedMeshMaterial;
class hkpShape;
struct hkContainerHeapAllocator;
template <class T> class NiTPrimitiveArray;

class bhkCompressedMeshShapeData : public NiObject {
public:
    struct DebugGeomData {
        DebugGeomData(const DebugGeomData &arSrc);
        DebugGeomData(BSTriShape *apData, unsigned int auiMaterial);
        DebugGeomData();
        ~DebugGeomData();
    private:
        DebugGeomData &operator=(const DebugGeomData &);
    public:
        NiPointer<BSTriShape> spGeomData;
        unsigned int uiMaterial;
    };
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    BHK_DECLARE_ALIGNED_ALLOCATOR();
private:
    bhkCompressedMeshShapeData(const bhkCompressedMeshShapeData &);
public:
    bhkCompressedMeshShapeData();
    virtual ~bhkCompressedMeshShapeData();
    void CopyFrom(const hkpCompressedMeshShape &arCompressedMeshShape);
    void CopyTo(hkpCompressedMeshShape &arCompressedMeshShape);
    hkArray<hkpBSMaterial, hkContainerHeapAllocator> &QMatA() { return MatA; }
    void SetWeldingType(hkpWeldingUtility::WeldingType aeType) { ucWeldingType = static_cast<unsigned char>(aeType); }
    void CacheWeldingInfo(hkpCompressedMeshShape *apMesh);
private:
    bhkCompressedMeshShapeData &operator=(const bhkCompressedMeshShapeData &);
public:
    static const NiRTTI ms_RTTI;
    BSTArray<DebugGeomData, BSTArrayHeapAllocator> DebugGeomDataA;
private:
    int iBitsPerIdx;
    int iBitsPerWIdx;
    int iWIdxMask;
    int iIdxMask;
    float fError;
    hkVector4f AABBBoundMin;
    hkVector4f AABBBoundMax;
    hkArray<unsigned int, hkContainerHeapAllocator> Mat32A;
    hkArray<unsigned short, hkContainerHeapAllocator> Mat16A;
    hkArray<unsigned char, hkContainerHeapAllocator> Mat8A;
    hkArray<hkpNamedMeshMaterial, hkContainerHeapAllocator> NamedMatA;
    hkArray<hkpBSMaterial, hkContainerHeapAllocator> MatA;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> TransfA;
    hkArray<hkpCompressedMeshShape::BigTriangle, hkContainerHeapAllocator> BigTriA;
    hkArray<hkVector4f, hkContainerHeapAllocator> BigVertA;
    hkArray<hkpCompressedMeshShape::Chunk, hkContainerHeapAllocator> ChunkA;
    hkArray<hkpCompressedMeshShape::ConvexPiece, hkContainerHeapAllocator> ConvexPieceA;
    unsigned char ucWeldingType;
    unsigned char ucMatType;
};

struct hkpCompressedMeshShapeCinfo : public hkShapeCollectionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
private:
    hkpCompressedMeshShapeCinfo(const hkpCompressedMeshShapeCinfo &);
public:
    hkpCompressedMeshShapeCinfo(bhkCompressedMeshShapeData *);
    hkpCompressedMeshShapeCinfo();
    ~hkpCompressedMeshShapeCinfo() { spData = 0; }
    void WriteCInfo(NiStream &arStream) const;
private:
    hkpCompressedMeshShapeCinfo &operator=(const hkpCompressedMeshShapeCinfo &);
public:
    NiPointer<bhkCompressedMeshShapeData> spData;
    float fRadius;
    hkVector4f Scale;
};

class bhkCompressedMeshShape : public bhkShapeCollection {
public:
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkCompressedMeshShape(const hkpCompressedMeshShapeCinfo &);
    bhkCompressedMeshShape(NiAVObject &, unsigned int);
    bhkCompressedMeshShape() {}
    virtual ~bhkCompressedMeshShape();
    hkpCompressedMeshShape *Gethk() const { return static_cast<hkpCompressedMeshShape *>(phkObject); }
    hkpCompressedMeshShape *operator*() const { return static_cast<hkpCompressedMeshShape *>(phkObject); }
    hkpCompressedMeshShapeCinfo &GetCinfo() {
        bool bResult;
        return static_cast<hkpCompressedMeshShapeCinfo &>(CreateCinfo(bResult));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    static bhkCompressedMeshShape *Getbhk(const hkpShape *apShape) {
        if (apShape)
            return reinterpret_cast<bhkCompressedMeshShape *>(apShape->m_userData);
        return 0;
    }
    virtual void Init(const hkSerializableCinfo &arInfo);
    void Init(NiAVObject &arScene, unsigned int auiFilterInfo);
    void Init(const hkNiTriStripsShapeCinfo &arInfo);
    void SetWeldingType(hkpWeldingUtility::WeldingType aeType);
    void CacheWeldingInfo();
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual unsigned int QCinfoSize() const { return 48; }
    virtual int LoadCInfo(NiStream &arStream);
    virtual void KillCinfo(bool abCreated);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual void BuildDisplayGeometry(NiNode *apNode, const NiColor &arDefColor);
    virtual void DestroyDisplayGeometry();
    virtual bool CanShare(NiCloningProcess &arCloneData) const;
    virtual unsigned int QSubMaterial(unsigned int aiKey) const;
protected:
    void CopyCinfo(hkpCompressedMeshShapeCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int uiCount;
protected:
    NiPointer<bhkCompressedMeshShapeData> spData;
};
