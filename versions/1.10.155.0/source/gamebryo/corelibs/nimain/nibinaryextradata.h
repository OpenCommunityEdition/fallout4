#pragma once
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiBinaryExtraData;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiBinaryExtraData : public NiExtraData {
public:
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiBinaryExtraData * pDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pObject);
    static NiObject * CreateObject();
protected:
    NiBinaryExtraData();
public:
    NiBinaryExtraData(const unsigned int uiSize, char * pcBinaryData);
    virtual ~NiBinaryExtraData();
    void SetValue(const unsigned int uiSize, char * pcBinaryData);
    void GetValue(unsigned int & uiSize, char *& pcBinaryData) const;
    static const NiRTTI ms_RTTI;
protected:
    char * m_pcBinaryData;  // 0x18
    unsigned int m_uiSize;  // 0x20
};
