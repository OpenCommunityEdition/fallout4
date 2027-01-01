#pragma once
#include "bscore/bstset.h"
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niextradata.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitransform.h"
#include "havok/physics/physics/dynamics/motion/hknpmotionpropertiesid.h"

class CFilter;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTransform;
class NiUpdateData;
class bhkNPCollisionObject;
class bhkNPCollisionObjectBase;
class bhkNPCollisionObjectUnlinked;
class bhkPhysicsSystem;
class bhkWorld;
class hkAabb;
class hkTransformf;
class hkVector4f;
class hknpBSWorld;
class hknpBody;
class hknpShape;
struct hknpBodyId;
template <class T> class NiPointer;
template <class T> struct BSTScatterTableDefaultHashPolicy;

class bhkNPCollisionObjectBase : public NiCollisionObject {
public:
    enum bhkNiCollisionObjectFLAGS {
        NOTIFY_POS = 4,
        SETLOCAL_POS = 8,
        USEVEL_POS = 32,
        RESET_POS = 64,
        SYNC_ON_UPDATE = 128,
        ANIM_TARGETED = 0x400,
        DISMEMBERED_LIMB = 0x800,
    };
    enum TRANSCHANGEFLAGS {
        TC_NONE,
        TC_POS,
        TC_ROT,
    };
    typedef void (*TRANSCHANGEFUNC)(bhkNPCollisionObjectBase *, unsigned int);
private:
    virtual void LockMotionImpl() = 0;
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    static bool QAlwaysReportTransform() { return bAlwaysReportTransform; }
    static void SetAlwaysReportTransform(bool);
    static void SetTransChangeCallback(void (*apFunc)(bhkNPCollisionObjectBase *, unsigned int)) { pTransChangeFunc = apFunc; }
    bool QNotify() const { return ((static_cast<unsigned int>(m_uFlags) >> 2) & 1) != 0; }
    void SetNotify(bool abTF) {
        m_uFlags.SetBit(abTF, NOTIFY_POS);
        if (abTF)
            SetSetLocal(true);
    }
    bool QSetLocal() const { return ((static_cast<unsigned int>(m_uFlags) >> 3) & 1) != 0; }
    void SetSetLocal(bool abTF) { m_uFlags.SetBit(abTF, 8); }
    void LockMotion() { LockMotionImpl(); }
protected:
    bhkNPCollisionObjectBase() {}
    void SetField(unsigned short, unsigned short, unsigned short);
    unsigned short GetField(unsigned short, unsigned short) const;
    void SetBit(bool bVal, unsigned short uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned short uMask) const { return (m_uFlags.QFlags() & uMask) != 0; }
    void NotifyTransChange(unsigned int auiFlags) {
        if (pTransChangeFunc)
            pTransChangeFunc(this, auiFlags);
    }
    void SetSceneGraphTransformAndNotify(const NiTransform &arTransf);
public:
    static const NiRTTI ms_RTTI;
protected:
    static void (*pTransChangeFunc)(bhkNPCollisionObjectBase *, unsigned int);
    static bool bAlwaysReportTransform;
    NiTFlags<unsigned short, bhkNPCollisionObjectBase> m_uFlags;
};

class bhkNPCollisionObject : public bhkNPCollisionObjectBase {
public:
    enum UserBodyFlags {
        USER_BODY_FLAG_START_AS_KEYFRAMED = 0x10000,
        USER_BODY_FLAG_KEYFRAMED_COLLIDE_WITH_STATIC_AND_KEYFRAMED = 0x4000000,
    };
    template <class T>
    bool SetProperty(unsigned short, const T &) const;
    template <class T>
    T HasProperty(unsigned short) const;
    template <class T>
    bool GetProperty(unsigned short, T &) const;
    virtual void CreateInstance(bhkWorld &arWorld);
    virtual void AddToWorld(bhkWorld &arWorld);
    virtual void RemoveFromWorld();
    virtual bool SetCollisionFilterInfo(CFilter auiFilterInfo);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkNPCollisionObject *apDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    static NiObject *CreateObject();
    void SetReset(bool abTF) { m_uFlags.SetBit(abTF, 64); }
    bool QReset() const { return ((static_cast<unsigned int>(m_uFlags) >> 6) & 1) != 0; }
    bool QSyncOnUpdate() const { return ((static_cast<unsigned int>(m_uFlags) >> 7) & 1) != 0; }
    void SetSyncOnUpdate(bool abTF) { m_uFlags.SetBit(abTF, 128); }
    bool QDismemberedLimb() const { return ((static_cast<unsigned int>(m_uFlags) >> 11) & 1) != 0; }
    void SetDismemberdLimb(bool abTF) { m_uFlags.SetBit(abTF, 2048); }
    bool QAnimTargeted() const { return ((static_cast<unsigned int>(m_uFlags) >> 10) & 1) != 0; }
    void SetAnimTargeted(bool abTF) { m_uFlags.SetBit(abTF, 1024); }
    void SetMotionType(hknpMotionPropertiesId::Preset aeType) const;
    void ForceNoSync();
    bhkNPCollisionObject(unsigned int auiSystemBodyIdx, bhkPhysicsSystem &arSystem);
    bhkNPCollisionObject();
    virtual ~bhkNPCollisionObject();
    virtual bhkNPCollisionObject *IsbhkNPCollisionObject();
    static bhkNPCollisionObject *Getbhk(const bhkWorld *apWorld, const hknpBodyId &aBodyId);
    static bhkNPCollisionObject *Getbhk(const hknpBSWorld *apWorld, const hknpBodyId &aBodyId);
    static bhkNPCollisionObject *Getbhk(const hknpBody &arBody);
    static bhkNPCollisionObject *GetbhkNPCollisionObject(NiAVObject *apObj);
    void hktoNiTransform();
    void NitohkTransform();
    void ClearVelocities();
    unsigned int QSystemBodyIdx() const { return uiSystemBodyIdx; }
    const hknpBody *GetBody() const;
    hknpBody *AccessBody();
    hknpBodyId GetBodyId() const;
    const hknpShape *GetShape() const;
    bhkPhysicsSystem *QPhysicsSystem() const { return spSystem; }
    const hknpBSWorld *GetWorld() const;
    hknpBSWorld *AccessWorld() const;
    bool GetLinearVelocity(hkVector4f &arLinVel) const;
    bool SetLinearVelocity(const hkVector4f &arLinVel);
    bool GetAngularVelocity(hkVector4f &arAngVel) const;
    bool SetAngularVelocity(const hkVector4f &arAngVel);
    bool GetVelocity(hkVector4f &arLinVel, hkVector4f &arAngVel) const;
    bool SetVelocity(const hkVector4f &arLinVel, const hkVector4f &arAngVel);
    bool GetPreviousLinearVelocity(hkVector4f &arLinVel) const;
    bool GetPreviousAngularVelocity(hkVector4f &arAngVel) const;
    bool ApplyLinearImpulse(const hkVector4f &arLinImpl);
    bool ApplyAngularImpulse(const hkVector4f &arAngImpl);
    bool ApplyPointImpulseAt(const hkVector4f &arImpulse, const hkVector4f &arPoint);
    bool ApplyHardKeyframe(const hkTransformf &arTransf, float afDeltaTime);
    bool GetTransform(hkTransformf &arTransf) const;
    bool SetTransform(const hkTransformf &arTransf);
    float GetMass() const;
    bool SetMass(float afMass);
    float GetMassFromSystemData() const;
    CFilter GetCollisionFilterInfo() const;
    bool GetCenterOfMassInWorld(hkVector4f &arCenterOfMass) const;
    bool IsTrigger() const;
    bool IsBodyConstrainedToWorld() const;
    bool IsBodyConstrained() const;
    bool IsBodyConstrainedChild() const;
    bool IsCompoundBody() const;
    bool IsBodyFirstAttachedToMotion() const;
    bool IsBodyStaticOrKeyframed() const;
    bool IsBodyStatic() const;
    bool IsBodyKeyframed() const;
    bool IsActive() const;
    bool IsAddedToWorld() const;
    bool IsPendingAddToWorld() const;
    bool HasInstance() const;
    bool GetAabb(hkAabb &arAabbOut) const;
    static void ResetSim(NiAVObject *, bool);
    virtual void UpdateWorldData(NiUpdateData &);
#ifdef BETAVERSION
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    void ForceNewDynamicMotion(float afMass);
    bool RemoveProperty(unsigned short key) const;
    void ReleaseSystemInstance();
private:
    virtual void LockMotionImpl();
public:
    static const NiRTTI ms_RTTI;
protected:
    NiPointer<bhkPhysicsSystem> spSystem;
    unsigned int uiSystemBodyIdx;
};

class bhkNPCollisionObjectUnlinked : public bhkNPCollisionObject {
public:
    class LinkExtraData : public NiExtraData {
    public:
        virtual ~LinkExtraData();
        BSTSet<NiPointer<bhkNPCollisionObjectUnlinked>, BSTScatterTableDefaultHashPolicy> LinkedCollisionObjSet;
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkNPCollisionObjectUnlinked(unsigned int auiSystemBodyIdx, bhkPhysicsSystem &arSystem);
    bhkNPCollisionObjectUnlinked();
    virtual void SetSceneGraphObject(NiAVObject *pkSceneObject);
    void ClearSceneGraphObject();
    static const NiRTTI ms_RTTI;
};

class bhkNPCollisionProxyObject : public bhkNPCollisionObjectBase {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkNPCollisionProxyObject(bhkNPCollisionObject &arColObject, const NiTransform &arOffset);
    bhkNPCollisionProxyObject();
    virtual void UpdateWorldData(NiUpdateData &);
#ifdef BETAVERSION
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
private:
    virtual void LockMotionImpl();
public:
    static const NiRTTI ms_RTTI;
private:
    NiPointer<bhkNPCollisionObject> spCollisionObject;
    NiTransform OffsetTransf;
#ifdef BETAVERSION
public:
    bhkNPCollisionObject *QProxyCollisionObject() const;
#endif
};
