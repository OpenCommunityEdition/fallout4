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
