#include "f4_common.h"
#include <stdint.h>
#include <windows.h>

// @f4 0x142adf6e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142adf6f0 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142adf6f0

// @f4 0x142adf6f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142adf700 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142adf700

// @f4 0x142adf710
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142adf720 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142adf720

// @f4 0x142adf730
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142adf740 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142adf740

// @f4 0x142adf740
// `anonymous namespace'::`dynamic initializer for 'HktExtensionSC''   bshkbhkxdb.cpp:41
namespace f4m_142adf750 {
class BSFixedString;

extern BSFixedString HktExtensionSC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_HktExtensionSC();
extern int atexit_f(void (*cleanup)());

void init_HktExtensionSC()
{
    BSFixedString_ctor(&HktExtensionSC_f, ".hkt");
    atexit_f(destroy_HktExtensionSC);
}
}   // namespace f4m_142adf750

// @f4 0x142adf770
// BShkbHkxDB::`dynamic initializer for 'HktID''   bshkbhkxdb.cpp:194
namespace f4m_142adf780 {
extern unsigned char HktExtensionSC_f[];
extern unsigned char HktID_f[];

void* BSFixedString_QString(void*);
void BSResource_ID_ctor(void*, void*);

void BShkbHkxDB_init_HktID()
{
    BSResource_ID_ctor(HktID_f, BSFixedString_QString(HktExtensionSC_f));
}
}   // namespace f4m_142adf780

// @f4 0x142adf7a0
// `anonymous namespace'::`dynamic initializer for 'HkxExtensionSC''   bshkbhkxdb.cpp:40
namespace f4m_142adf7b0 {
class BSFixedString;

extern BSFixedString HkxExtensionSC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_HkxExtensionSC();
extern int atexit_f(void (*cleanup)());

void init_HkxExtensionSC()
{
    BSFixedString_ctor(&HkxExtensionSC_f, ".hkx");
    atexit_f(destroy_HkxExtensionSC);
}
}   // namespace f4m_142adf7b0

// @f4 0x142adf7d0
// BShkbHkxDB::`dynamic initializer for 'HkxID''   bshkbhkxdb.cpp:191
namespace f4m_142adf7e0 {
extern unsigned char HkxExtensionSC_f[];
extern unsigned char HkxID_f[];

void* BSFixedString_QString(void*);
void BSResource_ID_ctor(void*, void*);

void BShkbHkxDB_init_HkxID()
{
    BSResource_ID_ctor(HkxID_f, BSFixedString_QString(HkxExtensionSC_f));
}
}   // namespace f4m_142adf7e0

// @f4 0x142adf800
// `anonymous namespace'::`dynamic initializer for 'ProjecthkxDBDataName''   bshkbhkxdb.cpp:44
namespace f4m_142adf810 {
class BSFixedString;
extern BSFixedString ProjecthkxDBDataName_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_ProjecthkxDBDataName();
int atexit_f(void (*cleanup)());

// src: reasoned from the "ProjecthkxDBData" string literal.
void InitializeProjecthkxDBDataFixedString()
{
    BSFixedString_ctor(&ProjecthkxDBDataName_f, "ProjecthkxDBData");
    atexit_f(destroy_ProjecthkxDBDataName);
}
}   // namespace f4m_142adf810

// @f4 0x142adf830
// `anonymous namespace'::`dynamic initializer for 'TxtExtensionSC''   bshkbhkxdb.cpp:42
namespace f4m_142adf840 {
class BSFixedString;

extern BSFixedString TxtExtensionSC_f;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TxtExtensionSC();
extern int atexit_f(void (*cleanup)());

void init_TxtExtensionSC()
{
    BSFixedString_ctor(&TxtExtensionSC_f, ".txt");
    atexit_f(destroy_TxtExtensionSC);
}
}   // namespace f4m_142adf840

// @f4 0x142adf860
// BShkbHkxDB::`dynamic initializer for 'TxtID''   bshkbhkxdb.cpp:192
namespace f4m_142adf870 {
extern unsigned char TxtExtensionSC_f[];
extern unsigned char TxtID_f[];

void* BSFixedString_QString(void*);
void BSResource_ID_ctor(void*, void*);

void BShkbHkxDB_init_TxtID()
{
    BSResource_ID_ctor(TxtID_f, BSFixedString_QString(TxtExtensionSC_f));
}
}   // namespace f4m_142adf870

// @f4 0x142adf890
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142adf8a0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142adf8a0

// @f4 0x142adf8b0
// `anonymous namespace'::`dynamic initializer for 'hkxDBDataName''   bshkbhkxdb.cpp:43
namespace f4m_142adf8c0 {
class BSFixedString;
extern BSFixedString hkxDBDataName_f;

void BSFixedString_ctor(BSFixedString* string, const char* value);
void destroy_hkxDBDataName();
int atexit_f(void (*cleanup)());

// src: reasoned from the "hkxDBData" string literal.
void InitializeHkxDBDataFixedString()
{
    BSFixedString_ctor(&hkxDBDataName_f, "hkxDBData");
    atexit_f(destroy_hkxDBDataName);
}
}   // namespace f4m_142adf8c0

// @f4 0x142adf8e0
// `anonymous namespace'::`dynamic initializer for 'registerProjectDBData''   bshkbhkxdb.cpp:47
namespace f4m_142adf8f0 {
extern unsigned char destroy_registerProjectDBData[];
extern unsigned char DAT_142db9c08[];
extern unsigned char registerProjectDBData_f[];
extern unsigned char ProjecthkxDBDataName_f[];
unsigned char BSTScatterTableKernel_SetAt(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_Rehash(__int64);
void BSCRC32_GenerateCRC(__int64, __int64, int);

void init_registerProjectDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)registerProjectDBData_f);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance();
        v1017 = (__int64)((__int64)(*(__int64*)ProjecthkxDBDataName_f));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)ProjecthkxDBDataName_f);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)ProjecthkxDBDataName_f);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142db9c08);
    __int64 v1088 = (__int64)((__int64)destroy_registerProjectDBData);
    *(__int64*)registerProjectDBData_f = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142adf8f0

// @f4 0x142adf9b0
// `anonymous namespace'::`dynamic initializer for 'registerhkxDBData''   bshkbhkxdb.cpp:46
namespace f4m_142adf9c0 {
extern unsigned char destroy_registerhkxDBData[];
extern unsigned char DAT_142db9ba8[];
extern unsigned char registerhkxDBData_f[];
extern unsigned char hkxDBDataName_f[];
unsigned char BSTScatterTableKernel_SetAt(__int64, __int64, int, __int64, __int64, __int64);
__int64 BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_Rehash(__int64);
void BSCRC32_GenerateCRC(__int64, __int64, int);

void init_registerhkxDBData(void)
{
    {
        __int64 v1003;
        __int64 v_lh2;
        __int64 v1008;
        __int64 v1017;
        __int64 v1018;
        unsigned int v1019;
        __int64 v1020;
        unsigned int v1034;
        int v_lh1;
        __int64 v1035;
        __int64 v1036;
        __int64 v1037;
        unsigned int v1038;
        __int64 v1039;
        __int64 v1040;
        unsigned char v1045;
        __int64 v1054;
        __int64 v1068;
        __int64 v1069;
        __int64 v1070;
        __int64 v1071;
        unsigned int v1072;
        __int64 v1073;
        unsigned char v1078;
        char v_lh0;
        v1003 = (__int64)((__int64)registerhkxDBData_f);
        v_lh2 = (__int64)(v1003);
        v1008 = (__int64)BSTSingletonImplicit_QInstance();
        v1017 = (__int64)((__int64)(*(__int64*)hkxDBDataName_f));
        v1018 = (__int64)((__int64)&v_lh1);
        v1019 = (unsigned int)((unsigned int)0);
        v1020 = (__int64)(v1008 + (__int64)8);
        BSCRC32_GenerateCRC((__int64)(v1018), (__int64)(v1017), (int)((int)(v1019)));
        v1034 = (unsigned int)(v_lh1);
        v1035 = (__int64)(*(__int64*)((char*)(v1020) + 792));
        v1036 = (__int64)((__int64)&v_lh0);
        v1037 = (__int64)((__int64)hkxDBDataName_f);
        v1038 = (unsigned int)(v1034);
        v1039 = (__int64)((__int64)&v_lh2);
        v1040 = (__int64)(v1020);
        v1045 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1040), (__int64)(v1035), (int)((int)(v1038)), (__int64)(v1037), (__int64)(v1039), (__int64)(v1036));
        if (v1045 == (unsigned char)0) {
            do {
                v1054 = (__int64)(v1020);
                BSTScatterTableBase_Rehash((__int64)(v1054));
                v1068 = (__int64)(*(__int64*)((char*)(v1020) + 792));
                v1069 = (__int64)((__int64)&v_lh0);
                v1070 = (__int64)((__int64)&v_lh2);
                v1071 = (__int64)((__int64)hkxDBDataName_f);
                v1072 = (unsigned int)(v1034);
                v1073 = (__int64)(v1020);
                v1078 = (unsigned char)BSTScatterTableKernel_SetAt((__int64)(v1073), (__int64)(v1068), (int)((int)(v1072)), (__int64)(v1071), (__int64)(v1070), (__int64)(v1069));
            } while (v1078 == (unsigned char)0);
        }
    }
    __int64 v1087 = (__int64)((__int64)DAT_142db9ba8);
    __int64 v1088 = (__int64)((__int64)destroy_registerhkxDBData);
    *(__int64*)registerhkxDBData_f = (__int64)(v1087);
    atexit((void (*)())v1088);
}
}   // namespace f4m_142adf9c0
