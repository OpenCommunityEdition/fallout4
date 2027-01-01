#pragma once
#include "bsresource/bsresourceconstants.h"
#include "bssystem/bstsmartpointer.h"

namespace BSExternalAudioIO { struct ExternalLoad; }
namespace BSResource { struct ID; }

namespace BSExternalAudioIO {

struct ExternalLoad : public BSIntrusiveRefCounted {
    ExternalLoad() : uiBufferSize(0), uiSourceSize(0), uiStreamOffset(0), pBuffer(0) {}
    unsigned int uiBufferSize;  // 0x4
    unsigned int uiSourceSize;  // 0x8
    unsigned int uiStreamOffset;  // 0xc
    void * pBuffer;  // 0x10
};

class ExternalIOInterface {
public:
    virtual ~ExternalIOInterface() {}
    virtual BSResource::ErrorCode Request(const BSResource::ID &, BSExternalAudioIO::ExternalLoad *&) const = 0;
};

struct LipVoiceHeader {
    bool QValid() const { return uiMagic == 0x455A5546 || uiMagic == 0x46555A45; }
    static const unsigned int uiMagicC;
    static const unsigned int uiMagicPreEndianC;
    unsigned int uiMagic;  // 0x0
    unsigned int uiVersion;  // 0x4
    unsigned int uiLipSize;  // 0x8
};

}  // namespace BSExternalAudioIO
