#pragma once
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class MemoryHeap; struct MemAddressStub; }
namespace Scaleform { namespace GFx { namespace AS3 { class AbcDataBuffer; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AbcDataBuffer : public Scaleform::RefCountBase<Scaleform::GFx::AS3::AbcDataBuffer, 263> {
public:
    AbcDataBuffer(const Scaleform::String &, unsigned int, unsigned int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int, const char *, int);
    static void * operator new(unsigned __int64, int, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, const char *, int);
    static void * operator new(unsigned __int64, const char *, int);
    static void * operator new(unsigned __int64, Scaleform::MemAddressStub *);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *, int);
    static void * operator new(unsigned __int64, Scaleform::MemoryHeap *);
    static void * operator new(unsigned __int64);
    static void * operator new(unsigned __int64 value, void * ptr) { return ptr; }
    static void operator delete(void *, Scaleform::MemAddressStub *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, const char *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *, int);
    static void operator delete(void *, Scaleform::MemAddressStub *);
    static void operator delete(void *, Scaleform::MemoryHeap *, int, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, const char *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *, int);
    static void operator delete(void *, Scaleform::MemoryHeap *);
    static void operator delete(void *, int, const char *, int);
    static void operator delete(void *, const char *, int);
    static void operator delete(void *);
    static void operator delete(void *, void *);
    bool IsNull() const;
    unsigned int GetLength() const;
    const unsigned char * GetBufferPtr() const;
    const char * GetFileName() const;
    Scaleform::String Name;  // 0x10
    unsigned int DataSize;  // 0x18
    unsigned char Flags;  // 0x1c
    Scaleform::StringLH FileName;  // 0x20
    unsigned char Data[1];  // 0x28
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
