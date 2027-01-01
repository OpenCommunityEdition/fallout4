#pragma once
#include <string.h>
#include "scaleform/kernel/sf_types.h"

namespace Scaleform {
namespace Alg {

template <typename T>
inline void Swap(T &a, T &b) {
    T temp(a);
    a = b;
    b = temp;
}

template <typename A, typename B>
inline void Swap(Pair<A, B> &a, Pair<A, B> &b) {
    Swap(a.First, b.First);
    Swap(a.Second, b.Second);
}

template <typename T>
inline const T Min(T a, T b) {
    return (a < b) ? a : b;
}

template <typename T>
inline const T Max(T a, T b) {
    return (b < a) ? a : b;
}

template <typename T>
inline const T Clamp(T v, T minVal, T maxVal) {
    return Max<T>(minVal, Min<T>(v, maxVal));
}

template <typename T>
inline T Lerp(T a, T b, T alpha) {
    return a + (b - a) * alpha;
}

template <typename T, typename F>
inline T Lerp(T a, T b, F alpha) {
    return (T)(a + (b - a) * alpha);
}

template <typename T>
inline int IRound(T v) {
    return (int)((v > 0.0) ? (v + 0.5) : (v - 0.5));
}

template <typename T>
inline unsigned URound(T v) {
    return (unsigned)(v + 0.5);
}

template <typename T>
inline bool ToleranceEqual(T v1, T v2, T tolerance) {
    return v1 + tolerance >= v2 && v1 - tolerance <= v2;
}

// For sizes, where -1 stands for the maximum.
template <typename T>
inline const T PMin(T a, T b) {
    return (a < b) ? a : b;
}

template <typename T>
inline const T PMax(T a, T b) {
    return (b < a) ? a : b;
}

inline bool IsMax(UPInt v) { return v == ~(UPInt)0; }
inline bool IsMax(unsigned v) { return v == ~0U; }

template <typename T>
inline const T Abs(T v) {
    return (v < 0) ? -v : v;
}

template <int A, typename T>
inline const T Align(T v) {
    return (v + (A - 1)) & ~(A - 1);
}

template <typename T>
inline const T UpperPowerOfTwo(T v) {
    v -= 1;
    v |= (v >> 1);
    v |= (v >> 2);
    v |= (v >> 4);
    v |= (v >> 8);
    v |= (v >> 16);
    return v + 1;
}

template <class T>
struct OperatorLess {
    static bool Compare(const T &a, const T &b) { return a < b; }
};

// Sorts arr[start] to arr[end - 1]. Short parts are sorted by insertion, and the longer part of a division waits on a stack.
template <class Array, class Less>
void QuickSortSliced(Array &arr, UPInt start, UPInt end, Less less) {
    enum { Threshold = 9 };

    if (end - start < 2)
        return;

    SPInt stack[80];
    SPInt *top = stack;
    SPInt base = (SPInt)start;
    SPInt limit = (SPInt)end;

    for (;;) {
        SPInt len = limit - base;
        SPInt i, j, pivot;

        if (len > Threshold) {
            // The median of three elements becomes the pivot, at the base.
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                Swap(arr[j], arr[base]);

            for (;;) {
                do {
                    i++;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                } while (less(arr[base], arr[j]));

                if (i > j)
                    break;
                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;
            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base)
                        break;
                }
            }

            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
}

// The same for comparisons that may contradict themselves, such as those of a script. Returns false in place of leaving the array.
template <class Array, class Less>
bool QuickSortSlicedSafe(Array &arr, UPInt start, UPInt end, Less less) {
    enum { Threshold = 9 };

    if (end - start < 2)
        return true;

    SPInt stack[80];
    SPInt *top = stack;
    SPInt base = (SPInt)start;
    SPInt limit = (SPInt)end;

    for (;;) {
        SPInt len = limit - base;
        SPInt i, j, pivot;

        if (len > Threshold) {
            pivot = base + len / 2;
            Swap(arr[base], arr[pivot]);

            i = base + 1;
            j = limit - 1;

            if (less(arr[j], arr[i]))
                Swap(arr[j], arr[i]);
            if (less(arr[base], arr[i]))
                Swap(arr[base], arr[i]);
            if (less(arr[j], arr[base]))
                Swap(arr[j], arr[base]);

            for (;;) {
                do {
                    i++;
                    if (i >= limit)
                        return false;
                } while (less(arr[i], arr[base]));
                do {
                    j--;
                    if (j < 0)
                        return false;
                } while (less(arr[base], arr[j]));

                if (i > j)
                    break;
                Swap(arr[i], arr[j]);
            }

            Swap(arr[base], arr[j]);

            if (j - base > limit - i) {
                top[0] = base;
                top[1] = j;
                base = i;
            } else {
                top[0] = i;
                top[1] = limit;
                limit = j;
            }
            top += 2;
        } else {
            j = base;
            i = j + 1;
            for (; i < limit; j = i, i++) {
                for (; less(arr[j + 1], arr[j]); j--) {
                    Swap(arr[j + 1], arr[j]);
                    if (j == base)
                        break;
                }
            }

            if (top > stack) {
                top -= 2;
                base = top[0];
                limit = top[1];
            } else {
                break;
            }
        }
    }
    return true;
}

template <class Array>
void QuickSortSliced(Array &arr, UPInt start, UPInt end) {
    typedef typename Array::ValueType ValueType;
    QuickSortSliced(arr, start, end, OperatorLess<ValueType>::Compare);
}

template <class Array, class Less>
void QuickSort(Array &arr, Less less) {
    QuickSortSliced(arr, 0, arr.GetSize(), less);
}

template <class Array, class Less>
bool QuickSortSafe(Array &arr, Less less) {
    return QuickSortSlicedSafe(arr, 0, arr.GetSize(), less);
}

template <class Array>
void QuickSort(Array &arr) {
    typedef typename Array::ValueType ValueType;
    QuickSortSliced(arr, 0, arr.GetSize(), OperatorLess<ValueType>::Compare);
}

template <class Array, class Less>
void InsertionSortSliced(Array &arr, UPInt start, UPInt end, Less less) {
    UPInt j = start;
    UPInt i = j + 1;
    for (; i < end; j = i, i++) {
        for (; less(arr[j + 1], arr[j]); j--) {
            Swap(arr[j + 1], arr[j]);
            if (j <= start)
                break;
        }
    }
}

template <class Array>
void InsertionSortSliced(Array &arr, UPInt start, UPInt end) {
    typedef typename Array::ValueType ValueType;
    InsertionSortSliced(arr, start, end, OperatorLess<ValueType>::Compare);
}

template <class Array, class Less>
void InsertionSort(Array &arr, Less less) {
    InsertionSortSliced(arr, 0, arr.GetSize(), less);
}

template <class Array>
void InsertionSort(Array &arr) {
    typedef typename Array::ValueType ValueType;
    InsertionSortSliced(arr, 0, arr.GetSize(), OperatorLess<ValueType>::Compare);
}

// The index of the first element that is not less than val, in a sorted array.
template <class Array, class Value, class Less>
UPInt LowerBoundSliced(const Array &arr, UPInt start, UPInt end, const Value &val, Less less) {
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0) {
        half = len >> 1;
        middle = first + half;
        if (less(arr[middle], val)) {
            first = middle + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return (UPInt)first;
}

template <class Array, class Value>
UPInt LowerBoundSized(const Array &arr, UPInt size, const Value &val) {
    SPInt first = 0;
    SPInt len = (SPInt)size;
    SPInt half;
    SPInt middle;

    while (len > 0) {
        half = len >> 1;
        middle = first + half;
        if (arr[middle] < val) {
            first = middle + 1;
            len = len - half - 1;
        } else {
            len = half;
        }
    }
    return (UPInt)first;
}

template <class Array, class Value, class Less>
UPInt LowerBound(const Array &arr, const Value &val, Less less) {
    return LowerBoundSliced(arr, 0, arr.GetSize(), val, less);
}

template <class Array, class Value>
UPInt LowerBound(const Array &arr, const Value &val) {
    return LowerBoundSized(arr, arr.GetSize(), val);
}

// The index of the first element that is greater than val.
template <class Array, class Value, class Less>
UPInt UpperBoundSliced(const Array &arr, UPInt start, UPInt end, const Value &val, Less less) {
    SPInt first = (SPInt)start;
    SPInt len = (SPInt)(end - start);
    SPInt half;
    SPInt middle;

    while (len > 0) {
        half = len >> 1;
        middle = first + half;
        if (less(val, arr[middle])) {
            len = half;
        } else {
            first = middle + 1;
            len = len - half - 1;
        }
    }
    return (UPInt)first;
}

template <class Array, class Value, class Less>
UPInt UpperBound(const Array &arr, const Value &val, Less less) {
    return UpperBoundSliced(arr, 0, arr.GetSize(), val, less);
}

template <class Array>
void ReverseArray(Array &arr) {
    SPInt from = 0;
    SPInt to = arr.GetSize() - 1;
    while (from < to) {
        Swap(arr[from], arr[to]);
        ++from;
        --to;
    }
}

// Makes a plain C array usable for the functions above.
template <class T>
class ArrayAdaptor {
public:
    typedef T ValueType;

    ArrayAdaptor() : Data(0), Size(0) { }
    ArrayAdaptor(T *ptr, UPInt size) : Data(ptr), Size(size) { }
    UPInt GetSize() const { return Size; }
    const T &operator[](UPInt i) const { return Data[i]; }
    T &operator[](UPInt i) { return Data[i]; }

private:
    T *Data;
    UPInt Size;
};

// The index of the highest and of the lowest bit that is set. The tables give it for a byte.
extern const UByte UpperBitTable[256];
extern const UByte LowerBitTable[256];

inline UByte UpperBit(UPInt val) {
    if (val & 0xFFFFFFFF00000000ULL) {
        if (val & 0xFFFF000000000000ULL) {
            return (val & 0xFF00000000000000ULL) ? UpperBitTable[(val >> 56)] + 56 : UpperBitTable[(val >> 48) & 0xFF] + 48;
        }
        return (val & 0xFF0000000000ULL) ? UpperBitTable[(val >> 40) & 0xFF] + 40 : UpperBitTable[(val >> 32) & 0xFF] + 32;
    } else {
        if (val & 0xFFFF0000ULL) {
            return (val & 0xFF000000ULL) ? UpperBitTable[(val >> 24)] + 24 : UpperBitTable[(val >> 16) & 0xFF] + 16;
        }
        return (val & 0xFF00) ? UpperBitTable[(val >> 8) & 0xFF] + 8 : UpperBitTable[(val) & 0xFF];
    }
}

inline UByte LowerBit(UPInt val) {
    if (val & 0xFFFFFFFFULL) {
        if (val & 0xFFFF) {
            return (val & 0xFF) ? LowerBitTable[val & 0xFF] : LowerBitTable[(val >> 8) & 0xFF] + 8;
        }
        return (val & 0xFF0000) ? LowerBitTable[(val >> 16) & 0xFF] + 16 : LowerBitTable[(val >> 24) & 0xFF] + 24;
    } else {
        if (val & 0xFFFF00000000ULL) {
            return (val & 0xFF00000000ULL) ? LowerBitTable[(val >> 32) & 0xFF] + 32 : LowerBitTable[(val >> 40) & 0xFF] + 40;
        }
        return (val & 0xFF000000000000ULL) ? LowerBitTable[(val >> 48) & 0xFF] + 48 : LowerBitTable[(val >> 56)] + 56;
    }
}

// Memory functions by element size.
class MemUtil {
public:
    static void *Copy(void *dest, const void *src, UPInt byteCount) { return memcpy(dest, src, byteCount); }
    static void *Move(void *dest, const void *src, UPInt byteCount) { return memmove(dest, src, byteCount); }
    static void Set(void *dest, int c, UPInt byteCount) { memset(dest, c, byteCount); }
    static int Cmp(const void *p0, const void *p1, UPInt byteCount) { return memcmp(p0, p1, byteCount); }

    static void *Copy16(void *dest, const void *src, UPInt int16Count) { return memcpy(dest, src, int16Count * 2); }
    static void *Move16(void *dest, const void *src, UPInt int16Count) { return memmove(dest, src, int16Count * 2); }
    static int Cmp16(const void *p0, const void *p1, UPInt int16Count) { return memcmp(p0, p1, int16Count * 2); }

    static void *Copy32(void *dest, const void *src, UPInt int32Count) { return memcpy(dest, src, int32Count * 4); }
    static void *Move32(void *dest, const void *src, UPInt int32Count) { return memmove(dest, src, int32Count * 4); }
    static int Cmp32(const void *p0, const void *p1, UPInt int32Count) { return memcmp(p0, p1, int32Count * 4); }

    static void *Copy64(void *dest, const void *src, UPInt int64Count) { return memcpy(dest, src, int64Count * 8); }
    static void *Move64(void *dest, const void *src, UPInt int64Count) { return memmove(dest, src, int64Count * 8); }
    static int Cmp64(const void *p0, const void *p1, UPInt int64Count) { return memcmp(p0, p1, int64Count * 8); }
};

// Conversion between the byte orders. The system is little-endian.
namespace ByteUtil {

inline UByte SwapOrder(UByte v) { return v; }
inline SByte SwapOrder(SByte v) { return v; }
inline UInt16 SwapOrder(UInt16 v) { return (UInt16)(v >> 8) | (UInt16)(v << 8); }
inline SInt16 SwapOrder(SInt16 v) { return (SInt16)((UInt16(v) >> 8) | (v << 8)); }
inline UInt32 SwapOrder(UInt32 v) { return (v >> 24) | ((v & 0x00FF0000) >> 8) | ((v & 0x0000FF00) << 8) | (v << 24); }
inline SInt32 SwapOrder(SInt32 p) { return (SInt32)SwapOrder(UInt32(p)); }
inline UInt64 SwapOrder(UInt64 v) {
    return (v >> 56) | ((v & 0x00FF000000000000ULL) >> 40) | ((v & 0x0000FF0000000000ULL) >> 24) | ((v & 0x000000FF00000000ULL) >> 8) |
           ((v & 0x00000000FF000000ULL) << 8) | ((v & 0x0000000000FF0000ULL) << 24) | ((v & 0x000000000000FF00ULL) << 40) | (v << 56);
}
inline SInt64 SwapOrder(SInt64 v) { return (SInt64)SwapOrder(UInt64(v)); }

inline float SwapOrder(float p) {
    union {
        float p;
        UInt32 v;
    } u;
    u.p = p;
    u.v = SwapOrder(u.v);
    return u.p;
}

inline double SwapOrder(double p) {
    union {
        double p;
        UInt64 v;
    } u;
    u.p = p;
    u.v = SwapOrder(u.v);
    return u.p;
}

inline UByte LEToSystem(UByte v) { return v; }
inline SByte LEToSystem(SByte v) { return v; }
inline UInt16 LEToSystem(UInt16 v) { return v; }
inline SInt16 LEToSystem(SInt16 v) { return v; }
inline UInt32 LEToSystem(UInt32 v) { return v; }
inline SInt32 LEToSystem(SInt32 v) { return v; }
inline UInt64 LEToSystem(UInt64 v) { return v; }
inline SInt64 LEToSystem(SInt64 v) { return v; }
inline float LEToSystem(float v) { return v; }
inline double LEToSystem(double v) { return v; }

inline UByte BEToSystem(UByte v) { return SwapOrder(v); }
inline SByte BEToSystem(SByte v) { return SwapOrder(v); }
inline UInt16 BEToSystem(UInt16 v) { return SwapOrder(v); }
inline SInt16 BEToSystem(SInt16 v) { return SwapOrder(v); }
inline UInt32 BEToSystem(UInt32 v) { return SwapOrder(v); }
inline SInt32 BEToSystem(SInt32 v) { return SwapOrder(v); }
inline UInt64 BEToSystem(UInt64 v) { return SwapOrder(v); }
inline SInt64 BEToSystem(SInt64 v) { return SwapOrder(v); }
inline float BEToSystem(float v) { return SwapOrder(v); }
inline double BEToSystem(double v) { return SwapOrder(v); }

inline UByte SystemToLE(UByte v) { return v; }
inline SByte SystemToLE(SByte v) { return v; }
inline UInt16 SystemToLE(UInt16 v) { return v; }
inline SInt16 SystemToLE(SInt16 v) { return v; }
inline UInt32 SystemToLE(UInt32 v) { return v; }
inline SInt32 SystemToLE(SInt32 v) { return v; }
inline UInt64 SystemToLE(UInt64 v) { return v; }
inline SInt64 SystemToLE(SInt64 v) { return v; }
inline float SystemToLE(float v) { return v; }
inline double SystemToLE(double v) { return v; }

inline UByte SystemToBE(UByte v) { return SwapOrder(v); }
inline SByte SystemToBE(SByte v) { return SwapOrder(v); }
inline UInt16 SystemToBE(UInt16 v) { return SwapOrder(v); }
inline SInt16 SystemToBE(SInt16 v) { return SwapOrder(v); }
inline UInt32 SystemToBE(UInt32 v) { return SwapOrder(v); }
inline SInt32 SystemToBE(SInt32 v) { return SwapOrder(v); }
inline UInt64 SystemToBE(UInt64 v) { return SwapOrder(v); }
inline SInt64 SystemToBE(SInt64 v) { return SwapOrder(v); }
inline float SystemToBE(float v) { return SwapOrder(v); }
inline double SystemToBE(double v) { return SwapOrder(v); }

}  // namespace ByteUtil

}  // namespace Alg
}  // namespace Scaleform
