#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkbinaryaction.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/common/base/types/hkbasetypes.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkVector4f;
class hkpAction;
class hkpRigidBody;
class hkpSpringAction;
template <class T> class NiTPrimitiveArray;

struct hkSpringActionCinfo : public hkBinaryActionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkSpringActionCinfo();
    void setInWorldSpace(hkpRigidBody *, hkpRigidBody *, const hkVector4f &, const hkVector4f &);
    void setInBodySpace(hkpRigidBody *, hkpRigidBody *, const hkVector4f &, const hkVector4f &);
    void WriteCInfo(NiStream &arStream) const;
    __declspec(align(16)) bhkVector4 m_pivotA;
    bhkVector4 m_pivotB;
    float m_restLength;
    float m_strength;
    float m_damping;
    hkBool m_onCompression;
    hkBool m_onExtension;
};

class bhkSpringAction : public bhkBinaryAction {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkSpringAction(const hkSpringActionCinfo &);
    bhkSpringAction();
    virtual ~bhkSpringAction();
    hkpSpringAction *Gethk() const;
    hkpSpringAction *operator*() const;
    hkSpringActionCinfo &GetCinfo();
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const;
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    static bhkSpringAction *Getbhk(const hkpAction *);
protected:
    void CopyCinfo(hkSpringActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
