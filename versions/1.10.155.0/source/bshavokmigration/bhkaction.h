#pragma once
#include "bshavokmigration/bhkrefobject.h"
#include "bshavokmigration/bhkserializable.h"
#include "havok/physics2012/dynamics/action/hkpaction.h"

class NiRTTI;
class NiStream;
class bhkMigrationWorld;
class hkpWorld;
template <class T> class NiTPrimitiveArray;

struct hkActionCinfo : public hkSerializableCinfo {
    hkActionCinfo() : m_userData(0) {}
    void WriteCInfo(NiStream &arStream) const;
    unsigned __int64 m_userData;
};

class bhkAction : public bhkRefObject {
public:
    virtual void Update(float) {}
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    bhkAction() { ++iCount; }
    virtual ~bhkAction();
    hkpAction *Gethk() const { return static_cast<hkpAction *>(phkObject); }
    hkpAction *operator*() const { return Gethk(); }
    hkActionCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkActionCinfo &>(CreateCinfo(bc));
    }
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
