#pragma once
#include "gamebryo/corelibs/nimain/nirefobject.h"

class BSDynamicTriShape;
class BSFadeNode;
class BSGeometry;
class BSLines;
class BSMultiBoundNode;
class BSSegmentedTriShape;
class BSSubIndexTriShape;
class BSTriShape;
class NiCamera;
class NiCloningProcess;
class NiControllerManager;
class NiGeometry;
class NiLight;
class NiNode;
class NiObject;
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiRTTI;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class NiUpdateData;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;
template <class T> class NiPointer;

enum UPDATE_FLAGS {
    UF_UPDATE_CONTROLLERS = 1,
    UF_UPDATE_PARALLEL,
    UF_FADENODE_CULLED = 4,
    UF_SKIP_MULTIBOUNDS = 8,
    UF_MOVE_COLLISION_USING_VEL = 256,
    UF_NO_UPWARD_PASS = 512,
    UF_TRANSFORMS_ONLY = 0x800,
    UF_FOUND_PARTICLES = 0x10000,
    UF_FOUND_MORPHS = 0x20000,
    UF_SCENEGRAPH_CHANGE = 0x40000,
    UF_BOUND_CHANGE = 0x80000,
    UF_FOUND_TRANSF_CONTROL_UD = 0x100000,
    UF_FOUND_EFFECT_LIGHTING = 0x200000,
    UF_SETONUPDATE_MASK = -65536,
};

class NiUpdateData {
public:
    class AutoFadeNodeDepth {
        AutoFadeNodeDepth(const NiUpdateData::AutoFadeNodeDepth & arData);
    public:
        AutoFadeNodeDepth(NiUpdateData & arData);
        ~AutoFadeNodeDepth();
    private:
        NiUpdateData::AutoFadeNodeDepth & operator=(const NiUpdateData::AutoFadeNodeDepth &);
        NiUpdateData & rData;  // 0x0
    };
    NiUpdateData(float aTime, unsigned int aFlags);
    void Reset();
    void ClearFlags();
    bool GetFlag(unsigned int aFlags) const;
    unsigned int QFlags() const;
    void SetFlag(unsigned int aFlags, bool abTF);
    void SetCamera(NiCamera * apCamera);
    NiCamera * QCamera() const;
    unsigned int QRenderObjects() const;
    void ResetRenderObjects();
    void AddRenderObject(unsigned int aCount);
    unsigned int QFadeNodeDepth() const;
    float fTime;  // 0x0
protected:
    NiCamera * pCamera;  // 0x8
    unsigned int Flags;  // 0x10
    unsigned int RenderObjects;  // 0x14
    unsigned int FadeNodeDepth;  // 0x18
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiNode * IsNode();
    virtual const NiNode * IsNode() const;
    virtual NiSwitchNode * IsSwitchNode();
    virtual BSFadeNode * IsFadeNode();
    virtual BSMultiBoundNode * IsMultiBoundNode();
    virtual BSGeometry * IsGeometry();
    virtual NiTriStrips * IsTriStrips();
    virtual BSTriShape * IsTriShape();
    virtual BSDynamicTriShape * IsDynamicTriShape();
    virtual BSSegmentedTriShape * IsSegmentedTriShape();
    virtual BSSubIndexTriShape * IsSubIndexTriShape();
    virtual NiGeometry * IsNiGeometry();
    virtual NiTriBasedGeom * IsNiTriBasedGeom();
    virtual NiTriShape * IsNiTriShape();
    virtual NiParticles * IsParticlesGeom();
    virtual NiParticleSystem * IsParticleSystem();
    virtual BSLines * IsLinesGeom();
    virtual NiLight * IsLight();
    virtual bhkNiCollisionObject * IsBhkNiCollisionObject();
    virtual bhkBlendCollisionObject * IsBhkBlendCollisionObject();
    virtual bhkRigidBody * IsBhkRigidBody() const;
    virtual bhkLimitedHingeConstraint * IsBhkLimitedHingeConstraint();
    virtual bhkNPCollisionObject * IsbhkNPCollisionObject();
    virtual NiObject * CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream & stream);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject * pObject);
    virtual void ProcessClone(NiCloningProcess & kCloning);
    virtual void PostLinkObject(NiStream &);
    virtual bool StreamCanSkip();
    virtual const NiRTTI * GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup * GetGroup() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiControllerManager * IsNiControllerManager();
    bool IsExactKindOf(const NiRTTI * pkRTTI) const;
    static bool IsExactKindOf(const NiRTTI * pkRTTI, const NiObject * pkObject);
    bool IsKindOf(const NiRTTI * pkRTTI) const;
    static bool IsKindOf(const NiRTTI * pkRTTI, const NiObject * pkObject);
    bool IsFinalKindOf(const NiRTTI * pkRTTI) const;
    static bool IsFinalKindOf(const NiRTTI * pkRTTI, const NiObject * pkObject);
    NiObject * DynamicCast(const NiRTTI * pkRTTI) const;
    static NiObject * DynamicCast(const NiRTTI * pkRTTI, const NiObject * pkObject);
    NiObject * DynamicCastFinal(const NiRTTI *) const;
    static NiObject * DynamicCastFinal(const NiRTTI *, const NiObject *);
    void CopyMembers(NiObject * pDest, NiCloningProcess & kCloning);
    static NiObject * CreateObject();
    virtual ~NiObject();
    NiObject * Clone(NiCloningProcess & kCloning);
    NiObject * Clone();
    NiObject * CreateSharedClone(NiCloningProcess & kCloning);
    void CreateDeepCopy(NiPointer<NiObject> & aspObject);
private:
    NiObject(const NiObject &);
protected:
    NiObject();
private:
    NiObject & operator=(const NiObject &);
public:
    static const NiRTTI ms_RTTI;
};
