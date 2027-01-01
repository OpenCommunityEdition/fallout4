#pragma once

template <class T, class U> struct BSTSDMTraits;
template <class T, template <class> class U> struct BSTSingletonSDM;
template <class T> struct BSTSingletonSDMBase;
template <class T> struct BSTSingletonSDMOpStaticBuffer;

template <class T, class U>
struct BSTSDMTraits {
    typedef T InstanceType;
    typedef U FactoryType;
};

template <class T>
struct BSTSingletonSDMOpStaticBuffer {
private:
    BSTSingletonSDMOpStaticBuffer(const BSTSingletonSDMOpStaticBuffer<T> &);
public:
    BSTSingletonSDMOpStaticBuffer();
    ~BSTSingletonSDMOpStaticBuffer();
    static void * QBuffer();
    static T * Create();
    static void Destroy(T * apPtr);
private:
    const BSTSingletonSDMOpStaticBuffer<T> & operator=(const BSTSingletonSDMOpStaticBuffer<T> &);
};

template <class T>
struct BSTSingletonSDMBase : public T, private BSTSingletonSDMOpStaticBuffer<typename T::InstanceType> {
    typedef typename T::InstanceType InstanceType;
    typedef BSTSingletonSDMOpStaticBuffer<typename T::InstanceType> FactoryType;
private:
    static typename T::InstanceType *& QInstancePtr();
    BSTSingletonSDMBase(const BSTSingletonSDMBase<T> &);
protected:
    BSTSingletonSDMBase();
    ~BSTSingletonSDMBase();
public:
    static bool QInitialized();
    static void InitSDM();
    static void KillSDM();
    static typename T::InstanceType & QInstance();
private:
    const BSTSingletonSDMBase<T> & operator=(const BSTSingletonSDMBase<T> &);
};

template <class T, template <class> class U>
struct BSTSingletonSDM : public BSTSingletonSDMBase<BSTSDMTraits<T, U<T> > > {
    typedef BSTSingletonSDMBase<BSTSDMTraits<T, U<T> > > BaseType;
    typedef T InstanceType;
protected:
    BSTSingletonSDM();
private:
    BSTSingletonSDM(const BSTSingletonSDM<T, BSTSingletonSDMOpStaticBuffer> &);
protected:
    ~BSTSingletonSDM();
public:
    static void InitSDM();
    static void KillSDM();
    static T & QInstance();
};

template <class T>
class BSTSingletonExplicit {
    static T *& QinstancePtr();
protected:
    BSTSingletonExplicit();
    ~BSTSingletonExplicit();
public:
    static T & QInstance();
    static bool QInitialized();
};

template <class T>
class BSTSingletonImplicit {
protected:
    BSTSingletonImplicit();
    ~BSTSingletonImplicit();
    // TODO QInstance: DEPENDENT & QInstance()
};
