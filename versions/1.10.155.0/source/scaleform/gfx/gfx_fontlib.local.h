#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { struct ArrayDefaultPolicy; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class MovieDataDef; }}

namespace Scaleform {

namespace GFx {

class FontLibImpl : public Scaleform::NewOverrideBase<2> {
public:
    Scaleform::Array<Scaleform::Ptr<Scaleform::GFx::MovieDataDef>, 2, Scaleform::ArrayDefaultPolicy> FontMovies;  // 0x0
    Scaleform::String FileToSubstitute;  // 0x18
};

}  // namespace GFx

}  // namespace Scaleform
