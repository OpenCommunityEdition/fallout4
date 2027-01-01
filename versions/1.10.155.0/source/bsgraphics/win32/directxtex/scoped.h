#pragma once

template <class T> class ScopedObject;

struct aligned_deleter {
    void operator()(void * p);
};

struct handle_closer {
    void operator()(void * h);
};

template <class T>
class ScopedObject {
    ScopedObject(const ScopedObject<T> & p);
public:
    ScopedObject(T * p);
    ~ScopedObject();
    bool IsNull() const;
    T & operator*();
    T * operator->();
    T ** operator&();
    void Reset(T * p);
    T * Get() const;
private:
    ScopedObject<T> & operator=(const ScopedObject<T> &);
    T * _pointer;
};
