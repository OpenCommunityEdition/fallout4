#include "f4_common.h"
#include <stdint.h>
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include "BSFixedString.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include "NiRefObject.h"
#include "TESForm.h"
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1406c8000
// CustomActorPackageData::QPackageData   custompackage.h:67
namespace f4m_1406c8010 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* CustomActorPackageData_QPackageData(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_1406c8010
