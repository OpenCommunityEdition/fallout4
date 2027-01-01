#pragma once
#include "gamebryo/corelibs/nimain/nismartpointer.h"

class BSHandleRefObject;
class BSReadWriteLock;
class HandleManager;
template <class T, class U> class BSPointerHandle;
template <class T> class NiPointer;
template <int T, int U> class BSUntypedPointerHandle;

template <class T>
class BSPointerHandleManager {
public:
    class Entry {
    public:
        enum EntryBitfieldConstants {
            FREE_LIST_MASK = 0x1fffff,
            AGE_INC,
            IN_USE_BIT = 0x4000000,
        };
        // TODO IsValid: DEPENDENT IsValid(DEPENDENT)
        // TODO QAge: DEPENDENT QAge()
        // TODO IsInUse: DEPENDENT IsInUse()
        // TODO SetInUse: DEPENDENT SetInUse()
        // TODO SetNotInUse: DEPENDENT SetNotInUse()
        // TODO IncrementAge: DEPENDENT IncrementAge()
        // TODO QNextFreeEntry: DEPENDENT QNextFreeEntry()
        // TODO SetNextFreeEntry: DEPENDENT SetNextFreeEntry(DEPENDENT)
        // TODO iHandleEntryBits: its type differs between instantiations, such as unsigned int
        NiPointer<BSHandleRefObject> spPointer;
    };
    typedef T GenericHandleType;
    // TODO InitSDM: DEPENDENT InitSDM()
    // TODO KillSDM: DEPENDENT KillSDM()
protected:
    static const DEPENDENT BSPH_END_OF_LIST;
    static volatile DEPENDENT iFreeListHead;
    static volatile DEPENDENT iFreeListTail;
    static BSReadWriteLock HandleManagerLock;
    static const DEPENDENT uiNUMENTRIES;
    static BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry HandleEntries[2097152];
};

template <class T, class U>
class BSPointerHandleManagerInterface {
public:
    typedef BSUntypedPointerHandle<21, 5> GenericHandleType;
    typedef BSPointerHandleManager<BSUntypedPointerHandle<21, 5> >::Entry EntryType;
    typedef HandleManager HandleManager;
    typedef T ObjectType;
    typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > H;
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > CreateHandle(T * apPtr);
    static void Destroy(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & aHandle);
    static void Destroy(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & aHandle);
    static bool GetSmartPointer(BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & aHandle, NiPointer<T> & spSmartPointerOut);
    static bool GetSmartPointer(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & aHandle, NiPointer<T> & spSmartPointerOut);
    static bool IsValid(const BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > & aHandle);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetHandle(T * apPtr);
    static BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > GetCurrentHandle(const T * apPtr);
};
