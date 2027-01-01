// The inline functions and templates of headers that the original's compiler wrote out for BGSTerrainNode.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bscore/scrapheap.h"
#include "bsresource/bsresourceentry.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/distantterrain/bgsdistanttreeblock.h"

template void BSSwap<ScrapHeap *>(ScrapHeap *&, ScrapHeap *&);
template ScrapHeap *&& std::move<ScrapHeap *&>(ScrapHeap *&);
template BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBttDB::DBTraits>>::RHandleType<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBttDB::DBTraits>>();
template bool BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBttDB::DBTraits>>::operator!() const;
template BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs> * BSResource::RHandleType<BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>, BSResource::EntryDB<BGSBttDB::DBTraits>>::operator->() const;
template BGSDistantTreeBlock *const & BSResource::Entry<BGSDistantTreeBlock *, BSResource::EntryDBTraits<BGSBttDB::DBTraits, BSResource::EntryDB<BGSBttDB::DBTraits>>::CArgs>::QData() const;
