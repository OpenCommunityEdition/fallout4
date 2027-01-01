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
    virtual const hkpWorld *GethkWorld() const;
    virtual hkpWorld *GethkWorldRw() const;
    virtual bool Add(bhkMigrationWorld *);
    virtual bool Remove();
protected:
    virtual void Kill();
    virtual void Link(bool abAttach);
public:
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkRefObject();
    virtual ~bhkRefObject();
    void SethkObjectNoRemove(hkReferencedObject *aphkObject);
    hkReferencedObject *GethkObject() const;
    hkReferencedObject *operator*() const;
    int GetReferenceCount() const;
    static const NiRTTI ms_RTTI;
protected:
    hkReferencedObject *phkObject;
};
