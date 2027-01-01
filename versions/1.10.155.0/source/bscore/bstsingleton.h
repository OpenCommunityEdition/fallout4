#pragma once
#include "bscore/bsassert.h"
#include "bscore/bssafesleep.h"
#include <intrin.h>
#include <new>

#undef BS_FILE
#ifdef BS_ALT_BSTSINGLETON   // some objects found this header by another path
#define BS_FILE "g:\\_f4\\code\\gamesln\\bscore\\BSTSingleton.h"
#else
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSCore/BSTSingleton.h"
#endif

// Singletons whose lifetime is managed explicitly, with InitSDM and KillSDM. ("SDM": startup and shutdown manager.)
//
//     class TESDataHandler : public BSTSingletonSDM<TESDataHandler> { ... };

template <class T, class U>
struct BSTSDMTraits {
    typedef T InstanceType;
    typedef U FactoryType;
};

template <class Traits>
struct BSTSingletonSDMBase : public Traits, private Traits::FactoryType {
    typedef typename Traits::InstanceType InstanceType;
    typedef typename Traits::FactoryType FactoryType;

private:
    static InstanceType *&QInstancePtr() {
        static InstanceType *pinstanceS = nullptr;
        return pinstanceS;
    }

    BSTSingletonSDMBase(const BSTSingletonSDMBase<Traits> &);

protected:
    BSTSingletonSDMBase() {
        BSASSERT(87, !QInstancePtr(), "BSTSingletonSDMBase is already initialized");
        QInstancePtr() = (InstanceType *)this;
    }

    ~BSTSingletonSDMBase() {
        BSASSERT(93, QInstancePtr(), "BSTSingletonSDMBase wasn't ever initialized");
        QInstancePtr() = nullptr;
    }

public:
    static bool QInitialized() { return QInstancePtr() != nullptr; }

    static void InitSDM() {
        if (!QInstancePtr())
            QInstancePtr() = FactoryType::Create();
    }

    template <class Arg>
    static void InitSDM(Arg aArg) {
        if (!QInstancePtr())
            QInstancePtr() = FactoryType::Create(aArg);
    }

    static void KillSDM() {
        if (QInstancePtr()) {
            FactoryType::Destroy(QInstancePtr());
            QInstancePtr() = nullptr;
        }
    }

    static InstanceType &QInstance() {
        BSASSERT(139, QInstancePtr(), "BSTSingletonSDMBase isn't initialized yet.");
        return *QInstancePtr();
    }

private:
    const BSTSingletonSDMBase<Traits> &operator=(const BSTSingletonSDMBase<Traits> &);
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer;

template <class T, template <class> class Factory = BSTSingletonSDMOpStaticBuffer>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, Factory<T> > > {
    typedef BSTSingletonSDMBase<BSTSDMTraits<T, Factory<T> > > BaseType;
    typedef T InstanceType;

protected:
#ifdef BETAVERSION
    BSTSingletonSDM() { spDebuggingInstance = (T *)this; }
#else
    BSTSingletonSDM() {}
#endif

private:
    BSTSingletonSDM(const BSTSingletonSDM<T, Factory> &);

protected:
    ~BSTSingletonSDM() {}

public:
    static void InitSDM() { BaseType::InitSDM(); }

    template <class Arg>
    static void InitSDM(Arg aArg) {
        BaseType::InitSDM(aArg);
    }

    static void KillSDM() { BaseType::KillSDM(); }
    static InstanceType &QInstance() { return BaseType::QInstance(); }

#ifdef BETAVERSION
private:
    static T *spDebuggingInstance;
#endif
};

#ifdef BETAVERSION
template <class T, template <class> class Factory>
T *BSTSingletonSDM<T, Factory>::spDebuggingInstance = nullptr;
#endif

// The place of a BSTSingletonSDM: a static buffer.
template <class T>
struct BSTSingletonSDMOpStaticBuffer {
private:
    BSTSingletonSDMOpStaticBuffer(const BSTSingletonSDMOpStaticBuffer<T> &);

public:
    BSTSingletonSDMOpStaticBuffer() {}
    ~BSTSingletonSDMOpStaticBuffer() {}

    static void *QBuffer() {
        __declspec(align(16)) static char cBuffer[sizeof(T)];
        return cBuffer;
    }

    static T *Create() { return new (QBuffer()) T; }

    template <class Arg>
    static T *Create(Arg aArg) {
        return new (QBuffer()) T(aArg);
    }

    static void Destroy(T *apPtr) { apPtr->~T(); }

private:
    const BSTSingletonSDMOpStaticBuffer<T> &operator=(const BSTSingletonSDMOpStaticBuffer<T> &);
};

// A singleton that its owner creates and destroys.
template <class T>
class BSTSingletonExplicit {
    static T *&QinstancePtr() {
        static T *pInstanceS = nullptr;
        return pInstanceS;
    }

protected:
    BSTSingletonExplicit() {
        BSASSERT(317, !QinstancePtr(), "BSTSingletonExplicit is already initialized");
        QinstancePtr() = (T *)this;
#ifdef BETAVERSION
        spDebuggingInstance = QinstancePtr();
#endif
    }

    ~BSTSingletonExplicit() {
        BSASSERT(329, QinstancePtr(), "BSTSingletonExplicit wasn't ever initialized");
        QinstancePtr() = nullptr;
    }

public:
    static T &QInstance() {
        BSASSERT(337, QinstancePtr(), "BSTSingletonExplicit isn't initialized yet!");
        return *QinstancePtr();
    }

    static bool QInitialized() { return QinstancePtr() != nullptr; }

#ifdef BETAVERSION
private:
    static T *spDebuggingInstance;
#endif
};

#ifdef BETAVERSION
template <class T>
T *BSTSingletonExplicit<T>::spDebuggingInstance = nullptr;
#endif

// A singleton that comes to life at its first use, by whichever thread is first.
template <class T>
class BSTSingletonImplicit {
protected:
    BSTSingletonImplicit() {
#ifdef BETAVERSION
        spDebuggingInstance = (T *)this;
#endif
    }

    ~BSTSingletonImplicit() {}

public:
    static T &QInstance() {
        enum { NOT_INITIALIZED, INITIALIZING, INITIALIZED };
        static unsigned int initBarrier = NOT_INITIALIZED;

        unsigned int uiState = initBarrier;
        if (uiState != INITIALIZED) {
            uiState = _InterlockedCompareExchange((volatile long *)&initBarrier, INITIALIZING, NOT_INITIALIZED);
            if (uiState == INITIALIZING) {
                BSSafeSleep sleeper;
                do {
                    sleeper.Sleep();
                    uiState = initBarrier;
                } while (uiState == INITIALIZING);
            }
        }
        static T instance;
        if (uiState == NOT_INITIALIZED) {
            _mm_mfence();
            initBarrier = INITIALIZED;
        }
        return instance;
    }

#ifdef BETAVERSION
private:
    static T *spDebuggingInstance;
#endif
};

#ifdef BETAVERSION
template <class T>
T *BSTSingletonImplicit<T>::spDebuggingInstance = nullptr;
#endif
