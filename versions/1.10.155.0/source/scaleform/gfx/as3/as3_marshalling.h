#pragma once

namespace Scaleform { namespace GFx { namespace AS3 { class StringManager; class VM; class Value; struct ThunkInfo; template <class T, class U, class V, class W, class X, class Y, class Z> class UnboxArgV6; template <class T, class U, class V, class W, class X, class Y> class UnboxArgV5; template <class T, class U, class V, class W, class X, class Y> struct DefArgs6; template <class T, class U, class V, class W, class X> class UnboxArgV4; template <class T, class U, class V, class W, class X> struct DefArgs5; template <class T, class U, class V, class W> class UnboxArgV3; template <class T, class U, class V, class W> struct DefArgs4; template <class T, class U, class V> class UnboxArgV2; template <class T, class U, class V> struct DefArgs3; template <class T, class U> class UnboxArgV1; template <class T, class U> struct DefArgs2; template <class T> class UnboxArgV0; template <class T> struct DefArgs1; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

namespace Impl {

template <class T, class U>
class Convert {
public:
    typedef U TO;
    typedef T FROM;
    Convert(U &, const T &);
};

template <class T, class U>
class ConvertUnsafe {
public:
    typedef U TO;
    // TODO ConvertUnsafe: void ConvertUnsafe(U &, DEPENDENT)
};

template <class T, class U>
class Coerce {
public:
    typedef U TO;
    typedef T FROM;
    Coerce(Scaleform::GFx::AS3::VM &, U &, const T &);
};

}  // namespace Impl

template <class T, int U, class V>
struct ThunkFunc0 {
    typedef void (T::*TMethod)(V &);
    static void Func(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static const void (T::*Method)(V &);
};

template <class T, int U, class V, class W>
struct ThunkFunc1 {
    typedef void (T::*TMethod)(V &, W);
    static void Func(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static const void (T::*Method)(V &, W);
};

template <class T, int U, class V, class W, class X>
struct ThunkFunc2 {
    typedef void (T::*TMethod)(V &, W, X);
    static void Func(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static const void (T::*Method)(V &, W, X);
};

template <class T, int U, class V, class W, class X, class Y>
struct ThunkFunc3 {
    typedef void (T::*TMethod)(V &, W, X, Y);
    static void Func(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static const void (T::*Method)(V &, W, X, Y);
};

template <class T, int U, class V, class W, class X, class Y, class Z>
struct ThunkFunc4 {
    typedef void (T::*TMethod)(V &, W, X, Y, Z);
    static void Func(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static const void (T::*Method)(V &, W, X, Y, Z);
};

template <class T, int U, class V, class W, class X, class Y, class Z, class A>
struct ThunkFunc5 {
    typedef void (T::*TMethod)(V &, W, X, Y, Z, A);
    static void Func(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static const void (T::*Method)(V &, W, X, Y, Z, A);
};

template <class T, int U, class V, class W, class X, class Y, class Z, class A, class B>
struct ThunkFunc6 {
    typedef void (T::*TMethod)(V &, W, X, Y, Z, A, B);
    static void Func(const Scaleform::GFx::AS3::ThunkInfo &, Scaleform::GFx::AS3::VM &, const Scaleform::GFx::AS3::Value &, Scaleform::GFx::AS3::Value &, unsigned int, const Scaleform::GFx::AS3::Value *);
    static const void (T::*Method)(V &, W, X, Y, Z, A, B);
};

template <class T>
struct DefArgs1 {
    // TODO DefArgs1: its parameters differ between instantiations
    Scaleform::GFx::AS3::DefArgs1<T> & operator=(const Scaleform::GFx::AS3::DefArgs1<T> &);
    // TODO _0: its type differs between instantiations, such as unsigned long
};

template <class T, class U>
struct DefArgs2 : public Scaleform::GFx::AS3::DefArgs1<T> {
    // TODO DefArgs2: its parameters differ between instantiations
    Scaleform::GFx::AS3::DefArgs2<T, U> & operator=(const Scaleform::GFx::AS3::DefArgs2<T, U> &);
    // TODO _1: its type differs between instantiations, such as Scaleform::GFx::AS3::Value
};

template <class T, class U, class V>
struct DefArgs3 : public Scaleform::GFx::AS3::DefArgs2<T, U> {
    // TODO DefArgs3: its parameters differ between instantiations
    Scaleform::GFx::AS3::DefArgs3<T, U, V> & operator=(const Scaleform::GFx::AS3::DefArgs3<T, U, V> &);
    // TODO _2: its type differs between instantiations, such as unsigned long
};

template <class T, class U, class V, class W>
struct DefArgs4 : public Scaleform::GFx::AS3::DefArgs3<T, U, V> {
    // TODO DefArgs4: its parameters differ between instantiations
    Scaleform::GFx::AS3::DefArgs4<T, U, V, W> & operator=(const Scaleform::GFx::AS3::DefArgs4<T, U, V, W> &);
    // TODO _3: its type differs between instantiations, such as bool
};

template <class T, class U, class V, class W, class X>
struct DefArgs5 : public Scaleform::GFx::AS3::DefArgs4<T, U, V, W> {
    // TODO DefArgs5: its parameters differ between instantiations
    Scaleform::GFx::AS3::DefArgs5<T, U, V, W, X> & operator=(const Scaleform::GFx::AS3::DefArgs5<T, U, V, W, X> &);
    X _4;
};

template <class T, class U, class V, class W, class X, class Y>
struct DefArgs6 : public Scaleform::GFx::AS3::DefArgs5<T, U, V, W, X> {
    // TODO DefArgs6: its parameters differ between instantiations
    Scaleform::GFx::AS3::DefArgs6<T, U, V, W, X, Y> & operator=(const Scaleform::GFx::AS3::DefArgs6<T, U, V, W, X, Y> &);
    Y _5;
};

template <class T>
class UnboxArgV0 {
    // TODO UnboxArgV0: its parameters differ between instantiations
public:
    ~UnboxArgV0();
    Scaleform::GFx::AS3::VM & GetVM() const;
    Scaleform::GFx::AS3::StringManager & GetStringManager() const;
private:
    Scaleform::GFx::AS3::UnboxArgV0<T> & operator=(const Scaleform::GFx::AS3::UnboxArgV0<T> &);
    Scaleform::GFx::AS3::VM & Vm;
public:
    Scaleform::GFx::AS3::Value & Result;
    T r;
};

template <class T, class U>
class UnboxArgV1 : public Scaleform::GFx::AS3::UnboxArgV0<T> {
    // TODO UnboxArgV1: its parameters differ between instantiations
    // TODO UnboxArgV1: its parameters differ between instantiations
    Scaleform::GFx::AS3::UnboxArgV1<T, U> & operator=(const Scaleform::GFx::AS3::UnboxArgV1<T, U> &);
    // TODO a0: its type differs between instantiations, such as Scaleform::GFx::AS3::Instances::fl_utils::ByteArray *
};

template <class T, class U, class V>
class UnboxArgV2 : public Scaleform::GFx::AS3::UnboxArgV1<T, U> {
    // TODO UnboxArgV2: its parameters differ between instantiations
    // TODO UnboxArgV2: its parameters differ between instantiations
    Scaleform::GFx::AS3::UnboxArgV2<T, U, V> & operator=(const Scaleform::GFx::AS3::UnboxArgV2<T, U, V> &);
    // TODO a1: its type differs between instantiations, such as double
};

template <class T, class U, class V, class W>
class UnboxArgV3 : public Scaleform::GFx::AS3::UnboxArgV2<T, U, V> {
    // TODO UnboxArgV3: its parameters differ between instantiations
    // TODO UnboxArgV3: its parameters differ between instantiations
    Scaleform::GFx::AS3::UnboxArgV3<T, U, V, W> & operator=(const Scaleform::GFx::AS3::UnboxArgV3<T, U, V, W> &);
    // TODO a2: its type differs between instantiations, such as unsigned long
};

template <class T, class U, class V, class W, class X>
class UnboxArgV4 : public Scaleform::GFx::AS3::UnboxArgV3<T, U, V, W> {
    // TODO UnboxArgV4: its parameters differ between instantiations
    // TODO UnboxArgV4: its parameters differ between instantiations
    Scaleform::GFx::AS3::UnboxArgV4<T, U, V, W, X> & operator=(const Scaleform::GFx::AS3::UnboxArgV4<T, U, V, W, X> &);
    // TODO a3: its type differs between instantiations, such as long
};

template <class T, class U, class V, class W, class X, class Y>
class UnboxArgV5 : public Scaleform::GFx::AS3::UnboxArgV4<T, U, V, W, X> {
    // TODO UnboxArgV5: its parameters differ between instantiations
    // TODO UnboxArgV5: its parameters differ between instantiations
    Scaleform::GFx::AS3::UnboxArgV5<T, U, V, W, X, Y> & operator=(const Scaleform::GFx::AS3::UnboxArgV5<T, U, V, W, X, Y> &);
public:
    Y a4;
};

template <class T, class U, class V, class W, class X, class Y, class Z>
class UnboxArgV6 : public Scaleform::GFx::AS3::UnboxArgV5<T, U, V, W, X, Y> {
    // TODO UnboxArgV6: its parameters differ between instantiations
    // TODO UnboxArgV6: its parameters differ between instantiations
    Scaleform::GFx::AS3::UnboxArgV6<T, U, V, W, X, Y, Z> & operator=(const Scaleform::GFx::AS3::UnboxArgV6<T, U, V, W, X, Y, Z> &);
public:
    Z a5;
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
