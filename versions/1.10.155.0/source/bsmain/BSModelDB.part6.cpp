#include "f4_common.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "NiRefObject.h"
#include <type_traits>
#include <atomic>
#include "MemoryManager.h"
#include "Setting.h"
#include <new>
#include <stdlib.h>

// @f4 0x141c91040
// BSTSingletonSDM<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_141c91050 {
extern unsigned char DAT_145e4fce0[];
extern void* DAT_1458cd0a0;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDM_InitSDM()
{
    if (DAT_1458cd0a0 == 0)
    {
        DAT_1458cd0a0 = BSResource_EntryDB_ctor(DAT_145e4fce0);
    }
}
}   // namespace f4m_141c91050

// @f4 0x141c91070
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSModelDB::DBTraits> > > >::InitSDM   bstsingleton.h:101
namespace f4m_141c91080 {
extern unsigned char DAT_145e4fce0[];
extern void* DAT_1458cd0a0;
void* BSResource_EntryDB_ctor(void*);

void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_1458cd0a0 == 0)
    {
        DAT_1458cd0a0 = BSResource_EntryDB_ctor(DAT_145e4fce0);
    }
}
}   // namespace f4m_141c91080

// @f4 0x141c910a0
// BSTSingletonSDM<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_141c910b0 {
// BSResource::EntryDB<BSModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSModelDB_DBTraits();
};

extern BSResource_EntryDBBSModelDB_DBTraits* g_1458cd0a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer>
struct BSResource_EntryDBBSModelDB_DBTraitsSDM {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSModelDB_DBTraitsSDM::KillSDM()
{
    if (g_1458cd0a0) {
        g_1458cd0a0->~BSResource_EntryDBBSModelDB_DBTraits();
        g_1458cd0a0 = nullptr;
    }
}
}   // namespace f4m_141c910b0

// @f4 0x141c910d0
// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSModelDB::DBTraits> > > >::KillSDM   bstsingleton.h:128
namespace f4m_141c910e0 {
// BSResource::EntryDB<BSModelDB::DBTraits>: the singleton object (destroyed through its virtual destructor).
class BSResource_EntryDBBSModelDB_DBTraits {
public:
    virtual ~BSResource_EntryDBBSModelDB_DBTraits();
};

extern BSResource_EntryDBBSModelDB_DBTraits* g_1458cd0a0;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<BSResource::EntryDB<BSModelDB::DBTraits>,BSTSingletonSDMOpStaticBuffer<BSResource::EntryDB<BSModelDB::DBTraits>>>>
struct BSResource_EntryDBBSModelDB_DBTraitsSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void BSResource_EntryDBBSModelDB_DBTraitsSDMBase::KillSDM()
{
    if (g_1458cd0a0) {
        g_1458cd0a0->~BSResource_EntryDBBSModelDB_DBTraits();
        g_1458cd0a0 = nullptr;
    }
}
}   // namespace f4m_141c910e0
