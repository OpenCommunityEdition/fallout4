#pragma once
#include "gamebryo/corelibs/nianimation/nianimationkey.h"
#include "gamebryo/corelibs/nianimation/nifloatdata.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/nitimecontroller.h"

class NiCloningProcess;
class NiFloatController;
class NiFloatData;
class NiFloatKey;
class NiObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiFloatController : public NiTimeController {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    void CopyMembers(NiFloatController *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    NiFloatController(NiFloatData *pData);
    virtual ~NiFloatController();
    virtual void Update(NiUpdateData &) = 0;
    void SetFloatData(NiFloatData *pData);
    NiFloatData *GetFloatData();
    NiFloatKey *GetAnim(unsigned int &uiNumKeys, NiAnimationKey::KeyType &eType, unsigned char &ucSize) const;
    void ReplaceAnim(unsigned int uiNumKeys, NiFloatKey *pkKeys, NiAnimationKey::KeyType eType);
    virtual void ProcessClone(NiCloningProcess &kCloning);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    unsigned int m_uiLastIdx;
    NiPointer<NiFloatData> m_spFloatData;
};

#include "gamebryo/corelibs/nianimation/nifloatcontroller.inl"
