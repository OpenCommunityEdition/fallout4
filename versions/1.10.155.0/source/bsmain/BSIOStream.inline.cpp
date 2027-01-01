// The inline functions and templates of headers that the original's compiler wrote out for BSIOStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSResource::Stream *);
