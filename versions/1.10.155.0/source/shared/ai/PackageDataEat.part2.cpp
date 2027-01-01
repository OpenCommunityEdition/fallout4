#include "f4_common.h"
#include "TESForm.h"
#include <stddef.h>

// @f4 0x140722e00
// TESEatPackageData::~TESEatPackageData   packagedataeat.cpp:35
namespace f4m_140722e10 {
// An object a package data owns and deletes through its virtual destructor.  src: reasoned
class PackageDataOwnedObject {
public:
    virtual ~PackageDataOwnedObject();
};

// src: RTTI (TESPackageData)
class TESPackageData {
public:
    virtual ~TESPackageData() {}
};

// src: RTTI (TESEatPackageData)
class TESEatPackageData : public TESPackageData {
public:
    virtual ~TESEatPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESEatPackageData vtable, then the TESPackageData base's)
TESEatPackageData::~TESEatPackageData()
{
    delete owned;
}
}   // namespace f4m_140722e10
