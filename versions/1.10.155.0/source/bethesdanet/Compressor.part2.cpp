#include "f4_common.h"
#include <atomic>
#include <chrono>
#include <memory>
#include <new>
#include <utility>
#include <vector>
#include <algorithm>
#include <assert.h>
#include <string.h>
#include <intrin.h>

// @f4 0x14264af50
// ?Compress@Compressor@CryptLibrary@@SA?AW4ECompressorErrorCode@2@AEAUCompressorStream@2@@Z
namespace f4m_14264af60 {
namespace CryptLibrary {
struct DeflateStream {
  void *nextIn;
  unsigned availIn, totalIn;
  void *nextOut;
  unsigned availOut;
};
struct CompressorStream {
  void *input;
  size_t inputSize;
  unsigned char *output;
  size_t outputSize;
  bool ownsOutput;
  int level, windowBits;
  DeflateStream *state;
};
enum ECompressorErrorCode {
  Success,
  InvalidInput,
  OutOfMemory = 3,
  CompressionFailed
};
class Compressor {
public:
  static ECompressorErrorCode Compress(CompressorStream &stream);
};
} // namespace CryptLibrary
namespace CryptLibrary {
namespace CryptLibrary_ScopedBuffer_ctor {
class Base {
public:
  void *data;
  size_t size;
  Base();
};
} // namespace CryptLibrary_ScopedBuffer_ctor
namespace CryptLibrary_ScopedBuffer_dtor {
class Derived : public CryptLibrary_ScopedBuffer_ctor::Base {
public:
  using CryptLibrary_ScopedBuffer_ctor::Base::Base;
  ~Derived();
};
} // namespace CryptLibrary_ScopedBuffer_dtor
typedef CryptLibrary_ScopedBuffer_dtor::Derived ScopedBuffer;
} // namespace CryptLibrary
using namespace CryptLibrary;
extern ECompressorErrorCode CryptLibrary_CompressorStream_SetDeflateMode(CompressorStream *);
extern int deflate(DeflateStream *, int);
extern bool CryptLibrary_ScopedBuffer_Allocate(ScopedBuffer *, size_t);
extern void *CryptLibrary_ScopedBuffer_Get(ScopedBuffer *);
extern size_t CryptLibrary_ScopedBuffer_Size(ScopedBuffer *);
extern void CryptLibrary_CryptLogger_Log(const char *, ...);
extern void *(*CryptLibrary_CryptLibrary_sAllocator)(size_t);
extern void (*DAT_1466a3998)(void *);
extern int DAT_1438b909c, DAT_1438b90a0, CryptLibrary_Compressor_sConfig;
extern char DAT_143058f00[], DAT_143058ee0[], DAT_143058eb8[], DAT_143058fe0;
extern wchar_t DAT_143058f38[], DAT_143058f80[];
// src: PDB 1.10.155
ECompressorErrorCode Compressor::Compress(CompressorStream &stream) {
  if (!stream.input || !stream.inputSize)
    return InvalidInput;
  DeflateStream *state = stream.state;
  stream.level =
      stream.level == -1 ? -1 : std::max(0, std::min(9, stream.level));
  stream.windowBits =
      stream.windowBits == -1
          ? CryptLibrary_Compressor_sConfig
          : std::max(DAT_1438b909c, std::min(DAT_1438b90a0, stream.windowBits));
  ECompressorErrorCode result = CryptLibrary_CompressorStream_SetDeflateMode(&stream);
  if (result != Success)
    return result;
  const unsigned capacity = 32 * 1024 * 1024;
  state->nextIn = stream.input;
  state->availIn = static_cast<unsigned>(stream.inputSize);
  state->availOut = capacity;
  void *output = CryptLibrary_CryptLibrary_sAllocator(capacity);
  if (!output) {
    CryptLibrary_CryptLogger_Log(DAT_143058f00, DAT_143058ee0, 245, DAT_143058eb8, capacity);
    return OutOfMemory;
  }
  stream.outputSize = 0;
  ScopedBuffer chunks[10];
  unsigned count = 0;
  do {
    state->availOut = capacity;
    state->nextOut = output;
    unsigned int status = deflate(state, 4);
    if (status != 0 && status != 1 && status != -5)
      return CompressionFailed;
    {
      auto t1 = state->availOut;
      unsigned size = capacity - t1;
      stream.outputSize += size;
      if (count >= 10) {
        _wassert(DAT_143058f80, DAT_143058f38, 269);
        return CompressionFailed;
      }
      if (!CryptLibrary_ScopedBuffer_Allocate(&chunks[count], size))
        return OutOfMemory;
      memcpy_s(CryptLibrary_ScopedBuffer_Get(&chunks[count]), size, output, size);
    }
    ++count;
  } while (!state->availOut);
  stream.output =
      static_cast<unsigned char *>(CryptLibrary_CryptLibrary_sAllocator(stream.outputSize));
  stream.ownsOutput = true;
  if (stream.output) {
    size_t offset = 0;
    for (size_t i = 0; i < count; i += 1) {
      ScopedBuffer &chunk = chunks[i];
      memcpy_s(stream.output + offset, CryptLibrary_ScopedBuffer_Size(&chunk),
               CryptLibrary_ScopedBuffer_Get(&chunk), CryptLibrary_ScopedBuffer_Size(&chunk));
      offset += CryptLibrary_ScopedBuffer_Size(&chunk);
    }
    CryptLibrary_CryptLogger_Log((&DAT_143058fe0), stream.inputSize, offset,
                  (1.0f - static_cast<float>(offset) / stream.inputSize) *
                      100.0f);
    DAT_1466a3998(output);
  } else
    return OutOfMemory;
  return Success;
}
}   // namespace f4m_14264af60

// @f4 0x14264b290
// ?Decompress@Compressor@CryptLibrary@@SA?AW4ECompressorErrorCode@2@AEAUCompressorStream@2@@Z
namespace f4m_14264b2a0 {
// zlib's stream state (zlib.h).
typedef struct z_stream_s {
    unsigned char* next_in;
    unsigned int avail_in;
    unsigned long total_in;
    unsigned char* next_out;
    unsigned int avail_out;
    unsigned long total_out;
    char* msg;
    struct internal_state* state;
    void* zalloc;
    void* zfree;
    void* opaque;
    int data_type;
    unsigned long adler;
    unsigned long reserved;
} z_stream;

extern "C" int inflate(z_stream* strm, int flush);

extern void* (*CryptLibrary_CryptLibrary_sAllocator)(unsigned __int64 auiSize);   // the library's allocator
extern void (*DAT_1466a3998)(void* apBlock);               // the library's deallocator

void CryptLibrary_CryptLogger_Log(const char* apFormat, ...);   // the library's log

namespace CryptLibrary_ScopedBuffer_dtor_2 {

// One owned heap block: its data and its size.
class ScopedBuffer_1425fb920 {
public:
    ~ScopedBuffer_1425fb920();

    unsigned char* pData;
    unsigned __int64 uiSize;
};

}   // namespace CryptLibrary_ScopedBuffer_dtor_2

using CryptLibrary_ScopedBuffer_dtor_2::ScopedBuffer_1425fb920;

void CryptLibrary_ScopedBuffer_ctor_2(void* apBuffer);   // ScopedBuffer::ScopedBuffer
namespace Cleanup {
void CryptLibrary_ScopedBuffer_dtor_2(void* apBuffer);   // ScopedBuffer::~ScopedBuffer
}
bool CryptLibrary_ScopedBuffer_Allocate(ScopedBuffer_1425fb920* apBuffer, unsigned __int64 auiSize);   // ScopedBuffer::Allocate
unsigned char* CryptLibrary_ScopedBuffer_Get(ScopedBuffer_1425fb920* apBuffer);                   // ScopedBuffer::GetData
unsigned __int64 CryptLibrary_ScopedBuffer_Size(ScopedBuffer_1425fb920* apBuffer);                 // ScopedBuffer::GetSize
void eh_vector_constructor_iterator(void* apArray, unsigned __int64 auiSize, int aiCount, void (*apConstructor)(void*), void (*apDestructor)(void*));   // eh vector constructor iterator

#define MAX_SCOPED_BUFFER_LIST 10

namespace CryptLibrary {

enum ECompressorErrorCode {
    COMPRESSOR_OK = 0,
    COMPRESSOR_OUT_OF_MEMORY = 3,
    COMPRESSOR_DECOMPRESS_ERROR = 4
};

// What is decompressed and where it goes.
struct CompressorStream {
    unsigned char* pInput;                  // 0x00
    unsigned __int64 uiInputSize;           // 0x08
    unsigned char* pOutput;                 // 0x10
    unsigned __int64 uiOutputSize;          // 0x18
    bool bOwnsOutput;                       // 0x20
    unsigned char m_21[0x30 - 0x21];
    z_stream* pZStream;                     // 0x30
};

class Compressor {
public:
    static ECompressorErrorCode Decompress(CompressorStream& arStream);
};

}   // namespace CryptLibrary

CryptLibrary::ECompressorErrorCode CryptLibrary_CompressorStream_SetInflateMode(CryptLibrary::CompressorStream* apStream);   // starts inflating the stream

namespace CryptLibrary {

static const unsigned int DECOMPRESS_BUFFER_SIZE = 32 * 1024 * 1024;

// src: string in executable 0x14264b2a0 (CryptLibrary::Compressor::Decompress)
ECompressorErrorCode Compressor::Decompress(CompressorStream& arStream)
{
    z_stream* pZStream = arStream.pZStream;
    pZStream->next_in = arStream.pInput;
    pZStream->avail_in = static_cast<unsigned int>(arStream.uiInputSize);
    ECompressorErrorCode eResult = CryptLibrary_CompressorStream_SetInflateMode(&arStream);
    if (eResult != COMPRESSOR_OK)
        return eResult;

    pZStream->avail_out = DECOMPRESS_BUFFER_SIZE;
    unsigned char* pBuffer = static_cast<unsigned char*>(CryptLibrary_CryptLibrary_sAllocator(DECOMPRESS_BUFFER_SIZE));
    if (!pBuffer) {
#line 337 "src\\Compressor\\Compressor.cpp"
        CryptLibrary_CryptLogger_Log("\nError: %s : %u : %s : Out of memory : size %u bytes \n", __FILE__, __LINE__, __FUNCTION__, DECOMPRESS_BUFFER_SIZE);
        return COMPRESSOR_OUT_OF_MEMORY;
    }

    ScopedBuffer_1425fb920 kBufferList[MAX_SCOPED_BUFFER_LIST];
    eh_vector_constructor_iterator(kBufferList, sizeof(ScopedBuffer_1425fb920), MAX_SCOPED_BUFFER_LIST, CryptLibrary_ScopedBuffer_ctor_2, Cleanup::CryptLibrary_ScopedBuffer_dtor_2);
    __nop();
    arStream.uiOutputSize = 0;
    unsigned int BufferListIndex = 0;
    do {
        pZStream->avail_out = DECOMPRESS_BUFFER_SIZE;
        pZStream->next_out = pBuffer;
        int iStatus = inflate(pZStream, 0);
        if (static_cast<unsigned int>(iStatus) <= 1 || iStatus == -5) {
            unsigned __int64 uiProduced = DECOMPRESS_BUFFER_SIZE - pZStream->avail_out;
            if (uiProduced) {
                arStream.uiOutputSize += uiProduced;
                if (BufferListIndex >= MAX_SCOPED_BUFFER_LIST) {
#line 361 "src\\Compressor\\Compressor.cpp"
                    assert(BufferListIndex < MAX_SCOPED_BUFFER_LIST);
                    return COMPRESSOR_DECOMPRESS_ERROR;
                }
                ScopedBuffer_1425fb920* pScoped = &kBufferList[BufferListIndex];
                if (!CryptLibrary_ScopedBuffer_Allocate(pScoped, uiProduced))
                    return COMPRESSOR_OUT_OF_MEMORY;
                memcpy_s(CryptLibrary_ScopedBuffer_Get(pScoped), uiProduced, pBuffer, uiProduced);
                ++BufferListIndex;
            }
        } else {
            CryptLibrary_CryptLogger_Log("\n Error: Decompress Error : %u \n", iStatus);
            return COMPRESSOR_DECOMPRESS_ERROR;
        }
    } while (pZStream->avail_out == 0);

    arStream.pOutput = static_cast<unsigned char*>(CryptLibrary_CryptLibrary_sAllocator(arStream.uiOutputSize));
    arStream.bOwnsOutput = true;
    if (!arStream.pOutput)
        return COMPRESSOR_OUT_OF_MEMORY;

    unsigned __int64 uiOffset = 0;
    unsigned __int64 uiLeft = BufferListIndex;
    if (BufferListIndex) {
        ScopedBuffer_1425fb920* pScoped = kBufferList;
        do {
            memcpy_s(arStream.pOutput + uiOffset, CryptLibrary_ScopedBuffer_Size(pScoped), CryptLibrary_ScopedBuffer_Get(pScoped), CryptLibrary_ScopedBuffer_Size(pScoped));
            uiOffset += CryptLibrary_ScopedBuffer_Size(pScoped);
            ++pScoped;
        } while (--uiLeft);
    }

    float fRatio = static_cast<float>(arStream.uiInputSize) / static_cast<float>(uiOffset);
    CryptLibrary_CryptLogger_Log("\nDebug: Decompressed from size %zu  -> %zu bytes. Compressed space savings: %f \n", arStream.uiInputSize, uiOffset,
        (1.0f - fRatio) * 100.0f);
    DAT_1466a3998(pBuffer);
    return COMPRESSOR_OK;
}

}   // namespace CryptLibrary
}   // namespace f4m_14264b2a0
