// The inline functions and templates of headers that the original's compiler wrote out for BSResourceEntryDB.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) Stream; }
namespace BSResource { struct __declspec(dllexport) EntryDBBaseUtil; }
#ifdef BETAVERSION
namespace BSResource { class __declspec(dllexport) StreamBase; }
#endif

#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestream.h"
#ifdef BETAVERSION
#include "bsresource/bsresourcestreambase.h"
#include "bssystem/bstsmartpointer.h"
#endif

template BSResource::EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify, 8>::EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify, 8>();
template BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::EntryQueue<BSResource::IEntryDB::PostFlushNotify>();
template BSResource::EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify, 8>::~EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify, 8>();
template BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::~EntryQueue<BSResource::IEntryDB::PostFlushNotify>();
template void BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::Join(BSResource::IEntryDB::PostFlushNotify *, BSResource::IEntryDB::PostFlushNotify **);
template void BSResource::EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify, 8>::JoinAbsolute(BSResource::IEntryDB::PostFlushNotify *, BSResource::IEntryDB::PostFlushNotify **, unsigned int);
template bool BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::LoosePeek() const;
template void BSResource::EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify, 8>::MergeBucketsFromToAbsolute(unsigned int, unsigned int);
template bool BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::Pop(BSResource::IEntryDB::PostFlushNotify *&);
template bool BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::PopAll(BSResource::IEntryDB::PostFlushNotify *&, BSResource::IEntryDB::PostFlushNotify **&);
template void BSResource::EntryQueue<BSResource::IEntryDB::PostFlushNotify>::Push(BSResource::IEntryDB::PostFlushNotify *);
template void BSResource::EntryBucketQueue<BSResource::IEntryDB::PostFlushNotify, 8>::PushAbsolute(BSResource::IEntryDB::PostFlushNotify *, unsigned int);

#ifdef BETAVERSION
template bool BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>::operator==<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> const &) const;
template bool BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>::operator!=<BSResource::Stream, BSTSmartPointerIntrusiveRefCount>(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> const &) const;
#endif
