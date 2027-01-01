#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class String; }
namespace Scaleform { namespace GFx { class FileOpenerBase; class SharedObjectVisitor; }}

namespace Scaleform {

namespace GFx {

class SharedObjectVisitor : public Scaleform::RefCountBaseNTS<Scaleform::GFx::SharedObjectVisitor, 2> {
public:
    virtual void Begin() = 0;
    virtual void PushObject(const Scaleform::String &) = 0;
    virtual void PushArray(const Scaleform::String &) = 0;
    virtual void AddProperty(const Scaleform::String &, const Scaleform::String &, Scaleform::GFx::Value::ValueType) = 0;
    virtual void PopObject() = 0;
    virtual void PopArray() = 0;
    virtual void End() = 0;
};

class SharedObjectManagerBase : public Scaleform::GFx::State {
public:
    virtual bool LoadSharedObject(const Scaleform::String &, const Scaleform::String &, Scaleform::GFx::SharedObjectVisitor *, Scaleform::GFx::FileOpenerBase *) = 0;
    virtual Scaleform::GFx::SharedObjectVisitor * CreateWriter(const Scaleform::String &, const Scaleform::String &, Scaleform::GFx::FileOpenerBase *) = 0;
    SharedObjectManagerBase();
};

}  // namespace GFx

}  // namespace Scaleform
