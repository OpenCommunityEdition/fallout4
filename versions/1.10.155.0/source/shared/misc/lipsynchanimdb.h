#pragma once
#include "bsaudio/bsexternalaudioio.h"
#include "bsresource/bsresourceconstants.h"

class LipSynchAnim;
template <class T, template <class> class U> class BSTSmartPointer;
template <class T> struct BSTSmartPointerIntrusiveRefCount;
namespace BSExternalAudioIO { struct ExternalLoad; }
namespace BSResource { class Stream; struct ID; }

namespace LipSynchAnimDB {

struct DBTraits {
    struct ArgsType {
        ArgsType() {}
    };
    typedef LipSynchAnim * StorageType;
    static void Create(BSTSmartPointer<BSResource::Stream, BSTSmartPointerIntrusiveRefCount> &, const char *, const LipSynchAnimDB::DBTraits::ArgsType &, LipSynchAnim *&);
    static void Destroy(LipSynchAnim *& arpLipSynchAnim);
    static bool IsReleasable(const BSResource::ID &, LipSynchAnim * const &);
};

class LipAudioInterface : public BSExternalAudioIO::ExternalIOInterface {
public:
    virtual BSResource::ErrorCode Request(const BSResource::ID & arNameID, BSExternalAudioIO::ExternalLoad *& apPayload) const;
};

}  // namespace LipSynchAnimDB
