#include "f4_common.h"
#include <stdint.h>
#include <new>
#include <intrin.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>
#include <stddef.h>

// @f4 0x14216b4d0
// Scaleform::GFx::AS3::ClassTraits::fl::RegExp::~RegExp
namespace f4m_14216b4e0 {
namespace Scaleform {
namespace GFx {
namespace AS3 {

template <int Stat>
class RefCountBaseGC {
public:
    void Release() const {
        if (RefCount & 0x3fffff) {
            --RefCount;
            ReleaseInternal();
        }
    }

private:
    void ReleaseInternal() const;

    uint8_t pad00[0x20];
    mutable uint32_t RefCount;
};

template <class T>
class SPtr {
public:
    ~SPtr() {
        if (pObject) {
            if (reinterpret_cast<uintptr_t>(pObject) & 1) {
                pObject = reinterpret_cast<T*>(reinterpret_cast<uintptr_t>(pObject) - 1);
            } else {
                pObject->Release();
            }
        }
    }

    T* pObject;
};

class Traits {
public:
    virtual ~Traits();

    uint8_t pad08[0xc0];
};

namespace InstanceTraits {

class Traits : public RefCountBaseGC<328> {};

} // namespace InstanceTraits

namespace ClassTraits {

class Traits : public AS3::Traits {
public:
    SPtr<InstanceTraits::Traits> ITraits;
};

namespace fl {

class Object : public ClassTraits::Traits {};

class __declspec(novtable) RegExp : public Object {
public:
    virtual ~RegExp();
};

// src: PC_PDB_2019 0x14216b4e0
RegExp::~RegExp() {}

} // namespace fl
} // namespace ClassTraits
} // namespace AS3
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14216b4e0
