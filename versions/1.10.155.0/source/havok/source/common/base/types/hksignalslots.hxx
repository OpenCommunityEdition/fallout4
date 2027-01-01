#pragma once
#include "havok/source/common/base/types/hksignalslots.h"

class hknpWorld;
template <class T, class U, int V> class hkPtrAndInt;

template <class T>
struct hkSignal1 : public hkSignal {
    struct Slot : public hkSlot {
        virtual void call(T) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual ~Slot();
    };
    template <class U, class V>
    struct MemberSlot : public hkSignal1<T>::Slot {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        // TODO MemberSlot: void MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, DEPENDENT *, void (DEPENDENT::*)(T), const char *)
        virtual void call(T p0);
        virtual unsigned int matchMethod(const void * methodData, int methodLength) const;
        // TODO m_method: its type differs between instantiations, such as ?
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSignal1(const char *);
    void fire(T);
    void _fire(T p0);
};

template <class T, class U>
struct hkSignal2 : public hkSignal {
    struct Slot : public hkSlot {
        virtual void call(T, U) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual ~Slot();
    };
    template <class V>
    struct GlobalSlot : public hkSignal2<T, U>::Slot {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        GlobalSlot(hkPtrAndInt<hkSlot, unsigned int, 3> & _slots, V method, const char * name);
        virtual void call(T p0, U p1);
        virtual unsigned int matchMethod(const void * methodData, int methodLength) const;
        V m_method;
    };
    template <class V, class W>
    struct MemberSlot : public hkSignal2<T, U>::Slot {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        // TODO MemberSlot: void MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, DEPENDENT *, void (DEPENDENT::*)(T, U), const char *)
        virtual void call(T p0, U p1);
        virtual unsigned int matchMethod(const void * methodData, int methodLength) const;
        // TODO m_method: its type differs between instantiations, such as ?
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSignal2(const char *);
    void fire(T, U);
    void _fire(T, U);
};

struct hkSignal0 : public hkSignal {
    struct Slot : public hkSlot {
        virtual void call() = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual ~Slot();
    };
    template <class T, class U>
    struct MemberSlot : public hkSignal0::Slot {
        // TODO operator new: DEPENDENT * operator new(DEPENDENT, DEPENDENT *)
        // TODO operator new: DEPENDENT * operator new(DEPENDENT)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT *)
        // TODO operator delete: DEPENDENT operator delete(DEPENDENT *, DEPENDENT)
        // TODO operator new[]: DEPENDENT * operator new[](DEPENDENT, DEPENDENT *)
        // TODO operator delete[]: DEPENDENT operator delete[](DEPENDENT *, DEPENDENT *)
        // TODO MemberSlot: DEPENDENT MemberSlot(hkPtrAndInt<hkSlot, DEPENDENT, DEPENDENT> &, T *, DEPENDENT (T::*)(), const DEPENDENT *)
        // TODO call: DEPENDENT call()
        // TODO matchMethod: DEPENDENT matchMethod(const DEPENDENT *, DEPENDENT)
        // TODO m_method: its type differs between instantiations, such as ?
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSignal0(const char *);
    void fire();
    void _fire();
};

template <class T, class U, class V>
struct hkSignal3 : public hkSignal {
    struct Slot : public hkSlot {
        virtual void call(hknpWorld *, U, V) = 0;
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        virtual ~Slot();
    };
    template <class W, class X>
    struct MemberSlot : public hkSignal3<hknpWorld *, U, V>::Slot {
        static void * operator new(unsigned __int64, void *);
        static void * operator new(unsigned __int64);
        static void operator delete(void *, void *);
        static void operator delete(void *, unsigned __int64);
        static void * operator new[](unsigned __int64, void *);
        static void operator delete[](void *, void *);
        MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> & _slots, W * object, void (W::*method)(hknpWorld *, U, V), const char * name);
        virtual void call(hknpWorld * p0, U p1, V p2);
        virtual unsigned int matchMethod(const void * methodData, int methodLength) const;
        void (W::*m_method)(hknpWorld *, U, V);
    };
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
    hkSignal3(const char *);
    void fire(hknpWorld *, U, V);
    void _fire(hknpWorld *, U, V);
};
