#pragma once
#include "bshavokmigration/bhkaction.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkMigrationWorld;
class bhkRigidBody;
class bhkSerializable;
class hkpAction;
class hkpRigidBody;
class hkpUnaryAction;
template <class T> class NiTPrimitiveArray;

struct hkUnaryActionCinfo : public hkActionCinfo {
    hkUnaryActionCinfo();
    void WriteCInfo(NiStream &arStream) const;
    hkpRigidBody *m_body;
};

class bhkUnaryAction : public bhkAction {
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    bhkUnaryAction();
    virtual ~bhkUnaryAction();
    hkpUnaryAction *Gethk() const;
    hkpUnaryAction *operator*() const;
    hkUnaryActionCinfo &GetCinfo();
    hkpRigidBody *GethkRigidBody();
    bhkRigidBody *GetRigidBody();
    static bhkUnaryAction *Getbhk(const hkpAction *);
    void ProcessEntity(bhkMigrationWorld *apWorld);
    void CopyMembers(bhkSerializable *pDest, NiCloningProcess &arCloneData);
    virtual bool Add(bhkMigrationWorld *apWorld);
    virtual bool WriteCInfo(NiStream &arStream);
protected:
    void CopyCinfo(hkUnaryActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
