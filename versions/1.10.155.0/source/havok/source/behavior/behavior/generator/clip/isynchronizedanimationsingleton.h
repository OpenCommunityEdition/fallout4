#pragma once

class ISynchronizedAnimationSingleton;
class hkbClipGenerator;
class hkbContext;

class ISynchronizedAnimationSingleton {
protected:
    virtual ~ISynchronizedAnimationSingleton();
private:
    virtual void SynchronizedAnimationCallbackImpl(hkbClipGenerator &, const hkbContext &) = 0;
public:
    static void SynchronizedAnimationCallback(hkbClipGenerator &, const hkbContext &);
private:
    ISynchronizedAnimationSingleton(const ISynchronizedAnimationSingleton &);
protected:
    ISynchronizedAnimationSingleton();
    static void SetInstance(ISynchronizedAnimationSingleton * apInstance);
private:
    ISynchronizedAnimationSingleton & operator=(const ISynchronizedAnimationSingleton &);
    static ISynchronizedAnimationSingleton * pInstance;
};
