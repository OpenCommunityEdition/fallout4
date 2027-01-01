#pragma once
#include "gamebryo/corelibs/nimain/nicollisionobject.h"

class BSPistonController;
class NiAVObject;
class NiCloningProcess;
class NiObject;
class NiRTTI;
class NiUpdateData;
namespace BSConnectPoint { class Parent; struct ConnectData; }

class BSPistonController : public NiCollisionObject {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &arCloneData);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *apStrings);
#endif
    void CopyMembers(BSPistonController *pDest, NiCloningProcess &arCloneData);
    BSPistonController(NiAVObject *apPiston, NiAVObject *apTargetAV, const BSConnectPoint::Parent &arTargetCP);
    BSPistonController();
    virtual void UpdateWorldData(NiUpdateData &arUpdateData);
    bool QEnabled() const { return bEnabled; }
    void SetEnabled(bool abTF) { bEnabled = abTF; }
    float QShaftLength() const { return fShaftLength; }
    float QPistonLength() const { return fPistonLength; }
    static bool AttachPiston(const BSConnectPoint::Parent &arTargetCP, const BSConnectPoint::ConnectData &arData);
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject *pUpperMountTarget;
    const BSConnectPoint::Parent *pUpperMountPoint;
    float fShaftLength;
    float fPistonLength;
    bool bEnabled;
};
