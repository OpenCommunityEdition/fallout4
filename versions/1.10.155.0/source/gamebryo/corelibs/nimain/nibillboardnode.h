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
    virtual const NiRTTI * GetRTTI() const;
    virtual NiObject * CreateClone(NiCloningProcess & kCloning);
    void CopyMembers(NiBillboardNode * pkDest, NiCloningProcess & kCloning);
    virtual void LoadBinary(NiStream & kStream);
    virtual void LinkObject(NiStream & kStream);
    virtual bool RegisterStreamables(NiStream & kStream);
    virtual void SaveBinary(NiStream & kStream);
    virtual bool IsEqual(NiObject * pkObject);
    static NiObject * CreateObject();
protected:
    void SetField(unsigned short uVal, unsigned short uMask, unsigned short uPos);
    unsigned short GetField(unsigned short uMask, unsigned short uPos) const;
    void SetBit(bool, unsigned short);
    bool GetBit(unsigned short) const;
public:
    NiBillboardNode();
    void SetMode(NiBillboardNode::FaceMode eMode);
    NiBillboardNode::FaceMode GetMode() const;
    virtual void UpdateWorldBound();
    virtual void UpdateWorldData(NiUpdateData * apData);
protected:
    void RotateToCamera(const NiCamera * pkCamera);
    bool RotateToCenter(const NiCamera * pkCamera, const NiPoint3 & kWorldTranslate, NiPoint3 & kCamD, NiPoint3 & kCamU, NiPoint3 & kCamR);
    virtual void OnVisible(NiCullingProcess & kCuller);
public:
    static const NiRTTI ms_RTTI;
protected:
    NiTFlags<unsigned short, NiBillboardNode> m_uFlags;  // 0x140
};
