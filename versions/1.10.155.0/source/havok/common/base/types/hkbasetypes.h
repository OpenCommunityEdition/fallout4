#pragma once

class hkClass;
struct hkInternalClassMember;

// The offset of a member, also of a class with base classes and virtual functions.
#define HK_OFFSET_OF(CLASS, MEMBER) static_cast<int>(reinterpret_cast<unsigned __int64>(&reinterpret_cast<CLASS *>(16)->MEMBER) - 16)

inline __int64 hkGetByteOffset(const void *base, const void *pntr) {
    return static_cast<const char *>(pntr) - static_cast<const char *>(base);
}

inline int hkGetByteOffsetInt(const void *base, const void *pntr) {
    return static_cast<int>(static_cast<const char *>(pntr) - static_cast<const char *>(base));
}

// The other one of two pointers.
template <class T>
inline T hkSelectOther(T a, T pntrA, T pntrB) {
    return reinterpret_cast<T>(reinterpret_cast<unsigned __int64>(a) ^ reinterpret_cast<unsigned __int64>(pntrA) ^ reinterpret_cast<unsigned __int64>(pntrB));
}

// a if select is 0, b if it is 1, without a branch.
template <class T>
inline T *hkSelect(int select, T *a, T *b) {
    unsigned __int64 ua = reinterpret_cast<unsigned __int64>(a);
    unsigned __int64 ub = reinterpret_cast<unsigned __int64>(b);
    unsigned __int64 mask = static_cast<unsigned __int64>(static_cast<__int64>(-select));
    return reinterpret_cast<T *>(ua ^ ((ua ^ ub) & mask));
}

template <class T>
inline T *hkAddByteOffset(T *base, __int64 offset) {
    return reinterpret_cast<T *>(reinterpret_cast<char *>(base) + offset);
}

template <class T>
inline T hkAddByteOffsetCpuPtr(T base, __int64 offset) {
    return reinterpret_cast<T>(reinterpret_cast<char *>(base) + offset);
}

template <class T>
inline const T *hkAddByteOffsetConst(const T *base, __int64 offset) {
    return reinterpret_cast<const T *>(reinterpret_cast<const char *>(base) + offset);
}

template <class T, class U>
inline T hkClearBits(T x, U bits) {
    return (T)((unsigned __int64)x & ~static_cast<unsigned __int64>(static_cast<unsigned int>(bits)));
}

inline unsigned int hkNextPowerOf2(unsigned int x) {
    --x;
    x |= x >> 16;
    x |= x >> 8;
    x |= x >> 4;
    x |= x >> 2;
    x |= x >> 1;
    return x + 1;
}

// The lowest numBits bits set, also for 32 of them.
inline unsigned int hkBitmask(int numBits) {
    return (1 << (numBits & 31)) - ((numBits >> 5) & 1) - 1;
}

namespace hkTrait {

template <int SIZE>
struct UnsignedFor {
};

template <>
struct UnsignedFor<1> {
    typedef unsigned char Type;
};

template <>
struct UnsignedFor<2> {
    typedef unsigned short Type;
};

template <>
struct UnsignedFor<4> {
    typedef unsigned int Type;
};

template <>
struct UnsignedFor<8> {
    typedef unsigned __int64 Type;
};

}  // namespace hkTrait

class hkFinishLoadedObjectFlag {
public:
    hkFinishLoadedObjectFlag() : m_finishing(0) {}
    int m_finishing;
};

struct hkVariant {
    void *m_object;
    const hkClass *m_class;
};

// The upper half of a float.
class hkHalf {
public:
    typedef short Storage;
    hkHalf &operator=(const hkHalf &other) {
        m_value = other.m_value;
        return *this;
    }

#ifndef HK_DISABLE_MATH_CONSTRUCTORS
    hkHalf() {}
    explicit hkHalf(const float &f) { set<false>(f); }
    explicit hkHalf(const double &d) { set<false>(static_cast<float>(d)); }

    hkHalf &operator=(const float &f) {
        set<false>(f);
        return *this;
    }

    hkHalf &operator=(const double &d) {
        set<false>(static_cast<float>(d));
        return *this;
    }
#endif

    void store(float *f) const { *reinterpret_cast<int *>(f) = m_value << 16; }
    void store(double *f) const { *f = getDouble(); }
    bool operator==(const hkHalf &other) const { return m_value == other.m_value; }
    bool isZero() const { return 0 == (m_value & 0x7fff); }
    bool isOne() const { return 0x3f80 == m_value; }
    bool isMax() const { return m_value == 0x7f7f; }
    void setZero() { m_value = 0; }
    void setOne() { m_value = 0x3f80; }
    void setMax() { m_value = 0x7f7f; }
    void setNegativeOne() { m_value = static_cast<short>(0xbf80); }
    operator float() const { return getFloat32(); }

    float getFloat32() const {
        union {
            int i;
            float f;
        } u;
        u.i = m_value << 16;
        return u.f;
    }

    double getDouble() const { return getFloat32(); }
    float getReal() const { return getFloat32(); }
    short getStorage() const { return m_value; }
    void setStorage(short s) { m_value = s; }

    template <bool ROUND>
    void set(const float &f) {
        union {
            int i;
            float f;
        } u;
        u.f = ROUND ? f * (1.0f + 1.0f / 256.0f) : f;
        m_value = static_cast<short>(u.i >> 16);
    }

    template <bool ROUND>
    void setReal(const float &r) {
        set<ROUND>(r);
    }

private:
    short m_value;
};

class hkFloat16 {
public:
    static const hkClass &staticClass();
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
    hkFloat16() {}
    explicit hkFloat16(const float &f);
#endif
    hkFloat16 &operator=(const hkFloat16 &other) {
        m_value = other.m_value;
        return *this;
    }

    void setZero() { m_value = 0; }
    void setOne() { m_value = 0x3c00; }
    float getFloat32() const;
    float getReal() const;
    unsigned short getBits() const { return m_value; }
    void setBits(unsigned short bits) { m_value = bits; }
    static const hkInternalClassMember Members[];

private:
    unsigned short m_value;
};

enum hkBool32FalseType {
    hkFalse32,
};

class hkBool {
public:
    typedef char CompileTimeTrueType;
    typedef int CompileTimeFalseType;
    hkBool() {}
    hkBool(bool b) : m_bool(b) {}
    operator bool() const { return m_bool != 0; }

    hkBool &operator=(bool e) {
        m_bool = e;
        return *this;
    }

    hkBool operator==(bool e) const { return (m_bool != 0) == e; }
    hkBool operator!=(bool e) const { return (m_bool != 0) != e; }

private:
    char m_bool;
};

// An enum kept in a smaller type.
template <class ENUM, class STORAGE>
class hkEnum {
public:
    hkEnum() {}
    hkEnum(ENUM e) : m_storage(static_cast<STORAGE>(e)) {}
    operator ENUM() const { return static_cast<ENUM>(m_storage); }
    void operator=(ENUM e) { m_storage = static_cast<STORAGE>(e); }
    hkBool operator==(ENUM e) const { return m_storage == static_cast<STORAGE>(e); }
    hkBool operator!=(ENUM e) const { return m_storage != static_cast<STORAGE>(e); }
    STORAGE val() const { return m_storage; }

private:
    STORAGE m_storage;
};

template <class BITS, class STORAGE>
class hkFlags {
public:
    typedef STORAGE StorageType;
    hkFlags() {}
    hkFlags(STORAGE s) : m_storage(s) {}
    void clear() { m_storage = 0; }
    void clear(STORAGE s) { m_storage &= ~s; }
    void setAll(STORAGE s) { m_storage = s; }
    void orWith(STORAGE s) { m_storage |= s; }
    void xorWith(STORAGE s) { m_storage ^= s; }
    void andWith(STORAGE s) { m_storage &= s; }
    void setWithMask(STORAGE s, STORAGE mask) { m_storage = (m_storage & ~mask) | (s & mask); }
    STORAGE get() const { return m_storage; }
    STORAGE get(STORAGE mask) const { return m_storage & mask; }
    unsigned int anyIsSet(STORAGE mask) const { return m_storage & mask; }
    unsigned int noneIsSet(STORAGE mask) const { return (m_storage & mask) == 0; }
    bool allAreSet(STORAGE mask) const { return (m_storage & mask) == mask; }
    bool operator==(const hkFlags<BITS, STORAGE> &f) const { return f.m_storage == m_storage; }
    unsigned int operator!=(const hkFlags<BITS, STORAGE> &f) const { return m_storage != f.m_storage; }

private:
    STORAGE m_storage;
};

// Filled up to 16 bytes on the SPU, a plain value everywhere else.
template <class T>
class hkPadSpu {
public:
    hkPadSpu() {}
    hkPadSpu(T e) : m_storage(e) {}
    void operator=(T e) { m_storage = e; }
    T val() const { return m_storage; }
    T &ref() const { return const_cast<T &>(m_storage); }
    T operator->() const { return m_storage; }
    operator T() const { return m_storage; }
    void operator+=(T e) { m_storage += e; }
    void operator|=(T e) { m_storage |= e; }
    void operator&=(T e) { m_storage &= e; }
    void operator-=(T e) { m_storage -= e; }

    T operator++(int) {
        T e = m_storage;
        m_storage = e + 1;
        return e;
    }

    hkPadSpu<T> &operator++() {
        m_storage++;
        return *this;
    }

    T operator--(int) {
        T e = m_storage;
        m_storage = e - 1;
        return e;
    }

    hkPadSpu<T> &operator--() {
        m_storage--;
        return *this;
    }

private:
    T m_storage;
};

enum hkResultEnum {
    HK_SUCCESS,
    HK_FAILURE,
};

struct hkResult {
    hkResult() {}
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResult &operator=(hkResultEnum e) {
        m_enum = e;
        return *this;
    }

    bool operator==(hkResultEnum e) const { return m_enum == e; }
    bool operator!=(hkResultEnum e) const { return m_enum != e; }
    unsigned int isSuccess() const { return m_enum == HK_SUCCESS; }
    hkResultEnum m_enum;
};

inline bool operator==(hkResultEnum e, hkResult r) {
    return r.m_enum == e;
}

inline bool operator!=(hkResultEnum e, hkResult r) {
    return r.m_enum != e;
}

namespace hkCompileError {

template <int X>
struct VAR_UNROLL_X_OUT_OF_RANGE {
};

}  // namespace hkCompileError

#define HK_COMPILE_TIME_ASSERT(CONDITION) static_assert(CONDITION, #CONDITION)

namespace hkStructPackingCheck {

struct PackTester {
    unsigned int m_a;
    unsigned __int64 m_b;
};

template <int SIZE>
struct STRUCT_PACKING_IS_NOT_DEFAULT {
};

}  // namespace hkStructPackingCheck

struct hkCountOfBadArgCheck {
    static int isArrayType(const void *, const void *);
};

#define HK_COUNT_OF(ARRAY) static_cast<int>(sizeof(ARRAY) / sizeof((ARRAY)[0]))
