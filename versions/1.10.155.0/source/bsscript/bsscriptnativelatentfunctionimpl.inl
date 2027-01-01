#pragma once
#include "bsscript/bsscriptnativefunctionimpl.inl"

class TESObjectREFR;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSScript { class IVirtualMachine; template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D, class E> class NativeLatentFunction10; template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D> class NativeLatentFunction9; template <class T, class U, class V, class W, class X, class Y, class Z, class A> class NativeLatentFunction6; template <class T, class U, class V, class W, class X, class Y, class Z> class NativeLatentFunction5; template <class T, class U, class V, class W, class X, class Y> class NativeLatentFunction4; template <class T, class U, class V, class W, class X> class NativeLatentFunction3; template <class T, class U, class V, class W> class NativeLatentFunction2; template <class T, class U, class V> class NativeLatentFunction1; template <class T, class U> class NativeLatentFunction0; }

namespace BSScript {

template <class T, class U, class V, class W, class X>
class NativeLatentFunction3 : public BSScript::NativeFunction3<T, bool, V, W, X> {
public:
    typedef U returnType;
    typedef BSScript::NativeLatentFunction3<T, U, V, W, X> thisClass;
    typedef BSScript::NativeFunction3<T, bool, V, W, X> parentClass;
    // TODO typedef bool (*stubType)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X)
private:
    NativeLatentFunction3(const BSScript::NativeLatentFunction3<T, U, V, W, X> &);
    // TODO NativeLatentFunction3: void NativeLatentFunction3(const char *, const char *, bool (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeLatentFunction3: void NativeLatentFunction3(const char *, const char *, const char *, bool (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V, W, X), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeLatentFunction3<T, U, V, W, X> & operator=(const BSScript::NativeLatentFunction3<T, U, V, W, X> &);
};

template <class T, class U, class V>
class NativeLatentFunction1 : public BSScript::NativeFunction1<T, bool, V> {
public:
    typedef U returnType;
    typedef BSScript::NativeLatentFunction1<T, U, V> thisClass;
    typedef BSScript::NativeFunction1<T, bool, V> parentClass;
    // TODO typedef bool (*stubType)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V)
private:
    NativeLatentFunction1(const BSScript::NativeLatentFunction1<T, U, V> &);
    // TODO NativeLatentFunction1: void NativeLatentFunction1(const char *, const char *, bool (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeLatentFunction1: void NativeLatentFunction1(const char *, const char *, const char *, bool (*)(BSScript::IVirtualMachine *, unsigned int, DEPENDENT *, V), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeLatentFunction1<T, U, V> & operator=(const BSScript::NativeLatentFunction1<T, U, V> &);
};

template <class T, class U>
class NativeLatentFunction0 : public BSScript::NativeFunction0<T, bool> {
public:
    typedef U returnType;
    typedef BSScript::NativeLatentFunction0<T, U> thisClass;
    typedef BSScript::NativeFunction0<T, bool> parentClass;
    typedef bool (*stubType)(BSScript::IVirtualMachine *, unsigned int, T *);
private:
    NativeLatentFunction0(const BSScript::NativeLatentFunction0<T, U> &);
public:
    NativeLatentFunction0(const char * asName, const char * asObjName, bool (*apStub)(BSScript::IVirtualMachine *, unsigned int, T *), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> & apVM);
    NativeLatentFunction0(const char *, const char *, const char *, bool (*)(BSScript::IVirtualMachine *, unsigned int, T *), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::NativeLatentFunction0<T, U> & operator=(const BSScript::NativeLatentFunction0<T, U> &);
};

template <class T, class U, class V, class W, class X, class Y>
class NativeLatentFunction4 : public BSScript::NativeFunction4<TESObjectREFR, bool, V, W, X, Y> {
public:
    typedef void returnType;
    typedef BSScript::NativeLatentFunction4<TESObjectREFR, void, V, W, X, Y> thisClass;
    typedef BSScript::NativeFunction4<TESObjectREFR, bool, V, W, X, Y> parentClass;
    typedef bool (*stubType)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, V, W, X, Y);
private:
    NativeLatentFunction4(const BSScript::NativeLatentFunction4<TESObjectREFR, void, V, W, X, Y> &);
public:
    NativeLatentFunction4(const char * asName, const char * asObjName, bool (*apStub)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, V, W, X, Y), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> & apVM);
    NativeLatentFunction4(const char *, const char *, const char *, bool (*)(BSScript::IVirtualMachine *, unsigned int, TESObjectREFR *, V, W, X, Y), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::NativeLatentFunction4<TESObjectREFR, void, V, W, X, Y> & operator=(const BSScript::NativeLatentFunction4<TESObjectREFR, void, V, W, X, Y> &);
};

template <class T, class U, class V, class W>
class NativeLatentFunction2 : public BSScript::NativeFunction2<T, bool, V, W> {
public:
    typedef U returnType;
    typedef BSScript::NativeLatentFunction2<T, U, V, W> thisClass;
    typedef BSScript::NativeFunction2<T, bool, V, W> parentClass;
    typedef bool (*stubType)(BSScript::IVirtualMachine *, unsigned int, T *, V, W);
private:
    NativeLatentFunction2(const BSScript::NativeLatentFunction2<T, U, V, W> &);
public:
    NativeLatentFunction2(const char * asName, const char * asObjName, bool (*apStub)(BSScript::IVirtualMachine *, unsigned int, T *, V, W), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> & apVM);
    NativeLatentFunction2(const char *, const char *, const char *, bool (*)(BSScript::IVirtualMachine *, unsigned int, T *, V, W), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::NativeLatentFunction2<T, U, V, W> & operator=(const BSScript::NativeLatentFunction2<T, U, V, W> &);
};

template <class T, class U, class V, class W, class X, class Y, class Z>
class NativeLatentFunction5 : public BSScript::NativeFunction5<T, bool, V, W, X, Y, Z> {
public:
    typedef U returnType;
    typedef BSScript::NativeLatentFunction5<T, U, V, W, X, Y, Z> thisClass;
    typedef BSScript::NativeFunction5<T, bool, V, W, X, Y, Z> parentClass;
    typedef bool (*stubType)(BSScript::IVirtualMachine *, unsigned int, T *, V, W, X, Y, Z);
private:
    NativeLatentFunction5(const BSScript::NativeLatentFunction5<T, U, V, W, X, Y, Z> &);
public:
    NativeLatentFunction5(const char * asName, const char * asObjName, bool (*apStub)(BSScript::IVirtualMachine *, unsigned int, T *, V, W, X, Y, Z), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> & apVM);
    NativeLatentFunction5(const char *, const char *, const char *, bool (*)(BSScript::IVirtualMachine *, unsigned int, T *, V, W, X, Y, Z), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &);
private:
    BSScript::NativeLatentFunction5<T, U, V, W, X, Y, Z> & operator=(const BSScript::NativeLatentFunction5<T, U, V, W, X, Y, Z> &);
};

template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D, class E>
class NativeLatentFunction10 : public BSScript::NativeFunction10<T, A, V, W, U, Y, Y, A, A, A, A, A> {
public:
    typedef U returnType;
    typedef BSScript::NativeLatentFunction10<T, U, V, W, U, Y, Y, A, A, A, A, A> thisClass;
    typedef BSScript::NativeFunction10<T, A, V, W, U, Y, Y, A, A, A, A, A> parentClass;
    // TODO typedef A (*stubType)(BSScript::IVirtualMachine *, DEPENDENT, T *, V, W, U, Y, Y, A, A, A, A, A)
    // TODO NativeLatentFunction10: DEPENDENT NativeLatentFunction10(const BSScript::NativeLatentFunction10<T, U, V, W, U, Y, Y, A, A, A, A, A> &)
    // TODO NativeLatentFunction10: DEPENDENT NativeLatentFunction10(const DEPENDENT *, const DEPENDENT *, A (*)(BSScript::IVirtualMachine *, DEPENDENT, T *, V, W, U, Y, Y, A, A, A, A, A), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeLatentFunction10: DEPENDENT NativeLatentFunction10(const DEPENDENT *, const DEPENDENT *, const DEPENDENT *, A (*)(BSScript::IVirtualMachine *, DEPENDENT, T *, V, W, U, Y, Y, A, A, A, A, A), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
private:
    BSScript::NativeLatentFunction10<T, U, V, W, U, Y, Y, A, A, A, A, A> & operator=(const BSScript::NativeLatentFunction10<T, U, V, W, U, Y, Y, A, A, A, A, A> &);
};

template <class T, class U, class V, class W, class X, class Y, class Z, class A>
class NativeLatentFunction6 : public BSScript::NativeFunction6<T, W, V, W, W, W, W, W> {
public:
    typedef U returnType;
    typedef BSScript::NativeLatentFunction6<T, U, V, W, W, W, W, W> thisClass;
    typedef BSScript::NativeFunction6<T, W, V, W, W, W, W, W> parentClass;
    // TODO typedef W (*stubType)(BSScript::IVirtualMachine *, DEPENDENT, U *, V, W, W, W, W, W)
private:
    NativeLatentFunction6(const BSScript::NativeLatentFunction6<T, U, V, W, W, W, W, W> &);
    // TODO NativeLatentFunction6: U NativeLatentFunction6(const DEPENDENT *, const DEPENDENT *, W (*)(BSScript::IVirtualMachine *, DEPENDENT, U *, V, W, W, W, W, W), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeLatentFunction6: U NativeLatentFunction6(const DEPENDENT *, const DEPENDENT *, const DEPENDENT *, W (*)(BSScript::IVirtualMachine *, DEPENDENT, U *, V, W, W, W, W, W), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    BSScript::NativeLatentFunction6<T, U, V, W, W, W, W, W> & operator=(const BSScript::NativeLatentFunction6<T, U, V, W, W, W, W, W> &);
};

template <class T, class U, class V, class W, class X, class Y, class Z, class A, class B, class C, class D>
class NativeLatentFunction9 : public BSScript::NativeFunction9<T, DEPENDENT, V, V, V, V, V, V, V, V, V> {
public:
    typedef U returnType;
    typedef BSScript::NativeLatentFunction9<T, U, V, V, V, V, V, V, V, V, V> thisClass;
    // TODO typedef BSScript::NativeFunction9<T, DEPENDENT, V, V, V, V, V, V, V, V, V> parentClass
    // TODO typedef DEPENDENT (*stubType)(BSScript::IVirtualMachine *, DEPENDENT, T *, V, V, V, V, V, V, V, V, V)
    // TODO NativeLatentFunction9: DEPENDENT NativeLatentFunction9(const BSScript::NativeLatentFunction9<T, U, V, V, V, V, V, V, V, V, V> &)
    // TODO NativeLatentFunction9: DEPENDENT NativeLatentFunction9(const DEPENDENT *, const DEPENDENT *, DEPENDENT (*)(BSScript::IVirtualMachine *, DEPENDENT, T *, V, V, V, V, V, V, V, V, V), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
    // TODO NativeLatentFunction9: DEPENDENT NativeLatentFunction9(const DEPENDENT *, const DEPENDENT *, const DEPENDENT *, DEPENDENT (*)(BSScript::IVirtualMachine *, DEPENDENT, T *, V, V, V, V, V, V, V, V, V), const BSTSmartPointer<BSScript::IVirtualMachine, BSTSmartPointerIntrusiveRefCount> &)
private:
    BSScript::NativeLatentFunction9<T, U, V, V, V, V, V, V, V, V, V> & operator=(const BSScript::NativeLatentFunction9<T, U, V, V, V, V, V, V, V, V, V> &);
};

}  // namespace BSScript
