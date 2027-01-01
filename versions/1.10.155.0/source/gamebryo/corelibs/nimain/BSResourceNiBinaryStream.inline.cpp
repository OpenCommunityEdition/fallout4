// The inline functions and templates of headers that the original's compiler wrote out for BSResourceNiBinaryStream.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsresource/bsresourcestream.h"
#include "bssystem/bstsmartpointer.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.local.h"

template BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::StreamBuffer(BSResource::Stream &, void *, unsigned int, bool);
template BSResource::Stream & BSTSmartPointer<BSResource::Stream, ::BSTSmartPointerIntrusiveRefCount>::operator*() const;
template void BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::GetBufferState(void *&, unsigned __int64 &, unsigned __int64);
template unsigned int BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::QSize() const;
template unsigned int BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::QWritable() const;
template void BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits>::Unlock();
