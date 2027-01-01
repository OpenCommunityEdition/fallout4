#pragma once
#include "sdk/bethesdanet/bnet-sdk-cpp/include/uniqueptr.h"

namespace bnet { namespace Compressor { class CompressResult; struct ConstRawBuffer; }}

namespace bnet {

namespace Compressor {

enum Error {
    Success,
    NullBuffer,
    InvalidParameter,
    OutOfMemory,
    Failed,
};

struct DefaultCompression {
};

struct NoCompression {
};

struct CompressionLevel {
    enum Level {
        Minimum = 1,
        Maximum = 9,
        BestSpeed = 1,
        BestCompression = 9,
    };
    CompressionLevel(Level);
    Level WantedLevel;
};

struct ConstRawBuffer {
    ConstRawBuffer(const void *, unsigned __int64);
    const void *Buffer;
    unsigned __int64 BufferSize;
};

class CompressResult {
    class pImpl;

    CompressResult(const CompressResult &);
    CompressResult(UniquePtr<pImpl>);
public:
    CompressResult(CompressResult &&);
private:
    CompressResult &operator=(const CompressResult &);
public:
    CompressResult &operator=(CompressResult &&);
    Error GetError() const;
    ConstRawBuffer GetOutData() const;
private:
    UniquePtr<pImpl> m_pImpl;
};

}  // namespace Compressor

}  // namespace bnet
