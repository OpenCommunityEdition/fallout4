#pragma once
#include "bshavokmigration/bhkconstraint.h"
#include "havok/common/base/container/array/hkarray.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class bhkMigrationWorld;
class bhkSerializable;
class hkSerializableCinfo;
class hkpConstraintInstance;
class hkpEntity;
struct hkConstraintCinfo;
struct hkContainerHeapAllocator;
template <class T> class NiTPrimitiveArray;

struct hkConstraintChainCinfo : public hkConstraintCinfo {
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData() { return 0; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    hkArray<hkpEntity *, hkContainerHeapAllocator> EntitiesA;
};

class bhkConstraintChain : public bhkConstraint {
public:
    virtual bool ProcessEntities(bhkMigrationWorld *apWorld, bool abAdd);
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    bhkConstraintChain(const hkConstraintChainCinfo &);
    bhkConstraintChain() { ++iCount; }
    virtual ~bhkConstraintChain();
    hkConstraintChainCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkConstraintChainCinfo &>(CreateCinfo(bc));
    }
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 56; }
    virtual void Init(const hkSerializableCinfo &arInfo);
    void CopyMembers(bhkSerializable *pDest, NiCloningProcess &arCloneData);
    virtual bool Add(bhkMigrationWorld *apWorld);
    virtual bool Remove();
    static bhkConstraintChain *Getbhk(const hkpConstraintInstance *);
protected:
    void CopyCinfo(hkConstraintCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
