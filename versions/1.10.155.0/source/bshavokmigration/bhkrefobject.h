#pragma once
#include "bshavokmigration/bhkserializable.h"

class NiRTTI;
class bhkMigrationWorld;
class hkReferencedObject;
class hkpWorld;
template <class T> class NiTPrimitiveArray;

class bhkRefObject : public bhkSerializable {
public:
    virtual void SethkObject(hkReferencedObject *aphkObject);
    virtual const hkpWorld *GethkWorld() const { return 0; }
    virtual hkpWorld *GethkWorldRw() const { return 0; }
    virtual bool Add(bhkMigrationWorld *) { return false; }
    virtual bool Remove() { return false; }
protected:
    virtual void Kill();
    virtual void Link(bool abAttach);
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkRefObject();
    virtual ~bhkRefObject();
    void SethkObjectNoRemove(hkReferencedObject *aphkObject);
    hkReferencedObject *GethkObject() const { return phkObject; }
    hkReferencedObject *operator*() const { return phkObject; }
    int GetReferenceCount() const;
    static const NiRTTI ms_RTTI;
protected:
    hkReferencedObject *phkObject;
};
