// The inline functions and templates of headers that the original's compiler wrote out for BShkNonTransformController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshknontransformcontroller.h"
#include "bscore/bsthashmap.h"
#include "bscore/bstscattertable.h"
#include "bscore/bstsingleton.h"
#include "bscore/bststatichashmap.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "gamebryo/corelibs/nimain/nirefobject.h"
#include "gamebryo/corelibs/nimain/nismartpointer.h"

template <class Function, Function pFunction>
struct Emit {
    static Function pAddress;
};
template <class Function, Function pFunction>
Function Emit<Function, pFunction>::pAddress = pFunction;

template bool BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BShkNonTransformController> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAt<IBSTCreator<BShkNonTransformController> const *>(BSTScatterTableEntry<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &, IBSTCreator<BShkNonTransformController> const *&) const;
template bool NiPointer<NiRefObject>::operator!=(NiRefObject *) const;
template struct Emit<void (BShkNonTransformController::ConstructionInfo::*)(), &BShkNonTransformController::ConstructionInfo::ClearStrings>;
template BShkNonTransformController * BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>::Create(BSFixedString const &);
template bool BSTHashMapBase<BSTHashMapTraits<BSFixedString, IBSTCreator<BShkNonTransformController> const *, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BShkNonTransformController> const *, 32, ::BSTScatterTableDefaultHashPolicy>::ScatterTableType<BSFixedString, IBSTCreator<BShkNonTransformController> const *>>>::GetAt(BSFixedString const &, IBSTCreator<BShkNonTransformController> const *&) const;
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BShkNonTransformController> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAt(BSTScatterTableEntry<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int, BSFixedString const &) const;
template bool BSTScatterTableBase<BSTScatterTableTraits<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BShkNonTransformController> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::GetAtImpl(BSFixedString const &, IBSTCreator<BShkNonTransformController> const *&) const;
template IBSTCreator<BShkNonTransformController> const * BSTFactoryManager<BSFixedString, IBSTCreator<BShkNonTransformController>, 32, ::BSTSingletonImplicit>::GetFactory(BSFixedString const &);
template BSTScatterTableEntry<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage> const * BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<BSFixedString>, BSTStaticHashMapBase<BSFixedString, IBSTCreator<BShkNonTransformController> const *, 32, ::BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage>>, 32>>::HashToEntry(BSTScatterTableEntry<BSFixedString, IBSTCreator<BShkNonTransformController> const *, ::BSTScatterTableDefaultKVStorage> const *, unsigned int) const;
