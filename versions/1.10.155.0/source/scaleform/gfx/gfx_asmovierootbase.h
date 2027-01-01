#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_player.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_refcount.h"

namespace Scaleform { class AmpMovieObjectDesc; class Log; class MemoryHeap; class String; struct ArrayDefaultPolicy; template <class T, int U, class V> class Array; template <class T, int U, class V> class ArrayPOD; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class ASString; class ASStringManager; class ASSupport; class AccelerometerEvent; class AppLifecycleEvent; class DisplayObjContainer; class DisplayObject; class EventId; class FunctionHandler; class GeolocationEvent; class InputEventsQueueEntry; class InteractiveObject; class LoadQueueEntry; class LoadStates; class MemoryContext; class MouseState; class MovieDefImpl; class MovieDefRootNode; class MovieImpl; class OrientationEvent; class Value; struct ProcessFocusKeyInfo; }}
namespace Scaleform { namespace Render { template <class T> class Point; }}
namespace Scaleform { namespace Render { namespace Text { class Allocator; }}}

namespace Scaleform {

namespace GFx {

class ASMovieRootBase : public Scaleform::RefCountBase<Scaleform::GFx::ASMovieRootBase, 327> {
public:
    virtual void SetMovie(Scaleform::GFx::MovieImpl * pmovieImpl) { pMovieImpl = pmovieImpl; }
    virtual void AdvanceFrame(bool) = 0;
    virtual void ChangeMouseCursorType(unsigned int, unsigned int) = 0;
    virtual bool CheckAvm() = 0;
    virtual void ClearDisplayList() = 0;
    virtual Scaleform::GFx::MovieDefRootNode * CreateMovieDefRootNode(Scaleform::MemoryHeap *, Scaleform::GFx::MovieDefImpl *, bool) = 0;
    virtual void DoActions() = 0;
    virtual Scaleform::GFx::InteractiveObject * FindTarget(const Scaleform::GFx::ASString &) const = 0;
    virtual void ForceCollect(unsigned int) = 0;
    virtual void ForceEmergencyCollect() = 0;
    virtual void SuspendGC(bool) = 0;
    virtual void ScheduleGC(unsigned int) = 0;
    virtual void GenerateMouseEvents(unsigned int) = 0;
    virtual void GenerateTouchEvents(unsigned int) {}
    virtual void GenerateGestureEvents(Scaleform::GFx::InteractiveObject *, unsigned int, const Scaleform::Render::Point<float> &, const Scaleform::Render::Point<float> &, const Scaleform::Render::Point<float> &, float, unsigned int) {
    }
    virtual Scaleform::GFx::DisplayObjContainer * GetRootMovie(Scaleform::GFx::DisplayObject *) const = 0;
    virtual bool Init(Scaleform::GFx::MovieDefImpl *) = 0;
    virtual void NotifyMouseEvent(const Scaleform::GFx::InputEventsQueueEntry *, const Scaleform::GFx::MouseState &, int) = 0;
    virtual void NotifyOnResize() = 0;
    virtual void NotifyQueueSetFocus(Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType) = 0;
    virtual void NotifyTransferFocus(Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, unsigned int) = 0;
    virtual bool NotifyOnFocusChange(Scaleform::GFx::InteractiveObject *, Scaleform::GFx::InteractiveObject *, unsigned int, Scaleform::GFx::FocusMovedType, Scaleform::GFx::ProcessFocusKeyInfo *) = 0;
    virtual void NotifyGamePadAnalogEvent(const Scaleform::GFx::EventId *) {}
    virtual void NotifyStatusEvent(const Scaleform::GFx::EventId *) {}
    virtual void NotifyAccelerometerEvent(const Scaleform::GFx::EventId *, int) {}
    virtual void NotifyGeolocationEvent(const Scaleform::GFx::EventId *, int) {}
    virtual void OnMovieFocus(bool) = 0;
    virtual void OnNextFrame() = 0;
    virtual void OnDeviceOrientationChanged(const Scaleform::GFx::OrientationEvent &) {}
    virtual void OnAppLifecycleEvent(const Scaleform::GFx::AppLifecycleEvent &) {}
    virtual void OnAccelerometerEvent(const Scaleform::GFx::AccelerometerEvent &) {}
    virtual void OnGeolocationEvent(const Scaleform::GFx::GeolocationEvent &) {}
    virtual void PrintObjectsReport(unsigned long, Scaleform::Log *, const char *) {}
    virtual void GetObjectsTree(Scaleform::Array<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2, Scaleform::ArrayDefaultPolicy> *, Scaleform::MemoryHeap *) {
    }
    virtual Scaleform::AmpMovieObjectDesc * GetDisplayObjectsTree(Scaleform::MemoryHeap *) const { return 0; }
    virtual void ProcessLoadQueueEntry(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::LoadStates *) = 0;
    virtual void ProcessLoadVarsMT(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::LoadStates *, const Scaleform::String &, unsigned __int64, bool) = 0;
    virtual void ProcessLoadBinaryMT(Scaleform::GFx::LoadQueueEntry *, Scaleform::GFx::LoadStates *, const Scaleform::ArrayPOD<unsigned char, 2, Scaleform::ArrayDefaultPolicy> &, unsigned __int64, bool) {
    }
    virtual void RegisterAuxASClasses() = 0;
    virtual void ResolveStickyVariables(Scaleform::GFx::InteractiveObject *) = 0;
    virtual void SetExternalInterfaceRetVal(const Scaleform::GFx::Value &) = 0;
    virtual void SetMemoryParams(unsigned int, unsigned int) = 0;
    virtual void Shutdown() = 0;
    virtual void CreateString(Scaleform::GFx::Value *, const char *) = 0;
    virtual void CreateStringW(Scaleform::GFx::Value *, const wchar_t *) = 0;
    virtual void CreateObject(Scaleform::GFx::Value *, const char *, const Scaleform::GFx::Value *, unsigned int) = 0;
    virtual void CreateArray(Scaleform::GFx::Value *) = 0;
    virtual void CreateFunction(Scaleform::GFx::Value *, Scaleform::GFx::FunctionHandler *, void *) = 0;
    virtual bool SetVariable(const char *, const Scaleform::GFx::Value &, Scaleform::GFx::Movie::SetVarType) = 0;
    virtual bool GetVariable(Scaleform::GFx::Value *, const char *) const = 0;
    virtual bool SetVariableArray(Scaleform::GFx::Movie::SetArrayType, const char *, unsigned int, const void *, unsigned int, Scaleform::GFx::Movie::SetVarType) = 0;
    virtual bool SetVariableArraySize(const char *, unsigned int, Scaleform::GFx::Movie::SetVarType) = 0;
    virtual unsigned int GetVariableArraySize(const char *) = 0;
    virtual bool GetVariableArray(Scaleform::GFx::Movie::SetArrayType, const char *, unsigned int, void *, unsigned int) = 0;
    virtual bool IsAvailable(const char *) const = 0;
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int) = 0;
    virtual bool Invoke(const char *, Scaleform::GFx::Value *, const char *, ...) = 0;
    virtual bool InvokeArgs(const char *, Scaleform::GFx::Value *, const char *, char *) = 0;
    virtual Scaleform::GFx::MemoryContext * GetMemoryContext() const = 0;
    virtual Scaleform::GFx::ASStringManager * GetStringManager() const = 0;
    virtual Scaleform::Render::Text::Allocator * GetTextAllocator() = 0;
    ASMovieRootBase(Scaleform::GFx::ASSupport * pasSupport) :
        pMovieImpl(NULL), pASSupport(pasSupport) {
        AVMVersion = pasSupport->GetAVMVersion();
    }
    virtual ~ASMovieRootBase() {}
    int GetAVMVersion() const { return AVMVersion; }
    Scaleform::GFx::ASSupport * GetASSupport() const { return pASSupport; }
    Scaleform::GFx::MovieImpl * GetMovieImpl() const { return pMovieImpl; }
protected:
    Scaleform::GFx::MovieImpl * pMovieImpl;  // 0x10
    Scaleform::Ptr<Scaleform::GFx::ASSupport> pASSupport;  // 0x18
    unsigned char AVMVersion;  // 0x20
};

}  // namespace GFx

}  // namespace Scaleform
