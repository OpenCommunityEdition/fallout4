#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <new>
#include <stdint.h>
#include "Setting.h"
#include <memory>

// @f4 0x14126cc70
// UserEvents::QMultiActivateA   usereventdefines.h:137
namespace f4m_14126cc80 {
extern int DAT_145adb618;
extern unsigned char DAT_145adb610[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateA_2_destroy_MultiActivateAStr();

void* UserEvents_QMultiActivateA()
{
    if ((DAT_145adb618 & 1) == 0)
    {
        DAT_145adb618 = DAT_145adb618 | 1;
        BSFixedString_ctor(DAT_145adb610, "MultiActivateA");
        atexit_f(QMultiActivateA_2_destroy_MultiActivateAStr);
    }
    return DAT_145adb610;
}
}   // namespace f4m_14126cc80

// @f4 0x14126ccd0
// UserEvents::QMultiActivateB   usereventdefines.h:138
namespace f4m_14126cce0 {
extern int DAT_145adb628;
extern unsigned char DAT_145adb620[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateB_2_destroy_MultiActivateBStr();

void* UserEvents_QMultiActivateB()
{
    if ((DAT_145adb628 & 1) == 0)
    {
        DAT_145adb628 = DAT_145adb628 | 1;
        BSFixedString_ctor(DAT_145adb620, "MultiActivateB");
        atexit_f(QMultiActivateB_2_destroy_MultiActivateBStr);
    }
    return DAT_145adb620;
}
}   // namespace f4m_14126cce0

// @f4 0x14126cd30
// UserEvents::QMultiActivateX   usereventdefines.h:139
namespace f4m_14126cd40 {
extern int DAT_145adb638;
extern unsigned char DAT_145adb630[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateX_2_destroy_MultiActivateXStr();

void* UserEvents_QMultiActivateX()
{
    if ((DAT_145adb638 & 1) == 0)
    {
        DAT_145adb638 = DAT_145adb638 | 1;
        BSFixedString_ctor(DAT_145adb630, "MultiActivateX");
        atexit_f(QMultiActivateX_2_destroy_MultiActivateXStr);
    }
    return DAT_145adb630;
}
}   // namespace f4m_14126cd40

// @f4 0x14126cd90
// UserEvents::QMultiActivateY   usereventdefines.h:140
namespace f4m_14126cda0 {
extern int DAT_145adb648;
extern unsigned char DAT_145adb640[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QMultiActivateY_2_destroy_MultiActivateYStr();

void* UserEvents_QMultiActivateY()
{
    if ((DAT_145adb648 & 1) == 0)
    {
        DAT_145adb648 = DAT_145adb648 | 1;
        BSFixedString_ctor(DAT_145adb640, "MultiActivateY");
        atexit_f(QMultiActivateY_2_destroy_MultiActivateYStr);
    }
    return DAT_145adb640;
}
}   // namespace f4m_14126cda0
