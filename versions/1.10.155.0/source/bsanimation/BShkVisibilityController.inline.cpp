// The inline functions and templates of headers that the original's compiler wrote out for BShkVisibilityController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshknontransformcontroller.h"
#include "bsanimation/bshkvisibilitycontroller.local.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"

template AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>(BSFixedString const &);
template BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>::BSTDerivedCreator();
template AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterCreator<BShkVisibilityController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>();
template AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterFactory<BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>();
template BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>::~BSTDerivedCreator();
template BShkNonTransformController * BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>::Create() const;
template void BSTDerivedCreator<BShkVisibilityController, BShkNonTransformController>::Destroy(BShkNonTransformController const *) const;
