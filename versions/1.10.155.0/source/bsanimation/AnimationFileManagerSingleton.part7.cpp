#include "f4_common.h"
#include <intrin.h>
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "BSReadWriteLock.h"
#include "BSSpinLock.h"
#include "BSTArray_inst.h"
#include "hkPlanarPrelude.h"
#include "BSFixedString.h"
#include <cstdint>
#include <string.h>
#include "MemoryManager.h"
#include <xmmintrin.h>
#include <locale.h>
#include <windows.h>

// @f4 0x1416aac00
// BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_1416aac10 {
// AnimationFileManagerSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationFileManagerSingleton {
public:
    virtual ~AnimationFileManagerSingleton();
};

extern AnimationFileManagerSingleton* g_1459db6a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>
struct AnimationFileManagerSingletonSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDM::KillSDM()
{
    if (g_1459db6a8) {
        g_1459db6a8->~AnimationFileManagerSingleton();
        g_1459db6a8 = nullptr;
    }
}
}   // namespace f4m_1416aac10

// @f4 0x1416aac30
// BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton> > >::KillSDM   bstsingleton.h:128
namespace f4m_1416aac40 {
// AnimationFileManagerSingleton: the singleton object (destroyed through its virtual destructor).
class AnimationFileManagerSingleton {
public:
    virtual ~AnimationFileManagerSingleton();
};

extern AnimationFileManagerSingleton* g_1459db6a8;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton>>>
struct AnimationFileManagerSingletonSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void AnimationFileManagerSingletonSDMBase::KillSDM()
{
    if (g_1459db6a8) {
        g_1459db6a8->~AnimationFileManagerSingleton();
        g_1459db6a8 = nullptr;
    }
}
}   // namespace f4m_1416aac40
