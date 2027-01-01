#pragma once
#include "gamebryo/corelibs/nianimation/bsanimnote.h"

class BSLookIKNote;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTextKey;

class BSLookIKNote : public BSAnimNote {
public:
    enum LOOKIK_STATE {
        BS_LIK_NONE,
        BS_LIK_START,
        BS_LIK_STOP,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSLookIKNote *pDest, NiCloningProcess &arCloneData);
    BSLookIKNote();
    BSLookIKNote(float afTime);
    BSLookIKNote(float afTime, float afGain, LOOKIK_STATE aeState);
    float QGain();
    LOOKIK_STATE QState();
    virtual bool ParseTextKey(const NiTextKey *apTextKey);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    float fGain;
    LOOKIK_STATE eState;
};
