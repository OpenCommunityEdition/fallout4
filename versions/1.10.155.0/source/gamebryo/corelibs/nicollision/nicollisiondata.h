#pragma once
#include "gamebryo/corelibs/nicollision/nicollisiongroup.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/nipoint3.h"

class NiAVObject;
class NiBoundingVolume;
class NiCloningProcess;
class NiCollisionData;
class NiNode;
class NiOBBRoot;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiCollisionData : public NiCollisionObject {
public:
    enum PropagationMode {
        PROPAGATE_ON_SUCCESS,
        PROPAGATE_ON_FAILURE,
        PROPAGATE_ALWAYS,
        PROPAGATE_NEVER,
        PROPAGATIONMODE_POS,
    };
    enum CollisionTest {
        OBB_OBB,
        OBB_TRI,
        OBB_ABV,
        OBB_NIBOUND,
        TRI_TRI,
        TRI_ABV,
        TRI_NIBOUND,
        ABV_ABV,
        ABV_NIBOUND,
        NIBOUND_NIBOUND,
        NOTEST_NOTEST,
    };
    enum CollisionMode {
        USE_OBB,
        USE_TRI,
        USE_ABV,
        NOTEST,
        USE_NIBOUND,
        COLLISIONMODE_POS,
    };
    virtual NiPoint3 GetVelocity();
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiCollisionData * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiCollisionData();
public:
    NiCollisionData(NiAVObject * pkSceneObject);
    virtual ~NiCollisionData();
    virtual void SetSceneGraphObject(NiAVObject * pkSceneObject);
    void CreateWorldVertices();
    void UpdateWorldVertices();
    void DestroyWorldVertices();
    const NiPoint3 * GetWorldVertices() const;
    unsigned short GetTriangleCount();
    void MarkVerticesAsChanged();
    void CreateWorldNormals();
    void UpdateWorldNormals();
    void DestroyWorldNormals();
    const NiPoint3 * GetWorldNormals() const;
    void MarkNormalsAsChanged();
    void SetLocalVelocity(const NiPoint3 & kLocalVelocity);
    const NiPoint3 & GetLocalVelocity() const;
    void SetWorldVelocity(const NiPoint3 & kWorldVelocity);
    const NiPoint3 & GetWorldVelocity() const;
    static void SetEnableVelocity(bool);
    static bool GetEnableVelocity();
    void SetPropagationMode(NiCollisionData::PropagationMode ePropagation);
    NiCollisionData::PropagationMode GetPropagationMode() const;
    void SetCollisionMode(NiCollisionData::CollisionMode eCollision);
    NiCollisionData::CollisionMode GetCollisionMode() const;
    virtual void Initialize(void * pkData);
    virtual void Convert(unsigned int uiVersion, void * pkData);
    void SetEnableAuxCallbacks(bool);
    bool GetEnableAuxCallbacks();
    void SetModelSpaceABV(NiBoundingVolume * pkBV);
    NiBoundingVolume * GetModelSpaceABV() const;
    NiBoundingVolume * GetWorldSpaceABV() const;
    void SetCollideCallback(int (*)(NiCollisionGroup::Intersect &));
    int (*GetCollideCallback())(NiCollisionGroup::Intersect &);
    void SetCollideCallbackData(void *);
    void * GetCollideCallbackData();
    int FindCollisionProcessing(NiCollisionGroup::Intersect & kIntr, NiCollisionData::PropagationMode ePropagationMode1, NiCollisionData::PropagationMode ePropagationMode2);
    int TestCollisionProcessing(NiCollisionData::PropagationMode ePropagationMode1, NiCollisionData::PropagationMode ePropagationMode2);
    virtual void UpdateWorldData(NiUpdateData & UpdateData);
    void CreateOBB(int);
    void DestroyOBB();
    bool TestOBBCollisions(float fDeltaTime, NiCollisionData * pkTestData, NiAVObject * pThisObj, NiAVObject * pOtherObj, int iMaxDepth, int iTestMaxDepth);
    int FindOBBCollisions(float fDeltaTime, NiCollisionData * pkTestData, NiAVObject * pThisRoot, NiAVObject * pOtherRoot, NiAVObject * pThisObj, NiAVObject * pOtherObj, int iMaxDepth, int iTestMaxDepth, bool & bCollision);
    bool GetWorldTriangle(unsigned short, NiPoint3 *&, NiPoint3 *&, NiPoint3 *&);
    static NiCollisionData::CollisionTest GetCollisionTestType(NiAVObject * pkObj1, NiAVObject * pkObj2);
protected:
    NiNode * FindAncestorWithCollisionData(NiAVObject * pkObj);
    static void SetPrecacheAttributes(NiAVObject *, NiCollisionData::CollisionMode);
public:
    static const NiRTTI ms_RTTI;
protected:
    static bool ms_bComputeWorldVelocity;
    NiPoint3 m_kLocalVelocity;  // 0x18
    NiPoint3 m_kWorldVelocity;  // 0x24
    NiCollisionData::PropagationMode m_ePropagationMode;  // 0x30
    NiCollisionData::CollisionMode m_eCollisionMode;  // 0x34
    NiBoundingVolume * m_pkModelABV;  // 0x38
    NiBoundingVolume * m_pkWorldABV;  // 0x40
    NiOBBRoot * m_pkOBBRoot;  // 0x48
    int (*m_pfnCollideCallback)(NiCollisionGroup::Intersect &);  // 0x50
    void * m_pvCollideCallbackData;  // 0x58
    NiPoint3 * m_pkWorldVertex;  // 0x60
    NiPoint3 * m_pkWorldNormal;  // 0x68
    bool m_bWorldVerticesNeedUpdate;  // 0x70
    bool m_bWorldNormalsNeedUpdate;  // 0x71
    unsigned short m_usNumVertices;  // 0x72
    unsigned short m_usNumTriangles;  // 0x74
    bool m_bAuxCallbacks;  // 0x76
};
