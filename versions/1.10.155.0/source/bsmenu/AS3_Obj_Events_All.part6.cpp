#include "f4_common.h"
#include <new>
#include <intrin.h>
#include <cstdint>
#include <string.h>
#include <type_traits>
#include <stdint.h>

// @f4 0x142218b40
// Scaleform::GFx::AS3::UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_events::Event *>::~UnboxArgV1<bool,Scaleform::GFx::AS3::Instances::fl_events::Event *>
namespace f4m_142218b50 {
// src: PC_PDB_2019 0x142218b50
// Scaleform AS3 UnboxArgV1<bool, Scaleform::GFx::AS3::Instances::fl_events::Event*>'s destructor: unless the VM is handling an exception, stores the returned bool into
// the result value (kind set, the value union copied whole from a temporary).

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_events
{
class Event;
}
}

class VM
{
public:
    bool IsException() const { return HandleException; }

    uint8_t unk00[0xa8];
    bool HandleException;
};

class Value
{
public:
    enum
    {
        kThisKind = 1,
        kKindMask = 0x1f
    };

    struct VU
    {
        bool V1;
        void* V2;
    };

    void SetKind(unsigned k) { Flags = (Flags & ~kKindMask) | k; }
    void AssignUnsafe(bool v)
    {
        SetKind(kThisKind);
        VU u;
        u.V1 = v;
        value = u;
    }

    uint32_t Flags;
    uint32_t pad04;
    void* Bonus;
    VU value;
};

template <class T>
inline void BoxArgV(Value& arResult, const T& arValue)
{
    Value& rResult = arResult;
    rResult.AssignUnsafe(arValue);
}

template <class R>
struct UnboxArgV0
{
    __forceinline ~UnboxArgV0()
    {
        if (!vm.IsException())
            BoxArgV(result, r);
    }

    VM& vm;
    Value& result;
    R r;
};

template <class R, class A0>
struct UnboxArgV1 : public UnboxArgV0<R>
{
    ~UnboxArgV1();

    A0 a0;
};

template <>
UnboxArgV1<bool, Scaleform::GFx::AS3::Instances::fl_events::Event*>::~UnboxArgV1()
{
}
}
}
}
}   // namespace f4m_142218b50
