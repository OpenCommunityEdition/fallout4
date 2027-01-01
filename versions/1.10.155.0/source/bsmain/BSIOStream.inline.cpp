// The inline functions and templates of headers that the original's compiler wrote out for BSIOStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
struct __declspec(dllexport) BSIOStreamTraits;

#include "bsmain/bsiostream.h"
#include "bsmain/bstiostream.h"
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSResource::Stream *);
template BSTIOStream::TIStream<BSIOStreamTraits>::TIStream(BSIOStreamTraits const &);
template BSTIOStream::TOStream<BSIOStreamTraits>::TOStream(BSIOStreamTraits const &);
template BSTIOStream::TIStream<BSIOStreamTraits>::~TIStream();
template BSTIOStream::TOStream<BSIOStreamTraits>::~TOStream();
