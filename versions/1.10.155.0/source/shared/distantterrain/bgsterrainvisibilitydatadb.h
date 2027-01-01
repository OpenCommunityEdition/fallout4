#pragma once
#include "bsresource/bsresourceentrydb.h"

namespace BGSTerrainVisibilityDataDB { struct DBTraits; }

namespace BSResource {

template <>
struct FactoryRequestQueueSize<BGSTerrainVisibilityDataDB::DBTraits> {
    enum { Value = 64 };
};

template <>
struct FactoryReleaseSteps<BGSTerrainVisibilityDataDB::DBTraits> {
    enum { Value = 128 };
};

}  // namespace BSResource

class BGSTerrainVisibilityData;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSResource { class Stream; struct ID; }

namespace BGSTerrainVisibilityDataDB {

struct DBTraits {
    struct ArgsType {
    };
    typedef BGSTerrainVisibilityData * StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const BGSTerrainVisibilityDataDB::DBTraits::ArgsType &, BGSTerrainVisibilityData *&);
    static void Destroy(BGSTerrainVisibilityData *& arpData);
    static bool IsReleasable(const BSResource::ID &, BGSTerrainVisibilityData * const &);
};

}  // namespace BGSTerrainVisibilityDataDB
