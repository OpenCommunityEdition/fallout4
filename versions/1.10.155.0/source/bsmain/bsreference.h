#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"
#include "gamebryo/corelibs/nimain/nitarray.h"

class BSStream;
class NiAVObject;
class NiRTTI;
class NiStream;

class BSReference : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &);
    virtual bool RegisterStreamables(NiStream &);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
protected:
    BSReference(const char *apName) : pName(0) { SetName(apName); }
    BSReference() : pName(0) {}
    virtual ~BSReference() { SetName(0); }
    void SetName(const char *apName);
    const char *GetName() { return pName; }
public:
    static const NiRTTI ms_RTTI;
protected:
    char *pName;
};

class BSNodeReferences : public NiObject {
public:
    virtual const NiRTTI * GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *);
    static NiObject *CreateObject();
protected:
    BSNodeReferences() {}
    virtual ~BSNodeReferences();
    bool AddParentRef(BSStream &arStream, NiObject *apObject);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTPrimitiveArray<NiAVObject *> RefNodeA;
};
