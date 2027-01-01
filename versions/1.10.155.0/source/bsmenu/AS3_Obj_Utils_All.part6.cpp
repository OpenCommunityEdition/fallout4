#include "f4_common.h"
#include <intrin.h>
#include <string.h>
#include <new>
#include <stdint.h>
#include <stddef.h>

// @f4 0x1422a0330
// Scaleform::GFx::AS3::ClassTraits::fl_utils::IDataOutput::`scalar deleting destructor'
namespace f4m_1422a0340 {
namespace Scaleform {
class MemoryHeap {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void Free(void* p);
};
extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap
namespace GFx { namespace AS3 {
template <int Stat>
class RefCountBaseGC {
public:
    virtual ~RefCountBaseGC();
    void Release() const {
        if ((RefCount & 0x3fffff) == 0)
            return;
        --RefCount;
        ReleaseInternal();
    }
private:
    void ReleaseInternal() const;
public:
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    mutable uint32_t RefCount;   // 20
};
template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1)
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            else
                pObject->Release();
        }
    }
    T* pObject;
};
namespace InstanceTraits { class Traits : public RefCountBaseGC<328> {}; }
class Traits {
public:
    virtual ~Traits();
    static void operator delete(void* p) { Scaleform_Memory_pGlobalHeap->Free(p); }
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unka0;
    uint64_t unka8;
    uint64_t unkb0;
    uint64_t unkb8;
    uint64_t unkc0;
};
namespace ClassTraits {
class Traits : public AS3::Traits {
public:
    SPtr<InstanceTraits::Traits> ITraits;   // c8
};
namespace fl { class Object : public ClassTraits::Traits {}; }
namespace fl_utils {
class IDataOutput : public fl::Object {
public:
    void* fl_utils_IDataOutput_scalar_deleting_destructor(unsigned flags);   // vector deleting destructor
};
}
}
}}}

using namespace Scaleform::GFx::AS3;

// src: PC_PDB_2019 0x1422a0340
void* ClassTraits::fl_utils::IDataOutput::fl_utils_IDataOutput_scalar_deleting_destructor(unsigned flags) {
    this->IDataOutput::~IDataOutput();
    if (flags & 1)
        AS3::Traits::operator delete(this);
    return this;
}
}   // namespace f4m_1422a0340
