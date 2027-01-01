#include "f4_common.h"
#include <intrin.h>

// @f4 0x1427b6740
// BSPrecomputedVisibility::BSVisDB::InitSDM   bsvisdb.cpp:76
namespace f4m_1427b6750 {
extern __declspec(thread) uint32_t etMemContextS;

struct Scope1427b6750 {
    Scope1427b6750(uint32_t a_type) : saved(etMemContextS) { etMemContextS = a_type; }
    ~Scope1427b6750() { etMemContextS = saved; }
    uint32_t saved;
};

struct EntryDB1427b6750 {
    void* vtbl;
    uint8_t pad8[0xf8];
    void* root;
};

extern EntryDB1427b6750* DAT_145975e20;
extern uint32_t DAT_14671ed74;
extern char DAT_14671ed80[];
EntryDB1427b6750* BSResource_EntryDB_ctor(void*);
void BSResource_GetLocationRoot(void** out, bool flag);
void BSResource_RegisterDBForExtension(uint32_t id, EntryDB1427b6750* db);

static inline void Help_1()
{
    if (!DAT_145975e20)
        DAT_145975e20 = BSResource_EntryDB_ctor(DAT_14671ed80);
}

void BSPrecomputedVisibility_BSVisDB_InitSDM()
{
    Scope1427b6750 scope(9);
    void* root = 0;
    Help_1();
    BSResource_GetLocationRoot(&root, false);
    DAT_145975e20->root = root;
    BSResource_RegisterDBForExtension(DAT_14671ed74, DAT_145975e20);
}
}   // namespace f4m_1427b6750
