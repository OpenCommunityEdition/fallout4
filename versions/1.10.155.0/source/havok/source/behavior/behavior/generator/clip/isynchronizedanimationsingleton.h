#pragma once

class ISynchronizedAnimationSingleton;
class hkbClipGenerator;
class hkbContext;

class ISynchronizedAnimationSingleton {
protected:
    virtual ~ISynchronizedAnimationSingleton() {}
private:
    virtual void SynchronizedAnimationCallbackImpl(hkbClipGenerator &, const hkbContext &) = 0;
public:

    static void SynchronizedAnimationCallback(hkbClipGenerator &a0, const hkbContext &a1) {
        if (pInstance)
            pInstance->SynchronizedAnimationCallbackImpl(a0, a1);
    }

private:
    ISynchronizedAnimationSingleton(const ISynchronizedAnimationSingleton &);
protected:
    ISynchronizedAnimationSingleton() {}
    static void SetInstance(ISynchronizedAnimationSingleton * apInstance) { pInstance = apInstance; }
private:
    ISynchronizedAnimationSingleton & operator=(const ISynchronizedAnimationSingleton &);
    static ISynchronizedAnimationSingleton * pInstance;
};
