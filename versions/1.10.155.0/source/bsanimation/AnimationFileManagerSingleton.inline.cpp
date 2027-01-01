// The inline functions and templates of headers that the original's compiler wrote out for AnimationFileManagerSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IAnimationClipLoaderSingleton;
class __declspec(dllexport) hkbAnimationBindingWithTriggers;

#include "havok/source/animation/animation/animation/hkaanimationbinding.h"
#include "havok/source/behavior/behavior/character/hkbanimationbindingset.h"
#include "havok/source/behavior/behavior/generator/clip/ianimationcliploadersingleton.h"
#include "havok/source/common/base/types/hkrefptr.h"
#ifdef BETAVERSION
#include "bscore/bsscraparray.h"
#include "bscore/bstarray.h"
#include "bscore/bsttuple.h"
#include "bssystem/bsfixedstring.h"
#endif

template hkRefPtr<hkbAnimationBindingWithTriggers>::hkRefPtr(hkRefPtr<hkbAnimationBindingWithTriggers> const &);
template hkRefPtr<hkbAnimationBindingWithTriggers>::hkRefPtr(hkbAnimationBindingWithTriggers *);
template hkRefPtr<hkbAnimationBindingWithTriggers>::hkRefPtr<hkbAnimationBindingWithTriggers>();
template hkRefPtr<hkbAnimationBindingWithTriggers>::~hkRefPtr<hkbAnimationBindingWithTriggers>();
template void hkRefPtr<hkaAnimationBinding>::operator=(hkaAnimationBinding *);
template void hkRefPtr<hkbAnimationBindingWithTriggers>::operator=(hkRefPtr<hkbAnimationBindingWithTriggers> const &);
template void hkRefPtr<hkbAnimationBindingWithTriggers>::operator=(hkbAnimationBindingWithTriggers *);
template hkbAnimationBindingWithTriggers * hkRefPtr<hkbAnimationBindingWithTriggers>::operator->() const;
template void hkRefPtr<hkbAnimationBindingWithTriggers>::setAndDontIncrementRefCount(hkbAnimationBindingWithTriggers *);
template hkbAnimationBindingWithTriggers * hkRefPtr<hkbAnimationBindingWithTriggers>::val() const;

#ifdef BETAVERSION
template unsigned int BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::Add<BSFixedString const &, BSFixedString const &>(BSFixedString const &, BSFixedString const &);
template void BSTArray<BSTTuple<BSFixedString, BSFixedString>, BSScrapArrayAllocator>::ConstructItems<BSFixedString const &, BSFixedString const &>(unsigned int, unsigned int, BSFixedString const &, BSFixedString const &);
#endif
