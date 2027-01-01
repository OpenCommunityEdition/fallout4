#pragma once
#include "bsresource/bsresourceconstants.h"
#include "bsresource/bsresourcestream.h"
#include "gamebryo/corelibs/nimain/bsresourcenibinarystream.h"

namespace BSResource { class Stream; }

namespace BSResourceNiBinaryStreamPrivate {

struct SBTraits {
    typedef BSResource::Stream StreamType;
    static BSResource::ErrorCode Read(BSResource::Stream &arStream, void *apBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiRead);
    static BSResource::ErrorCode ReadAt(BSResource::Stream &arStream, void *apBuffer, unsigned __int64 auiBytes, unsigned __int64 auiPos, unsigned __int64 &auiRead);
    static BSResource::ErrorCode Write(BSResource::Stream &arStream, const void *apBuffer, unsigned __int64 auiBytes, unsigned __int64 &auiWrite);
    static BSResource::ErrorCode MovePosition(BSResource::Stream &arStream, __int64 aiOffset, unsigned __int64 &auiPos);
};

}

struct BSResourceNiBinaryStream::BufferType : public BSResource::StreamBuffer<BSResourceNiBinaryStreamPrivate::SBTraits> {
    BufferType(BSResource::Stream &arStream, void *apBuffer, unsigned int auiBufferSize, bool abWriteable);
};
