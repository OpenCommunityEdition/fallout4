#pragma once
#include "scaleform/gfx/gfx_loader.h"

namespace Scaleform {

namespace GFx {

namespace `anonymous-namespace' {

struct KeyMapEntryComparator {
    static int Compare(const Scaleform::GFx::TextKeyMap::KeyMapEntry &, const Scaleform::GFx::TextKeyMap::KeyMapEntry &);
    static int Less(const Scaleform::GFx::TextKeyMap::KeyMapEntry &, const Scaleform::GFx::TextKeyMap::KeyMapEntry &);
};

struct KeyCodeComparator {
    static int Compare(const Scaleform::GFx::TextKeyMap::KeyMapEntry &, unsigned int);
    static int Less(const Scaleform::GFx::TextKeyMap::KeyMapEntry &, unsigned int);
};

}  // namespace `anonymous-namespace'

}  // namespace GFx

}  // namespace Scaleform
