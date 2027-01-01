// The inline functions and templates of headers that the original's compiler wrote out for AnimationFileManagerSingleton.cpp, because its code used them.
// Once the code there uses them itself, their lines can go.
class __declspec(dllexport) IAnimationClipLoaderSingleton;

#include "bsanimation/animationfilemanagersingleton.h"
#include "bscore/bstsingleton.h"
#include "havok/source/behavior/behavior/generator/clip/ianimationcliploadersingleton.h"

template BSTSingletonSDM<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer>::BSTSingletonSDM<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>();
template BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>::BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>();
template BSTSingletonSDM<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer>::~BSTSingletonSDM<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer>();
template BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::~BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>();
template BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>::~BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>();
template void BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>::Destroy(AnimationFileManagerSingleton *);
template void BSTSingletonSDM<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer>::KillSDM();
template void BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton, BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>::KillSDM();
