#pragma once
#include "bshavokmigration/bhkconstraintchain.h"
#include "havok/common/base/container/array/hkarray.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class hkSerializableCinfo;
class hkVector4f;
class hkpConstraintData;
class hkpConstraintInstance;
struct hkConstraintCinfo;
struct hkContainerHeapAllocator;
template <class T> class NiTPrimitiveArray;

struct hkBallSocketChainCinfo : public hkConstraintChainCinfo {
    virtual void CloneData(hkpConstraintData *apData, NiCloningProcess &arCloneData);
    virtual void LoadBinary(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual unsigned int CreateData();
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    hkArray<hkVector4f, hkContainerHeapAllocator> PivotsA;
};

class bhkBallSocketConstraintChain : public bhkConstraintChain {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    bhkBallSocketConstraintChain(const hkBallSocketChainCinfo &);
    bhkBallSocketConstraintChain() { ++iCount; }
    virtual ~bhkBallSocketConstraintChain();
    hkBallSocketChainCinfo &GetCinfo() {
        bool bc;
        return static_cast<hkBallSocketChainCinfo &>(CreateCinfo(bc));
    }
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    virtual hkSerializableCinfo &CreateCinfo(bool &arCreated);
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 72; }
    static bhkBallSocketConstraintChain *Getbhk(const hkpConstraintInstance *);
protected:
    void CopyCinfo(hkConstraintCinfo &arInfo);
public:
    static const NiRTTI ms_RTTI;
    static unsigned int iCount;
};
