#pragma once
#include "havok/common/base/types/hkbasetypes.h"

namespace ClipGeneratorUserData {

enum ClipStatus {
    CS_UNINITIALIZED_OR_NOT_STREAMING,
    CS_QUERYSINGLETONFORBINDINGWITHTRIGGERS = 4,
    CS_LOADDYNAMICCLIP = 8,
    CS_SAVELOADDYNAMICCLIP = 16,
};

}  // namespace ClipGeneratorUserData

class IAnimationClipLoaderSingleton;
class hkBool;
class hkbAnimationBindingWithTriggers;
class hkbClipGenerator;
class hkbContext;

class IAnimationClipLoaderSingleton {
protected:
    virtual ~IAnimationClipLoaderSingleton() {}
private:
    virtual hkbAnimationBindingWithTriggers * GetBindingForClipGeneratorImpl(const hkbContext &, hkbClipGenerator &) = 0;
    virtual hkbAnimationBindingWithTriggers * GetBindingForDynamicClipImpl(const hkbContext &, hkbClipGenerator &) = 0;
    virtual void DeactivateDynamicClipImpl(const hkbContext &, hkbClipGenerator &) = 0;
    virtual hkBool CheckLoadingClipImpl(const hkbContext &, hkbClipGenerator &) = 0;
public:
    static hkbAnimationBindingWithTriggers * GetBindingForClipGenerator(const hkbContext &, hkbClipGenerator &);
    static hkbAnimationBindingWithTriggers * GetBindingForDynamicClip(const hkbContext &, hkbClipGenerator &);

    static void DeactivateDynamicClip(const hkbContext &a0, hkbClipGenerator &a1) {
        if (pInstance)
            pInstance->DeactivateDynamicClipImpl(a0, a1);
    }

    static hkBool CheckLoadingClip(const hkbContext & arContext, hkbClipGenerator & arClipGen) {
        return pInstance ? pInstance->CheckLoadingClipImpl(arContext, arClipGen) : hkBool(false);
    }

private:
    IAnimationClipLoaderSingleton(const IAnimationClipLoaderSingleton &);
protected:
    IAnimationClipLoaderSingleton() {}
    static void SetInstance(IAnimationClipLoaderSingleton * apInstance) { pInstance = apInstance; }
private:
    IAnimationClipLoaderSingleton & operator=(const IAnimationClipLoaderSingleton &);
    static IAnimationClipLoaderSingleton * pInstance;
};
