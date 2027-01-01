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

// @f4 0x141d4b7d0
// BSD3DResourceCreator::ReleaseSRVRequested   bsd3dresourcecreator.cpp:1951
namespace f4m_141d4b7e0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);

struct StandInSRV { virtual void V0(); virtual void V1(); virtual uint32_t Release(); };   // vtable +0x10
struct StandInBuffer {
    char pad[0x18];
    StandInSRV* pShaderResource;
    char pad2[0x3c - 0x20];
    volatile long SRAcquire;
};

extern volatile int32_t BSGraphics_PresentBarrier;

// src: PC_PDB_2019 0x141d4b7e0
void BSD3DResourceCreator_ReleaseSRVRequested(StandInBuffer* apBuffer) {
    if (_InterlockedDecrement(&apBuffer->SRAcquire) == 0) {
        while (BSGraphics_PresentBarrier) {
            Sleep(1);
        }
        apBuffer->pShaderResource->Release();
        apBuffer->pShaderResource = 0;
    }
}
}   // namespace f4m_141d4b7e0

// @f4 0x141d4b830
// BSD3DResourceCreator::ReleaseUAVRequested   bsd3dresourcecreator.cpp:1966
namespace f4m_141d4b840 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long);

extern volatile int BSGraphics_PresentBarrier;   // set while another thread is still using the object

class Object_141d4b840
{
public:
    virtual void v00();
    virtual void v01();
    virtual void Release();
};

struct Holder_141d4b840
{
    char pad00[0x20];
    Object_141d4b840* object;   // 0x20
    char pad28[0x18];
    long refCount;              // 0x40

    void BSD3DResourceCreator_ReleaseUAVRequested();
};

void Holder_141d4b840::BSD3DResourceCreator_ReleaseUAVRequested()
{
    if (_InterlockedDecrement(&refCount) == 0)
    {
        while (BSGraphics_PresentBarrier != 0)
            Sleep(1);
        object->Release();
        object = 0;
    }
}
}   // namespace f4m_141d4b840

// @f4 0x141d4b890
// BSD3DResourceCreator::ReleaseSRVRequested   bsd3dresourcecreator.cpp:1980
namespace f4m_141d4b8a0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t ms);
extern "C" volatile int BSGraphics_PresentBarrier;

struct Cls_141d4b8a0 {
    void* ptr;
};

extern "C" void BSD3DResourceCreator_ReleaseSRVRequested_2(Cls_141d4b8a0* self)
{
    int val = BSGraphics_PresentBarrier;
    if (val != 0) {
        do {
            Sleep(1);
            val = BSGraphics_PresentBarrier;
        } while (val != 0);
    }
    void* p = self->ptr;
    void** vtbl = *reinterpret_cast<void***>(p);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(p);
    self->ptr = nullptr;
}
}   // namespace f4m_141d4b8a0

// @f4 0x141d4b8e0
// BSD3DResourceCreator::ReleaseUAVRequested   bsd3dresourcecreator.cpp:1992
namespace f4m_141d4b8f0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long milliseconds);

extern volatile int32_t BSGraphics_PresentBarrier; // busy flag

struct Job_141d4b8f0
{
    virtual void unk00();
    virtual void unk01();
    virtual void Release(); // slot 2
};

struct Object_141d4b8f0
{
    void BSD3DResourceCreator_ReleaseUAVRequested_2();

    uint8_t        unk00[0x10];
    Job_141d4b8f0* job; // 0x10
};

// Waits until the system is idle, then releases the job.
void Object_141d4b8f0::BSD3DResourceCreator_ReleaseUAVRequested_2()
{
    while (BSGraphics_PresentBarrier)
    {
        Sleep(1);
    }
    job->Release();
    job = NULL;
}
}   // namespace f4m_141d4b8f0
