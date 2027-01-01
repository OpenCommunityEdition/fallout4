// The inline functions and templates of headers that the original's compiler wrote out for BSResourceLooseFiles.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSSystemFileStreamer { struct __declspec(dllexport) ID; }
namespace BSResource { class __declspec(dllexport) LocationTraverser; }
namespace BSResource { class __declspec(dllexport) StreamBase; }
namespace BSResource { class __declspec(dllexport) Location; }
namespace BSResource { class __declspec(dllexport) Stream; }
namespace BSResource { class __declspec(dllexport) LooseFileLocation; }
class __declspec(dllexport) BSSystemFile;

#include "bsresource/bsresourcelocation.h"
#include "bsresource/bsresourceloosefiles.h"
#include "bsresource/bsresourceloosefiles.local.h"
#include "bsresource/bsresourcestream.h"
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bssystemfile.h"
#include "bssystem/bssystemfilestreamer.h"
#include "bssystem/bstsmartpointer.h"

template BSTSmartPointer<BSResource::LooseFileAsyncStream, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSTSmartPointer<BSResource::LooseFileAsyncStream, ::BSTSmartPointerIntrusiveRefCount> const &);
template BSTSmartPointer<BSResource::LooseFileAsyncStream, ::BSTSmartPointerIntrusiveRefCount>::BSTSmartPointer(BSResource::LooseFileAsyncStream *);
template BSTSmartPointer<BSResource::LooseFileAsyncStream, ::BSTSmartPointerIntrusiveRefCount>::~BSTSmartPointer();
template BSResource::LooseFileAsyncStream * BSTSmartPointer<BSResource::LooseFileAsyncStream, ::BSTSmartPointerIntrusiveRefCount>::operator->() const;
template void BSResource::StreamBuffer<BSResource::LooseFileSBTraits>::GetBufferState(void *&, unsigned __int64 &, unsigned __int64);
template unsigned int BSResource::StreamBuffer<BSResource::LooseFileSBTraits>::QSize() const;
template unsigned int BSResource::StreamBuffer<BSResource::LooseFileSBTraits>::QWritable() const;
template void BSTSmartPointerIntrusiveRefCount<BSResource::LooseFileAsyncStream>::Release(BSResource::LooseFileAsyncStream *);
template void BSResource::StreamBuffer<BSResource::LooseFileSBTraits>::Unlock();
