#pragma once
#include "scaleform/gfx/gfx_interactiveobject.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { namespace GFx { class ASMovieRootBase; class CharacterDef; class DisplayObjContainer; class MovieDefImpl; class ResourceId; class Sprite; }}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class FrameCounter : public Scaleform::GFx::InteractiveObject {
public:
    FrameCounter(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~FrameCounter();
    virtual int CheckAdvanceStatus(bool);
    virtual void AdvanceFrame(bool, float);
    virtual unsigned int GetLoadingFrame() const;
    virtual Scaleform::GFx::CharacterDef * GetCharacterDef() const;
    Scaleform::GFx::DisplayObjContainer * GetRoot();
    void SetRoot(Scaleform::GFx::DisplayObjContainer *);
    virtual void ForceShutdown();
    void AddScriptableMovieClip(Scaleform::GFx::Sprite *);
    void QueueFrameActions();
protected:
    void AddChildsFrameExecutionSnapshot(Scaleform::GFx::DisplayObjContainer *);
private:
    Scaleform::Ptr<Scaleform::GFx::DisplayObjContainer> pRoot;  // 0xd8
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
