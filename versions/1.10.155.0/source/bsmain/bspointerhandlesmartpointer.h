#pragma once
#include "bsmain/bspointerhandlemanager.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

// A smart pointer to the object of a handle: NULL if the handle is not valid any more.
template <class Interface>
class BSPointerHandleSmartPointer : public NiPointer<typename Interface::ObjectType> {
public:
    typedef typename Interface::ObjectType ObjectType;
    typedef typename Interface::H H;

    // This one also clears a handle that is not valid any more.
    explicit BSPointerHandleSmartPointer(H &ahHandle) { Interface::GetSmartPointer(ahHandle, *this); }
    explicit BSPointerHandleSmartPointer(const H &ahHandle) { Interface::GetSmartPointer(ahHandle, *this); }

    H GetHandle() { return Interface::GetHandle(this->m_pObject); }

    BSPointerHandleSmartPointer<Interface> &operator=(const NiPointer<ObjectType> &aPtr) {
        NiPointer<ObjectType>::operator=(aPtr);
        return *this;
    }

    BSPointerHandleSmartPointer<Interface> &operator=(ObjectType *aPtr) {
        NiPointer<ObjectType>::operator=(aPtr);
        return *this;
    }
};
