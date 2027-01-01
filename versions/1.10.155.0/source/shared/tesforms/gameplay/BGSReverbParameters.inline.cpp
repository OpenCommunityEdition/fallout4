// The inline functions and templates of headers that the original's compiler wrote out for BGSReverbParameters.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsmain/setting.h"
#include "shared/fileio/tesfile.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgsreverbparameters.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#ifdef BETAVERSION
#include "bscore/bsstringutilities.h"
#include "bscore/bstarray.h"
#include "bssystem/bsfixedstring.h"
#endif

template bool TESFile::GetChunkDataStruct<BGSReverbParameters::ReverbParams>(BGSReverbParameters::ReverbParams &);
template ConcreteFormFactory<BGSReverbParameters, 138>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSReverbParameters, 138>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::~ConcreteObjectFormFactory();
template ENUM_FORM_ID ConcreteFormFactory<BGSReverbParameters, 138>::GetFormID() const;
template char const * ConcreteFormFactory<BGSReverbParameters, 138>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSReverbParameters, 138, 102, 8>::GetObjectType() const;

#ifdef BETAVERSION
template unsigned int BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::Add<char *>(char *);
template void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::ConstructItems<char *>(unsigned int, unsigned int, char *);
template void BSStringUtilities::Split<BSFixedStringCS, BSTArrayHeapAllocator>(char const *, char const *, BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> &, bool);
template BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::BSTArray();
template BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::~BSTArray();
template unsigned int BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::Add(BSFixedStringCS &&);
template unsigned int BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::AddUninitialized();
template void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::Clear(bool);
template void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::ConstructDefaultItems(unsigned int, unsigned int);
template void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::DestructItems(unsigned int, unsigned int);
template bool BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::SetSize(unsigned int);
#endif
