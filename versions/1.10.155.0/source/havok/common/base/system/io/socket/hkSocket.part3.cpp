#include "f4_common.h"
#include <windows.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include <intrin.h>

// @f4 0x1419976c0
// hkSocket::getAddress   hksocket.cpp:215
namespace f4m_1419976d0 {
typedef void (*Callback1V)(uint64_t);
extern uint64_t hkSocket_s_platformGetAddressString;

void hkSocket_getAddress(uint64_t argument1,uint64_t argument2,uint32_t *argument3)
{
  ((Callback1V)(hkSocket_s_platformGetAddressString))((uint64_t)(argument2));
  *argument3 = 0xffffffff;
  return;
}
}   // namespace f4m_1419976d0

// @f4 0x141997770
// hkSocket::ReaderAdapter::read   hksocket.cpp:172
namespace f4m_141997780 {
struct Sink_141997780 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual int unk30(void* buffer, int count);
};

struct Stream_141997780 {
    uint64_t unk00;
    uint64_t unk08;
    Sink_141997780* sink;
};

int hkSocket_ReaderAdapter_read(Stream_141997780* stream, void* buffer, int count)
{
    int written = 0;
    if (count > 0) {
        do {
            int result = stream->sink->unk30((char*)buffer + written, count - written);
            written += result;
            if (result == 0)
                return written;
        } while (written < count);
    }
    return count;
}
}   // namespace f4m_141997780

// @f4 0x1419977f0
// hkSocket::ReaderAdapter::isOk   hksocket.cpp:188
namespace f4m_141997800 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* hkSocket_ReaderAdapter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_141997800

// @f4 0x141997820
// hkSocket::WriterAdapter::write   hksocket.cpp:193
namespace f4m_141997830 {
struct Reader_141997830 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual int read(void* buffer, int count);
};

struct Stream_141997830 {
    uint64_t unk00;
    uint64_t unk08;
    Reader_141997830* reader;
};

int hkSocket_WriterAdapter_write(Stream_141997830* stream, char* buffer, int count)
{
    int total = 0;
    if (count > 0) {
        do {
            int read = stream->reader->read(buffer + total, count - total);
            total += read;
            if (read == 0)
                return total;
        } while (total < count);
    }
    return count;
}
}   // namespace f4m_141997830

// @f4 0x1419978a0
// hkSocket::WriterAdapter::isOk   hksocket.cpp:210
namespace f4m_1419978b0 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x10];
    Object2* m10; // +0x10
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4(void*);
};


void* hkSocket_WriterAdapter_isOk(Object* apArg1, void* apArg2)
{
    apArg1->m10->vf4(apArg2);
    return apArg2;
}
}   // namespace f4m_1419978b0

// @f4 0x1419978d0
// hkSocketCreate   hksocket.cpp:145
namespace f4m_1419978e0 {
typedef uint64_t (*Callback2R)(uint64_t, uint64_t);
extern uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" __declspec(dllimport) void * __stdcall TlsGetValue(uint32_t);
extern void hkBsdSocket_ctor(uint64_t, uint64_t);

void hkSocketCreate_f(void)
{
  int64_t value1;

  value1 = (int64_t)TlsGetValue((uint32_t)(hkMemoryRouter_s_memoryRouter));
  value1 = ((Callback2R)(*(uint64_t *)(**(int64_t **)(value1 + 0x58) + 8)))((uint64_t)(*(int64_t **)(value1 + 0x58)), (uint64_t)(0x48));
  if (value1 == 0) {
    return;
  }
  hkBsdSocket_ctor((uint64_t)(value1), (uint64_t)(0xffffffffffffffff));
  return;
}
}   // namespace f4m_1419978e0

// @f4 0x141997be0
// hkSocket::asyncSelect   hksocket.h:56
namespace f4m_141997bf0 {
struct Object;

struct Object
{
    int m0; // +0x0
};


Object* hkSocket_asyncSelect(void* apArg1, Object* apArg2)
{
    apArg2->m0 = 1;
    return apArg2;
}
}   // namespace f4m_141997bf0
