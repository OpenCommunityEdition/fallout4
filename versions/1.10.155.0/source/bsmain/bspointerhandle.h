#pragma once
#include "bscore/bsassert.h"

#undef BS_FILE
#define BS_FILE "g:\\_F4\\Code\\GameSln\\BSMain/BSPointerHandle.h"

template <class T, class Manager> class BSPointerHandleManagerInterface;

// A handle names an object without holding a reference to it: the index of an entry in the array of the handle manager, and the age
// that the entry had when the handle was made. An entry gets a new age each time it is used, so old handles become invalid.
template <int HANDLE_ARRAY_BITS = 21, int HANDLE_AGE_BITS = 5>
class BSUntypedPointerHandle {
    template <class T, class Manager> friend class BSPointerHandleManagerInterface;

public:
    enum HandleBitfieldConstants {
        H_ARRAY_BITS = HANDLE_ARRAY_BITS,
        H_AGE_BITS = HANDLE_AGE_BITS,
        H_AGE_OFFSET = H_ARRAY_BITS,
        H_ARRAY_MASK = (1 << H_ARRAY_BITS) - 1,
        H_AGE_MASK = ((1 << H_AGE_BITS) - 1) << H_AGE_OFFSET
    };

    BSUntypedPointerHandle() : iBits(0) {}
    BSUntypedPointerHandle(unsigned int aiBits) : iBits(aiBits) {}

    const BSUntypedPointerHandle<HANDLE_ARRAY_BITS, HANDLE_AGE_BITS> &operator=(unsigned int aiBits) {
        iBits = aiBits;
        return *this;
    }

    // Only for comparisons with NULL.
    bool operator==(int) const { return IsBitwiseNull(); }
    bool operator!=(int) const { return !IsBitwiseNull(); }
    bool operator==(const BSUntypedPointerHandle<HANDLE_ARRAY_BITS, HANDLE_AGE_BITS> &ahThat) const { return iBits == ahThat.iBits; }
    bool operator!=(const BSUntypedPointerHandle<HANDLE_ARRAY_BITS, HANDLE_AGE_BITS> &ahThat) const { return iBits != ahThat.iBits; }

    operator unsigned int() const { return iBits; }

    // While a game loads, a handle holds the form ID of its object until all objects are there.
    void SetViaFormIDAndConvertLater(unsigned int aiFormID) { iBits = aiFormID; }

protected:
    unsigned int QAge() const { return iBits & H_AGE_MASK; }
    unsigned int QIndex() const { return iBits & H_ARRAY_MASK; }
    bool IsBitwiseNull() const { return iBits == 0; }
    void SetBitwiseNull() { iBits = 0; }

    void Set(unsigned int aiIndex, unsigned int aiAge) {
        BSASSERT(204, aiIndex <= H_ARRAY_MASK, "BSUntypedPointerHandle::Set - parameter aiIndex is too large");
        iBits = aiIndex | aiAge;
    }

public:
    static const BSUntypedPointerHandle<HANDLE_ARRAY_BITS, HANDLE_AGE_BITS> hNull;

private:
    unsigned int iBits;
};

template <int HANDLE_ARRAY_BITS, int HANDLE_AGE_BITS>
const BSUntypedPointerHandle<HANDLE_ARRAY_BITS, HANDLE_AGE_BITS> BSUntypedPointerHandle<HANDLE_ARRAY_BITS, HANDLE_AGE_BITS>::hNull;

// The handle of an object of class T.
template <class T, class GenericHandle = BSUntypedPointerHandle<> >
class BSPointerHandle : public GenericHandle {
public:
    typedef T ObjectT;
    typedef GenericHandle GenericHandleT;

    BSPointerHandle() {}
    BSPointerHandle(unsigned int ahThat) : GenericHandle(ahThat) {}

    const BSPointerHandle<T, GenericHandle> &operator=(unsigned int ahThat) {
        GenericHandle::operator=(ahThat);
        return *this;
    }

    BSPointerHandle(const BSPointerHandle<T, GenericHandle> &ahThat);
    template <class U> BSPointerHandle(const BSPointerHandle<U, GenericHandle> &ahThat);
    explicit BSPointerHandle(const GenericHandle &ahThat);

    const BSPointerHandle<T, GenericHandle> &operator=(const BSPointerHandle<T, GenericHandle> &ahThat);
    template <class U> const BSPointerHandle<T, GenericHandle> &operator=(const BSPointerHandle<U, GenericHandle> &ahThat);
    const BSPointerHandle<T, GenericHandle> &operator=(const GenericHandle &ahThat);

    // For a handle whose object is known to be of the derived class U.
    template <class U> static BSPointerHandle<U, GenericHandle> UnsafeDowncast(const BSPointerHandle<T, GenericHandle> &ahThat);
};

template <class T, class GenericHandle>
BSPointerHandle<T, GenericHandle>::BSPointerHandle(const BSPointerHandle<T, GenericHandle> &ahThat) : GenericHandle(ahThat) {
}

template <class T, class GenericHandle>
template <class U>
BSPointerHandle<T, GenericHandle>::BSPointerHandle(const BSPointerHandle<U, GenericHandle> &ahThat) : GenericHandle(ahThat) {
    static_cast<T *>(static_cast<U *>(0)); // U must be T or derived from it
}

template <class T, class GenericHandle>
BSPointerHandle<T, GenericHandle>::BSPointerHandle(const GenericHandle &ahThat) : GenericHandle(ahThat) {
}

template <class T, class GenericHandle>
const BSPointerHandle<T, GenericHandle> &BSPointerHandle<T, GenericHandle>::operator=(const BSPointerHandle<T, GenericHandle> &ahThat) {
    GenericHandle::operator=(ahThat);
    return *this;
}

template <class T, class GenericHandle>
template <class U>
const BSPointerHandle<T, GenericHandle> &BSPointerHandle<T, GenericHandle>::operator=(const BSPointerHandle<U, GenericHandle> &ahThat) {
    static_cast<T *>(static_cast<U *>(0)); // U must be T or derived from it
    GenericHandle::operator=(ahThat);
    return *this;
}

template <class T, class GenericHandle>
const BSPointerHandle<T, GenericHandle> &BSPointerHandle<T, GenericHandle>::operator=(const GenericHandle &ahThat) {
    GenericHandle::operator=(ahThat);
    return *this;
}

template <class T, class GenericHandle>
template <class U>
BSPointerHandle<U, GenericHandle> BSPointerHandle<T, GenericHandle>::UnsafeDowncast(const BSPointerHandle<T, GenericHandle> &ahThat) {
    return BSPointerHandle<U, GenericHandle>(static_cast<const GenericHandle &>(ahThat));
}
