#pragma once
#include "gamebryo/corelibs/nimain/niflags.h"
#include "gamebryo/corelibs/nimain/ninode.h"

class NiBillboardNode;
class NiCamera;
class NiCloningProcess;
class NiCullingProcess;
class NiObject;
class NiPoint3;
class NiRTTI;
class NiStream;
class NiUpdateData;

class NiBillboardNode : public NiNode {
public:
    enum FaceMode {
        ALWAYS_FACE_CAMERA,
        ROTATE_ABOUT_UP,
        RIGID_FACE_CAMERA,
        ALWAYS_FACE_CENTER,
        RIGID_FACE_CENTER,
        BSROTATE_ABOUT_UP,
    };
    virtual const NiRTTI *GetRTTI() const { return &ms_RTTI; }
    virtual NiObject *CreateClone(NiCloningProcess &kCloning);
    void CopyMembers(NiBillboardNode *pkDest, NiCloningProcess &kCloning);
    virtual void LoadBinary(NiStream &kStream);
    virtual void LinkObject(NiStream &kStream);
    virtual bool RegisterStreamables(NiStream &kStream);
    virtual void SaveBinary(NiStream &kStream);
    virtual bool IsEqual(NiObject *pkObject);
    static NiObject *CreateObject();
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos) { m_uFlags.SetField(uVal, uMask, uPos); }
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const { return m_uFlags.GetField(uMask, uPos); }
    void SetBit(bool bVal, unsigned short uMask) { m_uFlags.SetBit(bVal, uMask); }
    bool GetBit(unsigned short uMask) const { return m_uFlags.GetBit(uMask); }
public:
    NiBillboardNode();
    void SetMode(FaceMode eMode);
    FaceMode GetMode() const;
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData *apData);
protected:
    void RotateToCamera(const NiCamera *pkCamera);
    bool RotateToCenter(const NiCamera *pkCamera, const NiPoint3 &kWorldTranslate, NiPoint3 &kCamD, NiPoint3 &kCamU, NiPoint3 &kCamR);
    virtual void OnVisible(NiCullingProcess &kCuller);
#ifdef BETAVERSION
public:
    virtual void GetViewerStrings(NiTPrimitiveArray<const char *> *pkStrings);
protected:
#endif
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiBillboardNode> m_uFlags;

protected:
    enum {
        MODE_MASK = 0x7,
        MODE_POS = 0,
    };
#ifdef BETAVERSION
public:
    static char *GetViewerString(const char *pcPrefix, NiBillboardNode::FaceMode eMode);
#endif
};

#include "gamebryo/corelibs/nimain/nibillboardnode.inl"
