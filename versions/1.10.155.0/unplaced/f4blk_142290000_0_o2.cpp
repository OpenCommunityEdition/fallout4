#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>


// 1.10.163: 0x142290db0
namespace f4m_142290db0 {
// src: reasoned from the secondary virtual dispatch and the primary base size.
// The concrete types and the purpose of the shared virtual are unknown.
namespace Scaleform
{
    struct PrimaryReceiver
    {
        virtual void FUN_1422911d0() = 0;

        int RefCount;
        void* pWeakProxy;
    };

    struct SecondaryReceiver
    {
        virtual void FUN_1422911d0() = 0;
    };

    template <class Primary, class Secondary>
    struct CombinedReceiver : Primary, Secondary
    {
        CombinedReceiver() {}
        virtual void FUN_1422911d0() override;
    };

    static_assert(sizeof(PrimaryReceiver) == 24, "Unexpected secondary base offset");
    template CombinedReceiver<PrimaryReceiver, SecondaryReceiver>::CombinedReceiver();
}
}   // namespace f4m_142290db0
