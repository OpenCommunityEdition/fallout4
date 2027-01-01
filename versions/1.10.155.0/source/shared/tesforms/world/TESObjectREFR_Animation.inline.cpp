// The inline functions and templates of headers that the original's compiler wrote out for TESObjectREFR_Animation.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IAnimationStreamRead;
class __declspec(dllexport) IAnimationStreamWrite;
class __declspec(dllexport) NiControllerSequence;
class __declspec(dllexport) BSIRagdollDriver;
class __declspec(dllexport) NiAVObject;

#include "bsanimation/bsanimationstream.h"
#include "bsanimation/bsiragdolldriver.h"
#include "bscore/bsscraparray.h"
#include "bscore/bsstring.h"
#include "bscore/bstarray.h"
#include "bscore/bstsingleton.h"
#include "gamebryo/corelibs/nianimation/nicontrollersequence.h"
#include "gamebryo/corelibs/nimain/niavobject.h"
#include "shared/animation/bgsfootikraycastinterfacedb.h"

template void BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::ConstructItems<BSStaticStringT<260> const &>(unsigned int, unsigned int, BSStaticStringT<260> const &);
template bool IAnimationStreamRead::Read<bool>(bool &);
template bool IAnimationStreamWrite::Write<bool>(bool const &);
template BSScrapArray<BSStaticStringT<260>>::BSScrapArray<BSStaticStringT<260>>();
template BSStaticStringT<260>::BSStaticStringT(BSStaticStringT<260> const &);
template BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>();
template BSTArrayConstIterator<BSStaticStringT<260>>::BSTArrayConstIterator(BSStaticStringT<260> const *);
template BSTArrayIterator<BSStaticStringT<260>>::BSTArrayIterator(BSStaticStringT<260> *);
template BSTArrayConstIterator<BSStaticStringT<260>>::~BSTArrayConstIterator<BSStaticStringT<260>>();
template BSTArrayIterator<BSStaticStringT<260>>::~BSTArrayIterator<BSStaticStringT<260>>();
template bool BSTArrayConstIterator<BSStaticStringT<260>>::operator!=(BSTArrayConstIterator<BSStaticStringT<260>> const &) const;
template BSStaticStringT<260> & BSTArrayIterator<BSStaticStringT<260>>::operator*() const;
template BSTArrayIterator<BSStaticStringT<260>> & BSTArrayIterator<BSStaticStringT<260>>::operator++();
template unsigned int BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::Add(BSStaticStringT<260> const &);
template BGSFootIkRaycastInterfaceDB & BSTSingletonSDM<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer>::QInstance();
template BGSFootIkRaycastInterfaceDB & BSTSingletonSDMBase<BSTSDMTraits<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer<BGSFootIkRaycastInterfaceDB>>>::QInstance();
template BGSFootIkRaycastInterfaceDB *& BSTSingletonSDMBase<BSTSDMTraits<BGSFootIkRaycastInterfaceDB, BSTSingletonSDMOpStaticBuffer<BGSFootIkRaycastInterfaceDB>>>::QInstancePtr();
template BSTArrayIterator<BSStaticStringT<260>> BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::begin();
template BSTArrayIterator<BSStaticStringT<260>> BSTArray<BSStaticStringT<260>, BSScrapArrayAllocator>::end();
