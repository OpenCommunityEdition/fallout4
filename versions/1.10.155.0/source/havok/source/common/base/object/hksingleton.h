#pragma once

class hkBool;
template <class T> class hkSingleton;

template <class T>
class hkSingleton {
public:
    static T & getInstance();
    static void replaceInstance(T * t);
    static void replaceInstanceAndAddReference(T *);
    static hkBool isInitialised();
protected:
    hkSingleton(const hkSingleton<T> &);
    hkSingleton();
    hkSingleton<T> & operator=(const hkSingleton<T> &);
public:
    static T * s_instance;
};
