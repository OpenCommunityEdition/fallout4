#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_morphcharacter.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_shape.h"
#include "scaleform/gfx/gfx_shapeswf.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/render/render_shapemeshprovider.h"

namespace Scaleform { namespace GFx {

MorphCharacterDef::MorphCharacterDef() {}

MorphCharacterDef::~MorphCharacterDef() {}

bool MorphCharacterDef::IsEqualGeometry(const ShapeBaseCharacterDef &arShapeBaseCharacterDef) const {
    return false;
}

}}  // namespace Scaleform::GFx
