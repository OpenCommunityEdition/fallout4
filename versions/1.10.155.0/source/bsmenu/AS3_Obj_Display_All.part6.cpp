#include "f4_common.h"
#include <new>
#include <cstdint>
#include <stdint.h>
#include <algorithm>
#include <string.h>

// @f4 0x14224d020
// Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr::`scalar deleting destructor'
namespace f4m_14224d030 {
void FreeDefaultAlignedAllocation(void* apMemory);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
class Value
{
public:
    struct Extra
    {
        int* pWeak;                         // +0x00
    };

    union VU
    {
        void* pObject;
        unsigned int uiValue;
        char m_bytes[16];
    };

    int Flags;                              // +0x00
    unsigned int m_pad_0004;                // +0x04
    Extra Bonus;                            // +0x08
    VU value;                               // +0x10
};
}
}
}

extern "C" void AS3_Value_ReleaseInternal(Scaleform::GFx::AS3::Value* apValue);
extern "C" void AS3_Value_ReleaseWeakRef(Scaleform::GFx::AS3::Value* apValue);

namespace Scaleform
{
namespace GFx
{
namespace AS3
{
namespace Instances
{
namespace fl_display
{
class MovieClip
{
public:
    class FrameScript
    {
    public:
        class Descr
        {
        public:
            ~Descr();
            static void operator delete(void* apMemory) { FreeDefaultAlignedAllocation(apMemory); }

            Value Method;                   // +0x00
            unsigned int Frame;             // +0x20
        };
    };
};
}
}
}
}
}

// src: PC_PDB_2019 0x14224d030
Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr::~Descr()
{
    if ((Method.Flags & 0x1f) > 9)
    {
        const bool bWeak = (static_cast<unsigned int>(Method.Flags) >> 9) & 1;
        if (bWeak)
            AS3_Value_ReleaseWeakRef(&Method);
        else
            AS3_Value_ReleaseInternal(&Method);
    }
}

void DeleteDescr(Scaleform::GFx::AS3::Instances::fl_display::MovieClip::FrameScript::Descr* apDescr)
{
    delete apDescr;
}
}   // namespace f4m_14224d030
