#include "f4_common.h"


// @f4 0x140723540
// TESFollowPackageData::~TESFollowPackageData   packagedatafollow.cpp:50
namespace f4m_140723550 {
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

// src: RTTI (TESFollowPackageData)
class TESFollowPackageData : public TESPackageData {
public:
    virtual ~TESFollowPackageData();

    PackageDataOwnedObject* owned;
};

// src: RTTI (TESFollowPackageData vtable, then the TESPackageData base's)
TESFollowPackageData::~TESFollowPackageData()
{
    delete owned;
}
}   // namespace f4m_140723550
