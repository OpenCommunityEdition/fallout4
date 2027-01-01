#pragma once
#include "gamebryo/corelibs/nisystem/nimemorydefines.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiSwitchStringExtraData;

class NiSwitchStringExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiSwitchStringExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
protected:
    NiSwitchStringExtraData();
public:
    NiSwitchStringExtraData(const unsigned int uiSize, const char **ppcValue, const int iIndex);
    virtual ~NiSwitchStringExtraData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void SetValue(const unsigned int auiSize, const char **appcValue, const int aiIndex);
    void GetValue(unsigned int &, char **&, int &) const;
    void SetActiveIndex(const int);
    const int GetActiveIndex() const;
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiSize;
    char **m_ppcValue;
    int m_iIndex;
};

#include "gamebryo/corelibs/nimain/niswitchstringextradata.inl"
