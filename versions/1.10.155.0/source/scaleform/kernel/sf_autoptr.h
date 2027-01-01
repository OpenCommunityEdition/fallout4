#pragma once
#include <stddef.h>

namespace Scaleform {

// Owns an object, or refers to one that someone else owns. A copy takes over the ownership.
template <typename T>
class AutoPtr {
public:
    explicit AutoPtr(T *p = NULL) : pObject(p), Owner(true) { }
    AutoPtr(T *p, bool owner) : pObject(p), Owner(owner) { }
    AutoPtr(const AutoPtr<T> &src) : pObject(NULL), Owner(src.Owner) { pObject = src.constRelease(); }
    ~AutoPtr() { Reset(); }

    AutoPtr<T> &operator=(const AutoPtr<T> &src) {
        if (this != &src) {
            const bool owner = src.Owner;
            Reset(src.constRelease(), owner);
        }
        return *this;
    }

    AutoPtr<T> &operator=(T *p) {
        Reset(p, true);
        return *this;
    }

    T &operator*() const { return *pObject; }
    T *operator->() const { return pObject; }
    T *GetPtr() const { return pObject; }
    operator bool() const { return pObject != NULL; }

    // Gives up the ownership, but still refers to the object.
    T *Release() { return constRelease(); }

    void Reset(T *p = NULL, bool owner = true) {
        if (pObject != p) {
            if (pObject && Owner) {
                Owner = false;
                delete pObject;
            }
            pObject = p;
        }
        Owner = pObject && owner;
    }

private:
    T *constRelease() const {
        Owner = false;
        return pObject;
    }

    T *pObject;
    mutable bool Owner;
};

}  // namespace Scaleform
