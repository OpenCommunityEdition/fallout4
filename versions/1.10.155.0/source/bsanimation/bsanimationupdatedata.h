#pragma once

class IPostAnimationChannelUpdateFunctor;
class NiPoint3;
struct BSAnimationUpdateData;

class IPostAnimationChannelUpdateFunctor {
public:
    virtual ~IPostAnimationChannelUpdateFunctor();
private:
    virtual void DoPostAnimationChannelUpdate() = 0;
public:
    void PostAnimationChannelUpdate() { DoPostAnimationChannelUpdate(); }
private:
    IPostAnimationChannelUpdateFunctor(const IPostAnimationChannelUpdateFunctor &);
protected:
    IPostAnimationChannelUpdateFunctor() {}
private:
    IPostAnimationChannelUpdateFunctor & operator=(const IPostAnimationChannelUpdateFunctor &);
};

struct BSAnimationUpdateData {
    BSAnimationUpdateData(const BSAnimationUpdateData & afDeltaTime);

    BSAnimationUpdateData(float afDeltaTime, bool abForceUpdate, unsigned short ausMinUpdateBones, const NiPoint3 *apOptionalEyePosition, IPostAnimationChannelUpdateFunctor *apFunctor)
        : fDeltaTime(afDeltaTime), pOptionalEyePosition(apOptionalEyePosition), pUpdateFunctor(apFunctor),
          usMinUpdateBones(ausMinUpdateBones), bForceUpdate(abForceUpdate), bCanInterpolate(true), bVisible(true), bEnableFootIK(true) {}

    BSAnimationUpdateData(float afDeltaTime)
        : fDeltaTime(afDeltaTime), pOptionalEyePosition(0), pUpdateFunctor(0), usMinUpdateBones(0), bForceUpdate(false),
          bCanInterpolate(true), bVisible(true), bEnableFootIK(true) {}

    const BSAnimationUpdateData & operator=(const BSAnimationUpdateData &);
    float fDeltaTime;  // 0x0
    const NiPoint3 * pOptionalEyePosition;  // 0x8
    IPostAnimationChannelUpdateFunctor * pUpdateFunctor;  // 0x10
    unsigned short usMinUpdateBones;  // 0x18
    bool bForceUpdate;  // 0x1a
    bool bCanInterpolate;  // 0x1b
    bool bVisible;  // 0x1c
    bool bEnableFootIK;  // 0x1d
};
