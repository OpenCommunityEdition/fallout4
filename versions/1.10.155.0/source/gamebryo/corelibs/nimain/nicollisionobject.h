#pragma once
#include "gamebryo/corelibs/nimain/niobject.h"

class NiAVObject;
class NiCloningProcess;
class NiCollisionObject;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiCollisionObject : public NiObject {
public:
    struct OldNifInit {
        NiAVObject * m_pkAVObject;  // 0x0
        NiStream * m_pkStream;  // 0x8
        bool m_bABV;  // 0x10
        unsigned short m_usProgagationBits;  // 0x12
    };
    virtual void SetSceneGraphObject(NiAVObject * pkSceneObject);
    virtual void UpdateWorldData(NiUpdateData &) = 0;
    virtual void Initialize(void *);
    virtual void Convert(unsigned int, void *);
    virtual const NiRTTI * GetRTTI() const;
    void CopyMembers(NiCollisionObject * pDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    NiCollisionObject();
public:
    NiCollisionObject(NiAVObject * pkSceneObject);
    virtual ~NiCollisionObject() = 0;
    NiAVObject * GetSceneGraphObject() const;
    static const NiRTTI ms_RTTI;
protected:
    NiAVObject * m_pkSceneObject;  // 0x10
};
