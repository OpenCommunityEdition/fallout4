#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiBinaryExtraData;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;

class NiBinaryExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBinaryExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiBinaryExtraData();
public:
    NiBinaryExtraData(const unsigned int uiSize, char *pcBinaryData);
    virtual ~NiBinaryExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetValue(const unsigned int uiSize, char *pcBinaryData);
    void GetValue(unsigned int &uiSize, char *&pcBinaryData) const {
        uiSize = m_uiSize;
        pcBinaryData = m_pcBinaryData;
    }
    static const NiRTTI ms_RTTI;
protected:
    char *m_pcBinaryData;
    unsigned int m_uiSize;
};

#include "gamebryo/corelibs/nimain/nibinaryextradata.inl"
