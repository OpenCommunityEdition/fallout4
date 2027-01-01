#pragma once
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_vm.h"
#include "scaleform/gfx/as3/obj/as3_obj_object.h"

namespace Scaleform {

namespace GFx {

namespace AS3 {

// The calls of native functions from ActionScript: arguments come as Values, are converted to the types of the function's parameters, and the result
// becomes a Value again.

namespace Impl {

template <class T>
struct StripConstRef {
    typedef T Type;
};

template <class T>
struct StripConstRef<const T &> {
    typedef T Type;
};

void CoerceInternal(VM &vm, const TypeInfo &ti, Value &to, const Value &from);

}  // namespace Impl

// What an argument is that the caller did not give.
template <class T>
inline typename Impl::StripConstRef<T>::Type DefaultValue(StringManager &) {
    return 0;
}

template <>
inline bool DefaultValue<bool>(StringManager &) {
    return false;
}

template <>
inline long DefaultValue<long>(StringManager &) {
    return 0;
}

template <>
inline unsigned long DefaultValue<unsigned long>(StringManager &) {
    return 0;
}

template <>
inline double DefaultValue<double>(StringManager &) {
    return NumberUtil::NaN();
}

template <>
inline ASString DefaultValue<ASString>(StringManager &sm) {
    return sm.CreateEmptyString();
}

template <>
inline ASString DefaultValue<const ASString &>(StringManager &sm) {
    return sm.CreateEmptyString();
}

template <>
inline Value DefaultValue<const Value &>(StringManager &) {
    return Value::GetUndefined();
}

namespace Impl {

// Functions with other defaults have specializations.
template <class T, UPInt ID, UPInt Num, class A>
inline typename StripConstRef<A>::Type GetMethodDefArg(StringManager &sm) {
    return DefaultValue<A>(sm);
}

// Between types that always convert, or whose failure nobody asks for.
template <class From, class To>
class Convert {
public:
    typedef To TO;
    typedef From FROM;

    Convert(TO &to, const FROM &from) { to = from; }
};

template <>
class Convert<Value, ASString> {
public:
    typedef ASString TO;
    typedef Value FROM;

    Convert(TO &to, const FROM &from) {
        if (from.IsNull())
            to.SetNull();
        else
            from.Convert2String(to).DoNotCheck();
    }
};

template <>
class Convert<Value, bool> {
public:
    typedef bool TO;
    typedef Value FROM;

    Convert(TO &to, const FROM &from) { to = from.Convert2Boolean(); }
};

template <>
class Convert<Value, int> {
public:
    typedef int TO;
    typedef Value FROM;

    Convert(TO &to, const FROM &from) {
        long v;
        if (from.Convert2Int32(v))
            to = v;
    }
};

template <>
class Convert<Value, long> {
public:
    typedef long TO;
    typedef Value FROM;

    Convert(TO &to, const FROM &from) { from.Convert2Int32(to).DoNotCheck(); }
};

template <>
class Convert<Value, unsigned> {
public:
    typedef unsigned TO;
    typedef Value FROM;

    Convert(TO &to, const FROM &from) {
        unsigned long v;
        if (from.Convert2UInt32(v))
            to = v;
    }
};

template <>
class Convert<Value, unsigned long> {
public:
    typedef unsigned long TO;
    typedef Value FROM;

    Convert(TO &to, const FROM &from) { from.Convert2UInt32(to).DoNotCheck(); }
};

template <>
class Convert<Value, double> {
public:
    typedef double TO;
    typedef Value FROM;

    Convert(TO &to, const FROM &from) { from.Convert2Number(to).DoNotCheck(); }
};

// The target holds nothing that has to be released.
template <class From, class To>
class ConvertUnsafe {
public:
    typedef To TO;
    typedef From FROM;

    ConvertUnsafe(TO &to, const FROM &from) { to = from; }
};

template <class T>
class ConvertUnsafe<SPtr<T>, Value> {
public:
    typedef Value TO;
    typedef SPtr<T> FROM;

    ConvertUnsafe(TO &to, FROM from) { to.AssignUnsafe(from.GetPtr()); }
};

template <>
class ConvertUnsafe<bool, Value> {
public:
    typedef Value TO;
    typedef bool FROM;

    ConvertUnsafe(TO &to, const FROM &from) { to.SetBoolUnsafe(from); }
};

template <>
class ConvertUnsafe<long, Value> {
public:
    typedef Value TO;
    typedef long FROM;

    ConvertUnsafe(TO &to, const FROM &from) { to.SetSInt32Unsafe(from); }
};

template <>
class ConvertUnsafe<unsigned long, Value> {
public:
    typedef Value TO;
    typedef unsigned long FROM;

    ConvertUnsafe(TO &to, const FROM &from) { to.SetUInt32Unsafe(from); }
};

template <>
class ConvertUnsafe<double, Value> {
public:
    typedef Value TO;
    typedef double FROM;

    ConvertUnsafe(TO &to, const FROM &from) { to.SetNumberUnsafe(from); }
};

template <>
class ConvertUnsafe<ASString, Value> {
public:
    typedef Value TO;
    typedef ASString FROM;

    ConvertUnsafe(TO &to, const FROM &from) {
        if (from.IsNull())
            to.SetNullUnsafe();
        else
            to.AssignUnsafe(from);
    }
};

// The conversions of the language, which can throw: then the VM has an exception.
template <class From, class To>
class Coerce {
public:
    typedef To TO;
    typedef From FROM;

    Coerce(VM &, TO &to, const FROM &from) { to = from; }
};

template <>
class Coerce<Value, ASString> {
public:
    typedef ASString TO;
    typedef Value FROM;

    Coerce(VM &, TO &to, const FROM &from) {
        if (from.IsNull())
            to.SetNull();
        else
            from.Convert2String(to).DoNotCheck();
    }
};

template <>
class Coerce<Value, bool> {
public:
    typedef bool TO;
    typedef Value FROM;

    Coerce(VM &, TO &to, const FROM &from) { to = from.Convert2Boolean(); }
};

template <>
class Coerce<Value, long> {
public:
    typedef long TO;
    typedef Value FROM;

    Coerce(VM &, TO &to, const FROM &from) { from.Convert2Int32(to).DoNotCheck(); }
};

template <>
class Coerce<Value, unsigned long> {
public:
    typedef unsigned long TO;
    typedef Value FROM;

    Coerce(VM &, TO &to, const FROM &from) { from.Convert2UInt32(to).DoNotCheck(); }
};

template <>
class Coerce<Value, double> {
public:
    typedef double TO;
    typedef Value FROM;

    Coerce(VM &, TO &to, const FROM &from) { from.Convert2Number(to).DoNotCheck(); }
};

template <>
class Coerce<Value, Instances::fl::Object *> {
public:
    typedef Instances::fl::Object *TO;
    typedef Value FROM;

    Coerce(VM &vm, TO &to, const FROM &from) {
        Value tmp;
        if (vm.GetClassTraitsObject().Coerce(from, tmp))
            to = static_cast<TO>(tmp.GetObjectA());
    }
};

template <class T>
class Coerce<Value, T *> {
public:
    typedef T *TO;
    typedef Value FROM;

    Coerce(VM &vm, TO &to, const FROM &from) {
        Value tmp;
        CoerceInternal(vm, T::GetTypeInfo(), tmp, from);
        to = static_cast<TO>(tmp.GetObjectA());
    }
};

template <class T>
class Coerce<Value, SPtr<T> > {
public:
    typedef SPtr<T> TO;
    typedef Value FROM;

    Coerce(VM &vm, TO &to, const FROM &from) {
        T *ptr = 0;
        Coerce<Value, T *> tmp(vm, ptr, from);
        to = ptr;
    }
};

}  // namespace Impl

template <class To, class From>
inline void Convert(To &to, const From &from) {
    Impl::Convert<From, To> tmp(to, from);
}

template <class To, class From>
inline void ConvertUnsafe(To &to, const From &from) {
    Impl::ConvertUnsafe<From, To> tmp(to, from);
}

template <class To, class From>
inline void Convert(VM &vm, To &to, const From &from) {
    Impl::Coerce<From, To> tmp(vm, to, from);
}

// Sets v from the argument with the number n, if there is one.
template <class T>
inline void ReadArg(VM &vm, unsigned n, T &v, unsigned argc, const Value *argv) {
    if (argc > n)
        Convert(vm, v, argv[n]);
}

template <class A0>
struct DefArgs1 {
    typename Impl::StripConstRef<A0>::Type _0;

    DefArgs1(A0 a0) : _0(a0) { }
    DefArgs1(const DefArgs1<A0> &other) : _0(other._0) { }
    DefArgs1<A0> &operator=(const DefArgs1<A0> &);
};

template <class A0, class A1>
struct DefArgs2 : public DefArgs1<A0> {
    typename Impl::StripConstRef<A1>::Type _1;

    DefArgs2(A0 a0, A1 a1) : DefArgs1<A0>(a0), _1(a1) { }
    DefArgs2(const DefArgs2<A0, A1> &other) : DefArgs1<A0>(other), _1(other._1) { }
    DefArgs2<A0, A1> &operator=(const DefArgs2<A0, A1> &);
};

template <class A0, class A1, class A2>
struct DefArgs3 : public DefArgs2<A0, A1> {
    typename Impl::StripConstRef<A2>::Type _2;

    DefArgs3(A0 a0, A1 a1, A2 a2) : DefArgs2<A0, A1>(a0, a1), _2(a2) { }
    DefArgs3(const DefArgs3<A0, A1, A2> &other) : DefArgs2<A0, A1>(other), _2(other._2) { }
    DefArgs3<A0, A1, A2> &operator=(const DefArgs3<A0, A1, A2> &);
};

template <class A0, class A1, class A2, class A3>
struct DefArgs4 : public DefArgs3<A0, A1, A2> {
    typename Impl::StripConstRef<A3>::Type _3;

    DefArgs4(A0 a0, A1 a1, A2 a2, A3 a3) : DefArgs3<A0, A1, A2>(a0, a1, a2), _3(a3) { }
    DefArgs4(const DefArgs4<A0, A1, A2, A3> &other) : DefArgs3<A0, A1, A2>(other), _3(other._3) { }
    DefArgs4<A0, A1, A2, A3> &operator=(const DefArgs4<A0, A1, A2, A3> &);
};

template <class A0, class A1, class A2, class A3, class A4>
struct DefArgs5 : public DefArgs4<A0, A1, A2, A3> {
    typename Impl::StripConstRef<A4>::Type _4;

    DefArgs5(A0 a0, A1 a1, A2 a2, A3 a3, A4 a4) : DefArgs4<A0, A1, A2, A3>(a0, a1, a2, a3), _4(a4) { }
    DefArgs5(const DefArgs5<A0, A1, A2, A3, A4> &other) : DefArgs4<A0, A1, A2, A3>(other), _4(other._4) { }
    DefArgs5<A0, A1, A2, A3, A4> &operator=(const DefArgs5<A0, A1, A2, A3, A4> &);
};

template <class A0, class A1, class A2, class A3, class A4, class A5>
struct DefArgs6 : public DefArgs5<A0, A1, A2, A3, A4> {
    typename Impl::StripConstRef<A5>::Type _5;

    DefArgs6(A0 a0, A1 a1, A2 a2, A3 a3, A4 a4, A5 a5) : DefArgs5<A0, A1, A2, A3, A4>(a0, a1, a2, a3, a4), _5(a5) { }
    DefArgs6(const DefArgs6<A0, A1, A2, A3, A4, A5> &other) : DefArgs5<A0, A1, A2, A3, A4>(other), _5(other._5) { }
    DefArgs6<A0, A1, A2, A3, A4, A5> &operator=(const DefArgs6<A0, A1, A2, A3, A4, A5> &);
};

// The result of a function: what the function writes to r becomes the Value of the caller, unless there was an exception.
template <class R>
class UnboxArgV0 {
public:
    UnboxArgV0(VM &vm, Value &result) : Vm(vm), Result(result), r(DefaultValue<R>(vm.GetStringManager())) { }

    ~UnboxArgV0() {
        if (!Vm.IsException())
            Impl::ConvertUnsafe<R, Value> tmp(Result, r);
    }

    VM &GetVM() const { return Vm; }
    StringManager &GetStringManager() const { return Vm.GetStringManager(); }

private:
    UnboxArgV0<R> &operator=(const UnboxArgV0<R> &);

    VM &Vm;

public:
    Value &Result;
    R r;
};

template <>
class UnboxArgV0<Value> {
public:
    UnboxArgV0(VM &vm, Value &result) : Vm(vm), r(result) { }
    ~UnboxArgV0() { }

    VM &GetVM() const { return Vm; }
    StringManager &GetStringManager() const { return Vm.GetStringManager(); }

private:
    UnboxArgV0<Value> &operator=(const UnboxArgV0<Value> &);

    VM &Vm;

public:
    Value &r;
};

// A function without a result.
template <>
class UnboxArgV0<const Value> {
public:
    UnboxArgV0(VM &vm, Value &result) : Vm(vm), r(result) { }
    ~UnboxArgV0() { }

    VM &GetVM() const { return Vm; }
    StringManager &GetStringManager() const { return Vm.GetStringManager(); }

private:
    UnboxArgV0<const Value> &operator=(const UnboxArgV0<const Value> &);

    VM &Vm;

public:
    const Value &r;
};

template <class R, class A0>
class UnboxArgV1 : public UnboxArgV0<R> {
public:
    __forceinline UnboxArgV1(VM &vm, Value &result, unsigned argc, const Value *argv)
        : UnboxArgV0<R>(vm, result), a0(DefaultValue<A0>(vm.GetStringManager())) {
        ReadArg(vm, 0, a0, argc, argv);
    }

    __forceinline UnboxArgV1(VM &vm, Value &result, unsigned argc, const Value *argv, const DefArgs1<A0> &da)
        : UnboxArgV0<R>(vm, result), a0(da._0) {
        ReadArg(vm, 0, a0, argc, argv);
    }

private:
    UnboxArgV1<R, A0> &operator=(const UnboxArgV1<R, A0> &);

public:
    typename Impl::StripConstRef<A0>::Type a0;
};

template <class R>
class UnboxArgV1<R, const Value &> : public UnboxArgV0<R> {
public:
    __forceinline UnboxArgV1(VM &vm, Value &result, unsigned argc, const Value *argv)
        : UnboxArgV0<R>(vm, result), a0(argc > 0 ? argv[0] : Value::GetUndefined()) { }

    __forceinline UnboxArgV1(VM &vm, Value &result, unsigned argc, const Value *argv, const DefArgs1<const Value &> &da)
        : UnboxArgV0<R>(vm, result), a0(argc > 0 ? argv[0] : da._0) { }

private:
    UnboxArgV1<R, const Value &> &operator=(const UnboxArgV1<R, const Value &> &);

public:
    const Value &a0;
};

template <class R, class A0, class A1>
class UnboxArgV2 : public UnboxArgV1<R, A0> {
public:
    UnboxArgV2(VM &vm, Value &result, unsigned argc, const Value *argv)
        : UnboxArgV1<R, A0>(vm, result, argc, argv), a1(DefaultValue<A1>(vm.GetStringManager())) {
        if (!vm.IsException())
            ReadArg(vm, 1, a1, argc, argv);
    }

    UnboxArgV2(VM &vm, Value &result, unsigned argc, const Value *argv, const DefArgs2<A0, A1> &da)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, da), a1(da._1) {
        if (!vm.IsException())
            ReadArg(vm, 1, a1, argc, argv);
    }

private:
    UnboxArgV2<R, A0, A1> &operator=(const UnboxArgV2<R, A0, A1> &);

public:
    typename Impl::StripConstRef<A1>::Type a1;
};

template <class R, class A0>
class UnboxArgV2<R, A0, const Value &> : public UnboxArgV1<R, A0> {
public:
    UnboxArgV2(VM &vm, Value &result, unsigned argc, const Value *argv)
        : UnboxArgV1<R, A0>(vm, result, argc, argv), a1(argc > 1 ? argv[1] : Value::GetUndefined()) { }

    UnboxArgV2(VM &vm, Value &result, unsigned argc, const Value *argv, const DefArgs2<A0, const Value &> &da)
        : UnboxArgV1<R, A0>(vm, result, argc, argv, da), a1(argc > 1 ? argv[1] : da._1) { }

private:
    UnboxArgV2<R, A0, const Value &> &operator=(const UnboxArgV2<R, A0, const Value &> &);

public:
    const Value &a1;
};

template <class R, class A0, class A1, class A2>
class UnboxArgV3 : public UnboxArgV2<R, A0, A1> {
public:
    UnboxArgV3(VM &vm, Value &result, unsigned argc, const Value *argv)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv), a2(DefaultValue<A2>(vm.GetStringManager())) {
        if (!vm.IsException())
            ReadArg(vm, 2, a2, argc, argv);
    }

    UnboxArgV3(VM &vm, Value &result, unsigned argc, const Value *argv, const DefArgs3<A0, A1, A2> &da)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, da), a2(da._2) {
        if (!vm.IsException())
            ReadArg(vm, 2, a2, argc, argv);
    }

private:
    UnboxArgV3<R, A0, A1, A2> &operator=(const UnboxArgV3<R, A0, A1, A2> &);

public:
    typename Impl::StripConstRef<A2>::Type a2;
};

template <class R, class A0, class A1>
class UnboxArgV3<R, A0, A1, const Value &> : public UnboxArgV2<R, A0, A1> {
public:
    UnboxArgV3(VM &vm, Value &result, unsigned argc, const Value *argv)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv), a2(argc > 2 ? argv[2] : Value::GetUndefined()) { }

    UnboxArgV3(VM &vm, Value &result, unsigned argc, const Value *argv, const DefArgs3<A0, A1, const Value &> &da)
        : UnboxArgV2<R, A0, A1>(vm, result, argc, argv, da), a2(argc > 2 ? argv[2] : da._2) { }

private:
    UnboxArgV3<R, A0, A1, const Value &> &operator=(const UnboxArgV3<R, A0, A1, const Value &> &);

public:
    const Value &a2;
};

template <class R, class A0, class A1, class A2, class A3>
class UnboxArgV4 : public UnboxArgV3<R, A0, A1, A2> {
public:
    UnboxArgV4(VM &vm, Value &result, unsigned argc, const Value *argv)
        : UnboxArgV3<R, A0, A1, A2>(vm, result, argc, argv), a3(DefaultValue<A3>(vm.GetStringManager())) {
        if (!vm.IsException())
            ReadArg(vm, 3, a3, argc, argv);
    }

    UnboxArgV4(VM &vm, Value &result, unsigned argc, const Value *argv, const DefArgs4<A0, A1, A2, A3> &da)
        : UnboxArgV3<R, A0, A1, A2>(vm, result, argc, argv, da), a3(da._3) {
        if (!vm.IsException())
            ReadArg(vm, 3, a3, argc, argv);
    }

private:
    UnboxArgV4<R, A0, A1, A2, A3> &operator=(const UnboxArgV4<R, A0, A1, A2, A3> &);

public:
    typename Impl::StripConstRef<A3>::Type a3;
};

template <class R, class A0, class A1, class A2, class A3, class A4>
class UnboxArgV5 : public UnboxArgV4<R, A0, A1, A2, A3> {
public:
    UnboxArgV5(VM &vm, Value &result, unsigned argc, const Value *argv)
        : UnboxArgV4<R, A0, A1, A2, A3>(vm, result, argc, argv), a4(DefaultValue<A4>(vm.GetStringManager())) {
        if (!vm.IsException())
            ReadArg(vm, 4, a4, argc, argv);
    }

    UnboxArgV5(VM &vm, Value &result, unsigned argc, const Value *argv, const DefArgs5<A0, A1, A2, A3, A4> &da)
        : UnboxArgV4<R, A0, A1, A2, A3>(vm, result, argc, argv, da), a4(da._4) {
        if (!vm.IsException())
            ReadArg(vm, 4, a4, argc, argv);
    }

private:
    UnboxArgV5<R, A0, A1, A2, A3, A4> &operator=(const UnboxArgV5<R, A0, A1, A2, A3, A4> &);

public:
    typename Impl::StripConstRef<A4>::Type a4;
};

template <class R, class A0, class A1, class A2, class A3, class A4, class A5>
class UnboxArgV6 : public UnboxArgV5<R, A0, A1, A2, A3, A4> {
public:
    UnboxArgV6(VM &vm, Value &result, unsigned argc, const Value *argv)
        : UnboxArgV5<R, A0, A1, A2, A3, A4>(vm, result, argc, argv), a5(DefaultValue<A5>(vm.GetStringManager())) {
        if (!vm.IsException())
            ReadArg(vm, 5, a5, argc, argv);
    }

    UnboxArgV6(VM &vm, Value &result, unsigned argc, const Value *argv, const DefArgs6<A0, A1, A2, A3, A4, A5> &da)
        : UnboxArgV5<R, A0, A1, A2, A3, A4>(vm, result, argc, argv, da), a5(da._5) {
        if (!vm.IsException())
            ReadArg(vm, 5, a5, argc, argv);
    }

private:
    UnboxArgV6<R, A0, A1, A2, A3, A4, A5> &operator=(const UnboxArgV6<R, A0, A1, A2, A3, A4, A5> &);

public:
    typename Impl::StripConstRef<A5>::Type a5;
};

// The function of a ThunkInfo for a method of a native class. ID tells methods with the same type apart.
#pragma pointers_to_members(full_generality, multiple_inheritance)

template <class T, UPInt ID, class R>
struct ThunkFunc0 {
    typedef void (T::*TMethod)(R &);
    static const TMethod Method;

    static void Func(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
        T *self = static_cast<T *>(_this.GetObjectA());
        UnboxArgV0<R> args(vm, result);
        (self->*Method)(args.r);
    }
};

template <class T, UPInt ID, class R, class A0>
struct ThunkFunc1 {
    typedef void (T::*TMethod)(R &, A0);
    static const TMethod Method;

    static void Func(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
        T *self = static_cast<T *>(_this.GetObjectA());
        const DefArgs1<A0> da(Impl::GetMethodDefArg<T, ID, 0, A0>(vm.GetStringManager()));
        UnboxArgV1<R, A0> args(vm, result, argc, argv, da);
        if (!vm.IsException())
            (self->*Method)(args.r, args.a0);
    }
};

template <class T, UPInt ID, class R, class A0, class A1>
struct ThunkFunc2 {
    typedef void (T::*TMethod)(R &, A0, A1);
    static const TMethod Method;

    static void Func(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
        T *self = static_cast<T *>(_this.GetObjectA());
        const DefArgs2<A0, A1> da(Impl::GetMethodDefArg<T, ID, 0, A0>(vm.GetStringManager()),
                                  Impl::GetMethodDefArg<T, ID, 1, A1>(vm.GetStringManager()));
        UnboxArgV2<R, A0, A1> args(vm, result, argc, argv, da);
        if (!vm.IsException())
            (self->*Method)(args.r, args.a0, args.a1);
    }
};

// The method takes the arguments as they are.
template <class T, UPInt ID, class R>
struct ThunkFunc2<T, ID, R, unsigned, const Value *> {
    typedef void (T::*TMethod)(R &, unsigned, const Value *);
    static const TMethod Method;

    static void Func(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
        T *self = static_cast<T *>(_this.GetObjectA());
        UnboxArgV0<R> args(vm, result);
        (self->*Method)(args.r, argc, argv);
    }
};

template <class T, UPInt ID, class R, class A0, class A1, class A2>
struct ThunkFunc3 {
    typedef void (T::*TMethod)(R &, A0, A1, A2);
    static const TMethod Method;

    static void Func(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
        T *self = static_cast<T *>(_this.GetObjectA());
        const DefArgs3<A0, A1, A2> da(Impl::GetMethodDefArg<T, ID, 0, A0>(vm.GetStringManager()),
                                      Impl::GetMethodDefArg<T, ID, 1, A1>(vm.GetStringManager()),
                                      Impl::GetMethodDefArg<T, ID, 2, A2>(vm.GetStringManager()));
        UnboxArgV3<R, A0, A1, A2> args(vm, result, argc, argv, da);
        if (!vm.IsException())
            (self->*Method)(args.r, args.a0, args.a1, args.a2);
    }
};

template <class T, UPInt ID, class R, class A0, class A1, class A2, class A3>
struct ThunkFunc4 {
    typedef void (T::*TMethod)(R &, A0, A1, A2, A3);
    static const TMethod Method;

    static void Func(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
        T *self = static_cast<T *>(_this.GetObjectA());
        const DefArgs4<A0, A1, A2, A3> da(Impl::GetMethodDefArg<T, ID, 0, A0>(vm.GetStringManager()),
                                          Impl::GetMethodDefArg<T, ID, 1, A1>(vm.GetStringManager()),
                                          Impl::GetMethodDefArg<T, ID, 2, A2>(vm.GetStringManager()),
                                          Impl::GetMethodDefArg<T, ID, 3, A3>(vm.GetStringManager()));
        UnboxArgV4<R, A0, A1, A2, A3> args(vm, result, argc, argv, da);
        if (!vm.IsException())
            (self->*Method)(args.r, args.a0, args.a1, args.a2, args.a3);
    }
};

template <class T, UPInt ID, class R, class A0, class A1, class A2, class A3, class A4>
struct ThunkFunc5 {
    typedef void (T::*TMethod)(R &, A0, A1, A2, A3, A4);
    static const TMethod Method;

    static void Func(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
        T *self = static_cast<T *>(_this.GetObjectA());
        const DefArgs5<A0, A1, A2, A3, A4> da(Impl::GetMethodDefArg<T, ID, 0, A0>(vm.GetStringManager()),
                                              Impl::GetMethodDefArg<T, ID, 1, A1>(vm.GetStringManager()),
                                              Impl::GetMethodDefArg<T, ID, 2, A2>(vm.GetStringManager()),
                                              Impl::GetMethodDefArg<T, ID, 3, A3>(vm.GetStringManager()),
                                              Impl::GetMethodDefArg<T, ID, 4, A4>(vm.GetStringManager()));
        UnboxArgV5<R, A0, A1, A2, A3, A4> args(vm, result, argc, argv, da);
        if (!vm.IsException())
            (self->*Method)(args.r, args.a0, args.a1, args.a2, args.a3, args.a4);
    }
};

template <class T, UPInt ID, class R, class A0, class A1, class A2, class A3, class A4, class A5>
struct ThunkFunc6 {
    typedef void (T::*TMethod)(R &, A0, A1, A2, A3, A4, A5);
    static const TMethod Method;

    static void Func(const ThunkInfo &, VM &vm, const Value &_this, Value &result, unsigned argc, const Value *argv) {
        T *self = static_cast<T *>(_this.GetObjectA());
        const DefArgs6<A0, A1, A2, A3, A4, A5> da(Impl::GetMethodDefArg<T, ID, 0, A0>(vm.GetStringManager()),
                                                  Impl::GetMethodDefArg<T, ID, 1, A1>(vm.GetStringManager()),
                                                  Impl::GetMethodDefArg<T, ID, 2, A2>(vm.GetStringManager()),
                                                  Impl::GetMethodDefArg<T, ID, 3, A3>(vm.GetStringManager()),
                                                  Impl::GetMethodDefArg<T, ID, 4, A4>(vm.GetStringManager()),
                                                  Impl::GetMethodDefArg<T, ID, 5, A5>(vm.GetStringManager()));
        UnboxArgV6<R, A0, A1, A2, A3, A4, A5> args(vm, result, argc, argv, da);
        if (!vm.IsException())
            (self->*Method)(args.r, args.a0, args.a1, args.a2, args.a3, args.a4, args.a5);
    }
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
