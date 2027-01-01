#pragma once
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/gfx/as3/as3_avmdisplayobjcontainer.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"

namespace Scaleform { class MemoryHeap; class String; struct MemAddressStub; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class CharacterDef; class InteractiveObject; class MovieDefImpl; class ResourceId; }}
namespace Scaleform { namespace GFx { namespace AS3 { class AvmLoader; }}}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class AvmLoader : public Scaleform::GFx::DisplayObjContainer, public Scaleform::GFx::AS3::AvmDisplayObjContainer {
    Scaleform::GFx::AS3::AvmLoader * GetThis() { return this; }
public:
    AvmLoader(Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~AvmLoader();
    virtual const char * GetDefaultASClassName() const { return "flash.display.Loader"; }
    virtual Scaleform::String & GetASClassName(Scaleform::String * pstr) const {
        *pstr = "flash.display.Loader";
        return *pstr;
    }

    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const { return 0; }
    SF_MEMORY_REDEFINE_NEW(AvmLoader, 2)
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
