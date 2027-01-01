#pragma once

class hknpDeactivatedIsland;

class hknpActivationListener {
public:
    virtual ~hknpActivationListener();
    virtual void activateCallback(hknpDeactivatedIsland *, void *) = 0;
    static void * operator new(unsigned __int64, void *);
    static void * operator new(unsigned __int64);
    static void operator delete(void *, void *);
    static void operator delete(void *, unsigned __int64);
    static void * operator new[](unsigned __int64, void *);
    static void operator delete[](void *, void *);
};
