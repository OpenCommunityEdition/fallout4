#pragma once
#include "havok/common/base/memory/router/hkmemoryrouter.h"
#include "havok/common/base/types/hksignalslots.h"

class hknpWorld;
struct hknpBodyId;
template <class T, class INT, int MASK> class hkPtrAndInt;

template <class T1>
struct hkSignal1 : public hkSignal {
    struct Slot : public hkSlot {
        virtual void call(T1) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Slot);
        virtual ~Slot();
    };
    template <class C, class M>
    struct MemberSlot : public hkSignal1<hknpWorld *>::Slot {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberSlot);
        MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &_slots, C *object, void (C::*method)(T1), const char *name);
        virtual void call(T1 p0);
        virtual unsigned int matchMethod(const void *methodData, int methodLength) const;
        void (C::*m_method)(T1);
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSignal1);
    hkSignal1(const char *);
    void fire(T1);
    void _fire(T1 p0);
};

template <class T1, class T2>
struct hkSignal2 : public hkSignal {
    struct Slot : public hkSlot {
        virtual void call(T1, T2) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Slot);
        virtual ~Slot();
    };
    template <class C>
    struct GlobalSlot : public hkSignal2<hknpWorld *, hknpBodyId>::Slot {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(GlobalSlot);
        GlobalSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &_slots, C method, const char *name);
        virtual void call(T1 p0, T2 p1);
        virtual unsigned int matchMethod(const void *methodData, int methodLength) const;
        C m_method;
    };
    template <class C, class M>
    struct MemberSlot : public hkSignal2<hknpWorld *, hknpBodyId>::Slot {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberSlot);
        MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &_slots, C *object, void (C::*method)(T1, T2), const char *name);
        virtual void call(T1 p0, T2 p1);
        virtual unsigned int matchMethod(const void *methodData, int methodLength) const;
        void (C::*m_method)(T1, T2);
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSignal2);
    hkSignal2(const char *);
    void fire(T1, T2);
    void _fire(T1, T2);
};

struct hkSignal0 : public hkSignal {
    struct Slot : public hkSlot {
        virtual void call() = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Slot);
        virtual ~Slot();
    };
    template <class C, class M>
    struct MemberSlot : public Slot {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberSlot);
        MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &, C *, void (C::*)(), const char *);
        virtual void call();
        virtual unsigned int matchMethod(const void *, int) const;
        void (C::*m_method)();
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSignal0);
    hkSignal0(const char *);
    void fire();
    void _fire();
};

template <class T1, class T2, class T3>
struct hkSignal3 : public hkSignal {
    struct Slot : public hkSlot {
        virtual void call(hknpWorld *, T2, T3) = 0;
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(Slot);
        virtual ~Slot();
    };
    template <class C, class M>
    struct MemberSlot : public hkSignal3<hknpWorld *, T2, T3>::Slot {
        HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(MemberSlot);
        MemberSlot(hkPtrAndInt<hkSlot, unsigned int, 3> &_slots, C *object, void (C::*method)(hknpWorld *, T2, T3), const char *name);
        virtual void call(hknpWorld *p0, T2 p1, T3 p2);
        virtual unsigned int matchMethod(const void *methodData, int methodLength) const;
        void (C::*m_method)(hknpWorld *, T2, T3);
    };
    HK_DECLARE_NONVIRTUAL_CLASS_ALLOCATOR(hkSignal3);
    hkSignal3(const char *);
    void fire(hknpWorld *, T2, T3);
    void _fire(hknpWorld *, T2, T3);
};
