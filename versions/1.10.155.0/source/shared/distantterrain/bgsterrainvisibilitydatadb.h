#pragma once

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
