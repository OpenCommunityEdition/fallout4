#pragma once
#include "gamebryo/corelibs/nianimation/nitextkey.h"
#include "gamebryo/corelibs/nimain/niextradata.h"

class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTextKeyExtraData;

class NiTextKeyExtraData : public NiExtraData {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiTextKeyExtraData *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    NiTextKeyExtraData(NiTextKey *, unsigned int);
    NiTextKeyExtraData();
    virtual ~NiTextKeyExtraData();
    void SetKeys(NiTextKey *pKeys, unsigned int uiNumKeys) {
        m_uiNumKeys = uiNumKeys;
        m_pKeys = pKeys;
    }
    NiTextKey *GetKeys(unsigned int &uiNumKeys) const {
        uiNumKeys = m_uiNumKeys;
        return m_pKeys;
    }
    virtual bool KeepForExporterOnly() const { return true; }
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumKeys;
    NiTextKey *m_pKeys;
};

#include "gamebryo/corelibs/nianimation/nitextkeyextradata.inl"
