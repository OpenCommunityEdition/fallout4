#include "f4_common.h"
#include "BSFixedString.h"
#include "BSScrapArray.h"
#include "BSTArray_inst.h"
#include "TESObjectREFR.h"
#include <xmmintrin.h>
#include <emmintrin.h>
#include "BSTArray.h"
#include <stdint.h>
#include <string.h>
#include <wchar.h>
#include <new>
#include <cstdint>
#include <intrin.h>

// @f4 0x140037740
// IForEachDynamicIdleInDir::IForEachDynamicIdleInDir   dynamicidledatasingleton.cpp:47
namespace f4m_140037740 {
struct Obj {
    void* m_value;
};

extern "C" char DAT_142c4bb90;
Obj* IForEachDynamicIdleInDir_ctor(Obj* self) { self->m_value = &DAT_142c4bb90; return self; }
}   // namespace f4m_140037740

// @f4 0x1400377f0
// DynamicIdleDataSingleton::GetFilePath   dynamicidledatasingleton.cpp:349
namespace f4m_1400377f0 {
extern void* DAT_1458cede0;

void DynamicIdleDataSingletonHelper_GetFilePath(void*, void*, void*, void*);

void DynamicIdleDataSingleton_GetFilePath(void* object, void* object2, void* object3)
{
    DynamicIdleDataSingletonHelper_GetFilePath(DAT_1458cede0, object, object2, object3);
}
}   // namespace f4m_1400377f0

// @f4 0x140037810
// DynamicIdleDataSingleton::GetWildcardFilePath   dynamicidledatasingleton.cpp:359
namespace f4m_140037810 {
extern void* DAT_1458cede0;
extern void DynamicIdleDataSingletonHelper_GetWildcardFilePath(void*, void*, void*, void*, void*);

void DynamicIdleDataSingleton_GetWildcardFilePath(void* a, void* b, void* c, void* d)
{
    DynamicIdleDataSingletonHelper_GetWildcardFilePath(DAT_1458cede0, a, b, c, d);
}
}   // namespace f4m_140037810

// @f4 0x140037970
// DynamicIdleDataSingleton::QReplaceSymbol   dynamicidledatasingleton.cpp:248
namespace f4m_140037970 {
// Returns the character code 0x24 ('$').
char DynamicIdleDataSingleton_QReplaceSymbol()
{
    return 0x24;
}
}   // namespace f4m_140037970

// @f4 0x140037980
// DynamicIdleDataSingleton::QWildcardSymbol   dynamicidledatasingleton.cpp:254
namespace f4m_140037980 {
// Returns the character code 0x2a ('*').
char DynamicIdleDataSingleton_QWildcardSymbol()
{
    return 0x2a;
}
}   // namespace f4m_140037980

// @f4 0x140037990
// DynamicIdleDataSingleton::QVersionString   dynamicidledatasingleton.cpp:259
namespace f4m_140037990 {
// Global object at 0x1458cedd8.
extern uint8_t VersionStringSC_f[];

// Returns the address of that global object.
void* DynamicIdleDataSingleton_QVersionString()
{
    return VersionStringSC_f;
}
}   // namespace f4m_140037990

// @f4 0x1400379a0
// DynamicIdleDataSingleton::QArchetypeString   dynamicidledatasingleton.cpp:263
namespace f4m_1400379a0 {
extern void* ArchetypeSymbolSC_f;

// Returns the address of the global slot ArchetypeSymbolSC_f.
void** DynamicIdleDataSingleton_QArchetypeString()
{
    return &ArchetypeSymbolSC_f;
}
}   // namespace f4m_1400379a0

// @f4 0x1400379b0
// DynamicIdleDataSingleton::QSubgraphString   dynamicidledatasingleton.cpp:267
namespace f4m_1400379b0 {
extern void* SubgraphSymbolSC_f;

// Returns the address of the global slot SubgraphSymbolSC_f.
void** DynamicIdleDataSingleton_QSubgraphString()
{
    return &SubgraphSymbolSC_f;
}
}   // namespace f4m_1400379b0

// @f4 0x1400379c0
// DynamicIdleDataSingleton::QFlavorString   dynamicidledatasingleton.cpp:271
namespace f4m_1400379c0 {
extern void* FlavorArchetypeSymbolSC_f;

// Returns the address of the global slot FlavorArchetypeSymbolSC_f.
void** DynamicIdleDataSingleton_QFlavorString()
{
    return &FlavorArchetypeSymbolSC_f;
}
}   // namespace f4m_1400379c0

// @f4 0x1400379d0
// DynamicIdleDataSingleton::QDefaultArchetype   dynamicidledatasingleton.cpp:275
namespace f4m_1400379d0 {
extern void* DefaultArchetypeNameSC_f;

// Returns the address of the global slot DefaultArchetypeNameSC_f.
void** DynamicIdleDataSingleton_QDefaultArchetype()
{
    return &DefaultArchetypeNameSC_f;
}
}   // namespace f4m_1400379d0

// @f4 0x1400379e0
// DynamicIdleDataSingleton::QArchetypePrefix   dynamicidledatasingleton.cpp:279
namespace f4m_1400379e0 {
extern unsigned char DefaultArchetypePrefixSC_f[];

unsigned char* DynamicIdleDataSingleton_QArchetypePrefix()
{
    return DefaultArchetypePrefixSC_f;
}
}   // namespace f4m_1400379e0

// @f4 0x1400379f0
// DynamicIdleDataSingleton::QFaceArchetypePrefix   dynamicidledatasingleton.cpp:283
namespace f4m_1400379f0 {
extern void* DefaultArchetypeFacePrefixSC_f;

// Returns the address of the global slot DefaultArchetypeFacePrefixSC_f.
void** DynamicIdleDataSingleton_QFaceArchetypePrefix()
{
    return &DefaultArchetypeFacePrefixSC_f;
}
}   // namespace f4m_1400379f0

// @f4 0x140037a00
// DynamicIdleDataSingleton::QFlavorPrefix   dynamicidledatasingleton.cpp:287
namespace f4m_140037a00 {
extern void* DefaultArchetypeFlavorPrefixSC_f;

// Returns the address of the global slot DefaultArchetypeFlavorPrefixSC_f.
void** DynamicIdleDataSingleton_QFlavorPrefix()
{
    return &DefaultArchetypeFlavorPrefixSC_f;
}
}   // namespace f4m_140037a00

// @f4 0x140037a10
// DynamicIdleDataSingleton::QDefaultFlavorArchetypeName   dynamicidledatasingleton.cpp:291
namespace f4m_140037a10 {
extern unsigned char DefaultFlavorArchetypeNameSC_f[];

void* DynamicIdleDataSingleton_QDefaultFlavorArchetypeName()
{
    return DefaultFlavorArchetypeNameSC_f;
}
}   // namespace f4m_140037a10

// @f4 0x140037a20
// DynamicIdleDataSingleton::GetDefaultFlavor   dynamicidledatasingleton.cpp:296
namespace f4m_140037a20 {
extern char FlavorArchetypeSymbolSC_f;
extern char DefaultArchetypePathDefaultSC_f;
extern char DefaultFlavorArchetypeNameSC_f;
extern uint32_t BSFixedString_QLength(void*);

char* DynamicIdleDataSingleton_GetDefaultFlavor(char* str)
{
    size_t len = strlen(str);
    uint32_t idx = BSFixedString_QLength(&FlavorArchetypeSymbolSC_f);
    if (idx < len) {
        size_t pos = BSFixedString_QLength(&FlavorArchetypeSymbolSC_f);
        if (str[pos] == '\\')
            return &DefaultArchetypePathDefaultSC_f;
        return &DefaultFlavorArchetypeNameSC_f;
    }
    return &DefaultArchetypePathDefaultSC_f;
}
}   // namespace f4m_140037a20

// @f4 0x140038ec0
// DynamicIdleDataSingletonHelper::FileInfo::FileInfo   dynamicidledatasingleton.cpp:176
namespace f4m_140038ec0 {
extern "C" void BSFixedString_ctor_2(void* a, void* b, void* c);
extern "C" void BSFixedString_ctor(void* a, void* b);
void* DynamicIdleDataSingletonHelper_FileInfo_ctor_2(void* a, void* b, void* c)
{
    BSFixedString_ctor_2(a, b, c);
    BSFixedString_ctor((char*)a + 8, c);
    return a;
}
}   // namespace f4m_140038ec0

// @f4 0x142b525f0
// `anonymous namespace'::`dynamic atexit destructor for 'DefaultArchetypePathDefaultSC''
namespace f4m_142b52600 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultArchetypePathDefaultSC_f;
void BSFixedString_dtor(void *object);

void destroy_DefaultArchetypePathDefaultSC() { BSFixedString_dtor(&DefaultArchetypePathDefaultSC_f); }
}   // namespace f4m_142b52600

// @f4 0x142b52610
// `anonymous namespace'::`dynamic atexit destructor for 'DefaultFlavorArchetypeNameSC''
namespace f4m_142b52620 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DefaultFlavorArchetypeNameSC_f;
void BSFixedString_dtor(void *object);

void destroy_DefaultFlavorArchetypeNameSC() { BSFixedString_dtor(&DefaultFlavorArchetypeNameSC_f); }
}   // namespace f4m_142b52620

// @f4 0x142b52620
// `anonymous namespace'::`dynamic atexit destructor for 'FlavorArchetypeSymbolSC''
namespace f4m_142b52630 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char FlavorArchetypeSymbolSC_f;
void BSFixedString_dtor(void *object);

void destroy_FlavorArchetypeSymbolSC() { BSFixedString_dtor(&FlavorArchetypeSymbolSC_f); }
}   // namespace f4m_142b52630
