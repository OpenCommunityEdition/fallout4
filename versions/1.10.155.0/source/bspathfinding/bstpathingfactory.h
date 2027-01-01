#pragma once
#include "bssystem/bstcreatefactory.h"

class BSPathingStreamRead;
class BSPathingStreamWrite;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;

template <class T, template <class> class U, int V>
class BSTPathingFactoryManager : public BSTCreateFactoryManager<unsigned int, T, 64> {
public:
    typedef BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> SmartPointerType;
    static bool Read(BSPathingStreamRead & arStream, BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> & aspRetObject);
    static bool Write(BSPathingStreamWrite & arStream, const BSTSmartPointer<T, BSTSmartPointerIntrusiveRefCount> & aspObject);
};

template <class T, class U>
struct AutoRegisterPathing : public AutoRegisterCreator<T, U> {
    AutoRegisterPathing(unsigned int aiIdentifier);
};

template <class T, class U, int V>
struct AutoRegisterSmartPtrDerivedPathingType : public AutoRegisterCreator<T, BSTSmartPointerPathingFactoryManager<U, 64> > {
    AutoRegisterSmartPtrDerivedPathingType(unsigned int aiIdentifier);
};
