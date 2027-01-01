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
    virtual NiPoint3 GetVelocity() { return NiPoint3::ZERO; }
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiCollisionData *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    NiCollisionData();
public:
    NiCollisionData(NiAVObject *pkSceneObject);
    virtual ~NiCollisionData();
    virtual void SetSceneGraphObject(NiAVObject *pkSceneObject);
    void CreateWorldVertices();
    void UpdateWorldVertices();
    void DestroyWorldVertices();
    const NiPoint3 *GetWorldVertices() const;
    unsigned short GetTriangleCount() { return m_usNumTriangles; }
    void MarkVerticesAsChanged() { m_bWorldVerticesNeedUpdate = true; }
    void CreateWorldNormals();
    void UpdateWorldNormals();
    void DestroyWorldNormals();
    const NiPoint3 *GetWorldNormals() const;
    void MarkNormalsAsChanged() { m_bWorldNormalsNeedUpdate = true; }
    void SetLocalVelocity(const NiPoint3 &kLocalVelocity) {
        m_kLocalVelocity.x = kLocalVelocity.x;
        m_kLocalVelocity.y = kLocalVelocity.y;
        m_kLocalVelocity.z = kLocalVelocity.z;
    }
    const NiPoint3 &GetLocalVelocity() const;
    void SetWorldVelocity(const NiPoint3 &kWorldVelocity) {
        m_kWorldVelocity.x = kWorldVelocity.x;
        m_kWorldVelocity.y = kWorldVelocity.y;
        m_kWorldVelocity.z = kWorldVelocity.z;
    }
    const NiPoint3 &GetWorldVelocity() const { return m_kWorldVelocity; }
    static void SetEnableVelocity(bool);
    static bool GetEnableVelocity();
    void SetPropagationMode(PropagationMode ePropagation) { m_ePropagationMode = ePropagation; }
    PropagationMode GetPropagationMode() const { return m_ePropagationMode; }
    void SetCollisionMode(CollisionMode eCollision) { m_eCollisionMode = eCollision; }
    CollisionMode GetCollisionMode() const { return m_eCollisionMode; }
    virtual void Initialize(void *pkData);
    virtual void Convert(unsigned int uiVersion, void *pkData);
    void SetEnableAuxCallbacks(bool);
    bool GetEnableAuxCallbacks();
    void SetModelSpaceABV(NiBoundingVolume *pkBV);
    NiBoundingVolume *GetModelSpaceABV() const { return m_pkModelABV; }
    NiBoundingVolume *GetWorldSpaceABV() const { return m_pkWorldABV; }
    void SetCollideCallback(int (*)(NiCollisionGroup::Intersect &));
    int (*GetCollideCallback())(NiCollisionGroup::Intersect &);
    void SetCollideCallbackData(void *);
    void *GetCollideCallbackData();
    int FindCollisionProcessing(NiCollisionGroup::Intersect &kIntr, PropagationMode ePropagationMode1, PropagationMode ePropagationMode2);
    int TestCollisionProcessing(PropagationMode ePropagationMode1, PropagationMode ePropagationMode2);
    virtual void UpdateWorldData(NiUpdateData &UpdateData);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void CreateOBB(int);
    void DestroyOBB();
    bool TestOBBCollisions(float fDeltaTime, NiCollisionData *pkTestData, NiAVObject *pThisObj, NiAVObject *pOtherObj, int iMaxDepth, int iTestMaxDepth);
    int FindOBBCollisions(float fDeltaTime, NiCollisionData *pkTestData, NiAVObject *pThisRoot, NiAVObject *pOtherRoot, NiAVObject *pThisObj, NiAVObject *pOtherObj, int iMaxDepth, int iTestMaxDepth, bool &bCollision);
    bool GetWorldTriangle(unsigned short, NiPoint3 *&, NiPoint3 *&, NiPoint3 *&);
    static CollisionTest GetCollisionTestType(NiAVObject *pkObj1, NiAVObject *pkObj2);
protected:
    NiNode *FindAncestorWithCollisionData(NiAVObject *pkObj);
    static void SetPrecacheAttributes(NiAVObject *, CollisionMode);
public:
    static const NiRTTI ms_RTTI;
protected:
    static bool ms_bComputeWorldVelocity;
    NiPoint3 m_kLocalVelocity;
    NiPoint3 m_kWorldVelocity;
    PropagationMode m_ePropagationMode;
    CollisionMode m_eCollisionMode;
    NiBoundingVolume *m_pkModelABV;
    NiBoundingVolume *m_pkWorldABV;
    NiOBBRoot *m_pkOBBRoot;
    int (*m_pfnCollideCallback)(NiCollisionGroup::Intersect &);
    void *m_pvCollideCallbackData;
    NiPoint3 *m_pkWorldVertex;
    NiPoint3 *m_pkWorldNormal;
    bool m_bWorldVerticesNeedUpdate;
    bool m_bWorldNormalsNeedUpdate;
    unsigned short m_usNumVertices;
    unsigned short m_usNumTriangles;
    bool m_bAuxCallbacks;
#ifdef BETAVERSION
protected:
    char *GetViewerString(const char *pcPrefix, NiCollisionData::CollisionMode eMode);
    char *GetViewerString(const char *pcPrefix, NiCollisionData::PropagationMode eMode);
#endif
};

#include "gamebryo/corelibs/nicollision/nicollisiondata.inl"
