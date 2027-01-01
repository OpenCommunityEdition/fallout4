#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x1407241b0
// TESUseWeaponPackageData::~TESUseWeaponPackageData   packagedatauseweapon.cpp:116
namespace f4m_1407241c0 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

// Returns the memory manager, initialising it on first use.
inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

class UseWeaponData;
void PackageTarget_dtor(UseWeaponData* data);

// Anything a package data owns through a pointer it deletes.
class PackageDataTarget {
public:
    virtual ~PackageDataTarget();
};

// Package data base.  src: RTTI
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// Package data of the use-weapon procedure.  src: RTTI
class TESUseWeaponPackageData : public TESPackageData {
public:
    virtual ~TESUseWeaponPackageData();

    UseWeaponData* weaponData;
    PackageDataTarget* target;
};

TESUseWeaponPackageData::~TESUseWeaponPackageData() {
    if (UseWeaponData* data = weaponData) {
        PackageTarget_dtor(data);
        GetMemoryManager().Deallocate(data, false);
    }
    weaponData = 0;
    delete target;
    target = 0;
}
}   // namespace f4m_1407241c0
