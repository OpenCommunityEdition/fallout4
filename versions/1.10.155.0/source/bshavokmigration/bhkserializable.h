#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class NiCloningProcess;
class NiRTTI;
class NiStream;
template <class T> class NiTPrimitiveArray;

class hkSerializableCinfo {
public:
    hkSerializableCinfo() {}
    void WriteCInfo(NiStream &) const {}
};

class bhkSerializable : public NiObject {
public:
    virtual void KillCinfo(bool abCreated);
    virtual unsigned int QCinfoSize() const { return 1; }
    virtual int LoadCInfo(NiStream &arStream);
    virtual bool WriteCInfo(NiStream &arStream);
    virtual void Init(const hkSerializableCinfo &) = 0;
    virtual hkSerializableCinfo &CreateCinfo(bool &) = 0;
protected:
    virtual void PostInit(const hkSerializableCinfo &);
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    void CopyMembers(bhkSerializable *pDest, NiCloningProcess &arCloneData);
    bhkSerializable() : pInfo(0) {}
    virtual ~bhkSerializable();
    hkSerializableCinfo &GetCinfo() {
        bool bResult;
        return CreateCinfo(bResult);
    }
protected:
    static void CloneCritLock();
    static void CloneCritUnlock();
public:
    static const NiRTTI ms_RTTI;
protected:
    hkSerializableCinfo *pInfo;
};
