#pragma once
#include "havok/common/base/types/hktrait.h"

namespace hkTrait {

namespace Detail {

struct PodAny {
    template <class T>
    PodAny(const T &);
};

long operator==(const PodAny &, const TraitBool<true> &);

// The size of the result tells a class with HK_DECLARE_POD_TYPE from the others.
template <class T>
struct IsPodClass {
    static const T &get();
    enum {
        val = sizeof(get() == *static_cast<const TraitBool<true> *>(0)) == sizeof(char),
    };
};

}  // namespace Detail

template <class T>
struct IsPodType : public TraitBool<Detail::IsPodClass<T>::val> {
};

template <class T>
struct IsPodType<T *> : public TraitBool<true> {
};

template <class T, int N>
struct IsPodType<T[N]> : public IsPodType<T> {
};

template <> struct IsPodType<hkBool> : public TraitBool<true> {};
template <> struct IsPodType<bool> : public TraitBool<true> {};
template <> struct IsPodType<char> : public TraitBool<true> {};
template <> struct IsPodType<signed char> : public TraitBool<true> {};
template <> struct IsPodType<unsigned char> : public TraitBool<true> {};
template <> struct IsPodType<short> : public TraitBool<true> {};
template <> struct IsPodType<unsigned short> : public TraitBool<true> {};
template <> struct IsPodType<int> : public TraitBool<true> {};
template <> struct IsPodType<unsigned int> : public TraitBool<true> {};
template <> struct IsPodType<long> : public TraitBool<true> {};
template <> struct IsPodType<unsigned long> : public TraitBool<true> {};
template <> struct IsPodType<__int64> : public TraitBool<true> {};
template <> struct IsPodType<unsigned __int64> : public TraitBool<true> {};
template <> struct IsPodType<float> : public TraitBool<true> {};
template <> struct IsPodType<double> : public TraitBool<true> {};

}  // namespace hkTrait
