#include "f4_common.h"
#include <stdint.h>
#include <stddef.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"
#include "BSTSingletonImplicit.h"
#include <new>
#include <string.h>

// @f4 0x140720540
// TESCustomPackageData::GetName   packagedatacustom.cpp:1060
namespace f4m_140720550 {
extern "C" uint8_t BGSPackageDataList_GetUIDForData(void* self);
extern "C" const char* BGSPackageDataNameMap_GetName(void* self, uint8_t index);
extern "C" const char DAT_142cee020[];

extern "C" const char* TESCustomPackageData_GetName(void* self)
{
    uint8_t index = BGSPackageDataList_GetUIDForData(reinterpret_cast<uint8_t*>(self) + 8);
    if (index != 0xFF) {
        void* table = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x28);
        if (table != nullptr) {
            return BGSPackageDataNameMap_GetName(table, index);
        }
    }
    return DAT_142cee020;
}
}   // namespace f4m_140720550

// @f4 0x140722640
// CustomUtils::HasForceGreetVisitor::IsDone   packagedatacustom.cpp:328
namespace f4m_140722650 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int CustomUtils_HasForceGreetVisitor_IsDone(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140722650

// @f4 0x140722680
// CustomUtils::HasForceGreetVisitor::QResult   packagedatacustom.cpp:326
namespace f4m_140722690 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

unsigned int CustomUtils_HasForceGreetVisitor_QResult(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140722690

// @f4 0x140722710
// CustomUtils::HasForceGreetVisitor::VisitProcedure   packagedatacustom.cpp:327
namespace f4m_140722720 {
class DispatchInterface140722720_f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual void ReservedSlot13() = 0;
    virtual void ReservedSlot14() = 0;
    virtual void ReservedSlot15() = 0;
    virtual void ReservedSlot16() = 0;
    virtual void ReservedSlot17() = 0;
    virtual void ReservedSlot18() = 0;
    virtual void ReservedSlot19() = 0;
    virtual void ReservedSlot20() = 0;
    virtual void ReservedSlot21() = 0;
    virtual void ReservedSlot22() = 0;
    virtual void ReservedSlot23() = 0;
    virtual void ReservedSlot24() = 0;
    virtual void ReservedSlot25() = 0;
    virtual uint64_t Invoke() = 0;
};

uint64_t CustomUtils_HasForceGreetVisitor_VisitProcedure(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface140722720_f*>(arg2)->Invoke();
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(callResult1);
    return callResult1;
}
}   // namespace f4m_140722720
