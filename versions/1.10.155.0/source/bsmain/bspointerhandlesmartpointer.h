#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class T, class U> class BSPointerHandle;
template <class T> class BSPointerHandleSmartPointer;
template <int T, int U> class BSUntypedPointerHandle;

template <class T>
class BSPointerHandleSmartPointer : public NiPointer<typename T::ObjectType> {
public:
    typedef typename T::ObjectType ObjectType;
    typedef BSPointerHandle<typename T::ObjectType, BSUntypedPointerHandle<21, 5> > H;
    BSPointerHandleSmartPointer(const BSPointerHandle<typename T::ObjectType, BSUntypedPointerHandle<21, 5> > & ahHandle);
    BSPointerHandleSmartPointer(BSPointerHandle<typename T::ObjectType, BSUntypedPointerHandle<21, 5> > & ahHandle);
    BSPointerHandle<typename T::ObjectType, BSUntypedPointerHandle<21, 5> > GetHandle();
    BSPointerHandleSmartPointer<T> & operator=(typename T::ObjectType * aPtr);
    BSPointerHandleSmartPointer<T> & operator=(const NiPointer<typename T::ObjectType> & aPtr);
};
