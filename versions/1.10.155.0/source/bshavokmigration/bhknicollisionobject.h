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
    virtual bool QIncludedInSkeleton() const;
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
    void SetBit(bool bVal, unsigned short uMask);
    bool GetBit(unsigned short uMask) const;
public:
    bhkNiCollisionObject(NiAVObject *apObject);
    bhkNiCollisionObject();
    virtual ~bhkNiCollisionObject();
    virtual bhkNiCollisionObject *IsBhkNiCollisionObject();
    static void SetTransChangeCallback(void (*)(bhkNiCollisionObject *, unsigned int));
    void NotifyTransChange(unsigned int auiFlags);
    bhkWorldObject *GetWorldObject();
    void SetWorldObject(bhkWorldObject *apWorldObject);
    bool IsFaceDown() const;
    virtual void UpdateWorldData(NiUpdateData &arUpdateData);
    virtual void SetSceneGraphObject(NiAVObject *apSceneObject);
    void SetTransform(NiTransform &arTrans);
    static bhkNiCollisionObject *Getbhk(const hkpWorldObject *apBody);
    static void ResetSim(NiAVObject *apObject, bool abRecurse);
    static void SetDebugDisplayCallback(void (*)(BSGeometry *, const NiColor &));
    static void (*GetDebugDisplayCallback())(BSGeometry *, const NiColor &);
    bool QDebugDisplay() const;
    bool QActive() const;
    void SetActive(bool abTF);
    void SetReset(bool abTF);
    bool QReset() const;
    bool QNotify() const;
    void SetNotify(bool);
    bool QSetLocal() const;
    void SetSetLocal(bool abTF);
    bool QSyncOnUpdate() const;
    void SetSyncOnUpdate(bool abTF);
    bool QDismemberedLimb() const;
    void SetDismemberdLimb(bool);
    bool QAnimTargeted() const;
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
    static bool QAlwaysReportTransform();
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
