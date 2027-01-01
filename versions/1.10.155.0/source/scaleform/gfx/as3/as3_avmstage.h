#pragma once
#include "scaleform/gfx/as3/as3_avmdisplayobjcontainer.h"
#include "scaleform/gfx/gfx_asstring.h"
#include "scaleform/gfx/gfx_displayobjcontainer.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class MemoryHeap; class String; struct ArrayDefaultPolicy; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class DisplayObjContainer; class EventId; class InteractiveObject; class MovieDefImpl; class ResourceId; class Sprite; }}

namespace Scaleform {

namespace GFx {

namespace AS3 {

class FrameExecSnapshot {
public:
    FrameExecSnapshot(Scaleform::MemoryHeap *);
    unsigned __int64 GetSize() const;
    Scaleform::GFx::Sprite * operator[](unsigned __int64) const;
    void PushBack(Scaleform::GFx::Sprite *);
private:
    Scaleform::ArrayDH<Scaleform::Ptr<Scaleform::GFx::Sprite>, 2, Scaleform::ArrayDefaultPolicy> mArray;  // 0x0
};

class Stage : public Scaleform::GFx::DisplayObjContainer {
public:
    virtual void ExecuteFrameTags(unsigned int);
    Stage(Scaleform::GFx::MovieDefImpl *, Scaleform::GFx::ASMovieRootBase *, Scaleform::GFx::InteractiveObject *, Scaleform::GFx::ResourceId);
    virtual ~Stage();
    virtual unsigned int GetLoadingFrame() const { return 1; }
    virtual bool IsFocusEnabled(Scaleform::GFx::FocusMovedType) const { return false; }
    virtual void ExecuteFrame0Events();
    virtual void OnInsertionAsLevel(int);
    virtual unsigned int GetCurrentFrame() const;
    virtual bool GetLabeledFrame(const char *, unsigned int *, bool);
    virtual const Scaleform::String * GetFrameLabel(unsigned int, unsigned int *);
    virtual void GotoFrame(unsigned int);
    void SetHasMouseCursorEventFlag() { ++MouseCursorEventCnt; }
    void ClearHasMouseCursorEventFlag() { --MouseCursorEventCnt; }
    bool HasMouseCursorEvent() const { return MouseCursorEventCnt != 0; }
    Scaleform::GFx::DisplayObjContainer * GetRoot() const { return pRoot; }
    void SetRoot(Scaleform::GFx::DisplayObjContainer * proot) { pRoot = proot; }
    virtual void ForceShutdown();
    virtual Scaleform::GFx::InteractiveObject * GetTopParent(bool ignoreLockRoot) const {
        if (!pParent)
            return const_cast<Stage *>(this);
        return pParent->GetTopParent(ignoreLockRoot);
    }

    void QueueFrameActions();
    const Scaleform::GFx::ASString & GetCurrentStageOrientation() const { return CurrentStageOrientation; }
    void SetOrientation(const Scaleform::GFx::ASString &);
protected:
    virtual void PropagateMouseEvent(const Scaleform::GFx::EventId &);
    virtual Scaleform::GFx::ASString CreateNewInstanceName() const;
private:
    Scaleform::Ptr<Scaleform::GFx::DisplayObjContainer> pRoot;  // 0x110
    Scaleform::Ptr<Scaleform::GFx::InteractiveObject> FrameCounterObj;  // 0x118
    Scaleform::GFx::ASString CurrentStageOrientation;  // 0x120
    unsigned int MouseCursorEventCnt;  // 0x128
};

class AvmStage : public Scaleform::GFx::AS3::AvmDisplayObjContainer {
public:
    AvmStage(Scaleform::GFx::DisplayObjContainer * pdispObj) : AvmDisplayObjContainer(pdispObj) { }
    virtual ~AvmStage();
    virtual void OnEventLoad();
    virtual void OnEventUnload();
    virtual bool OnEvent(const Scaleform::GFx::EventId &);
    virtual const char * GetDefaultASClassName() const { return "flash.display.Stage"; }
    virtual bool IsStage() const { return true; }
};

}  // namespace AS3

}  // namespace GFx

}  // namespace Scaleform
