#pragma once

namespace Scaleform { namespace GFx { namespace AS3 { class VSBase; class Value; template <int T, class U, class V> struct SH2; template <int T, class U, class V> struct TSH2; template <int T, class U> struct SH1; template <int T, class U> struct TSH1; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

template <int T, class U>
struct SH1 {
    typedef Scaleform::GFx::AS3::SH1<T, Scaleform::GFx::AS3::Value> SelfType;
    // TODO SH1: its parameters differ between instantiations
    bool IsOK() const;
    bool IsException() const;
private:
    Scaleform::GFx::AS3::SH1<T, Scaleform::GFx::AS3::Value> & operator=(const Scaleform::GFx::AS3::SH1<T, Scaleform::GFx::AS3::Value> &);
    // TODO _1: its type differs between instantiations, such as Scaleform::GFx::AS3::Value
};

template <int T, class U>
struct TSH1 {
    typedef Scaleform::GFx::AS3::TSH1<1, U> SelfType;
    // TODO TSH1: its parameters differ between instantiations
private:
    Scaleform::GFx::AS3::TSH1<1, U> & operator=(const Scaleform::GFx::AS3::TSH1<1, U> &);
public:
    U _1;
};

template <int T, class U, class V>
struct SH2 {
    typedef Scaleform::GFx::AS3::SH2<1, U, V> SelfType;
    SH2(Scaleform::GFx::AS3::VSBase &);
    bool IsOK() const;
    bool IsException() const;
private:
    Scaleform::GFx::AS3::SH2<1, U, V> & operator=(const Scaleform::GFx::AS3::SH2<1, U, V> &);
    bool Success;
public:
    V _2;
    U & _1;
};

template <int T, class U, class V>
struct TSH2 {
    typedef Scaleform::GFx::AS3::TSH2<T, U, U> SelfType;
    // TODO TSH2: its parameters differ between instantiations
private:
    Scaleform::GFx::AS3::TSH2<T, U, U> & operator=(const Scaleform::GFx::AS3::TSH2<T, U, U> &);
    // TODO _1: its type differs between instantiations, such as double
public:
    U _2;
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
