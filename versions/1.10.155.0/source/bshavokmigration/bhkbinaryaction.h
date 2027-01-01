#pragma once
#include "bshavokmigration/bhkaction.h"
#include "havok/physics2012/dynamics/action/hkpbinaryaction.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkMigrationWorld;
class bhkRigidBody;
class bhkSerializable;
class hkpAction;
class hkpRigidBody;
template <class T> class NiTPrimitiveArray;

struct hkBinaryActionCinfo : public hkActionCinfo {
    hkBinaryActionCinfo() : m_bodyA(0), m_bodyB(0) {}
    void WriteCInfo(NiStream &arStream) const;
    hkpRigidBody *m_bodyA;
    hkpRigidBody *m_bodyB;
};

class bhkBinaryAction : public bhkAction {
public:
    virtual void SetRigidBodyA(bhkRigidBody *apBody);
    virtual void SetRigidBodyB(bhkRigidBody *apBody);
    virtual void CopyMembers(bhkSerializable *pDest, NiCloningProcess &arCloneData);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    bhkBinaryAction() { ++iCount; }
    hkpBinaryAction *Gethk() const { return static_cast<hkpBinaryAction *>(phkObject); }
    hkpBinaryAction *operator*() const { return Gethk(); }
    virtual ~bhkBinaryAction();
    hkBinaryActionCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkBinaryActionCinfo &>(CreateCinfo(bc));
    }
    hkpRigidBody *GethkRigidBodyA();
    hkpRigidBody *GethkRigidBodyB();
    bhkRigidBody *GetRigidBodyA();
    bhkRigidBody *GetRigidBodyB();
    bhkRigidBody *GetRigidBody(char acBody);
    static bhkBinaryAction *Getbhk(const hkpAction *);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual bool Add(bhkMigrationWorld *apWorld);
    virtual bool Remove();
protected:
    void CopyCinfo(hkBinaryActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
