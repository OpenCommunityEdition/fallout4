// The inline functions and templates of headers that the original's compiler wrote out for BGShkMatFadeController.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
#include "bsanimation/bshknontransformcontroller.h"
#include "bssystem/bsfixedstring.h"
#include "bssystem/bstcreatefactory.h"
#include "bssystem/bstfactory.h"
#include "game/ai/animation/bgshkmatfadecontroller.local.h"

template AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>(BSFixedString const &);
template AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>(BSFixedString const &);
template BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::BSTDerivedCreator();
template AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterCreator<BGShkMatFadeController, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>();
template AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>::~AutoRegisterFactory<BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>, BSTCreateFactoryManager<BSFixedString, BShkNonTransformController, 32>>();
template BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::~BSTDerivedCreator();
template void BSTDerivedCreator<BGShkMatFadeController, BShkNonTransformController>::Destroy(BShkNonTransformController const *) const;
