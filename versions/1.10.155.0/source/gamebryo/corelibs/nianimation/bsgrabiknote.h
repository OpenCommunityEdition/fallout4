#pragma once
#include "gamebryo/corelibs/nianimation/bsanimnote.h"

class BSGrabIKNote;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiStream;
class NiTextKey;

class BSGrabIKNote : public BSAnimNote {
public:
    enum GRABIK_STATE {
        BS_GIK_NONE,
        BS_GIK_START,
        BS_GIK_STOP,
    };
    enum GRABIK_ARM {
        BS_GIK_LEFT_ARM,
        BS_GIK_RIGHT_ARM,
        BS_GIK_NUM_ARMS,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual void LoadBinary(NiStream &arStream);
    virtual void LinkObject(NiStream &arStream);
    virtual bool RegisterStreamables(NiStream &arStream);
    virtual void SaveBinary(NiStream &arStream);
    virtual bool IsEqual(NiObject *apObject);
    static NiObject *CreateObject();
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
    void CopyMembers(BSGrabIKNote *pDest, NiCloningProcess &arCloneData);
    BSGrabIKNote();
    BSGrabIKNote(float afTime);
    BSGrabIKNote(float afTime, GRABIK_ARM aeArm, float afGain, GRABIK_STATE aeState);
    GRABIK_ARM QArm();
    float QGain();
    GRABIK_STATE QState();
    virtual bool ParseTextKey(const NiTextKey *apTextKey);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    static const NiRTTI ms_RTTI;
protected:
    GRABIK_ARM eArm;
    float fGain;
    GRABIK_STATE eState;
};
