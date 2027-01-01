#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <type_traits>
#include "TESForm.h"
#include "BSSimpleList.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <string.h>

// @f4 0x140724130
// TESUseWeaponPackageData::TESUseWeaponPackageData   packagedatauseweapon.cpp:96
namespace f4m_140724140 {
extern unsigned char DAT_142cfc3b8[];

uint64_t TESUseWeaponPackageData_ctor_3(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142cfc3b8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = static_cast<uint64_t>(0);
    *reinterpret_cast<uint64_t*>(arg1 + 0x30) = static_cast<uint64_t>(0);
    const uint8_t value241 = *reinterpret_cast<const uint8_t*>(arg2);
    *reinterpret_cast<uint8_t*>(arg1 + 0x18) = static_cast<uint8_t>(static_cast<uint32_t>(value241));
    const uint8_t value301 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1);
    *reinterpret_cast<uint8_t*>(arg1 + 0x19) = static_cast<uint8_t>(static_cast<uint32_t>(value301));
    const uint8_t value371 = *reinterpret_cast<const uint8_t*>(arg2 + 0x2);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1a) = static_cast<uint8_t>(static_cast<uint32_t>(value371));
    const uint8_t value441 = *reinterpret_cast<const uint8_t*>(arg2 + 0x3);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1b) = static_cast<uint8_t>(static_cast<uint32_t>(value441));
    const uint8_t value511 = *reinterpret_cast<const uint8_t*>(arg2 + 0x4);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1c) = static_cast<uint8_t>(static_cast<uint32_t>(value511));
    const uint16_t value581 = *reinterpret_cast<const uint16_t*>(arg2 + 0x6);
    *reinterpret_cast<uint8_t*>(arg1 + 0x1d) = static_cast<uint8_t>(((static_cast<uint64_t>(static_cast<uint32_t>(value511)) & 0xffffffffffffff00ULL) | static_cast<uint8_t>(value581 <= 0)));
    const uint16_t value691 = *reinterpret_cast<const uint16_t*>(arg2 + 0x6);
    *reinterpret_cast<uint16_t*>(arg1 + 0x1e) = static_cast<uint16_t>(static_cast<uint32_t>(value691));
    const uint16_t value771 = *reinterpret_cast<const uint16_t*>(arg2 + 0x8);
    *reinterpret_cast<uint16_t*>(arg1 + 0x20) = static_cast<uint16_t>(static_cast<uint32_t>(value771));
    const uint16_t value851 = *reinterpret_cast<const uint16_t*>(arg2 + 0xa);
    *reinterpret_cast<uint16_t*>(arg1 + 0x22) = static_cast<uint16_t>(static_cast<uint32_t>(value851));
    const uint32_t value931 = *reinterpret_cast<const uint32_t*>(arg2 + 0xc);
    *reinterpret_cast<uint32_t*>(arg1 + 0x24) = value931;
    const uint32_t value991 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    *reinterpret_cast<uint32_t*>(arg1 + 0x28) = value991;
    return arg1;
}
}   // namespace f4m_140724140

// @f4 0x140724240
// TESUseWeaponPackageData::Copy   packagedatauseweapon.cpp:126
namespace f4m_140724250 {
class TESPackageData{public:virtual ~TESPackageData();};extern int DAT_1438cce00;struct Allocator{void MemoryManager_UpdateInitState(int*);void* MemoryManager_Allocate(size_t,unsigned,bool);void MemoryManager_Deallocate(void*,bool);};extern Allocator DAT_1438cc980;void* Allocate(size_t n){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);return DAT_1438cc980.MemoryManager_Allocate(n,0,false);}void Free(void* p){if(DAT_1438cce00!=2)DAT_1438cc980.MemoryManager_UpdateInitState(&DAT_1438cce00);DAT_1438cc980.MemoryManager_Deallocate(p,false);}struct Target{void* field0;void* field8;void* field10;void PackageTarget_dtor();Target* PackageTarget_ctor();void PackageTarget_Copy(const Target*);};struct Location{virtual ~Location();void* field8;void* field10;void* field18;Location* PackageLocation_ctor();void PackageLocation_Copy(const Location*,bool);};class TESUseWeaponPackageData:public TESPackageData{public:Target* target;Location* location;unsigned char b18,b19,b1a,b1b,b1c,b1d;unsigned short s1e,s20,s22;float f24,f28;void* p30;void TESUseWeaponPackageData_Copy(TESPackageData*);};void TESUseWeaponPackageData::TESUseWeaponPackageData_Copy(TESPackageData* value){TESUseWeaponPackageData* other=dynamic_cast<TESUseWeaponPackageData*>(value);if(!other)return;{Target* old=target;if(old){old->PackageTarget_dtor();Free(old);}}target=0;if(other->target){Target* p=(Target*)Allocate(sizeof(Target));target=p?p->PackageTarget_ctor():0;target->PackageTarget_Copy(other->target);}p30=other->p30;delete location;location=0;if(other->location){Location* p=(Location*)Allocate(sizeof(Location));location=p?p->PackageLocation_ctor():0;location->PackageLocation_Copy(other->location,false);}b18=other->b18;b19=other->b19;b1a=other->b1a;b1b=other->b1b;b1c=other->b1c;b1d=other->b1d;s1e=other->s1e;s20=other->s20;s22=other->s22;f24=other->f24;f28=other->f28;}
}   // namespace f4m_140724250
