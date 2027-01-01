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
