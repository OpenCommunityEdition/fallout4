// The inline functions and templates of headers that the original's compiler wrote out for BGSMod_Template.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
namespace BGSMod { class __declspec(dllexport) Container; }
namespace BGSMod { namespace Template { class __declspec(dllexport) Item; } }
namespace BSStreamer { class __declspec(dllexport) ScrapAllocator; }
namespace BGSMod { namespace Template { class __declspec(dllexport) Items; } }
class __declspec(dllexport) TESFile;
class __declspec(dllexport) TESFullName;
class __declspec(dllexport) BGSKeyword;
#ifdef BETAVERSION
namespace BGSMod { namespace Property { class __declspec(dllexport) InterpValue; } }
class __declspec(dllexport) TESBoundObject;
namespace BGSMod { namespace Property { class __declspec(dllexport) Mod; } }
namespace BGSMod { namespace Attachment { class __declspec(dllexport) Mod; } }
#endif

#include <new>
#include "bsanimation/bshkbhkxdb.h"
#include "bsanimation/bssubgraphdatatypes.h"
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bstarrayalg.h"
#include "bscore/bsttuple.h"
#include "bsmain/bsmodeldb.h"
#include "bsmain/bsqueuedresourcecollection.h"
#include "bsmain/bsstatictrishapedb.h"
#include "bsresource/bsresourceentrydb.h"
#include "bsresource/bsresourcestreamer.h"
#include "bssystem/bsbasicstreamer.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/bgsmod_container.h"
#include "shared/formcomponents/bgsmod_template.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesfullname.h"
#include "shared/formcomponents/tesleveledlist.h"
#include "shared/tesforms/character/bgskeyword.h"
#ifdef BETAVERSION
#include "shared/extradata/bgsobjectinstanceextra.h"
#include "shared/tesforms/objects/bgsmod_object.h"
#include "shared/tesforms/objects/bgsmod_property.h"
#include "shared/tesforms/objects/tesobject.h"
#endif

template BSStreamer::BaseT<BSStreamer::ScrapAllocator> const & BSStreamer::BaseT<BSStreamer::ScrapAllocator>::operator>><unsigned short>(unsigned short &) const;
template void BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::ConstructItems<BGSMod::Template::Item *const &>(unsigned int, unsigned int, BGSMod::Template::Item *const &);
template bool TESFile::GetChunkData<unsigned int>(unsigned int &);
template BGSMod::Template::Items * TESForm::GetFormComponentT<BGSMod::Template::Items>();
template unsigned int & RandomElement<unsigned int, BSScrapArrayAllocator>(BSTArray<unsigned int, BSScrapArrayAllocator> &);
template BSTArrayConstIterator<BGSMod::Template::Item *>::BSTArrayConstIterator(BGSMod::Template::Item *const *);
template BSTArrayIterator<BGSMod::Template::Item *>::BSTArrayIterator(BGSMod::Template::Item **);
template BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::~BSTArray();
template BSTArrayConstIterator<BGSMod::Template::Item *>::~BSTArrayConstIterator();
template BSTArrayIterator<BGSMod::Template::Item *>::~BSTArrayIterator();
template BSStreamer::BaseT<BSStreamer::ScrapAllocator>::~BaseT();
template bool BSTArrayConstIterator<BGSMod::Template::Item *>::operator!=(BSTArrayConstIterator<BGSMod::Template::Item *> const &) const;
template BGSMod::Template::Item *& BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::operator[](unsigned int);
template BSTTuple<BGSKeyword *, unsigned int> const & BSTArray<BSTTuple<BGSKeyword *, unsigned int>, BSScrapArrayAllocator>::operator[](unsigned int) const;
template BGSMod::Template::Item *& BSTArrayIterator<BGSMod::Template::Item *>::operator*() const;
template BSTArrayIterator<BGSMod::Template::Item *> & BSTArrayIterator<BGSMod::Template::Item *>::operator++();
template unsigned int BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::Add(BGSMod::Template::Item *const &);
template unsigned int BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template void BSStreamer::BaseT<BSStreamer::ScrapAllocator>::Reset();
template bool BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::SetAllocSize(unsigned int);
template void BSStreamer::BaseT<BSStreamer::ScrapAllocator>::SetVersion(unsigned short);
template BSTArrayIterator<BGSMod::Template::Item *> BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::begin();
template BSTArrayIterator<BGSMod::Template::Item *> BSTArray<BGSMod::Template::Item *, BSTArrayHeapAllocator>::end();

#ifdef BETAVERSION
template void BSTArray<char, BSScrapArrayAllocator>::ConstructItems<char const &>(unsigned int, unsigned int, char const &);
template char && std::move<char &>(char &);
template BSScrapArray<char>::BSScrapArray(unsigned int);
template BSTArray<char, BSScrapArrayAllocator>::BSTArray(unsigned int);
template BSTArray<char, BSScrapArrayAllocator>::~BSTArray();
template char & BSTArray<char, BSScrapArrayAllocator>::operator[](unsigned int);
template unsigned int BSTArray<char, BSScrapArrayAllocator>::Add(char &&);
template unsigned int BSTArray<char, BSScrapArrayAllocator>::AddUninitialized();
template void BSTArray<char, BSScrapArrayAllocator>::Clear(bool);
template void BSTArray<char, BSScrapArrayAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<char, BSScrapArrayAllocator>::InitialReserve(unsigned int);
template bool BSTArray<char, BSScrapArrayAllocator>::Insert(unsigned int, char const &);
template bool BSTArray<char, BSScrapArrayAllocator>::InsertUninitialized(unsigned int);
#endif

// Constructors, destructors and virtual functions of nested classes: compiled because they are called here without inlining.
#pragma inline_depth(0)
void EmitCall1(void *p) { ::new (p) BGSMod::Template::Item::Data(); }
void EmitCall2(BGSMod::Template::Item::Data *p) { p->BGSMod::Template::Item::Data::~Data(); }
#pragma inline_depth()
