#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nimain/niobject.h"

class NiBoolData;
class NiBoolKey;
class NiRTTI;
class NiStream;

class NiBoolData : public NiObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
    NiBoolData() : m_uiNumKeys(0), m_pkKeys(0), m_eType(NiAnimationKey::NOINTERP), m_ucKeySize(0) {}
    virtual ~NiBoolData();
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    unsigned int GetNumKeys() const { return m_uiNumKeys; }
    NiBoolKey *GetAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const {
        uiNumKeys = m_uiNumKeys;
        eType = m_eType;
        ucSize = m_ucKeySize;
        return m_pkKeys;
    }
    void ReplaceAnim(NiBoolKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void SetAnim(NiBoolKey *pkKeys, unsigned int uiNumKeys, NiAnimationKey::KeyType eType);
    void GuaranteeKeysAtStartAndEnd(float fStartTime, float fEndTime);
    void GetSequenceData(float fStartTime, float fEndTime, NiPointer<NiBoolData> &aspBoolData);
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiNumKeys;
    NiBoolKey *m_pkKeys;
    NiAnimationKey::KeyType m_eType;
    unsigned char m_ucKeySize;
};
