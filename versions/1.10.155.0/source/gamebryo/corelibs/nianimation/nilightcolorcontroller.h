#pragma once
#include "gamebryo/corelibs/nianimation/nipoint3interpcontroller.h"
#include "gamebryo/corelibs/nimain/niflags.h"

class NiCloningProcess;
class NiLightColorController;
class NiObject;
class NiObjectNET;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiLightColorController : public NiPoint3InterpController {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiLightColorController * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    void SetField(unsigned short, unsigned short, unsigned short);
    unsigned short GetField(unsigned short, unsigned short) const;
    void SetBit(bool bVal, unsigned short uMask);
    bool GetBit(unsigned short uMask) const;
public:
    NiLightColorController();
    virtual ~NiLightColorController();
    virtual void Update(NiUpdateData & UpdateData);
    void SetAmbient(bool bIsAmbient);
    bool GetAmbient() const;
    virtual const char * GetCtlrID();
protected:
    virtual bool InterpTargetIsCorrectType(NiObjectNET * pkTarget) const;
    virtual void GetTargetPoint3Value(NiPoint3 & kValue);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiLightColorController> m_uFlags;  // 0x50
};
