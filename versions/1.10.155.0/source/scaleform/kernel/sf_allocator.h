#pragma once
#include <new>
#include <string.h>
#include "scaleform/kernel/sf_memory.h"

namespace Scaleform {

// Construction and destruction of elements in memory that a container has allocated.
template <class T>
inline T *Construct(void *p) {
    return ::new (p) T;
}

template <class T>
inline T *Construct(void *p, const T &source) {
    return ::new (p) T(source);
}

// Constructs T from another class, such as a hash node from a reference to its parts.
template <class T, class S>
inline T *ConstructAlt(void *p, const S &source) {
    return ::new (p) T(source);
}

template <class T, class S1, class S2>
inline T *ConstructAlt(void *p, const S1 &src1, const S2 &src2) {
    return ::new (p) T(src1, src2);
}

template <class T>
inline void ConstructArray(void *p, UPInt count) {
    UByte *pdata = (UByte *)p;
    for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
        Construct<T>(pdata);
}

template <class T>
inline void ConstructArray(void *p, UPInt count, const T &source) {
    UByte *pdata = (UByte *)p;
    for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
        Construct<T>(pdata, source);
}

template <class T>
inline void Destruct(T *pobj) {
    pobj->~T();
}

template <class T>
inline void DestructArray(T *pobj, UPInt count) {
    for (UPInt i = 0; i < count; ++i, ++pobj)
        pobj->~T();
}

// Allocation policies: in the heap that holds an address, in a given heap, and in the global heap.
template <int SID>
class AllocatorBaseLH {
public:
    enum { StatId = SID };

    static void *Alloc(const void *pheapAddr, UPInt size, const char *file, unsigned line) {
        return Memory::AllocAutoHeap(pheapAddr, size, AllocInfo(SID, file, line));
    }
    static void *Realloc(void *p, UPInt newSize, const char *, unsigned) { return Memory::Realloc(p, newSize); }
    static void Free(void *p) { Memory::Free(p); }
};

template <int SID>
class AllocatorBaseDH {
public:
    enum { StatId = SID };

    static void *Alloc(const void *pheap, UPInt size, const char *file, unsigned line) {
        return Memory::AllocInHeap((MemoryHeap *)pheap, size, AllocInfo(SID, file, line));
    }
    static void *Realloc(void *p, UPInt newSize, const char *, unsigned) { return Memory::Realloc(p, newSize); }
    static void Free(void *p) { Memory::Free(p); }
};

template <int SID>
class AllocatorBaseGH {
public:
    enum { StatId = SID };

    static void *Alloc(const void *, UPInt size, const char *file, unsigned line) {
        return Memory::Alloc(size, AllocInfo(SID, file, line));
    }
    static void *Realloc(void *p, UPInt newSize, const char *, unsigned) { return Memory::Realloc(p, newSize); }
    static void Free(void *p) {
        if (p)
            Memory::Free(p);
    }
};

// Plain data: nothing to construct or destroy.
template <class T>
class ConstructorPOD {
public:
    static void Construct(void *) { }
    static void Construct(void *p, const T &source) { *(T *)p = source; }

    template <class S>
    static void ConstructAlt(void *p, const S &source) {
        *(T *)p = source;
    }

    static void ConstructArray(void *, UPInt) { }
    static void ConstructArray(void *p, UPInt count, const T &source) {
        UByte *pdata = (UByte *)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            *(T *)pdata = source;
    }
    static void ConstructArray(void *p, UPInt count, const T *psource) { memcpy(p, psource, sizeof(T) * count); }

    static void Destruct(T *) { }
    static void DestructArray(T *, UPInt) { }

    static void CopyArrayForward(T *dst, const T *src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T *dst, const T *src, UPInt count) { memmove(dst, src, count * sizeof(T)); }

    static bool IsMovable() { return true; }
};

// Classes with constructors whose objects can be moved in memory.
template <class T>
class ConstructorMov {
public:
    static void Construct(void *p) { Scaleform::Construct<T>(p); }
    static void Construct(void *p, const T &source) { Scaleform::Construct<T>(p, source); }

    template <class S>
    static void ConstructAlt(void *p, const S &source) {
        Scaleform::ConstructAlt<T, S>(p, source);
    }

    static void ConstructArray(void *p, UPInt count) {
        UByte *pdata = (UByte *)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void ConstructArray(void *p, UPInt count, const T &source) {
        UByte *pdata = (UByte *)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata, source);
    }
    static void ConstructArray(void *p, UPInt count, const T *psource) {
        UByte *pdata = (UByte *)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata, *psource++);
    }

    static void Destruct(T *p) { Scaleform::Destruct<T>(p); }
    static void DestructArray(T *p, UPInt count) {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }

    static void CopyArrayForward(T *dst, const T *src, UPInt count) { memmove(dst, src, count * sizeof(T)); }
    static void CopyArrayBackward(T *dst, const T *src, UPInt count) { memmove(dst, src, count * sizeof(T)); }

    static bool IsMovable() { return true; }
};

// Classes that must be copied one by one.
template <class T>
class ConstructorCPP {
public:
    static void Construct(void *p) { Scaleform::Construct<T>(p); }
    static void Construct(void *p, const T &source) { Scaleform::Construct<T>(p, source); }

    template <class S>
    static void ConstructAlt(void *p, const S &source) {
        Scaleform::ConstructAlt<T, S>(p, source);
    }

    static void ConstructArray(void *p, UPInt count) {
        UByte *pdata = (UByte *)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata);
    }
    static void ConstructArray(void *p, UPInt count, const T &source) {
        UByte *pdata = (UByte *)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata, source);
    }
    static void ConstructArray(void *p, UPInt count, const T *psource) {
        UByte *pdata = (UByte *)p;
        for (UPInt i = 0; i < count; ++i, pdata += sizeof(T))
            Construct(pdata, *psource++);
    }

    static void Destruct(T *p) { p->~T(); }
    static void DestructArray(T *p, UPInt count) {
        p += count - 1;
        for (UPInt i = 0; i < count; ++i, --p)
            p->~T();
    }

    static void CopyArrayForward(T *dst, const T *src, UPInt count) {
        for (UPInt i = 0; i < count; ++i)
            dst[i] = src[i];
    }
    static void CopyArrayBackward(T *dst, const T *src, UPInt count) {
        for (UPInt i = count; i; --i)
            dst[i - 1] = src[i - 1];
    }

    static bool IsMovable() { return false; }
};

template <class T, int SID = 2>
struct AllocatorGH_POD : public AllocatorBaseGH<SID>, public ConstructorPOD<T> { };

template <class T, int SID = 2>
struct AllocatorGH : public AllocatorBaseGH<SID>, public ConstructorMov<T> { };

template <class T, int SID = 2>
struct AllocatorGH_CPP : public AllocatorBaseGH<SID>, public ConstructorCPP<T> { };

template <class T, int SID = 2>
struct AllocatorLH_POD : public AllocatorBaseLH<SID>, public ConstructorPOD<T> { };

template <class T, int SID = 2>
struct AllocatorLH : public AllocatorBaseLH<SID>, public ConstructorMov<T> { };

template <class T, int SID = 2>
struct AllocatorDH_POD : public AllocatorBaseDH<SID>, public ConstructorPOD<T> { };

template <class T, int SID = 2>
struct AllocatorDH : public AllocatorBaseDH<SID>, public ConstructorMov<T> { };

}  // namespace Scaleform
