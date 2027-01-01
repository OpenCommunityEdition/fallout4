#pragma once
#include "bscore/bsthashmap.h"
#include "bssystem/bstsmartpointer.h"

template <class T, class U, class V, template <class> class W> class BSResponse;
template <class T, class U> class IHandlerFunctor;
template <class T, class U> struct BSTDefaultScatterTable;
template <class T> class DoNothingUnhandledPolicy;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T>
class DoNothingUnhandledPolicy {
    // TODO ~DoNothingUnhandledPolicy: DEPENDENT ~DoNothingUnhandledPolicy()
    // TODO HandleUnhandled: DEPENDENT HandleUnhandled(const T &)
    // TODO DoNothingUnhandledPolicy: DEPENDENT DoNothingUnhandledPolicy(const DoNothingUnhandledPolicy<T> &)
    // TODO DoNothingUnhandledPolicy: DEPENDENT DoNothingUnhandledPolicy()
    DoNothingUnhandledPolicy<T> & operator=(DoNothingUnhandledPolicy<T> &);
};

template <class T, class U, class V, template <class> class W>
class BSResponse : public BSIntrusiveRefCounted, private W<T> {
public:
    typedef BSTHashMap<T, BSTSmartPointer<IHandlerFunctor<U, T>, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> ResponseMap;
    typedef BSTSmartPointer<BSResponse<T, U, T, W>, BSTSmartPointerIntrusiveRefCount> BSResponseSmartPtr;
    // TODO BSResponse: DEPENDENT BSResponse(const BSResponse<T, U, T, W> &)
    // TODO BSResponse: DEPENDENT BSResponse(const BSTHashMap<T, BSTSmartPointer<IHandlerFunctor<U, T>, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> &, const BSTSmartPointer<BSResponse<T, U, T, W>, BSTSmartPointerIntrusiveRefCount> &)
    // TODO ~BSResponse: DEPENDENT ~BSResponse()
    // TODO handleEvent: DEPENDENT handleEvent(const T &, U &, const T &)
private:
    BSResponse<T, U, T, W> & operator=(const BSResponse<T, U, T, W> &);
    // TODO handleEventHelper: DEPENDENT handleEventHelper(const T &, U &, const T &, DEPENDENT &)
    BSTHashMap<T, BSTSmartPointer<IHandlerFunctor<U, T>, BSTSmartPointerIntrusiveRefCount>, BSTDefaultScatterTable> mHandlerMap;
    BSTSmartPointer<BSResponse<T, U, T, W>, BSTSmartPointerIntrusiveRefCount> spBackupResponse;
};
