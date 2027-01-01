#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include "BSScrapArray.h"
#include <type_traits>
#include <intrin.h>
#include <stdint.h>

// @f4 0x1402aca30
// BGSBaseAlias::QFillType   bgsbasealias.h:75
namespace f4m_1402aca40 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

unsigned int BGSBaseAlias_QFillType(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1402aca40

// @f4 0x1402aca60
// BGSRefCollectionAlias::QType   bgsrefcollectionalias.h:32
namespace f4m_1402aca70 {
class BSFixedString;
class BGSRefCollectionAlias;
extern const BSFixedString BGSRefAlias_CollType;

// src: RTTI identifies BGSRefCollectionAlias at BGSRefCollectionAlias_QType_f. The public BGSBaseAlias declaration names slot 3.
const BSFixedString& BGSRefCollectionAlias_QType(const BGSRefCollectionAlias*)
{
    return BGSRefAlias_CollType;
}
}   // namespace f4m_1402aca70
