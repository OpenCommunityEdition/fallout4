#include "f4_common.h"


// @f4 0x14071fa30
// TESAmbushPackageData::~TESAmbushPackageData   packagedataambush.cpp:35
namespace f4m_14071fa40 {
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

// src: RTTI (TESAmbushPackageData)
class TESAmbushPackageData : public TESPackageData {
public:
    virtual ~TESAmbushPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESAmbushPackageData vtable, then the TESPackageData base's)
TESAmbushPackageData::~TESAmbushPackageData()
{
    delete owned;
}
}   // namespace f4m_14071fa40
