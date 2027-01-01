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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & arCloneData);
    void CopyMembers(BSPistonController * pDest, NiCloningProcess & arCloneData);
    BSPistonController(NiAVObject * apPiston, NiAVObject * apTargetAV, const BSConnectPoint::Parent & arTargetCP);
    BSPistonController();
    virtual void UpdateWorldData(NiUpdateData & arUpdateData);
    bool QEnabled() const;
    void SetEnabled(bool abTF);
    float QShaftLength() const;
    float QPistonLength() const;
    static bool AttachPiston(const BSConnectPoint::Parent & arTargetCP, const BSConnectPoint::ConnectData & arData);
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject * pUpperMountTarget;  // 0x18
    const BSConnectPoint::Parent * pUpperMountPoint;  // 0x20
    float fShaftLength;  // 0x28
    float fPistonLength;  // 0x2c
    bool bEnabled;  // 0x30
};
