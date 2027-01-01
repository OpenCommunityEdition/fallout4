#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x140f527f0
// CustomActorPackageData::GetPackageType   custompackage.h:53
namespace f4m_140f52800 {
class CustomActorPackageData;

unsigned int CustomActorPackageData_GetPackageType(const CustomActorPackageData*)
{
    return 0x12u;
}
}   // namespace f4m_140f52800

// @f4 0x140f52800
// TESCustomPackageData::QVersion   packagedatacustom.h:89
namespace f4m_140f52810 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
};

unsigned int TESCustomPackageData_QVersion(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_140f52810

// @f4 0x142ab1950
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab1960 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab1960

// @f4 0x142ab1970
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab1980 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab1980
