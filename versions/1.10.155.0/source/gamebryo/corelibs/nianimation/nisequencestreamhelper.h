#pragma once
#include "gamebryo/corelibs/nimain/niobjectnet.h"

class NiObject;
class NiRTTI;
class NiStream;

class NiSequenceStreamHelper : public NiObjectNET {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiSequenceStreamHelper() {}
public:
    static const NiRTTI ms_RTTI;
};
