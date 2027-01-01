#pragma once
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"

namespace Scaleform { class AmpMovieObjectDesc; class AmpServer; class AmpStats; class File; class LogMessageId; class MemoryHeap; class StatBag; class String; struct ArrayDefaultPolicy; template <class T> class Ptr; }
namespace Scaleform { namespace GFx { class ImageResource; class LoadProcess; class Loader; class MovieDef; class MovieImpl; class SocketImplFactory; }}
namespace Scaleform { namespace GFx { namespace AMP { class AppControlInterface; class MessageAppControl; class ServerState; }}}
namespace Scaleform { namespace Render { class Renderer2D; }}

namespace Scaleform {

enum AmpNativeFunctionId {
    Amp_Native_Function_Id_Invalid = -1,
    Amp_Native_Function_Id_Advance,
    Amp_Native_Function_Id_AdvanceFrame,
    Amp_Native_Function_Id_DoActions,
    Amp_Native_Function_Id_ProcessInput,
    Amp_Native_Function_Id_ProcessMouse,
    Amp_Native_Function_Id_GcCollect,
    Amp_Native_Function_Id_GcMarkInCycle,
    Amp_Native_Function_Id_GcScanInUse,
    Amp_Native_Function_Id_GcFreeGarbage,
    Amp_Native_Function_Id_GcFinalize,
    Amp_Native_Function_Id_GcDelayedCleanup,
    Amp_Native_Function_Id_Display,
    Amp_Native_Function_Id_NextCapture,
    Amp_Native_Function_Id_Draw,
    Amp_Native_Function_Id_Present,
    Amp_Native_Function_Id_Tessellate,
    Amp_Native_Function_Id_GlyphTextureMapper_Create,
    Amp_Native_Function_Id_GradientFill,
    Amp_Native_Function_Id_GlyphCache_RasterizeGlyph,
    Amp_Native_Function_Id_GlyphCache_RasterizeShadow,
    Amp_Native_Function_Id_GlyphCache_EvictText,
    Amp_Native_Function_Id_Begin_ObjectInterface,
    Amp_Native_Function_Id_GetVariable,
    Amp_Native_Function_Id_GetVariableArray,
    Amp_Native_Function_Id_GetVariableArraySize,
    Amp_Native_Function_Id_SetVariable,
    Amp_Native_Function_Id_SetVariableArray,
    Amp_Native_Function_Id_SetVariableArraySize,
    Amp_Native_Function_Id_Invoke,
    Amp_Native_Function_Id_InvokeAlias,
    Amp_Native_Function_Id_InvokeArgs,
    Amp_Native_Function_Id_InvokeAliasArgs,
    Amp_Native_Function_Id_ObjectInterface_HasMember,
    Amp_Native_Function_Id_ObjectInterface_GetMember,
    Amp_Native_Function_Id_ObjectInterface_SetMember,
    Amp_Native_Function_Id_ObjectInterface_Invoke,
    Amp_Native_Function_Id_ObjectInterface_DeleteMember,
    Amp_Native_Function_Id_ObjectInterface_VisitMembers,
    Amp_Native_Function_Id_ObjectInterface_GetArraySize,
    Amp_Native_Function_Id_ObjectInterface_SetArraySize,
    Amp_Native_Function_Id_ObjectInterface_GetElement,
    Amp_Native_Function_Id_ObjectInterface_SetElement,
    Amp_Native_Function_Id_ObjectInterface_VisitElements,
    Amp_Native_Function_Id_ObjectInterface_PushBack,
    Amp_Native_Function_Id_ObjectInterface_PopBack,
    Amp_Native_Function_Id_ObjectInterface_RemoveElements,
    Amp_Native_Function_Id_ObjectInterface_GetDisplayMatrix,
    Amp_Native_Function_Id_ObjectInterface_SetDisplayMatrix,
    Amp_Native_Function_Id_ObjectInterface_GetMatrix3D,
    Amp_Native_Function_Id_ObjectInterface_SetMatrix3D,
    Amp_Native_Function_Id_ObjectInterface_IsDisplayObjectActive,
    Amp_Native_Function_Id_ObjectInterface_GetParent,
    Amp_Native_Function_Id_ObjectInterface_GetDisplayInfo,
    Amp_Native_Function_Id_ObjectInterface_SetDisplayInfo,
    Amp_Native_Function_Id_ObjectInterface_SetText,
    Amp_Native_Function_Id_ObjectInterface_GetText,
    Amp_Native_Function_Id_ObjectInterface_GotoAndPlay,
    Amp_Native_Function_Id_ObjectInterface_GetCxform,
    Amp_Native_Function_Id_ObjectInterface_SetCxform,
    Amp_Native_Function_Id_ObjectInterface_CreateEmptyMovieClip,
    Amp_Native_Function_Id_ObjectInterface_AttachMovie,
    Amp_Native_Function_Id_ObjectInterface_ToString,
    Amp_Native_Function_Id_ObjectInterface_GetWorldMatrix,
    Amp_Native_Function_Id_ObjectInterface_InvokeClosure,
    Amp_Native_Function_Id_ObjectInterface_IsInstanceOf,
    Amp_Native_Function_Id_ObjectInterface_IsByteArray,
    Amp_Native_Function_Id_ObjectInterface_GetByteArraySize,
    Amp_Native_Function_Id_ObjectInterface_SetByteArraySize,
    Amp_Native_Function_Id_ObjectInterface_ReadFromByteArray,
    Amp_Native_Function_Id_ObjectInterface_WriteToByteArray,
    Amp_Native_Function_Id_ObjectInterface_GetRawDataPtr,
    Amp_Native_Function_Id_End_ObjectInterface,
    Amp_Num_Native_Function_Ids,
};

enum AmpProfileLevel {
    Amp_Profile_Level_Null = -1,
    Amp_Profile_Level_Low,
    Amp_Profile_Level_Medium,
    Amp_Profile_Level_ActionScript = 1,
    Amp_Profile_Level_High,
};

class AmpServer {
public:
    virtual ~AmpServer();
    virtual void AdvanceFrame() = 0;
    virtual void MovieAdvance(Scaleform::GFx::MovieImpl *) = 0;
    virtual void SetAppControlCallback(Scaleform::GFx::AMP::AppControlInterface *) = 0;
    virtual bool OpenConnection() = 0;
    virtual void CloseConnection() = 0;
    virtual bool IsValidConnection() const = 0;
    virtual unsigned long GetCurrentState() const = 0;
    virtual void SetConnectedApp(const char *) = 0;
    virtual void SetAaMode(const char *) = 0;
    virtual void SetStrokeType(const char *) = 0;
    virtual void SetCurrentLocale(const char *) = 0;
    virtual void SetCurveTolerance(float) = 0;
    virtual void UpdateState(const Scaleform::GFx::AMP::ServerState *) = 0;
    virtual bool IsEnabled() const = 0;
    virtual bool IsPaused() const = 0;
    virtual bool IsProfiling() const = 0;
    virtual bool IsInstructionProfiling() const = 0;
    virtual bool IsInstructionSampling() const = 0;
    virtual bool IsFunctionAggregation() const = 0;
    virtual Scaleform::AmpProfileLevel GetProfileLevel() const = 0;
    virtual void SetProfileLevel(Scaleform::AmpProfileLevel, bool) = 0;
    virtual void SetMemReports(bool, bool) = 0;
    virtual void SetAppControlCaps(const Scaleform::GFx::AMP::MessageAppControl *) = 0;
    virtual void ToggleInternalStatRecording() = 0;
    virtual void SetListeningPort(unsigned long) = 0;
    virtual void SetBroadcastPort(unsigned long) = 0;
    virtual void SetNoBroadcast();
    virtual void SetConnectionWaitTime(unsigned int) = 0;
    virtual void SetHeapLimit(unsigned __int64) = 0;
    virtual void SetInitSocketLib(bool) = 0;
    virtual void SetSocketImplFactory(Scaleform::GFx::SocketImplFactory *) = 0;
    virtual bool HandleNextMessage() = 0;
    virtual void SendLog(const char *, int, Scaleform::LogMessageId) = 0;
    virtual void SendCurrentState() = 0;
    virtual void SendAppControlCaps() = 0;
    virtual void AddMovie(Scaleform::GFx::MovieImpl *) = 0;
    virtual void RemoveMovie(Scaleform::GFx::MovieImpl *) = 0;
    virtual bool FindMovieByHeap(Scaleform::MemoryHeap *, Scaleform::GFx::MovieImpl **) = 0;
    virtual void AddImage(Scaleform::GFx::ImageResource *) = 0;
    virtual void RemoveImage(Scaleform::GFx::ImageResource *) = 0;
    virtual void AddLoader(Scaleform::GFx::Loader *) = 0;
    virtual void RemoveLoader(Scaleform::GFx::Loader *) = 0;
    virtual void AddLoadProcess(Scaleform::GFx::LoadProcess *) = 0;
    virtual void RemoveLoadProcess(Scaleform::GFx::LoadProcess *) = 0;
    virtual void AddSound(unsigned __int64) = 0;
    virtual void RemoveSound(unsigned __int64) = 0;
    virtual void AddStrokes(unsigned long) = 0;
    virtual void RemoveStrokes(unsigned long) = 0;
    virtual void IncrementFontFailures() = 0;
    virtual void IncrementFontOptRead() = 0;
    virtual void DecrementFontOptRead() = 0;
    virtual void SetRenderer(Scaleform::Render::Renderer2D *) = 0;
    virtual unsigned long GetNextSwdHandle() const = 0;
    virtual void AddSwf(unsigned long, const char *, const char *) = 0;
    virtual Scaleform::String GetSwdId(unsigned long) const = 0;
    virtual Scaleform::String GetSwdFilename(unsigned long) const = 0;
    virtual void AddSourceFile(unsigned __int64, const char *) = 0;
    virtual Scaleform::AmpStats * GetDisplayStats() = 0;
    virtual unsigned int GetGpaGroupId() = 0;
    virtual void * GetGpaDomain() = 0;
    static Scaleform::AmpServer & GetInstance();
    static void Init();
    static void Uninit();
protected:
    static Scaleform::AmpServer * AmpServerSingleton;
};

class AmpStats : public Scaleform::RefCountBase<Scaleform::AmpStats, 2> {
public:
    virtual void NativePushCallstack(const char *, Scaleform::AmpNativeFunctionId, unsigned __int64) = 0;
    virtual void NativePopCallstack(unsigned __int64) = 0;
    virtual void AddGcRoots(unsigned long) = 0;
    virtual void AddGcFreedRoots(unsigned long) = 0;
    virtual void GetStats(Scaleform::StatBag *, bool) = 0;
    virtual void SetMovieDef(Scaleform::GFx::MovieDef *) = 0;
    virtual void SetName(const char *) = 0;
    virtual ~AmpStats();
};

class GPAScopedTask {
public:
    GPAScopedTask(const char *);
};

class AmpFunctionTimer {
public:
    AmpFunctionTimer(Scaleform::AmpStats *, const char *, Scaleform::AmpProfileLevel, Scaleform::AmpNativeFunctionId);
    ~AmpFunctionTimer();
private:
    unsigned __int64 StartTicks;  // 0x0
    Scaleform::AmpStats * Stats;  // 0x8
    Scaleform::GPAScopedTask GpaTask;  // 0x10
};

class AmpMovieObjectDesc : public Scaleform::RefCountBase<Scaleform::AmpMovieObjectDesc, 2> {
public:
    void Read(Scaleform::File &);
    void Write(Scaleform::File &) const;
    Scaleform::StringLH Description;  // 0x10
    Scaleform::ArrayLH<Scaleform::Ptr<Scaleform::AmpMovieObjectDesc>, 2, Scaleform::ArrayDefaultPolicy> Children;  // 0x18
};

}  // namespace Scaleform
