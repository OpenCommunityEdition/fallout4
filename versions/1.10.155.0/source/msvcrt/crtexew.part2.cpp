#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <excpt.h>
#include <exception>
#include <windows.h>
#include <stdint.h>

// @f4 0x142936f80
// pre_cpp_init   crtexe.c:285
namespace f4m_142936f90 {
struct Tag {};
extern unsigned char RTC_Terminate[];
extern unsigned char imp_getmainargs[];
extern unsigned char argc[];
extern unsigned char argret[];
extern unsigned char argv[];
extern unsigned char envp[];
extern unsigned char startinfo[];
extern unsigned char dowildcard[];
extern unsigned char newmode[];
void atexit_f(__int64);
void amsg_exit(int);

void pre_cpp_init_f(Tag)
{
    __int64 v1001;
    unsigned int v1015;
    unsigned int v1016;
    __int64 v1017;
    __int64 v1018;
    __int64 v1019;
    __int64 v1020;
    unsigned int v1025;
    unsigned int v1034;
    v1001 = (__int64)((__int64)RTC_Terminate);
    atexit_f((__int64)(v1001));
    v1015 = (unsigned int)((int)(*(int*)newmode));
    v1016 = (unsigned int)((int)(*(int*)dowildcard));
    *(int*)startinfo = (int)(v1015);
    v1017 = (__int64)((__int64)startinfo);
    v1018 = (__int64)((__int64)envp);
    v1019 = (__int64)((__int64)argv);
    v1020 = (__int64)((__int64)argc);
    v1025 = (int)((int (*)(__int64, __int64, __int64, int, __int64))((__int64)(*(__int64*)imp_getmainargs)))((__int64)(v1020), (__int64)(v1019), (__int64)(v1018), (int)((int)(v1016)), (__int64)(v1017));
    *(int*)argret = (int)(v1025);
    if ((int)(v1025) < (int)0) {
        v1034 = (unsigned int)((int)8);
        amsg_exit((int)((int)(v1034)));
    }
    return;
}
}   // namespace f4m_142936f90

// @f4 0x142936ff0
// WinMainCRTStartup   crtexe.c:367
namespace f4m_142937000 {
// src: reasoned name

void security_init_cookie();
void* tmainCRTStartup();

void* WinMainCRTStartup_f()
{
    security_init_cookie();
    return tmainCRTStartup();
}
}   // namespace f4m_142937000
