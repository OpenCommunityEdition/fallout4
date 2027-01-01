// The inline functions and templates of headers that the original's compiler wrote out for BGSSoundDescriptorForm.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) BGSSoundDescriptor;
class __declspec(dllexport) BSISoundDescriptor;

#include "bsaudio/bsisounddescriptor.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstset.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "shared/formcomponents/tesform.h"
#include "shared/formcomponents/tesformdef.h"
#include "shared/tesforms/gameplay/bgssounddescriptor.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.h"
#include "shared/tesforms/objects/tesobjectdef.h"
#ifdef BETAVERSION
#include "shared/misc/bgsjsonutil.h"
#include "shared/tesforms/gameplay/bgssounddescriptorform.local.h"
#endif

template bool BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, 8, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt<IBSTCreator<BGSSoundDescriptor> const *>(BSTScatterTableEntry<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &, IBSTCreator<BGSSoundDescriptor> const *&) const;
template ConcreteFormFactory<BGSSoundDescriptorForm, 132>::ConcreteFormFactory(char const *);
template ConcreteObjectFormFactory<BGSSoundDescriptorForm, 132, 94, 8>::ConcreteObjectFormFactory(char const *);
template ConcreteFormFactory<BGSSoundDescriptorForm, 132>::~ConcreteFormFactory();
template ConcreteObjectFormFactory<BGSSoundDescriptorForm, 132, 94, 8>::~ConcreteObjectFormFactory();
template BGSSoundDescriptor * BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>::Create(unsigned int const &);
template void BSTCreateFactoryManager<unsigned int, BGSSoundDescriptor, 8>::Destroy(unsigned int const &, BGSSoundDescriptor const *);
template bool BSTHashMapBase<BSTHashMapTraits<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, BSTStaticHashMapBase<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, 8, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<unsigned int, IBSTCreator<BGSSoundDescriptor> const *>>>::GetAt(unsigned int const &, IBSTCreator<BGSSoundDescriptor> const *&) const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, 8, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAt(BSTScatterTableEntry<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, unsigned int const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, 8, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::GetAtImpl(unsigned int const &, IBSTCreator<BGSSoundDescriptor> const *&) const;
template IBSTCreator<BGSSoundDescriptor> const * BSTFactoryManager<unsigned int, IBSTCreator<BGSSoundDescriptor>, 8, ::BSTSingletonImplicit>::GetFactory(unsigned int const &);
template ENUM_FORM_ID ConcreteFormFactory<BGSSoundDescriptorForm, 132>::GetFormID() const;
template char const * ConcreteFormFactory<BGSSoundDescriptorForm, 132>::GetFormName() const;
template OBJECT_CATEGORY_TYPE ConcreteObjectFormFactory<BGSSoundDescriptorForm, 132, 94, 8>::GetObjectCategory() const;
template char const * ConcreteObjectFormFactory<BGSSoundDescriptorForm, 132, 94, 8>::GetObjectName() const;
template OBJECT_TYPE ConcreteObjectFormFactory<BGSSoundDescriptorForm, 132, 94, 8>::GetObjectType() const;
template BSTScatterTableEntry<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>, BSTStaticHashMapBase<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, 8, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage>>, 8>>::HashToEntry(BSTScatterTableEntry<unsigned int, IBSTCreator<BGSSoundDescriptor> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
