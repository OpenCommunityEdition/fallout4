#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <stdint.h>
#include <new>

// @f4 0x1406e19d0
// BGSPackageDataTopic::QData   bgspackagedatatopic.h:65
namespace f4m_1406e19e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint8_t unk10;
};

void* BGSPackageDataTopic_QData(UnkObject* self) {
    return &self->unk10;
}
}   // namespace f4m_1406e19e0
