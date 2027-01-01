#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class MemoryHeap; struct MemAddressStub; }
namespace Scaleform { namespace GFx { namespace AS3 { class AbcDataBuffer; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AbcDataBuffer : public Scaleform::RefCountBase<Scaleform::GFx::AS3::AbcDataBuffer, 263> {
public:
    AbcDataBuffer(const Scaleform::String &arString, unsigned int auiValue, unsigned int auiValue2) :
        Name(arString),
        DataSize(auiValue2),
        Flags(static_cast<unsigned char>(auiValue)) {
    }
    SF_MEMORY_REDEFINE_NEW(AbcDataBuffer, 2)
    static void *operator new(Scaleform::UPInt, void *ptr) { return ptr; }
    static void operator delete(void *, void *) { }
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
