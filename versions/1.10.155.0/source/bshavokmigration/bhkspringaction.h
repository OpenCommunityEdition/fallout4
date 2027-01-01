#pragma once
#include "bshavok/bhkallocator.h"
#include "bshavokmigration/bhkbinaryaction.h"
#include "bshavokmigration/bhkmigrationconvert.h"
#include "havok/common/base/types/hkbasetypes.h"
#include "havok/physics2012/utilities/actions/spring/hkpspringaction.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkSerializable;
class hkSerializableCinfo;
class hkVector4f;
class hkpAction;
class hkpRigidBody;
template <class T> class NiTPrimitiveArray;

struct hkSpringActionCinfo : public hkBinaryActionCinfo {
    BHK_DECLARE_ALIGNED_ALLOCATOR();
    hkSpringActionCinfo() :
        m_restLength(1.0f),
        m_strength(1000.0f),
        m_damping(0.1f),
        m_onCompression(true),
        m_onExtension(true) {}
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
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkSpringAction(const hkSpringActionCinfo &);
    bhkSpringAction() { ++iCount; }
    virtual ~bhkSpringAction();
    hkpSpringAction *Gethk() const { return static_cast<hkpSpringAction *>(phkObject); }
    hkpSpringAction *operator*() const { return Gethk(); }
    hkSpringActionCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkSpringActionCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual void CopyMembers(bhkSerializable *apDest, NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual void Init(const hkSerializableCinfo &arInfo);
    virtual unsigned int QCinfoSize() const { return sizeof(hkSpringActionCinfo); }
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
