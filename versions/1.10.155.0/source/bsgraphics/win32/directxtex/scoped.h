#pragma once
#include <memory>
#include <windows.h>
#include "bscore/bscoretypes.h"

struct aligned_deleter {
    void operator()(void *p) { _aligned_free(p); }
};

struct handle_closer {
    void operator()(void *h) {
        if (h)
            CloseHandle(h);
    }
};

inline void *safe_handle(void *h) { return (h == INVALID_HANDLE_VALUE) ? 0 : h; }

// Releases a COM object at the end of a scope.
template <class T>
class ScopedObject {
public:
    explicit ScopedObject(T *p = 0) : _pointer(p) {}
    ~ScopedObject() {
        if (_pointer) {
            _pointer->Release();
            _pointer = nullptr;
        }
    }

    bool IsNull() const { return !_pointer; }

    T &operator*() { return *_pointer; }
    T *operator->() { return _pointer; }
    T **operator&() { return &_pointer; }

    void Reset(T *p = 0) {
        if (_pointer)
            _pointer->Release();
        _pointer = p;
    }

    T *Get() const { return _pointer; }

private:
    ScopedObject(const ScopedObject<T> &p);
    ScopedObject<T> &operator=(const ScopedObject<T> &);

    T *_pointer;
};
