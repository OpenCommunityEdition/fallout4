#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"
#include "gamebryo/corelibs/nimain/ninode.h"
#include "gamebryo/corelibs/nimain/niplane.h"

class NiAVObject;
class NiBSPNode;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiBSPNode : public NiNode {
public:
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBSPNode *pDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &stream);
    virtual void LinkObject(NiStream &stream);
    virtual bool RegisterStreamables(NiStream &stream);
    virtual void SaveBinary(NiStream &stream);
    virtual bool IsEqual(NiObject *pObject);
    static NiObject *CreateObject();
    NiBSPNode();
    void AttachLeft(NiAVObject *);
    void AttachRight(NiAVObject *);
    void DetachLeft(NiPointer<NiAVObject> &);
    void DetachRight(NiPointer<NiAVObject> &);
    void GetLeft(NiPointer<NiAVObject> &);
    void GetRight(NiPointer<NiAVObject> &);
    void SetModelPlane(const NiPlane &);
    const NiPlane &GetModelPlane() const;
    const NiPlane &GetWorldPlane() const;
    int WhichSide(const NiPoint3 &) const;
    virtual void OnVisible(NiCullingProcess &kCuller);
    virtual void UpdateWorldData(NiUpdateData *apData);
#ifdef BETAVERSION
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
#endif
    void UpdateWorldPlane();
    static const NiRTTI ms_RTTI;
    NiPlane m_kModelPlane;
    NiPlane m_kWorldPlane;
};

#include "gamebryo/corelibs/nimain/nibspnode.inl"
