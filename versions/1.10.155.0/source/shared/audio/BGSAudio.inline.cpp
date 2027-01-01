// The inline functions and templates of headers that the original's compiler wrote out for BGSAudio.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSoundCategory;

#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bstevent.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/setting.h"
#include "bsresource/bsresource.h"
#include "bsresource/bsresourceentrydb.h"
#include "shared/fileio/tesdatahandler.h"
#include "shared/formcomponents/tesform.h"
#include "shared/tesforms/character/bgskeyword.h"
#include "shared/tesforms/gameplay/bgssoundcategory.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/gameplay/tessound.h"

template BGSSoundDescriptorForm * BSBetaDyncast<BGSSoundDescriptorForm *, TESForm *>(TESForm *);
template TESSound * BSBetaDyncast<TESSound *, TESForm *>(TESForm *);
template bool BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::CopyTo<BGSKeyword const *, BSScrapArrayAllocator>(BSTArray<BGSKeyword const *, BSScrapArrayAllocator> &) const;
template BSTEventSink<BSResource::NameFoundEvent>::~BSTEventSink();
template BSTTuple<unsigned int, BGSKeyword const *> const & BSTArray<BSTTuple<unsigned int, BGSKeyword const *>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template unsigned int BSTArray<BGSKeyword const *, BSScrapArrayAllocator>::QAllocSize() const;
