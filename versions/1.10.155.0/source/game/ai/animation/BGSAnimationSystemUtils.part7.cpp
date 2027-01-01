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

// @f4 0x140f990f0
// BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f99100 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59060;
extern SingletonSource DAT_145ad6950;
Singleton* BSAlignBoneModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_4()
{
    if (!DAT_145a59060)
        DAT_145a59060 = BSAlignBoneModifierInterface_ctor(&DAT_145ad6950);
}
}   // namespace f4m_140f99100

// @f4 0x140f99120
// BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140f99130 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6900;
extern SingletonSource DAT_145ad6940;
Singleton* BSDirectAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_5()
{
    if (!DAT_145ad6900)
        DAT_145ad6900 = BSDirectAtModifierInterface_ctor(&DAT_145ad6940);
}
}   // namespace f4m_140f99130

// @f4 0x140f99340
// BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f99350 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145a59060;
extern SingletonSource DAT_145ad6950;
Singleton* BSAlignBoneModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_5()
{
    if (!DAT_145a59060)
        DAT_145a59060 = BSAlignBoneModifierInterface_ctor(&DAT_145ad6950);
}
}   // namespace f4m_140f99350

// @f4 0x140f99370
// BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface> > >::InitSDM   bstsingleton.h:101
namespace f4m_140f99380 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_145ad6900;
extern SingletonSource DAT_145ad6940;
Singleton* BSDirectAtModifierInterface_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_6()
{
    if (!DAT_145ad6900)
        DAT_145ad6900 = BSDirectAtModifierInterface_ctor(&DAT_145ad6940);
}
}   // namespace f4m_140f99380

// @f4 0x140f996a0
// BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140f996b0 {
// BSAlignBoneModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSAlignBoneModifierInterface {
public:
    virtual ~BSAlignBoneModifierInterface();
};

extern BSAlignBoneModifierInterface* g_145a59060;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSAlignBoneModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDM::KillSDM()
{
    if (g_145a59060) {
        g_145a59060->~BSAlignBoneModifierInterface();
        g_145a59060 = nullptr;
    }
}
}   // namespace f4m_140f996b0

// @f4 0x140f996d0
// BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140f996e0 {
// BSDirectAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSDirectAtModifierInterface {
public:
    virtual ~BSDirectAtModifierInterface();
};

extern BSDirectAtModifierInterface* g_145ad6900;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer>
struct BSDirectAtModifierInterfaceSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDM::KillSDM()
{
    if (g_145ad6900) {
        g_145ad6900->~BSDirectAtModifierInterface();
        g_145ad6900 = nullptr;
    }
}
}   // namespace f4m_140f996e0

// @f4 0x140f99820
// BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140f99830 {
// BSAlignBoneModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSAlignBoneModifierInterface {
public:
    virtual ~BSAlignBoneModifierInterface();
};

extern BSAlignBoneModifierInterface* g_145a59060;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSAlignBoneModifierInterface,BSTSingletonSDMOpStaticBuffer<BSAlignBoneModifierInterface>>>
struct BSAlignBoneModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSAlignBoneModifierInterfaceSDMBase::KillSDM()
{
    if (g_145a59060) {
        g_145a59060->~BSAlignBoneModifierInterface();
        g_145a59060 = nullptr;
    }
}
}   // namespace f4m_140f99830

// @f4 0x140f99850
// BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface> > >::KillSDM   bstsingleton.h:128
namespace f4m_140f99860 {
// BSDirectAtModifierInterface: the singleton object (destroyed through its virtual destructor).
class BSDirectAtModifierInterface {
public:
    virtual ~BSDirectAtModifierInterface();
};

extern BSDirectAtModifierInterface* g_145ad6900;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSDirectAtModifierInterface,BSTSingletonSDMOpStaticBuffer<BSDirectAtModifierInterface>>>
struct BSDirectAtModifierInterfaceSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSDirectAtModifierInterfaceSDMBase::KillSDM()
{
    if (g_145ad6900) {
        g_145ad6900->~BSDirectAtModifierInterface();
        g_145ad6900 = nullptr;
    }
}
}   // namespace f4m_140f99860
