#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nirtti.h"

#ifdef BETAVERSION
template <class T> class NiTPrimitiveArray;
#endif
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
class NiObjectGroup;
class NiParticleSystem;
class NiParticles;
class NiStream;
class NiSwitchNode;
class NiTriBasedGeom;
class NiTriShape;
class NiTriStrips;
class bhkBlendCollisionObject;
class bhkLimitedHingeConstraint;
class bhkNPCollisionObject;
class bhkNiCollisionObject;
class bhkRigidBody;

#undef BS_FILE
#define BS_FILE "g:\\_f4\\code\\gamesln\\gamebryo\\corelibs\\nimain\\NiObject.h"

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

// What an update of the scene graph hands down.
class NiUpdateData {
public:
    class AutoFadeNodeDepth {
        AutoFadeNodeDepth(const AutoFadeNodeDepth &arData);
    public:
        AutoFadeNodeDepth(NiUpdateData &arData) : rData(arData) { rData.FadeNodeDepth++; }
        ~AutoFadeNodeDepth() { rData.FadeNodeDepth--; }

    private:
        AutoFadeNodeDepth &operator=(const AutoFadeNodeDepth &);
        NiUpdateData &rData;
    };

    NiUpdateData(float aTime = 0.0f, unsigned int aFlags = 0)
        : fTime(aTime),
#ifdef BETAVERSION
          RenderUseDepth(0), bParentsChecked(false),
#endif
          pCamera(0), Flags(aFlags), RenderObjects(0), FadeNodeDepth(0) {}

    void Reset() {
        Flags &= ~UF_SETONUPDATE_MASK;
        RenderObjects = 0;
    }
    void ClearFlags() { Flags = 0; }
    bool GetFlag(unsigned int aFlags) const { return (Flags & aFlags) != 0; }
    unsigned int QFlags() const { return Flags; }
    void SetFlag(unsigned int aFlags, bool abTF) {
        if (abTF)
            Flags |= aFlags;
        else
            Flags &= ~aFlags;
    }
    void SetCamera(NiCamera *apCamera) { pCamera = apCamera; }
    NiCamera *QCamera() const { return pCamera; }
    unsigned int QRenderObjects() const { return RenderObjects; }
    void ResetRenderObjects() { RenderObjects = 0; }
    void AddRenderObject(unsigned int aCount) { RenderObjects += aCount; }
    unsigned int QFadeNodeDepth() const { return FadeNodeDepth; }

    float fTime;
#ifdef BETAVERSION
    unsigned int RenderUseDepth;
    bool bParentsChecked;
#endif

protected:
    NiCamera *pCamera;
    unsigned int Flags;
    unsigned int RenderObjects;
    unsigned int FadeNodeDepth;
};

class NiObject : public NiRefObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiNode *IsNode() { return 0; }
    virtual const NiNode *IsNode() const { return 0; }
    virtual NiSwitchNode *IsSwitchNode() { return 0; }
    virtual BSFadeNode *IsFadeNode() { return 0; }
    virtual BSMultiBoundNode *IsMultiBoundNode() { return 0; }
    virtual BSGeometry *IsGeometry() { return 0; }
    virtual NiTriStrips *IsTriStrips() { return 0; }
    virtual BSTriShape *IsTriShape() { return 0; }
    virtual BSDynamicTriShape *IsDynamicTriShape() { return 0; }
    virtual BSSegmentedTriShape *IsSegmentedTriShape() { return 0; }
    virtual BSSubIndexTriShape *IsSubIndexTriShape() { return 0; }
    virtual NiGeometry *IsNiGeometry() { return 0; }
    virtual NiTriBasedGeom *IsNiTriBasedGeom() { return 0; }
    virtual NiTriShape *IsNiTriShape() { return 0; }
    virtual NiParticles *IsParticlesGeom() { return 0; }
    virtual NiParticleSystem *IsParticleSystem() { return 0; }
    virtual BSLines *IsLinesGeom() { return 0; }
    virtual NiLight *IsLight() { return 0; }
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject() { return 0; }
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject() { return 0; }
    virtual bhkRigidBody *IsBhkRigidBody() const { return 0; }
    virtual bhkLimitedHingeConstraint *IsBhkLimitedHingeConstraint() { return 0; }
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject() { return 0; }
    virtual NiObject *CreateClone(NiCloningProcess &);
    virtual void LoadBinary(NiStream &);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &);
    virtual bool IsEqual(NiObject *pObject);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    virtual void ProcessClone(NiCloningProcess &kCloning);
    virtual void PostLinkObject(NiStream &);
    virtual bool StreamCanSkip();
    virtual const NiRTTI *GetStreamableRTTI() const;
    virtual unsigned int GetBlockAllocationSize() const;
    virtual NiObjectGroup *GetGroup() const;
    virtual void SetGroup(NiObjectGroup *);
    virtual NiControllerManager *IsNiControllerManager();
#ifdef BETAVERSION
private:
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
public:
#endif
    bool IsExactKindOf(const NiRTTI *pkRTTI) const { return GetRTTI() == pkRTTI; }
    static bool IsExactKindOf(const NiRTTI *pkRTTI, const NiObject *pkObject) {
        if (!pkObject)
            return false;
        return pkObject->IsExactKindOf(pkRTTI);
    }
    bool IsKindOf(const NiRTTI *pkRTTI) const {
        for (const NiRTTI *pkCurrent = GetRTTI(); pkCurrent; pkCurrent = pkCurrent->GetBaseRTTI()) {
            if (pkCurrent == pkRTTI)
                return true;
        }
        return false;
    }
    static bool IsKindOf(const NiRTTI *pkRTTI, const NiObject *pkObject) {
        if (!pkObject)
            return false;
        return pkObject->IsKindOf(pkRTTI);
    }
    bool IsFinalKindOf(const NiRTTI *pkRTTI) const {
        BSASSERT(152, IsExactKindOf(pkRTTI) || !IsKindOf(pkRTTI),
                 "A class that was assumed to have no descendants has been subclassed. Use NiIsKindOf instead of NiIsFinalKindOf for such cases.");
        return IsExactKindOf(pkRTTI);
    }
    static bool IsFinalKindOf(const NiRTTI *pkRTTI, const NiObject *pkObject) {
        if (!pkObject)
            return false;
        return pkObject->IsFinalKindOf(pkRTTI);
    }
    NiObject *DynamicCast(const NiRTTI *pkRTTI) const { return IsKindOf(pkRTTI) ? (NiObject *)this : 0; }
    static NiObject *DynamicCast(const NiRTTI *pkRTTI, const NiObject *pkObject) {
        if (!pkObject)
            return 0;
        return pkObject->DynamicCast(pkRTTI);
    }
    NiObject *DynamicCastFinal(const NiRTTI *pkRTTI) const { return IsFinalKindOf(pkRTTI) ? (NiObject *)this : 0; }
    static NiObject *DynamicCastFinal(const NiRTTI *pkRTTI, const NiObject *pkObject) {
        if (!pkObject)
            return 0;
        return pkObject->DynamicCastFinal(pkRTTI);
    }
    void CopyMembers(NiObject *pDest, NiCloningProcess &kCloning);
    static NiObject *CreateObject();
    virtual ~NiObject() {}
    NiObject *Clone(NiCloningProcess &kCloning);
    NiObject *Clone();
    NiObject *CreateSharedClone(NiCloningProcess &kCloning);
    void CreateDeepCopy(NiPointer<NiObject> &aspObject);
private:
    NiObject(const NiObject &);
protected:
    NiObject();
private:
    NiObject &operator=(const NiObject &);
public:
    static const NiRTTI ms_RTTI;
};
