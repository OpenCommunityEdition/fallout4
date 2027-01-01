#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>

// @f4 0x141b27760
// UserEvents::FlagToString   usereventdefines.cpp:18
namespace f4m_141b27770 {
struct Entry {
    int flag; // +0x0
    const char* str; // +0x8
};

extern int DAT_145b5be68;
extern Entry kFlagReferenceMapC[];
extern unsigned char sUnknownFlagC_f[];
extern unsigned char FlagToString_2_destroy_sUnknownFlagC[];
void BSFixedString_ctor(void*, const char*);
void BSFixedString_op_assign(void*, void*);
void BSFixedString_op_shift_left(void*, const char*);
extern "C" int __cdecl atexit(void (*)());

bool UserEvents_FlagToString(int aeFlag, void* arsString)
{
    int initState;
    initState = DAT_145b5be68;
    if ((initState & 1) == 0)
    {
        DAT_145b5be68 = initState | 1;
        BSFixedString_ctor(&sUnknownFlagC_f, "<UNKNOWN>");
        atexit((void (*)())&FlagToString_2_destroy_sUnknownFlagC);
    }
    BSFixedString_op_assign(arsString, &sUnknownFlagC_f);
    bool found = false;
    uint32_t i = 0;
    do
    {
        if (i >= 0xc)
        {
            goto tail_p2;
        }
        found = (kFlagReferenceMapC[i].flag == aeFlag);
        if (found)
        {
            BSFixedString_op_shift_left(arsString, kFlagReferenceMapC[i].str);
        }
        ++i;
    } while (!found);
    tail_p2:
    return found;
}
}   // namespace f4m_141b27770

// @f4 0x142bfd6d0
// `UserEvents::FlagToString'::`2'::`dynamic atexit destructor for 'sUnknownFlagC''
namespace f4m_142bfd6e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUnknownFlagC_f;
void BSFixedString_dtor(void *object);

void FlagToString_2_destroy_sUnknownFlagC_2() { BSFixedString_dtor(&sUnknownFlagC_f); }
}   // namespace f4m_142bfd6e0
