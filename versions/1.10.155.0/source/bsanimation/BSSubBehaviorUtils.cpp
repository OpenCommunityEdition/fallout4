#include "f4_common.h"
#include <intrin.h>
#include <windows.h>
#include "hkPlanarPrelude.h"
#include <stdint.h>

// @f4 0x1414b0000
// BSSubBehaviorUtils::IDValidForSubGraphData   bssubbehaviorutils.cpp:85
namespace f4m_1414b0010 {
// src: reasoned layout: two 32-bit values
struct Pair_1414b0010 {
    unsigned int first;   // 00
    unsigned int second;  // 04
};

// src: reasoned; true when both values are non-zero. Name unknown.
bool BSSubBehaviorUtils_IDValidForSubGraphData(const Pair_1414b0010* pair)
{
    Pair_1414b0010 copy = *pair;
    return copy.first != 0 && copy.second != 0;
}
}   // namespace f4m_1414b0010

// @f4 0x1414b0020
// BSSubBehaviorUtils::DoesBehaviorWrap   bssubbehaviorutils.cpp:95
namespace f4m_1414b0030 {
void* BSstristr(void* object, const char* name);

// src: a string in the executable ("Wrapping"); true when BSstristr finds that name. Name unknown.
bool BSSubBehaviorUtils_DoesBehaviorWrap(void* object)
{
    return BSstristr(object, "Wrapping") != 0;
}
}   // namespace f4m_1414b0030

// @f4 0x1414b0040
// BSStaticStringT<1024>::BSStaticStringT<1024>   bsstring.h:957
namespace f4m_1414b0050 {
struct Object;

struct Object
{
	char pad00[0x400];
	unsigned __int64 u400;
	unsigned int u408;
};

void BSStringT_Set(Object*, unsigned __int64, unsigned int);

Object* BSStaticStringT_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u400 = 0;
	apThis->u408 = 0;
	BSStringT_Set(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_1414b0050

// @f4 0x1414b0070
// BSStringT<char,1024,FixedLengthMemoryManagementPol>::BSStringT<char,1024,FixedLengthMemoryManagementPol>   bsstring.h:649
namespace f4m_1414b0080 {
struct Object;

struct Object
{
	char pad00[0x400];
	unsigned __int64 u400;
	unsigned int u408;
};

void BSStringT_Set(Object*, unsigned __int64, unsigned int);

Object* BSStringT_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	apThis->u400 = 0;
	apThis->u408 = 0;
	BSStringT_Set(apThis, auiArg1, 0);
	return apThis;
}
}   // namespace f4m_1414b0080

// @f4 0x1414b00a0
// BSCRC32::GenerateCRC   bscrc32.h:47
namespace f4m_1414b00b0 {
void* BSCRC32_GenerateCRC(void* a, void* b, void* c, void* d, unsigned int e);

// src: reasoned; BSCRC32_GenerateCRC with a zero fifth argument. Name unknown.
void* BSCRC32_GenerateCRC_2(void* a, void* b, void* c, void* d)
{
    return BSCRC32_GenerateCRC(a, b, c, d, 0);
}
}   // namespace f4m_1414b00b0

// @f4 0x142adfc00
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142adfc10 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142adfc10
