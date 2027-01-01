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
    CompressionLevel(bnet::Compressor::CompressionLevel::Level);
    bnet::Compressor::CompressionLevel::Level WantedLevel;  // 0x0
};

struct ConstRawBuffer {
    ConstRawBuffer(const void *, unsigned __int64);
    const void * Buffer;  // 0x0
    unsigned __int64 BufferSize;  // 0x8
};

class CompressResult {
    CompressResult(const bnet::Compressor::CompressResult &);
    CompressResult(bnet::UniquePtr<bnet::Compressor::CompressResult::pImpl>);
public:
    CompressResult(bnet::Compressor::CompressResult &&);
private:
    bnet::Compressor::CompressResult & operator=(const bnet::Compressor::CompressResult &);
public:
    bnet::Compressor::CompressResult & operator=(bnet::Compressor::CompressResult &&);
    bnet::Compressor::Error GetError() const;
    bnet::Compressor::ConstRawBuffer GetOutData() const;
private:
    bnet::UniquePtr<bnet::Compressor::CompressResult::pImpl> m_pImpl;  // 0x0
};

}  // namespace Compressor

}  // namespace bnet
