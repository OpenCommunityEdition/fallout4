#pragma once
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkserializable.h"

class NiRTTI;
class NiStream;
class bhkMigrationWorld;
class hkpAction;
class hkpWorld;
template <class T> class NiTPrimitiveArray;

struct hkActionCinfo : public hkSerializableCinfo {
    hkActionCinfo();
    void WriteCInfo(NiStream &arStream) const;
    unsigned __int64 m_userData;
};

class bhkAction : public bhkRefObject {
public:
    virtual void Update(float);
    virtual const NiRTTI *GetRTTI() const;
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkAction();
    virtual ~bhkAction();
    hkpAction *Gethk() const;
    hkpAction *operator*() const;
    hkActionCinfo &GetCinfo();
    virtual const hkpWorld *GethkWorld() const;
    virtual hkpWorld *GethkWorldRw() const;
    static bhkAction *Getbhk(const hkpAction *apAction);
    virtual bool Add(bhkMigrationWorld *apWorld);
    virtual bool Remove();
protected:
    virtual void Link(bool abAttach);
    void CopyCinfo(hkActionCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
