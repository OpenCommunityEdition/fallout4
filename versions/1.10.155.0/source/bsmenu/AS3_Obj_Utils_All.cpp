#include "scaleform/gfx/as3/obj/utils/as3_obj_utils_bytearray.local.h"
#include "sdk/zlib/zlib127/zlib.h"

namespace Scaleform { namespace GFx { namespace AS3 {

void ZStream::SetInput(const unsigned char *apValue, unsigned long aiValue) {
    Stream.next_in = const_cast<unsigned char *>(apValue);
    Stream.avail_in = aiValue;
}

void ZStream::SetOutput(unsigned char *apValue, unsigned long aiValue) {
    Stream.next_out = apValue;
    Stream.avail_out = aiValue;
}

int ZStream::GetAvailOutput() const {
    return Stream.avail_out;
}

}}}  // namespace Scaleform::GFx::AS3
