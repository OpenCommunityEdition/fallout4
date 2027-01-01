#include "f4_common.h"


// @f4 0x140723180
// TESEscortPackageData::~TESEscortPackageData   packagedataescort.cpp:51
namespace f4m_140723190 {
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

// src: RTTI (TESEscortPackageData)
class TESEscortPackageData : public TESPackageData {
public:
    virtual ~TESEscortPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESEscortPackageData vtable, then the TESPackageData base's)
TESEscortPackageData::~TESEscortPackageData()
{
    delete owned;
}
}   // namespace f4m_140723190
