#pragma once

class IAnimationClipLoaderSingleton;
class hkBool;
class hkbAnimationBindingWithTriggers;
class hkbClipGenerator;
class hkbContext;

class IAnimationClipLoaderSingleton {
protected:
    virtual ~IAnimationClipLoaderSingleton();
private:
    virtual hkbAnimationBindingWithTriggers * GetBindingForClipGeneratorImpl(const hkbContext &, hkbClipGenerator &) = 0;
    virtual hkbAnimationBindingWithTriggers * GetBindingForDynamicClipImpl(const hkbContext &, hkbClipGenerator &) = 0;
    virtual void DeactivateDynamicClipImpl(const hkbContext &, hkbClipGenerator &) = 0;
    virtual hkBool CheckLoadingClipImpl(const hkbContext &, hkbClipGenerator &) = 0;
public:
    static hkbAnimationBindingWithTriggers * GetBindingForClipGenerator(const hkbContext &, hkbClipGenerator &);
    static hkbAnimationBindingWithTriggers * GetBindingForDynamicClip(const hkbContext &, hkbClipGenerator &);
    static void DeactivateDynamicClip(const hkbContext &, hkbClipGenerator &);
    static hkBool CheckLoadingClip(const hkbContext & arContext, hkbClipGenerator & arClipGen);
private:
    IAnimationClipLoaderSingleton(const IAnimationClipLoaderSingleton &);
protected:
    IAnimationClipLoaderSingleton();
    static void SetInstance(IAnimationClipLoaderSingleton * apInstance);
private:
    IAnimationClipLoaderSingleton & operator=(const IAnimationClipLoaderSingleton &);
    static IAnimationClipLoaderSingleton * pInstance;
};
