#pragma once
#include "bsscript/bsscriptnativefunction.h"

class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSMessage;
class TESObjectREFR;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; class StackFrame; class Variable; template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D, class E, class F> class NativeFunction11; template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D, class E> class NativeFunction10; template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D> class NativeFunction9; template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C> class NativeFunction8; template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B> class NativeFunction7; template <class T, class U, class V, class W, class X, class Y, class Z, class A> class NativeFunction6; template <class T, class U, class V, class W, class X, class Y, class Z> class NativeFunction5; template <class T, class U, class V, class W, class X, class Y> class NativeFunction4; template <class T, class U, class V, class W, class X> class NativeFunction3; template <class T, class U, class V, class W> class NativeFunction2; template <class T, class U, class V> class NativeFunction1; template <class T, class U> class NativeFunction0; }
namespace BSScript { namespace Internal { class VirtualMachine; }}

namespace BSScript {

template <class T, class U, class V, class W, class X>
class NativeFunction3 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class Y, class Z, class A, class B, int C, class D>
    struct StubHandler {
        // TODO CallStub: bool CallStub(BSScript::Variable &, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X), V, W, X, BSScript::Internal::VirtualMachine *, const unsigned int, BSScript::Variable &)
    };
    typedef BSScript::NativeFunction3<T, U, V, W, X> thisClass;
    // TODO typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X)
protected:
    NativeFunction3(const BSScript::NativeFunction3<T, U, V, W, X> &);
    // TODO NativeFunction3: void NativeFunction3(const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeFunction3: void NativeFunction3(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeFunction3<T, U, V, W, X> & operator=(const BSScript::NativeFunction3<T, U, V, W, X> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    // TODO pStub: its type differs between instantiations, such as ?
};

template <class T, class U, class V>
class NativeFunction1 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class W, class X, int Y, class Z>
    struct StubHandler {
        // TODO CallStub: bool CallStub(BSScript::Variable &, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V), V, BSScript::Internal::VirtualMachine *, const unsigned int, BSScript::Variable &)
    };
    typedef BSScript::NativeFunction1<T, U, V> thisClass;
    // TODO typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V)
protected:
    NativeFunction1(const BSScript::NativeFunction1<T, U, V> &);
    // TODO NativeFunction1: void NativeFunction1(const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeFunction1: void NativeFunction1(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeFunction1<T, U, V> & operator=(const BSScript::NativeFunction1<T, U, V> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    // TODO pStub: its type differs between instantiations, such as ?
};

template <class T, class U>
class NativeFunction0 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class V, int W, class X>
    struct StubHandler {
        // TODO CallStub: bool CallStub(BSScript::Variable &, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *), BSScript::Internal::VirtualMachine *, const unsigned int, BSScript::Variable &)
    };
    typedef BSScript::NativeFunction0<T, U> thisClass;
    // TODO typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *)
protected:
    NativeFunction0(const BSScript::NativeFunction0<T, U> &);
    // TODO NativeFunction0: void NativeFunction0(const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeFunction0: void NativeFunction0(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeFunction0<T, U> & operator=(const BSScript::NativeFunction0<T, U> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    // TODO pStub: its type differs between instantiations, such as ?
};

template <class T, class U, class V, class W>
class NativeFunction2 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class X, class Y, class Z, int A, class B>
    struct StubHandler {
        // TODO CallStub: bool CallStub(BSScript::Variable &, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W), V, W, BSScript::Internal::VirtualMachine *, const unsigned int, BSScript::Variable &)
    };
    typedef BSScript::NativeFunction2<T, U, V, W> thisClass;
    // TODO typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W)
protected:
    NativeFunction2(const BSScript::NativeFunction2<T, U, V, W> &);
    // TODO NativeFunction2: void NativeFunction2(const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeFunction2: void NativeFunction2(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeFunction2<T, U, V, W> & operator=(const BSScript::NativeFunction2<T, U, V, W> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    // TODO pStub: its type differs between instantiations, such as ?
};

template <class T, class U, class V, class W, class X, class Y, class Z>
class NativeFunction5 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class A, class B, class C, class D, class E, class F, int G, class H>
    struct StubHandler {
        // TODO CallStub: bool CallStub(BSScript::Variable &, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X, Y, Z), V, W, X, Y, Z, BSScript::Internal::VirtualMachine *, const unsigned int, BSScript::Variable &)
    };
    typedef BSScript::NativeFunction5<T, U, V, W, X, Y, Z> thisClass;
    // TODO typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X, Y, Z)
protected:
    NativeFunction5(const BSScript::NativeFunction5<T, U, V, W, X, Y, Z> &);
    // TODO NativeFunction5: void NativeFunction5(const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X, Y, Z), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeFunction5: void NativeFunction5(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X, Y, Z), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeFunction5<T, U, V, W, X, Y, Z> & operator=(const BSScript::NativeFunction5<T, U, V, W, X, Y, Z> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    // TODO pStub: its type differs between instantiations, such as ?
};

template <class T, class U, class V, class W, class X, class Y, class Z, class A>
class NativeFunction6 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class B, class C, class D, class E, class F, class G, class H, int I, class J>
    struct StubHandler {
        // TODO CallStub: bool CallStub(BSScript::Variable &, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, W, Y, Z, A), V, W, W, Y, Z, A, BSScript::Internal::VirtualMachine *, const unsigned int, BSScript::Variable &)
    };
    typedef BSScript::NativeFunction6<T, U, V, W, W, Y, Z, A> thisClass;
    // TODO typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, W, Y, Z, A)
protected:
    NativeFunction6(const BSScript::NativeFunction6<T, U, V, W, W, Y, Z, A> &);
    // TODO NativeFunction6: void NativeFunction6(const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, W, Y, Z, A), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeFunction6: void NativeFunction6(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, W, Y, Z, A), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeFunction6<T, U, V, W, W, Y, Z, A> & operator=(const BSScript::NativeFunction6<T, U, V, W, W, Y, Z, A> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    // TODO pStub: its type differs between instantiations, such as ?
};

template <class T, class U, class V, class W, class X, class Y>
class NativeFunction4 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class Z, class A, class B, class C, class D, int E, class F>
    struct StubHandler {
        // TODO CallStub: bool CallStub(BSScript::Variable &, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X, Y), V, W, X, Y, BSScript::Internal::VirtualMachine *, const unsigned int, BSScript::Variable &)
    };
    typedef BSScript::NativeFunction4<T, U, V, W, X, Y> thisClass;
    // TODO typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X, Y)
protected:
    NativeFunction4(const BSScript::NativeFunction4<T, U, V, W, X, Y> &);
    // TODO NativeFunction4: void NativeFunction4(const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X, Y), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeFunction4: void NativeFunction4(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X, Y), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeFunction4<T, U, V, W, X, Y> & operator=(const BSScript::NativeFunction4<T, U, V, W, X, Y> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    // TODO pStub: its type differs between instantiations, such as ?
};

template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D, class E>
class NativeFunction10 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class F, class G, class H, class I, class J, class K, class L, class M, class P20, class P21, class P22, int P23, class P24>
    struct StubHandler {
        static bool CallStub(BSScript::Variable & arSelf, U (*apStub)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool), BGSKeyword * p1, BGSMessage * p2, BGSLocation * p3, BGSListForm * p4, BGSListForm * p5, bool p6, bool p7, bool p8, bool p9, bool p10, BSScript::Internal::VirtualMachine * apVM, const unsigned int auiStackID, BSScript::Variable & arRetValue);
    };
    typedef BSScript::NativeFunction10<TESObjectREFR, U, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool> thisClass;
    typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool);
protected:
    NativeFunction10(const BSScript::NativeFunction10<TESObjectREFR, U, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool> &);
public:
    NativeFunction10(const char * asName, const char * asObjName, U (*apStub)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> & apVM);
    NativeFunction10(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
protected:
    BSScript::NativeFunction10<TESObjectREFR, U, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool> & operator=(const BSScript::NativeFunction10<TESObjectREFR, U, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    U (*pStub)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, BGSKeyword *, BGSMessage *, BGSLocation *, BGSListForm *, BGSListForm *, bool, bool, bool, bool, bool);
};

template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B>
class NativeFunction7 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class C, class D, class E, class F, class G, class H, class I, class J, int K, class L>
    struct StubHandler {
        static Y CallStub(BSScript::Variable & arSelf, U (*apStub)(BSScript::IVirtualMachine *, X, U, V, W, X, Y, Y, Y, Y), V p1, W p2, X p3, Y p4, Y p5, Y p6, Y p7, BSScript::Internal::VirtualMachine * apVM, const X auiStackID, BSScript::Variable & arRetValue);
    };
    typedef BSScript::NativeFunction7<T, U, V, W, X, Y, Y, Y, Y> thisClass;
    typedef U (*stubType)(BSScript::IVirtualMachine *, X, U, V, W, X, Y, Y, Y, Y);
    // TODO NativeFunction7: DEPENDENT NativeFunction7(const BSScript::NativeFunction7<T, U, V, W, X, Y, Y, Y, Y> &)
    // TODO NativeFunction7: DEPENDENT NativeFunction7(const DEPENDENT *, const DEPENDENT *, U (*)(BSScript::IVirtualMachine *, X, U, V, W, X, Y, Y, Y, Y), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeFunction7: DEPENDENT NativeFunction7(const DEPENDENT *, const DEPENDENT *, const DEPENDENT *, U (*)(BSScript::IVirtualMachine *, X, U, V, W, X, Y, Y, Y, Y), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
protected:
    BSScript::NativeFunction7<T, U, V, W, X, Y, Y, Y, Y> & operator=(const BSScript::NativeFunction7<T, U, V, W, X, Y, Y, Y, Y> &);
    virtual Y MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, X auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual Y HasStub() const;
    U (*pStub)(BSScript::IVirtualMachine *, X, U, V, W, X, Y, Y, Y, Y);
};

template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C>
class NativeFunction8 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class D, class E, class F, class G, class H, class I, class J, class K, class L, int M, class P20>
    struct StubHandler {
        static bool CallStub(BSScript::Variable & arSelf, U (*apStub)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, V, W, float, float, float, float, B, B), V p1, W p2, float p3, float p4, float p5, float p6, B p7, B p8, BSScript::Internal::VirtualMachine * apVM, const unsigned int auiStackID, BSScript::Variable & arRetValue);
    };
    typedef BSScript::NativeFunction8<TESObjectREFR, U, V, W, float, float, float, float, B, B> thisClass;
    typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, V, W, float, float, float, float, B, B);
protected:
    NativeFunction8(const BSScript::NativeFunction8<TESObjectREFR, U, V, W, float, float, float, float, B, B> &);
public:
    NativeFunction8(const char * asName, const char * asObjName, U (*apStub)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, V, W, float, float, float, float, B, B), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> & apVM);
    NativeFunction8(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, V, W, float, float, float, float, B, B), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
protected:
    BSScript::NativeFunction8<TESObjectREFR, U, V, W, float, float, float, float, B, B> & operator=(const BSScript::NativeFunction8<TESObjectREFR, U, V, W, float, float, float, float, B, B> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    U (*pStub)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, V, W, float, float, float, float, B, B);
};

template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D, class E, class F>
class NativeFunction11 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class G, class H, class I, class J, class K, class L, class M, class P20, class P21, class P22, class P23, class P24, int P25, class P26>
    struct StubHandler {
        static bool CallStub(BSScript::Variable & arSelf, void (*apStub)(BSScript::IVirtualMachine *, unsigned int, T *, V, W, W, W, W, W, W, W, W, E, W), V p1, W p2, W p3, W p4, W p5, W p6, W p7, W p8, W p9, E p10, W p11, BSScript::Internal::VirtualMachine * apVM, const unsigned int auiStackID, BSScript::Variable & arRetValue);
    };
    typedef BSScript::NativeFunction11<T, void, V, W, W, W, W, W, W, W, W, E, W> thisClass;
    typedef void (*stubType)(BSScript::IVirtualMachine *, unsigned int, T *, V, W, W, W, W, W, W, W, W, E, W);
protected:
    NativeFunction11(const BSScript::NativeFunction11<T, void, V, W, W, W, W, W, W, W, W, E, W> &);
public:
    NativeFunction11(const char * asName, const char * asObjName, void (*apStub)(BSScript::IVirtualMachine *, unsigned int, T *, V, W, W, W, W, W, W, W, W, E, W), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> & apVM);
    NativeFunction11(const char *, const char *, const char *, void (*)(BSScript::IVirtualMachine *, unsigned int, T *, V, W, W, W, W, W, W, W, W, E, W), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
protected:
    BSScript::NativeFunction11<T, void, V, W, W, W, W, W, W, W, W, E, W> & operator=(const BSScript::NativeFunction11<T, void, V, W, W, W, W, W, W, W, W, E, W> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    void (*pStub)(BSScript::IVirtualMachine *, unsigned int, T *, V, W, W, W, W, W, W, W, W, E, W);
};

template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D>
class NativeFunction9 : public BSScript::NF_util::NativeFunctionBase {
public:
    template <class E, class F, class G, class H, class I, class J, class K, class L, class M, class P20, int P21, class P22>
    struct StubHandler {
        static bool CallStub(BSScript::Variable & arSelf, U (*apStub)(BSScript::IVirtualMachine *, unsigned int, T *, V, V, X, X, Z, Z, Z, Z, D), V p1, V p2, X p3, X p4, Z p5, Z p6, Z p7, Z p8, D p9, BSScript::Internal::VirtualMachine * apVM, const unsigned int auiStackID, BSScript::Variable & arRetValue);
    };
    typedef BSScript::NativeFunction9<T, U, V, V, X, X, Z, Z, Z, Z, D> thisClass;
    typedef U (*stubType)(BSScript::IVirtualMachine *, unsigned int, T *, V, V, X, X, Z, Z, Z, Z, D);
protected:
    NativeFunction9(const BSScript::NativeFunction9<T, U, V, V, X, X, Z, Z, Z, Z, D> &);
public:
    NativeFunction9(const char * asName, const char * asObjName, U (*apStub)(BSScript::IVirtualMachine *, unsigned int, T *, V, V, X, X, Z, Z, Z, Z, D), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> & apVM);
    NativeFunction9(const char *, const char *, const char *, U (*)(BSScript::IVirtualMachine *, unsigned int, T *, V, V, X, X, Z, Z, Z, Z, D), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
protected:
    BSScript::NativeFunction9<T, U, V, V, X, X, Z, Z, Z, Z, D> & operator=(const BSScript::NativeFunction9<T, U, V, V, X, X, Z, Z, Z, Z, D> &);
    virtual bool MarshallAndDispatch(BSScript::Variable & arSelf, BSScript::Internal::VirtualMachine & arVM, unsigned int auiStackID, BSScript::Variable & arRetVal, const BSScript::StackFrame & arStackFrame) const;
    virtual bool HasStub() const;
    U (*pStub)(BSScript::IVirtualMachine *, unsigned int, T *, V, V, X, X, Z, Z, Z, Z, D);
};

}  // namespace BSScript
