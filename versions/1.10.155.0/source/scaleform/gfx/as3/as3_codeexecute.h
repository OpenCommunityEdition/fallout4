#pragma once
#include "scaleform/gfx/as3/as3_value.h"
#include "scaleform/gfx/as3/as3_valuestack.h"

namespace Scaleform {

namespace GFx {

namespace AS3 {

// Converts v in place. When that fails, or something has failed before, the result is a variable that nobody reads.
template <class T>
T &ToType(Value &v, bool &success);

template <>
inline Value &ToType<Value>(Value &v, bool &) {
    return v;
}

template <>
inline bool &ToType<bool>(Value &v, bool &success) {
    if (success) {
        v.ToBooleanValue();
        return v.AsBool();
    } else {
        static bool tmp = false;
        return tmp;
    }
}

template <>
inline long &ToType<long>(Value &v, bool &success) {
    static long tmp = 0;
    success = success && v.ToInt32Value();
    return success ? v.AsInt() : tmp;
}

template <>
inline unsigned long &ToType<unsigned long>(Value &v, bool &success) {
    static unsigned long tmp = 0;
    success = success && v.ToUInt32Value();
    return success ? v.AsUInt() : tmp;
}

template <>
inline double &ToType<double>(Value &v, bool &success) {
    static double tmp = 0;
    success = success && v.ToNumberValue();
    return success ? v.AsNumber() : tmp;
}

// The operands of an instruction on the stack: _1 is below _2. T is the number of values that it takes off; the result goes into the
// one that stays, which is a reference then. The structs with a T know the types already and convert nothing.
template <int T, class U>
struct SH1 {
    typedef SH1<T, U> SelfType;

    SH1(VSBase &stack) : Success(true), _1(ToType<U>(stack.Top0(), Success)) { stack.Release0(); }

    bool IsOK() const { return Success; }
    bool IsException() const { return !Success; }

private:
    SH1<T, U> &operator=(const SH1<T, U> &);

    bool Success;

public:
    U _1;
};

template <>
struct SH1<0, Value> {
    typedef SH1<0, Value> SelfType;

    SH1(VSBase &stack) : _1(stack.Top0()) { }

    bool IsOK() const { return true; }
    bool IsException() const { return false; }

private:
    SH1<0, Value> &operator=(const SH1<0, Value> &);

public:
    Value &_1;
};

template <int T, class U>
struct TSH1 {
    typedef TSH1<T, U> SelfType;

    TSH1(VSBase &stack) : _1(static_cast<const U &>(stack.Top0())) { stack.Release0(); }

private:
    TSH1<T, U> &operator=(const TSH1<T, U> &);

public:
    U _1;
};

template <int T, class U, class V>
struct SH2;

template <class U, class V>
struct SH2<1, U, V> {
    typedef SH2<1, U, V> SelfType;

    SH2(VSBase &stack) : Success(true), _2(ToType<V>(stack.Top0(), Success)), _1(ToType<U>(stack.Top1(), Success)) { stack.PopBack(1); }

    bool IsOK() const { return Success; }
    bool IsException() const { return !Success; }

private:
    SH2<1, U, V> &operator=(const SH2<1, U, V> &);

    bool Success;

public:
    V _2;
    U &_1;
};

template <>
struct SH2<1, Value, Value> {
    typedef SH2<1, Value, Value> SelfType;

    SH2(VSBase &stack) : _2(stack.Top0(), Value::NotRefCounted), _1((stack.Release0(), stack.Top0())) { }

    bool IsOK() const { return true; }
    bool IsException() const { return false; }

private:
    SH2<1, Value, Value> &operator=(const SH2<1, Value, Value> &);

public:
    Value _2;
    Value &_1;
};

template <>
struct SH2<2, Value, Value> {
    typedef SH2<2, Value, Value> SelfType;

    SH2(VSBase &vs) : Success(true), _2(vs.Top0()), _1(vs.Top1()), stack(vs) { }
    ~SH2() { stack.PopBack(2); }

    bool IsOK() const { return Success; }
    bool IsException() const { return !Success; }

private:
    SH2<2, Value, Value> &operator=(const SH2<2, Value, Value> &);

    bool Success;

public:
    Value &_2;
    Value &_1;

private:
    VSBase &stack;
};

template <int T, class U, class V>
struct TSH2;

template <class U, class V>
struct TSH2<1, U, V> {
    typedef TSH2<1, U, V> SelfType;

    TSH2(VSBase &stack) : _2(static_cast<const V &>(stack.Top0())), _1(static_cast<U &>(stack.Top1())) { stack.Release0(); }

private:
    TSH2<1, U, V> &operator=(const TSH2<1, U, V> &);

public:
    V _2;
    U &_1;
};

template <class U, class V>
struct TSH2<2, U, V> {
    typedef TSH2<2, U, V> SelfType;

    TSH2(VSBase &stack) {
        const Value &v2 = stack.Top0();
        stack.Release0();
        _2 = v2;
        const Value &v1 = stack.Top0();
        stack.Release0();
        _1 = v1;
    }

private:
    TSH2<2, U, V> &operator=(const TSH2<2, U, V> &);

public:
    V _2;
    U _1;
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
