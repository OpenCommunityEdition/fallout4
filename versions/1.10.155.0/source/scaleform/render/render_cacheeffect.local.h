#pragma once
#include "scaleform/render/render_statebag.h"

namespace Scaleform { namespace Render { class CacheEffect; class State; class TreeCacheNode; }}

namespace Scaleform {

namespace Render {

struct ChainOrderRecord {
    Scaleform::Render::StateType Type;  // 0x0
    unsigned int ChangeFlag;  // 0x4
    Scaleform::Render::CacheEffect * (*Factory)(Scaleform::Render::TreeCacheNode *, const Scaleform::Render::State *, Scaleform::Render::CacheEffect *);  // 0x8
};

}  // namespace Render

}  // namespace Scaleform
