#pragma once
#include "bshavokmigration/bhkcollisionobject.h"
#include "bshavokmigration/bhkmigrationcollisionfilterdefs.h"
#include "havok/physics2012/dynamics/motion/hkpmotion.h"

class NiAVObject;
class NiCloningProcess;
class NiNode;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;
class bhkMigrationWorld;
class bhkWorldObject;
template <class T> class NiTPrimitiveArray;

struct BLENDVALUES {
    float fGain;
    float fVelGain;
};

class bhkBlendCollisionObject : public bhkCollisionObject {
public:
    enum TRANSTYPE {
        TT_BLEND,
        TT_HAVOK,
        TT_KEYFRAME,
        TT_UNDEFINED,
    };
    enum BHKBLENDCOLLISIONOBJECTFLAGS {
        BLENDPOS_POS = 256,
        ALWAYSBLEND_POS = 512,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(bhkBlendCollisionObject *apDest, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    bhkBlendCollisionObject(NiAVObject *apObject);
    bhkBlendCollisionObject();
    virtual ~bhkBlendCollisionObject();
    virtual bhkBlendCollisionObject *IsBhkBlendCollisionObject();
    virtual void hktoNiTransform();
    virtual void AddViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void UpdateWorldData(NiUpdateData &arUpdateData);
    virtual void SetMotionType(hkpMotion::MotionType aeType, bhkWorldObject *apObject, bool abAllowActivate);
    void ForceUpdateWorldData();
    void UpdateAddedToWorld();
    bool QBlendPos() const;
    void SetBlendPos(bool abTF);
    bool QAlwaysBlend() const;
    void SetAlwaysBlend(bool);
    float QVelGain() const;
    float QHeirGain() const;
    void SetVelGain(float afGain);
    void SetHeirGain(float afGain);
    static bhkBlendCollisionObject *GetbhkBlendCollisionObject(NiAVObject *apObject);
    static bhkBlendCollisionObject *GetFirstCollisionObject(NiNode *apBip);
    static const BLENDVALUES &GetDefGains(unsigned int);
    static const BLENDVALUES &GetDefGains(BIPED_PART_MIGRATION);
    bhkMigrationWorld *GetStoredWorld() const;
    void SetStoredWorld(bhkMigrationWorld *apWorld);
    bool GetForceAdd() const;
    void IncForceAdd();
    void DecForceAdd();
    void SynchronizeMotionType();
    int QForceAddCount() const;
    hkpMotion::MotionType QPrevMotionType();
protected:
    void Init();
public:
    static const NiRTTI ms_RTTI;
    static BLENDVALUES pDefaultBlendA[32];
protected:
    static int iCount;
    float fHeirGain;
    float fVelGain;
    hkpMotion::MotionType ePrevType;
    bhkMigrationWorld *pStoredWorld;
    int iForceAddCount;
};
