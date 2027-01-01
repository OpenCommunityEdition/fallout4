#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include "BSTArray.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "NiPoint3.h"
#include "BSFixedString.h"
#include <string.h>
#include "BSSpinLock.h"
#include "MemoryManager.h"
#include "BSTArray_inst.h"
#include <utility>
#include <cstdint>

// @f4 0x140f99090
// BSTSingletonSDM<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f990a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459db6a8;
extern SingletonSource DAT_145ad6920;
Singleton* AnimationFileManagerSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_2()
{
    if (!DAT_1459db6a8)
        DAT_1459db6a8 = AnimationFileManagerSingleton_ctor(&DAT_145ad6920);
}
}   // namespace f4m_140f990a0

// @f4 0x140f992e0
// BSTSingletonSDMBase<BSTSDMTraits<AnimationFileManagerSingleton,BSTSingletonSDMOpStaticBuffer<AnimationFileManagerSingleton> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f992f0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1459db6a8;
extern SingletonSource DAT_145ad6920;
Singleton* AnimationFileManagerSingleton_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_3()
{
    if (!DAT_1459db6a8)
        DAT_1459db6a8 = AnimationFileManagerSingleton_ctor(&DAT_145ad6920);
}
}   // namespace f4m_140f992f0
