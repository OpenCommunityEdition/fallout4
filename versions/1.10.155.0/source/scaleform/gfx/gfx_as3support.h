#pragma once
#include "scaleform/gfx/gfx_characterdef.h"
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_tags.h"

namespace Scaleform { template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ASIMEManager; class ButtonDef; class DisplayObjectBase; class InteractiveObject; class LoadProcess; class MemoryContext; class MovieImpl; class PlaceObject2Tag; class PlaceObject3Tag; class RemoveObject2Tag; class RemoveObjectTag; class ResourceId; struct CharacterCreateInfo; struct MemoryParams; struct TagInfo; }}

namespace Scaleform {

namespace GFx {

class AS3Support : public Scaleform::GFx::ASSupport {
public:
    AS3Support();
    virtual Scaleform::GFx::MovieImpl * CreateMovie(Scaleform::GFx::MemoryContext *);
    virtual Scaleform::GFx::MemoryContext * CreateMemoryContext(const char *, const Scaleform::GFx::MemoryParams &, bool);
    virtual Scaleform::Ptr<Scaleform::GFx::ASIMEManager> CreateASIMEManager();
    virtual Scaleform::GFx::DisplayObjectBase * CreateCharacterInstance(Scaleform::GFx::MovieImpl *, const Scaleform::GFx::CharacterCreateInfo &, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId, Scaleform::GFx::CharacterDef::CharacterDefType);
    virtual void DoActions();
    virtual unsigned char GetAVMVersion() const { return 2; }
    virtual Scaleform::GFx::PlaceObject2Tag * AllocPlaceObject2Tag(Scaleform::GFx::LoadProcess *, unsigned __int64, unsigned char);
    virtual Scaleform::GFx::PlaceObject3Tag * AllocPlaceObject3Tag(Scaleform::GFx::LoadProcess *, unsigned __int64);
    virtual Scaleform::GFx::RemoveObjectTag * AllocRemoveObjectTag(Scaleform::GFx::LoadProcess *);
    virtual Scaleform::GFx::RemoveObject2Tag * AllocRemoveObject2Tag(Scaleform::GFx::LoadProcess *);
    virtual void DoActionLoader(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &) {}
    virtual void DoInitActionLoader(Scaleform::GFx::LoadProcess *, const Scaleform::GFx::TagInfo &) {}
    virtual void ReadButtonActions(Scaleform::GFx::LoadProcess *, Scaleform::GFx::ButtonDef *, Scaleform::GFx::TagType) {}
    virtual void ReadButton2ActionConditions(Scaleform::GFx::LoadProcess *, Scaleform::GFx::ButtonDef *, Scaleform::GFx::TagType) {}
};

}  // namespace GFx

}  // namespace Scaleform
