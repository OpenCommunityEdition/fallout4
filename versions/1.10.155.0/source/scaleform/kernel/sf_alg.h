#pragma once

namespace Scaleform {

namespace Alg {

template <class T>
struct OperatorLess {
    static bool Compare(const T &, const T &);
};

template <class T>
class ArrayAdaptor {
public:
    typedef T ValueType;
    // TODO ArrayAdaptor: DEPENDENT ArrayAdaptor(T *, DEPENDENT)
    // TODO ArrayAdaptor: DEPENDENT ArrayAdaptor()
    // TODO GetSize: DEPENDENT GetSize()
    // TODO operator[]: T & operator[](DEPENDENT)
    // TODO operator[]: const T & operator[](DEPENDENT)
    // TODO Size: its type differs between instantiations, such as unsigned __int64
private:
    T * Data;
};

class MemUtil {
public:
    static void * Copy(void *, const void *, unsigned __int64);
    static void * Copy16(void *, const void *, unsigned __int64);
    static void * Copy32(void *, const void *, unsigned __int64);
    static void * Copy64(void *, const void *, unsigned __int64);
    static void * Move(void *, const void *, unsigned __int64);
    static void * Move16(void *, const void *, unsigned __int64);
    static void * Move32(void *, const void *, unsigned __int64);
    static void * Move64(void *, const void *, unsigned __int64);
    static int Cmp(const void *, const void *, unsigned __int64);
    static int Cmp16(const void *, const void *, unsigned __int64);
    static int Cmp32(const void *, const void *, unsigned __int64);
    static int Cmp64(const void *, const void *, unsigned __int64);
    static void Set(void *, int, unsigned __int64);
};

}  // namespace Alg

}  // namespace Scaleform
