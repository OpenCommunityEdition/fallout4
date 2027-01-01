#include "f4_common.h"
#include <d3d11.h>
#include <intrin.h>
#include <cstdint>
#include <windows.h>

// @f4 0x141d4b570
// BSD3DResourceCreator::ProcessDeferredTextureCopies   bsd3dresourcecreator.cpp:2066
namespace f4m_141d4b580 {
struct D3DResource;
struct Context;
struct ContextMethods {
  void *beforeCopy[46];
  void (*copySubresourceRegion)(Context *, D3DResource *, unsigned, unsigned,
                                unsigned, unsigned, D3DResource *, unsigned,
                                const void *);
};
struct Context {
  ContextMethods *methods;
};
struct TextureHeader {
  unsigned short height, width;
  unsigned char mipCount, format, flags, tileMode;
};
struct Texture {
  void *view;
  D3DResource *resource;
  void *state[3];
  TextureHeader header;
  unsigned streamingState, references;
  unsigned char unknown[4], currentMipLevel, targetMipLevel, status, flags;
};
struct CopyJob {
  Texture *texture;
  D3DResource *resource;
  void *view;
  void *context;
  unsigned firstMip;
};
struct Request {
  unsigned kind, flags;
  void *owner, *state;
  CopyJob *job;
};
struct JobQueue;
struct Pool;
Request *BSTLocklessQueue_PtrMultiProdCons_Next(Pool *);
void BSTLocklessQueue_PtrMultiProdCons_Add(JobQueue *, Request *);
extern "C" __declspec(dllimport) unsigned long __stdcall
WaitForSingleObject(void *, unsigned long);
extern "C" __declspec(dllimport) int __stdcall SetEvent(void *);
extern unsigned DAT_143851a50;
struct Creator {
  char initialization[0x38100];
  char queue[0x10200];
  char requestPool[0x10c00];
  struct Ring {
    CopyJob *copies[32768];
    volatile unsigned readIndex;
    char readerState[124];
    volatile unsigned writeIndex;
    CopyJob *pop() {
      if (readIndex == writeIndex)
        return 0;
      CopyJob *job = copies[readIndex];
      readIndex = (readIndex + 1) & 32767;
      _mm_mfence();
      return job;
    }
  } copyQueue;
  char producerState[0x1c0];
  void *available, *signal;
};
// src: REASONED, copy queued mip ranges before replacing a streamed texture.
void BSD3DResourceCreator_ProcessDeferredTextureCopies(Creator *creator, Context *context) {
  CopyJob *job = creator->copyQueue.pop();
  if (!job)
    return;
  unsigned done = 0;
  do {
    Texture *texture = job->texture;
    if (texture->references > 1) {
      unsigned first = texture->targetMipLevel;
      unsigned count = texture->header.mipCount - first;
      unsigned requested = job->firstMip;
      if (first > requested) {
        first -= requested;
        unsigned i = 0;
        if (count) {
          D3DResource *source = texture->resource;
          do {
            context->methods->copySubresourceRegion(
                context, job->resource, i + first, 0, 0, 0, source, i, 0);
          } while (++i < count);
        }
      } else {
        unsigned offset = requested - first;
        count -= offset;
        unsigned i = 0;
        if (count) {
          D3DResource *source = texture->resource;
          do {
            context->methods->copySubresourceRegion(
                context, job->resource, i, 0, 0, 0, source, i + offset, 0);
          } while (++i < count);
        }
      }

      D3DResource *previous = texture->resource;
      D3DResource *incoming = job->resource;
      texture->flags |= 0xfd;
      texture->resource = incoming;
      job->resource = previous;
      void *view = texture->view;
      texture->view = job->view;
      texture->targetMipLevel = static_cast<unsigned char>(job->firstMip);
      job->view = view;
    }
    WaitForSingleObject(creator->available, ~0ul);
    Request *request =
        BSTLocklessQueue_PtrMultiProdCons_Next(reinterpret_cast<Pool *>(creator->requestPool));
    request->kind = 13;
    request->owner = 0;
    request->job = job;
    BSTLocklessQueue_PtrMultiProdCons_Add(reinterpret_cast<JobQueue *>(creator->queue), request);
    SetEvent(creator->signal);
  } while (++done < DAT_143851a50 && (job = creator->copyQueue.pop()) != 0);
}
}   // namespace f4m_141d4b580
