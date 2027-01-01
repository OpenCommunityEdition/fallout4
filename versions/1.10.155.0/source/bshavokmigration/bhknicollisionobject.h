#pragma once
#include "gamebryo/corelibs/nimain/nicollisionobject.h"
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

class BSGeometry;
class NiAVObject;
class NiCloningProcess;
class NiColor;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiTransform;
class NiUpdateData;
class bhkWorldObject;
class hkpWorldObject;
template <class T> class NiTPrimitiveArray;

class bhkNiCollisionObject : public NiCollisionObject {
public:
    enum SYNCMODE {
        SYNC_BOTH,
        SYNC_TOHAVOK,
        SYNC_FROMHAVOK,
        SYNC_NONE,
    };
    enum TRANSCHANGEFLAGS {
        TC_NONE,
        TC_POS,
        TC_ROT,
    };
    enum bhkNiCollisionObjectFLAGS {
        ACTIVE_POS = 1,
        RESETTRANS_POS,
        NOTIFY_POS = 4,
        SETLOCAL_POS = 8,
        DEBUGDISPLAY_POS = 16,
        USEVEL_POS = 32,
        RESET_POS = 64,
        SYNC_ON_UPDATE = 128,
        ANIM_TARGETED = 0x400,
        DISMEMBERED_LIMB = 0x800,
    };
    typedef void (*TRANSCHANGEFUNC)(bhkNiCollisionObject *, unsigned int);
    typedef void (*DEBUG_DISPLAY_FUNC)(BSGeometry *, const NiColor &);
    virtual NiPoint3 GetVelocity();
    virtual void hktoNiTransform() = 0;
    virtual void NitohkTransform() = 0;
    virtual void ClearVelocities() = 0;
    virtual void SetMotionType(hkpMotion::MotionType, bhkWorldObject *, bool) = 0;
    virtual bool QKeyframe();
    virtual bool QIncludedInSkeleton() const { return true; }
    virtual void SetDebugDisplay(bool abTF);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(bhkNiCollisionObject *apDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
protected:
    void SetField(unsigned short, unsigned short, unsigned short);
    unsigned short GetField(unsigned short, unsigned short) const;
    void SetBit(bool bVal, unsigned short uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned short uMask) const { return (m_uFlags.QFlags() & uMask) != 0; }
public:
    bhkNiCollisionObject(NiAVObject *apObject);
    bhkNiCollisionObject();
    virtual ~bhkNiCollisionObject();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject() { return this; }
    static void SetTransChangeCallback(void (*)(bhkNiCollisionObject *, unsigned int));
    void NotifyTransChange(unsigned int auiFlags) {
        if (pTransChangeFunc)
            pTransChangeFunc(this, auiFlags);
    }
    bhkWorldObject *GetWorldObject() { return spWorldObject; }
    void SetWorldObject(bhkWorldObject *apWorldObject);
    bool IsFaceDown() const;
    virtual void UpdateWorldData(NiUpdateData &arUpdateData);
    virtual void SetSceneGraphObject(NiAVObject *apSceneObject);
    void SetTransform(NiTransform &arTrans);
    static bhkNiCollisionObject *Getbhk(const hkpWorldObject *apBody);
    static void ResetSim(NiAVObject *apObject, bool abRecurse);
    static void SetDebugDisplayCallback(void (*)(BSGeometry *, const NiColor &));
    static void (*GetDebugDisplayCallback())(BSGeometry *, const NiColor &);
    bool QDebugDisplay() const { return ((static_cast<unsigned int>(m_uFlags) >> 4) & 1) != 0; }
    bool QActive() const { return (m_uFlags.QFlags() & 1) != 0; }
    void SetActive(bool abTF) { m_uFlags.SetBit(abTF, 1); }
    void SetReset(bool abTF) { m_uFlags.SetBit(abTF, 64); }
    bool QReset() const { return ((static_cast<unsigned int>(m_uFlags) >> 6) & 1) != 0; }
    bool QNotify() const { return ((static_cast<unsigned int>(m_uFlags) >> 2) & 1) != 0; }
    void SetNotify(bool);
    bool QSetLocal() const { return ((static_cast<unsigned int>(m_uFlags) >> 3) & 1) != 0; }
    void SetSetLocal(bool abTF) { m_uFlags.SetBit(abTF, 8); }
    bool QSyncOnUpdate() const { return ((static_cast<unsigned int>(m_uFlags) >> 7) & 1) != 0; }
    void SetSyncOnUpdate(bool abTF) { m_uFlags.SetBit(abTF, 128); }
    bool QDismemberedLimb() const { return ((static_cast<unsigned int>(m_uFlags) >> 11) & 1) != 0; }
    void SetDismemberdLimb(bool);
    bool QAnimTargeted() const { return ((static_cast<unsigned int>(m_uFlags) >> 10) & 1) != 0; }
    void SetAnimTargeted(bool);
    void ForceNoSync();
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    static bhkNiCollisionObject *GetbhkNiCollisionObject(NiAVObject *apObject);
    static bool GetFaceUp(NiAVObject *apRoot, const char *apName);
    static bool GetLeftUp(NiAVObject *apRoot, const char *apName);
    static float GetHeading(NiAVObject *apRoot, const char *apName);
    static void EnableCollision(NiAVObject *apObject, bool abEnable);
    static SYNCMODE QSyncMode();
    static void SetSyncMode(SYNCMODE);
    static bool QAlwaysReportTransform() { return bAlwaysReportTransform; }
    static void SetAlwaysReportTransform(bool);
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
protected:
    static int iCount;
    static void (*pDebugDispFunc)(BSGeometry *, const NiColor &);
    static void (*pTransChangeFunc)(bhkNiCollisionObject *, unsigned int);
    static SYNCMODE eSyncMode;
    static bool bAlwaysReportTransform;
    NiTFlags<unsigned short, bhkNiCollisionObject> m_uFlags;
    NiPointer<bhkWorldObject> spWorldObject;
};
