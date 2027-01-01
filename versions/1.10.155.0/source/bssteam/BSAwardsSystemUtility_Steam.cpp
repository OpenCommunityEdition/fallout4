#include "f4_common.h"
#include <string.h>
#include <new>
#include <intrin.h>
#include "hkPlanarPrelude.h"

// @f4 0x141481630
// BSAwardsSystemUtility::QInstance   bsawardssystemutility_steam.cpp:17
namespace f4m_141481640 {
extern int DAT_145adf918;
extern unsigned char stawardsSystemUtility_f[];
void BSSteamAwardsSystemUtility_ctor(void*);
void atexit_f(void (*)());
void QInstance_2_destroy_stawardsSystemUtility();

void* BSAwardsSystemUtility_QInstance()
{
    if ((DAT_145adf918 & 1) == 0)
    {
        DAT_145adf918 = DAT_145adf918 | 1;
        BSSteamAwardsSystemUtility_ctor(stawardsSystemUtility_f);
        atexit_f(QInstance_2_destroy_stawardsSystemUtility);
    }
    return stawardsSystemUtility_f;
}
}   // namespace f4m_141481640

// @f4 0x142bfbe60
// `BSAwardsSystemUtility::QInstance'::`2'::`dynamic atexit destructor for 'stawardsSystemUtility''
namespace f4m_142bfbe70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char stawardsSystemUtility_f;
void BSAwardsSystemUtility_dtor(void *object);

void QInstance_2_destroy_stawardsSystemUtility() { BSAwardsSystemUtility_dtor(&stawardsSystemUtility_f); }
}   // namespace f4m_142bfbe70
