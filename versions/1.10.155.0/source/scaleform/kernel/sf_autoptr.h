#pragma once

namespace Scaleform { template <class T> class AutoPtr; }

namespace Scaleform {

template <class T>
class AutoPtr {
public:
    AutoPtr(const Scaleform::AutoPtr<T> &);
    AutoPtr(T *, bool);
    AutoPtr(T *);
    ~AutoPtr();
    Scaleform::AutoPtr<T> & operator=(T *);
    Scaleform::AutoPtr<T> & operator=(const Scaleform::AutoPtr<T> &);
    T & operator*() const;
    T * operator->() const;
    T * GetPtr() const;
    operator bool() const;
    T * Release();
    void Reset(T *, bool);
private:
    T * constRelease() const;
    T * pObject;
    bool Owner;
};

}  // namespace Scaleform
