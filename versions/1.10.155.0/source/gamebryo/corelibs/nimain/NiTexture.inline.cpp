// The inline functions and templates of headers that the original's compiler wrote out for NiTexture.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) NiTexture;

#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/nitexture.h"

// A constructor that is a template, used for an object of the same type, cannot be named in an explicit instantiation.
template <class Object>
Object EmitCopy(const Object &aOther) {
    return aOther;
}

template BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> EmitCopy<BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>>(const BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &);
