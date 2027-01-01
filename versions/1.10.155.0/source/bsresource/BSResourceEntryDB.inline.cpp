// The inline functions and templates of headers that the original's compiler wrote out for BSResourceEntryDB.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BSResource { class __declspec(dllexport) Stream; }
namespace BSResource { struct __declspec(dllexport) EntryDBBaseUtil; }

#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourceentryqueue.h"
#include "bsresource/bsresourcestream.h"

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
