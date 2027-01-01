#pragma once
#include "scaleform/gfx/gfx_loader.h"
#include "scaleform/gfx/gfx_resource.h"
#include "scaleform/gfx/gfx_types.h"
#include "scaleform/kernel/sf_array.h"
#include "scaleform/kernel/sf_memory.h"
#include "scaleform/kernel/sf_memoryheap.h"
#include "scaleform/kernel/sf_refcount.h"
#include "scaleform/kernel/sf_string.h"
#include "scaleform/render/render_constants.h"
#include "scaleform/render/render_matrix3x4.h"
#include "scaleform/render/render_matrix4x4.h"
#include "scaleform/render/render_viewport.h"

namespace Scaleform { class AmpMovieObjectDesc; class AmpStats; class Log; class MemoryHeap; class StatBag; class String; struct ArrayDefaultPolicy; }
namespace Scaleform { namespace GFx { class ASMovieRootBase; class ASUserData; class ActionControl; class Event; class FunctionHandler; class MemberValueSet; class MemoryContext; class Movie; class MovieDef; class MovieImpl; class ResourceId; class Value; class Viewport; struct ExporterInfo; struct MemberValue; struct MemoryParams; }}
namespace Scaleform { namespace Render { class Color; class Cxform; class ThreadCommandQueue; class TreeRoot; template <class T> class Matrix2x4; template <class T> class Matrix3x4; template <class T> class Matrix4x4; template <class T> class Point; template <class T> class Rect; }}
namespace Scaleform { namespace Render { namespace ContextImpl { template <class T> class DisplayHandle; }}}

namespace Scaleform {

namespace GFx {

class Viewport : public Scaleform::Render::Viewport {
public:
    Viewport(const Scaleform::GFx::Viewport & vp) : Render::Viewport(vp), Scale(vp.Scale), AspectRatio(vp.AspectRatio) { }
    Viewport(int bw, int bh, int left, int top, int w, int h, unsigned int flags);
    Viewport(int, int, int, int, int, int, int, int, int, int, float, float, unsigned int);
    Viewport();
    float Scale;  // 0x2c
    float AspectRatio;  // 0x30
};

class MemoryContext : public Scaleform::RefCountBase<Scaleform::GFx::MemoryContext, 2> {
public:
    virtual ~MemoryContext() {}
protected:
    MemoryContext() { }
};

struct MemoryParams {
    MemoryParams(unsigned __int64 memoryArena) {
        Desc.MinAlign = 16;
        Desc.Granularity = 0x2000;
        Desc.Flags = 0;
        Desc.Limit = 0;
        Desc.HeapId = 0;
        Desc.Reserve = 0x2000;
        Desc.Threshold = 0xFFFFFFFFFFFFFFFF;
        Desc.Arena = memoryArena;
        HeapLimitMultiplier = 0.25f;
        MaxCollectionRoots = 0xFFFFFFFF;
        FramesBetweenCollections = 0xFFFFFFFF;
        InitialDynamicLimit = 0xFFFFFFFF;
        RunsToUpgradeGen = 0xFFFFFFFF;
        RunsToCollectYoung = 0xFFFFFFFF;
        RunsToCollectOld = 0xFFFFFFFF;
    }
    Scaleform::MemoryHeap::HeapDesc Desc;  // 0x0
    float HeapLimitMultiplier;  // 0x40
    unsigned int MaxCollectionRoots;  // 0x44
    unsigned int FramesBetweenCollections;  // 0x48
    unsigned int InitialDynamicLimit;  // 0x4c
    unsigned int RunsToUpgradeGen;  // 0x50
    unsigned int RunsToCollectYoung;  // 0x54
    unsigned int RunsToCollectOld;  // 0x58
};

class MovieDef : public Scaleform::GFx::Resource, public Scaleform::GFx::StateBag {
public:
    enum FileAttrFlags {
        FileAttr_UseNetwork = 1,
        FileAttr_UseActionScript3 = 8,
        FileAttr_HasMetadata = 16,
    };
    struct ImportVisitor {
        virtual ~ImportVisitor();
        virtual void Visit(Scaleform::GFx::MovieDef *, Scaleform::GFx::MovieDef *, const char *) = 0;
    };
    struct ResourceVisitor : public Scaleform::GFx::FileTypeConstants {
        virtual ~ResourceVisitor() { }
        virtual void Visit(Scaleform::GFx::MovieDef *, Scaleform::GFx::Resource *, Scaleform::GFx::ResourceId, const char *) = 0;
    };
    enum VisitResourceMask {
        ResVisit_NestedMovies = 0x8000,
        ResVisit_Fonts = 1,
        ResVisit_Bitmaps,
        ResVisit_GradientImages = 4,
        ResVisit_EditTextFields = 8,
        ResVisit_Sounds = 16,
        ResVisit_Sprite = 32,
        ResVisit_AllLocalImages = 6,
        ResVisit_AllImages = 0x8006,
    };
    virtual unsigned int GetVersion() const = 0;
    virtual unsigned int GetLoadingFrame() const = 0;
    virtual float GetWidth() const = 0;
    virtual float GetHeight() const = 0;
    virtual unsigned int GetFrameCount() const = 0;
    virtual float GetFrameRate() const = 0;
    virtual Scaleform::Render::Rect<float> GetFrameRect() const = 0;
    virtual unsigned int GetSWFFlags() const = 0;
    virtual const char * GetFileURL() const = 0;
    virtual void WaitForLoadFinish(bool) const = 0;
    virtual void WaitForFrame(unsigned int) const = 0;
    virtual unsigned int GetFileAttributesA() const = 0;
    virtual unsigned int GetMetadata(char *, unsigned int) const = 0;
    virtual Scaleform::MemoryHeap * GetLoadDataHeap() const = 0;
    virtual Scaleform::MemoryHeap * GetBindDataHeap() const = 0;
    virtual Scaleform::MemoryHeap * GetImageHeap() const = 0;
    virtual Scaleform::GFx::Resource * GetMovieDataResource() const = 0;
    virtual const Scaleform::GFx::ExporterInfo * GetExporterInfo() const = 0;
    virtual Scaleform::GFx::MemoryContext * CreateMemoryContext(const char *, const Scaleform::GFx::MemoryParams &, bool) = 0;
    virtual Scaleform::GFx::Movie * CreateInstance(const Scaleform::GFx::MemoryParams & initFirstFrame, bool memoryArena, Scaleform::GFx::ActionControl * actionControl, Scaleform::Render::ThreadCommandQueue * queue) = 0;
    virtual Scaleform::GFx::Movie * CreateInstance(Scaleform::GFx::MemoryContext * initFirstFrame, bool memoryArena, Scaleform::GFx::ActionControl * actionControl, Scaleform::Render::ThreadCommandQueue * queue) = 0;
    virtual void VisitImportedMovies(Scaleform::GFx::MovieDef::ImportVisitor *) = 0;
    virtual void VisitResources(Scaleform::GFx::MovieDef::ResourceVisitor *, unsigned int) = 0;
    virtual Scaleform::GFx::Resource * GetResource(const char *) const = 0;
    Scaleform::GFx::Movie * CreateInstance(bool initFirstFrame, unsigned __int64 memoryArena, Scaleform::GFx::ActionControl * actionControl, Scaleform::Render::ThreadCommandQueue * queue);
};

class ImportVisitor : public Scaleform::GFx::State, public Scaleform::GFx::MovieDef::ImportVisitor, public Scaleform::GFx::FileTypeConstants {
public:
    ImportVisitor();
    virtual ~ImportVisitor();
    virtual void Visit(Scaleform::GFx::MovieDef *, Scaleform::GFx::MovieDef *, const char *) = 0;
};

class Value {
public:
    class DisplayInfo {
    public:
        enum Flags {
            V_x = 1,
            V_y,
            V_rotation = 4,
            V_xscale = 8,
            V_yscale = 16,
            V_alpha = 32,
            V_visible = 64,
            V_z = 128,
            V_xrotation = 256,
            V_yrotation = 512,
            V_zscale = 0x400,
            V_FOV = 0x800,
            V_projMatrix3D = 0x1000,
            V_viewMatrix3D = 0x2000,
            V_edgeaaMode = 0x4000,
        };
        DisplayInfo(bool);
        DisplayInfo(double);
        DisplayInfo(double, double);
        DisplayInfo();
        void Clear();
        void Initialize(unsigned short, double, double, double, double, double, double, bool, double, double, double, double, double, const Scaleform::Render::Matrix3x4<float> *, const Scaleform::Render::Matrix4x4<float> *, Scaleform::Render::EdgeAAMode);
        void SetX(double x) {
            VarsSet |= 1;
            X = x;
        }
        void SetY(double y) {
            VarsSet |= 2;
            Y = y;
        }
        void SetRotation(double degrees) {
            VarsSet |= 4;
            Rotation = degrees;
        }
        void SetXScale(double xscale) {
            VarsSet |= 8;
            XScale = xscale;
        }
        void SetYScale(double yscale) {
            VarsSet |= 0x10;
            YScale = yscale;
        }
        void SetAlpha(double alpha) {
            VarsSet |= 0x20;
            Alpha = alpha;
        }
        void SetVisible(bool visible) {
            VarsSet |= 0x40;
            Visible = visible;
        }
        void SetZ(double);
        void SetXRotation(double degrees) {
            XRotation = degrees;
            VarsSet |= 0x100;
        }
        void SetYRotation(double degrees) {
            YRotation = degrees;
            VarsSet |= 0x200;
        }
        void SetZScale(double zscale) {
            ZScale = zscale;
            VarsSet |= 0x400;
        }
        void SetFOV(double fov) {
            FOV = fov;
            VarsSet |= 0x800;
        }
        void SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float> * pmat) {
            if (pmat) {
                VarsSet |= V_projMatrix3D;
                ProjectionMatrix3D = *pmat;
            }
            else
                VarsSet &= ~V_projMatrix3D;
        }

        void SetViewMatrix3D(const Scaleform::Render::Matrix3x4<float> * pmat) {
            if (pmat) {
                VarsSet |= V_viewMatrix3D;
                ViewMatrix3D = *pmat;
            }
            else
                VarsSet &= ~V_viewMatrix3D;
        }

        void SetEdgeAAMode(Scaleform::Render::EdgeAAMode edgeAAMode) {
            EdgeAAMode = edgeAAMode;
            VarsSet |= 0x4000;
        }
        void SetPosition(double, double);
        void SetScale(double, double);
        void Set(double x, double y, double rotation, double xscale, double yscale, double alpha, bool visible, double z, double xrotation, double yrotation, double zscale) {
            X = x;
            Y = y;
            Rotation = rotation;
            XScale = xscale;
            YScale = yscale;
            Alpha = alpha;
            Visible = visible;
            Z = z;
            XRotation = xrotation;
            YRotation = yrotation;
            ZScale = zscale;
            VarsSet |= V_x | V_y | V_rotation | V_xscale | V_yscale | V_alpha | V_visible | V_z | V_xrotation | V_yrotation | V_zscale;
        }

        void Set(double, double, double, double, double, double, bool);
        double GetX() const { return X; }
        double GetY() const { return Y; }
        double GetRotation() const { return Rotation; }
        double GetXScale() const { return XScale; }
        double GetYScale() const { return YScale; }
        double GetAlpha() const { return Alpha; }
        bool GetVisible() const { return Visible; }
        double GetZ() const { return Z; }
        double GetXRotation() const { return XRotation; }
        double GetYRotation() const { return YRotation; }
        double GetZScale() const { return ZScale; }
        double GetFOV() const { return FOV; }
        const Scaleform::Render::Matrix4x4<float> * GetProjectionMatrix3D() const {
            return IsFlagSet(V_projMatrix3D) ? &ProjectionMatrix3D : NULL;
        }

        const Scaleform::Render::Matrix3x4<float> * GetViewMatrix3D() const { return IsFlagSet(V_viewMatrix3D) ? &ViewMatrix3D : NULL; }
        Scaleform::Render::EdgeAAMode GetEdgeAAMode() const { return EdgeAAMode; }
        bool IsFlagSet(unsigned int value) const { return (value & VarsSet) != 0; }
    private:
        void SetFlags(unsigned int flags) { VarsSet |= flags; }
        void ClearFlags(unsigned int flags) { VarsSet &= ~flags; }
        double X;  // 0x0
        double Y;  // 0x8
        double Rotation;  // 0x10
        double XScale;  // 0x18
        double YScale;  // 0x20
        double Alpha;  // 0x28
        double Z;  // 0x30
        double XRotation;  // 0x38
        double YRotation;  // 0x40
        double ZScale;  // 0x48
        double FOV;  // 0x50
        Scaleform::Render::Matrix3x4<float> ViewMatrix3D;  // 0x60
        Scaleform::Render::Matrix4x4<float> ProjectionMatrix3D;  // 0x90
        Scaleform::Render::EdgeAAMode EdgeAAMode;  // 0xd0
        unsigned short VarsSet;  // 0xd4
        bool Visible;  // 0xd6
    };
    enum ValueTypeControl {
        VTC_ConvertBit = 128,
        VTC_ManagedBit = 64,
        VTC_OrphanedBit = 32,
        VTC_TypeMask = 143,
    };
    class ObjectInterface : public Scaleform::NewOverrideBase<327> {
    public:
        class ObjVisitor {
        public:
            virtual ~ObjVisitor();
            virtual bool IncludeAS3PublicMembers() const;
            virtual void Visit(const char *, const Scaleform::GFx::Value &) = 0;
        };
        class ArrVisitor {
        public:
            virtual ~ArrVisitor() {}
            virtual void Visit(unsigned int, const Scaleform::GFx::Value &) = 0;
        };
        virtual ~ObjectInterface() { }
        ObjectInterface(Scaleform::GFx::MovieImpl * pmovieRoot) : pMovieRoot(pmovieRoot) { }
        void ObjectAddRef(Scaleform::GFx::Value *, void *);
        void ObjectRelease(Scaleform::GFx::Value *, void *);
        bool HasMember(void *, const char *, bool) const;
        bool GetMember(void *, const char *, Scaleform::GFx::Value *, bool) const;
        bool SetMember(void *, const char *, const Scaleform::GFx::Value &, bool);
        bool Invoke(void *, Scaleform::GFx::Value *, const char *, const Scaleform::GFx::Value *, unsigned __int64, bool);
        bool InvokeClosure(void *, unsigned __int64, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned __int64);
        bool DeleteMember(void *, const char *, bool);
        void VisitMembers(void *, Scaleform::GFx::Value::ObjectInterface::ObjVisitor *, bool) const;
        unsigned int GetArraySize(void *) const;
        bool SetArraySize(void *, unsigned int);
        bool GetElement(void *, unsigned int, Scaleform::GFx::Value *) const;
        bool SetElement(void *, unsigned int, const Scaleform::GFx::Value &);
        void VisitElements(void *, Scaleform::GFx::Value::ObjectInterface::ArrVisitor *, unsigned int, int) const;
        bool PushBack(void *, const Scaleform::GFx::Value &);
        bool PopBack(void *, Scaleform::GFx::Value *);
        bool RemoveElements(void *, unsigned int, int);
        bool IsInstanceOf(void *, const char *) const;
        bool IsByteArray(void *) const;
        unsigned int GetByteArraySize(void *) const;
        void SetByteArraySize(void *, unsigned __int64);
        bool ReadFromByteArray(void *, unsigned char *, unsigned __int64) const;
        bool WriteToByteArray(void *, const unsigned char *, unsigned __int64);
        void * GetRawDataPtr(void *);
        bool IsDisplayObjectActive(void *) const;
        bool GetParent(void *, Scaleform::GFx::Value *) const;
        bool GetDisplayInfo(void *, Scaleform::GFx::Value::DisplayInfo *) const;
        bool SetDisplayInfo(void *, const Scaleform::GFx::Value::DisplayInfo &);
        bool GetWorldMatrix(void *, Scaleform::Render::Matrix2x4<float> *) const;
        bool GetDisplayMatrix(void *, Scaleform::Render::Matrix2x4<float> *) const;
        bool SetDisplayMatrix(void *, const Scaleform::Render::Matrix2x4<float> &);
        bool GetMatrix3D(void *, Scaleform::Render::Matrix3x4<float> *) const;
        bool SetMatrix3D(void *, const Scaleform::Render::Matrix3x4<float> &);
        bool GetCxform(void *, Scaleform::Render::Cxform *) const;
        bool SetCxform(void *, const Scaleform::Render::Cxform &);
        bool GetText(void *, Scaleform::GFx::Value *, bool) const;
        bool SetText(void *, const wchar_t *, bool);
        bool SetText(void *, const char *, bool);
        bool CreateEmptyMovieClip(void *, Scaleform::GFx::Value *, const char *, long);
        bool AttachMovie(void *, Scaleform::GFx::Value *, const char *, const char *, long, const Scaleform::GFx::MemberValueSet *);
        bool GotoAndPlay(void *, unsigned int, bool);
        bool GotoAndPlay(void *, const char *, bool);
        void ToString(Scaleform::String *, const Scaleform::GFx::Value &) const;
        void SetUserData(void *, Scaleform::GFx::ASUserData *, bool);
        Scaleform::GFx::ASUserData * GetUserData(void *, bool) const;
        bool CreateObjectValue(Scaleform::GFx::Value *, void *, bool);
        Scaleform::AmpStats * GetAdvanceStats() const;
        bool IsSameContext(Scaleform::GFx::Value::ObjectInterface *);
        Scaleform::GFx::MovieImpl * GetMovieImpl() const { return pMovieRoot; }
    protected:
        Scaleform::GFx::MovieImpl * pMovieRoot;  // 0x8
    };
    enum ValueType {
        VT_Undefined,
        VT_Null,
        VT_Boolean,
        VT_Int,
        VT_UInt,
        VT_Number,
        VT_String,
        VT_StringW,
        VT_Object,
        VT_Array,
        VT_DisplayObject,
        VT_Closure,
        VT_ConvertBoolean = 130,
        VT_ConvertInt,
        VT_ConvertUInt,
        VT_ConvertNumber,
        VT_ConvertString,
        VT_ConvertStringW,
    };
    union ValueUnion {
        union {
            long IValue;  // 0x0
            unsigned long UIValue;  // 0x0
            double NValue;  // 0x0
            bool BValue;  // 0x0
            const char * pString;  // 0x0
            const char ** pStringManaged;  // 0x0
            const wchar_t * pStringW;  // 0x0
            void * pData;  // 0x0
        };
    };
    typedef Scaleform::GFx::Value::ObjectInterface::ObjVisitor ObjectVisitor;
    typedef Scaleform::GFx::Value::ObjectInterface::ArrVisitor ArrayVisitor;
    Value(const Scaleform::GFx::Value & v) : pObjectInterface(NULL), Type(v.Type) {
        mValue = v.mValue;
        DataAux = v.DataAux;
        if (v.IsManagedValue())
            AcquireManagedValue(v);
    }

    Value(const wchar_t * v) : pObjectInterface(0), Type(VT_StringW) { mValue.pString = reinterpret_cast<const char *>(v); }
    Value(const char * v) : pObjectInterface(0), Type(VT_String) { mValue.pString = v; }
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(double v) : pObjectInterface(NULL), Type(VT_Number) { mValue.NValue = v; }
    Value(unsigned long v) : pObjectInterface(0), Type(VT_UInt) { mValue.IValue = v; }
    Value(long v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(Scaleform::GFx::Value::ValueType v) : pObjectInterface(0), Type(v) { mValue.pString = 0; }
    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    ~Value() {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = VT_Undefined;
    }

    const Scaleform::GFx::Value & operator=(const Scaleform::GFx::Value & src) {
        if (this != &src) {
            if (IsManagedValue())
                ReleaseManagedValue();
            Type = src.Type;
            mValue = src.mValue;
            DataAux = src.DataAux;
            if (src.IsManagedValue())
                AcquireManagedValue(src);
        }
        return *this;
    }

    bool operator==(const Scaleform::GFx::Value & other) const;
    Scaleform::String ToString() const;
    const wchar_t * ToStringW(wchar_t *, unsigned __int64) const;
    Scaleform::GFx::Value::ValueType GetType() const { return Scaleform::GFx::Value::ValueType(Type & 0x8F); }
    bool IsUndefined() const { return (Type & VTC_TypeMask) == 0; }
    bool IsNull() const { return (Type & VTC_TypeMask) == 1; }
    bool IsBool() const { return (Type & VTC_TypeMask) == 2; }
    bool IsInt() const { return (Type & VTC_TypeMask) == 3; }
    bool IsUInt() const { return (Type & VTC_TypeMask) == 4; }
    bool IsNumber() const { return (Type & VTC_TypeMask) == 5; }
    bool IsNumeric() const;
    bool IsString() const { return (Type & VTC_TypeMask) == 6; }
    bool IsStringW() const;
    bool IsObject() const { return static_cast<unsigned int>((Type & VTC_TypeMask) - 8) <= 3; }
    bool IsArray() const { return (Type & VTC_TypeMask) == 9; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == 10; }
    bool IsClosure() const;
    bool IsOrphaned() const;
    bool GetBool() const { return mValue.BValue; }
    long GetInt() const { return mValue.IValue; }
    unsigned long GetUInt() const { return mValue.IValue; }
    double GetNumber() const { return mValue.NValue; }
    const char * GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }
    const wchar_t * GetStringW() const { return reinterpret_cast<const wchar_t *>(mValue.pString); }
    void SetUndefined() { ChangeType(VT_Undefined); }
    void SetNull() { ChangeType(VT_Null); }
    void SetBoolean(bool v) {
        ChangeType(VT_Boolean);
        mValue.BValue = v;
    }
    void SetInt(long v) {
        ChangeType(VT_Int);
        mValue.IValue = v;
    }
    void SetUInt(unsigned long v) {
        ChangeType(VT_UInt);
        mValue.IValue = v;
    }
    void SetNumber(double v) {
        ChangeType(VT_Number);
        mValue.NValue = v;
    }
    void SetString(const char * p) {
        ChangeType(VT_String);
        mValue.pString = p;
    }
    void SetStringW(const wchar_t * p) {
        ChangeType(VT_StringW);
        mValue.pStringW = p;
    }
    void SetConvertBoolean();
    void SetConvertNumber();
    void SetConvertString();
    void SetConvertStringW();
    bool HasMember(const char * name) const {
        return pObjectInterface->HasMember(const_cast<char *>(mValue.pString), name, (Type & VTC_TypeMask) == 10);
    }
    bool GetMember(const char * name, Scaleform::GFx::Value * pval) const {
        return pObjectInterface->GetMember(const_cast<char *>(mValue.pString), name, pval, (Type & VTC_TypeMask) == 10);
    }
    bool SetMember(const char * name, const Scaleform::GFx::Value & val) {
        return pObjectInterface->SetMember(const_cast<char *>(mValue.pString), name, val, (Type & VTC_TypeMask) == 10);
    }
    bool InvokeSelf(Scaleform::GFx::Value *);
    bool InvokeSelf(Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned __int64);
    bool Invoke(const char * name, Scaleform::GFx::Value * presult) {
        return pObjectInterface->Invoke(const_cast<char *>(mValue.pString), presult, name, 0, 0, (Type & VTC_TypeMask) == 10);
    }
    bool Invoke(const char * name, Scaleform::GFx::Value * presult, const Scaleform::GFx::Value * pargs, unsigned __int64 nargs) {
        return pObjectInterface->Invoke(const_cast<char *>(mValue.pString), presult, name, pargs, nargs, (Type & VTC_TypeMask) == 10);
    }
    void VisitMembers(Scaleform::GFx::Value::ObjectInterface::ObjVisitor *) const;
    bool DeleteMember(const char *);
    void SetUserData(Scaleform::GFx::ASUserData *);
    Scaleform::GFx::ASUserData * GetUserData() const;
    unsigned int GetArraySize() const { return pObjectInterface->GetArraySize(const_cast<char *>(mValue.pString)); }
    bool SetArraySize(unsigned int sz) { return pObjectInterface->SetArraySize(const_cast<char *>(mValue.pString), sz); }
    bool GetElement(unsigned int idx, Scaleform::GFx::Value * pval) const {
        return pObjectInterface->GetElement(const_cast<char *>(mValue.pString), idx, pval);
    }
    bool SetElement(unsigned int idx, const Scaleform::GFx::Value & val) {
        return pObjectInterface->SetElement(const_cast<char *>(mValue.pString), idx, val);
    }
    void VisitElements(Scaleform::GFx::Value::ObjectInterface::ArrVisitor * visitor) const {
        pObjectInterface->VisitElements(const_cast<char *>(mValue.pString), visitor, 0, -1);
    }
    void VisitElements(Scaleform::GFx::Value::ObjectInterface::ArrVisitor * visitor, unsigned int idx, int count) const {
        pObjectInterface->VisitElements(const_cast<char *>(mValue.pString), visitor, idx, count);
    }
    bool PushBack(const Scaleform::GFx::Value & val) { return pObjectInterface->PushBack(const_cast<char *>(mValue.pString), val); }
    bool PopBack(Scaleform::GFx::Value *);
    bool RemoveElements(unsigned int idx, int count) {
        return pObjectInterface->RemoveElements(const_cast<char *>(mValue.pString), idx, count);
    }
    bool RemoveElement(unsigned int idx) { return pObjectInterface->RemoveElements(const_cast<char *>(mValue.pString), idx, 1); }
    bool ClearElements() { return pObjectInterface->RemoveElements(const_cast<char *>(mValue.pString), 0, -1); }
    bool IsInstanceOf(const char *) const;
    bool IsByteArray() const;
    unsigned int GetByteArraySize() const;
    void SetByteArraySize(unsigned __int64);
    bool ReadFromByteArray(unsigned char *, unsigned __int64);
    bool WriteToByteArray(const unsigned char *, unsigned __int64);
    void * GetRawDataPtr();
    bool IsDisplayObjectActive() const;
    bool GetParent(Scaleform::GFx::Value *) const;
    bool GetDisplayInfo(Scaleform::GFx::Value::DisplayInfo * pinfo) const {
        return pObjectInterface->GetDisplayInfo(const_cast<char *>(mValue.pString), pinfo);
    }
    bool SetDisplayInfo(const Scaleform::GFx::Value::DisplayInfo & info) {
        return pObjectInterface->SetDisplayInfo(const_cast<char *>(mValue.pString), info);
    }
    bool GetWorldMatrix(Scaleform::Render::Matrix2x4<float> *apMatrix2x4) const {
        return pObjectInterface->GetWorldMatrix(const_cast<char *>(mValue.pString), apMatrix2x4);
    }
    bool GetDisplayMatrix(Scaleform::Render::Matrix2x4<float> *) const;
    bool SetDisplayMatrix(const Scaleform::Render::Matrix2x4<float> &);
    bool GetMatrix3D(Scaleform::Render::Matrix3x4<float> *) const;
    bool SetMatrix3D(const Scaleform::Render::Matrix3x4<float> &);
    bool GetColorTransform(Scaleform::Render::Cxform * pcx) const {
        return pObjectInterface->GetCxform(const_cast<char *>(mValue.pString), pcx);
    }
    bool SetColorTransform(Scaleform::Render::Cxform & cx) { return pObjectInterface->SetCxform(const_cast<char *>(mValue.pString), cx); }
    bool SetText(const wchar_t * ptext);
    bool SetText(const char * ptext) { return pObjectInterface->SetText(const_cast<char *>(mValue.pString), ptext, false); }
    bool SetTextHTML(const wchar_t * phtml);
    bool SetTextHTML(const char * phtml) { return pObjectInterface->SetText(const_cast<char *>(mValue.pString), phtml, true); }
    bool GetText(Scaleform::GFx::Value *) const;
    bool GetTextHTML(Scaleform::GFx::Value *) const;
    bool CreateEmptyMovieClip(Scaleform::GFx::Value *, const char *, long);
    bool AttachMovie(Scaleform::GFx::Value * pmc, const char * symbolName, const char * instanceName, long depth, const Scaleform::GFx::MemberValueSet * initArgs) {
        return pObjectInterface->AttachMovie(const_cast<char *>(mValue.pString), pmc, symbolName, instanceName, depth, initArgs);
    }
    bool GotoAndPlay(unsigned int frame) { return pObjectInterface->GotoAndPlay(const_cast<char *>(mValue.pString), frame, false); }
    bool GotoAndPlay(const char * frame) { return pObjectInterface->GotoAndPlay(const_cast<char *>(mValue.pString), frame, false); }
    bool GotoAndStop(unsigned int frame) { return pObjectInterface->GotoAndPlay(const_cast<char *>(mValue.pString), frame, true); }
    bool GotoAndStop(const char * frame) { return pObjectInterface->GotoAndPlay(const_cast<char *>(mValue.pString), frame, true); }
    Scaleform::GFx::Movie * GetMovie() const;
protected:
    bool IsManagedValue() const { return (static_cast<unsigned>(Type) >> 6) & 1; }
    void ChangeType(Scaleform::GFx::Value::ValueType type) {
        if (IsManagedValue())
            ReleaseManagedValue();
        Type = type;
    }
    void AcquireManagedValue(const Scaleform::GFx::Value & src) {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue() {
        pObjectInterface->ObjectRelease(this, const_cast<char *>(mValue.pString));
        pObjectInterface = 0;
    }
    Scaleform::GFx::Value::ObjectInterface * pObjectInterface;  // 0x0
    Scaleform::GFx::Value::ValueType Type;  // 0x8
    Scaleform::GFx::Value::ValueUnion mValue;  // 0x10
    unsigned __int64 DataAux;  // 0x18
};

struct MemberValue {
    MemberValue(const Scaleform::String &, const Scaleform::GFx::Value &);
    Scaleform::String Key;  // 0x0
    Scaleform::GFx::Value mValue;  // 0x8
};

class MemberValueSet : public Scaleform::ArrayCPP<Scaleform::GFx::MemberValue, 2, Scaleform::ArrayDefaultPolicy> {
};

class ASUserData : public Scaleform::RefCountBase<Scaleform::GFx::ASUserData, 2> {
public:
    virtual void OnDestroy(Scaleform::GFx::Movie *, void *) = 0;
    ASUserData();
    virtual ~ASUserData();
    void SetLastObjectValue(Scaleform::GFx::Value::ObjectInterface *, void *, bool);
    bool GetLastObjectValue(Scaleform::GFx::Value *) const;
private:
    Scaleform::GFx::Value::ObjectInterface * pLastObjectInterface;  // 0x10
    void * pLastData;  // 0x18
    bool IsLastDispObj;  // 0x20
};

class FunctionHandler : public Scaleform::RefCountBase<Scaleform::GFx::FunctionHandler, 2> {
public:
    struct Params {
        Scaleform::GFx::Value * pRetVal;  // 0x0
        Scaleform::GFx::Movie * pMovie;  // 0x8
        Scaleform::GFx::Value * pThis;  // 0x10
        Scaleform::GFx::Value * pArgsWithThisRef;  // 0x18
        Scaleform::GFx::Value * pArgs;  // 0x20
        unsigned int ArgCount;  // 0x28
        void * pUserData;  // 0x30
    };
    virtual void Call(const Scaleform::GFx::FunctionHandler::Params &) = 0;
    virtual ~FunctionHandler() {}
};

class VirtualKeyboardInterface : public Scaleform::GFx::State {
public:
    virtual void OnInputTextfieldFocusIn(bool, const Scaleform::Render::Rect<float> &) = 0;
    virtual void OnInputTextfieldFocusOut() = 0;
    VirtualKeyboardInterface();
};

class ExternalInterface : public Scaleform::GFx::State {
public:
    virtual void Callback(Scaleform::GFx::Movie *, const char *, const Scaleform::GFx::Value *, unsigned int) = 0;
    ExternalInterface();
    virtual ~ExternalInterface();
};

class ExtensionContextInterface : public Scaleform::GFx::State {
public:
    virtual bool Call(const char *, const char *, const char *, unsigned int, const Scaleform::GFx::Value * const, Scaleform::GFx::Value * const) = 0;
    virtual const char * GetExtensionDirectory(const char *) = 0;
    virtual void FinalizeExtensionContext(const char *, const char *) = 0;
    virtual void InitializeExtensionContext(const char *, const char *) = 0;
    virtual Scaleform::GFx::Value * GetActionScriptData(const char *, const char *) = 0;
    virtual void SetActionScriptData(const char *, const char *, Scaleform::GFx::Value *) = 0;
    virtual void SetMovie(Scaleform::GFx::Movie *) = 0;
    ExtensionContextInterface();
};

class MultitouchInterface : public Scaleform::GFx::State {
public:
    enum GestureMask {
        MTG_None,
        MTG_Pan,
        MTG_Zoom,
        MTG_Rotate = 4,
        MTG_Swipe = 8,
    };
    enum MultitouchInputMode {
        MTI_None,
        MTI_TouchPoint,
        MTI_Gesture,
        MTI_Mixed,
    };
    virtual unsigned int GetMaxTouchPoints() const = 0;
    virtual unsigned long GetSupportedGesturesMask() const = 0;
    virtual bool SetMultitouchInputMode(Scaleform::GFx::MultitouchInterface::MultitouchInputMode) = 0;
    MultitouchInterface();
};

class AccelerometerInterface : public Scaleform::GFx::State {
public:
    virtual bool RegisterAccelerometer(int) = 0;
    virtual bool UnregisterAccelerometer(int) = 0;
    virtual bool IsAccelerometerMuted() const = 0;
    virtual bool IsAccelerometerSupported() const = 0;
    virtual void SetAccelerometerInterval(int, int) = 0;
    AccelerometerInterface();
};

class GeolocationInterface : public Scaleform::GFx::State {
public:
    virtual bool RegisterGeolocation(int) = 0;
    virtual bool UnregisterGeolocation(int) = 0;
    virtual bool IsGeolocationMuted() const = 0;
    virtual bool IsGeolocationSupported() const = 0;
    virtual void SetGeolocationInterval(int, int) = 0;
    GeolocationInterface();
};

class Movie : public Scaleform::RefCountBase<Scaleform::GFx::Movie, 327>, public Scaleform::GFx::StateBag {
public:
    enum AlignType {
        Align_Center,
        Align_TopCenter,
        Align_BottomCenter,
        Align_CenterLeft,
        Align_CenterRight,
        Align_TopLeft,
        Align_TopRight,
        Align_BottomLeft,
        Align_BottomRight,
    };
    enum ReportFlags {
        Report_ShortFileNames = 1,
        Report_NoCircularReferences,
        Report_SuppressOverallStats = 4,
        Report_AddressesForAnonymObjsOnly = 8,
        Report_SuppressMovieDefsStats = 16,
        Report_NoEllipsis = 32,
    };
    enum SetVarType {
        SV_Normal,
        SV_Sticky,
        SV_Permanent,
    };
    enum SetArrayType {
        SA_Int,
        SA_Double,
        SA_Float,
        SA_String,
        SA_StringW,
        SA_Value,
    };
    enum ScaleModeType {
        SM_NoScale,
        SM_ShowAll,
        SM_ExactFit,
        SM_NoBorder,
    };
    enum HE_ReturnValueType {
        HE_NotHandled,
        HE_Handled,
        HE_NoDefaultAction,
        HE_Completed,
    };
    enum HitTestType {
        HitTest_Bounds,
        HitTest_Shapes,
        HitTest_ButtonEvents,
        HitTest_ShapesNoInvisible,
    };
    enum GCFlags {
        GCF_Quick,
        GCF_Medium,
        GCF_Full,
    };
    virtual Scaleform::GFx::MovieDef * GetMovieDef() const = 0;
    virtual unsigned int GetCurrentFrame() const = 0;
    virtual bool HasLooped() const = 0;
    virtual void GotoFrame(unsigned int) = 0;
    virtual bool GotoLabeledFrame(const char *, int) = 0;
    virtual void SetPlayState(Scaleform::GFx::PlayState) = 0;
    virtual Scaleform::GFx::PlayState GetPlayState() const = 0;
    virtual bool IsValid() = 0;
    virtual void SetVisible(bool) = 0;
    virtual bool GetVisible() const = 0;
    virtual unsigned __int64 GetASTimerMs() const = 0;
    virtual void SetViewport(const Scaleform::GFx::Viewport &) = 0;
    virtual void GetViewport(Scaleform::GFx::Viewport *) const = 0;
    virtual void SetViewScaleMode(Scaleform::GFx::Movie::ScaleModeType) = 0;
    virtual Scaleform::GFx::Movie::ScaleModeType GetViewScaleMode() const = 0;
    virtual void SetViewAlignment(Scaleform::GFx::Movie::AlignType) = 0;
    virtual Scaleform::GFx::Movie::AlignType GetViewAlignment() const = 0;
    virtual Scaleform::Render::Rect<float> GetVisibleFrameRect() const = 0;
    virtual Scaleform::Render::Rect<float> GetSafeRect() const = 0;
    virtual void SetSafeRect(const Scaleform::Render::Rect<float> &) = 0;
    virtual void SetEdgeAAMode(Scaleform::Render::EdgeAAMode) = 0;
    virtual Scaleform::Render::EdgeAAMode GetEdgeAAMode() const = 0;
    virtual void Restart(bool) = 0;
    virtual float Advance(float, unsigned int, bool) = 0;
    virtual void Capture(bool) = 0;
    virtual const Scaleform::Render::ContextImpl::DisplayHandle<Scaleform::Render::TreeRoot> & GetDisplayHandle() const = 0;
    virtual void SetCaptureThread(void *) = 0;
    virtual void ShutdownRendering(bool) = 0;
    virtual bool IsShutdownRenderingComplete() const = 0;
    virtual void SetPause(bool) = 0;
    virtual bool IsPaused() const = 0;
    virtual void SetBackgroundColor(const Scaleform::Render::Color) = 0;
    virtual void SetBackgroundAlpha(float) = 0;
    virtual float GetBackgroundAlpha() const = 0;
    virtual unsigned int HandleEvent(const Scaleform::GFx::Event &) = 0;
    virtual void GetMouseState(unsigned int, float *, float *, unsigned int *) = 0;
    virtual void NotifyMouseState(float, float, unsigned int, unsigned int) = 0;
    virtual bool HitTest(float, float, Scaleform::GFx::Movie::HitTestType, unsigned int) = 0;
    virtual void * GetUserData() const = 0;
    virtual void SetUserData(void *) = 0;
    virtual bool IsMovieFocused() const = 0;
    virtual bool GetDirtyFlag(bool) = 0;
    virtual void SetMouseCursorCount(unsigned int) = 0;
    virtual unsigned int GetMouseCursorCount() const = 0;
    virtual void SetControllerCount(unsigned int) = 0;
    virtual unsigned int GetControllerCount() const = 0;
    virtual void GetStats(Scaleform::StatBag *, bool) = 0;
    virtual Scaleform::MemoryHeap * GetHeap() const = 0;
    virtual void ForceCollectGarbage(unsigned int) = 0;
    virtual void SuspendGC(bool) = 0;
    virtual void ScheduleGC(unsigned int) = 0;
    virtual void PrintObjectsReport(unsigned long, Scaleform::Log *, const char *, Scaleform::Ptr<Scaleform::AmpMovieObjectDesc> *, Scaleform::MemoryHeap *) = 0;
    virtual Scaleform::Render::Point<float> TranslateToScreen(const Scaleform::Render::Point<float> &, Scaleform::Render::Matrix2x4<float> *) = 0;
    virtual Scaleform::Render::Rect<float> TranslateToScreen(const Scaleform::Render::Rect<float> &, Scaleform::Render::Matrix2x4<float> *) = 0;
    virtual bool TranslateLocalToScreen(const char *, const Scaleform::Render::Point<float> &, Scaleform::Render::Point<float> *, Scaleform::Render::Matrix2x4<float> *) = 0;
    virtual bool SetControllerFocusGroup(unsigned int, unsigned int) = 0;
    virtual unsigned int GetControllerFocusGroup(unsigned int) const = 0;
    virtual void ResetInputFocus(unsigned int) = 0;
    virtual bool IsExitRequested() const = 0;
    virtual void GetViewMatrix3D(Scaleform::Render::Matrix3x4<float> *) = 0;
    virtual void SetViewMatrix3D(const Scaleform::Render::Matrix3x4<float> &) = 0;
    virtual void GetProjectionMatrix3D(Scaleform::Render::Matrix4x4<float> *) = 0;
    virtual void SetProjectionMatrix3D(const Scaleform::Render::Matrix4x4<float> &) = 0;
    virtual void SetStageAutoOrients(bool) = 0;
    virtual void ForceUpdateImages() = 0;
    virtual void MakeAreaVisible(const Scaleform::Render::Rect<float> &, const Scaleform::Render::Rect<float> &, unsigned long) = 0;
    virtual void RestoreViewport() = 0;
    Movie();
    virtual ~Movie();
    unsigned int GetFrameCount() const;
    float GetFrameRate() const;
    int GetAVMVersion() const;
    bool IsAvailable(const char *) const;
    void CreateString(Scaleform::GFx::Value *, const char *);
    void CreateStringW(Scaleform::GFx::Value *, const wchar_t *);
    void CreateObject(Scaleform::GFx::Value * pvalue, const char * className = NULL, const Scaleform::GFx::Value * pargs = NULL, unsigned int nargs = 0);
    void CreateArray(Scaleform::GFx::Value *);
    void CreateFunction(Scaleform::GFx::Value *, Scaleform::GFx::FunctionHandler *, void *);
    bool SetVariable(const char *, const wchar_t *, Scaleform::GFx::Movie::SetVarType);
    bool SetVariable(const char *, const char *, Scaleform::GFx::Movie::SetVarType);
    bool SetVariable(const char *, const Scaleform::GFx::Value &, Scaleform::GFx::Movie::SetVarType);
    bool GetVariable(Scaleform::GFx::Value *, const char *) const;
    bool SetVariableDouble(const char *, double, Scaleform::GFx::Movie::SetVarType);
    double GetVariableDouble(const char *) const;
    bool SetVariableArray(const char *, unsigned int, const Scaleform::GFx::Value *, unsigned int, Scaleform::GFx::Movie::SetVarType);
    bool SetVariableArray(Scaleform::GFx::Movie::SetArrayType, const char *, unsigned int, const void *, unsigned int, Scaleform::GFx::Movie::SetVarType);
    bool SetVariableArraySize(const char *, unsigned int, Scaleform::GFx::Movie::SetVarType);
    unsigned int GetVariableArraySize(const char *);
    bool GetVariableArray(const char *, unsigned int, Scaleform::GFx::Value *, unsigned int);
    bool GetVariableArray(Scaleform::GFx::Movie::SetArrayType, const char *, unsigned int, void *, unsigned int);
    bool Invoke(const char *, const char *, ...);
    bool Invoke(const char *, Scaleform::GFx::Value *, const char *, ...);
    bool Invoke(const char *, Scaleform::GFx::Value *, const Scaleform::GFx::Value *, unsigned int);
    bool InvokeArgs(const char *, Scaleform::GFx::Value *, const char *, char *);
    void SetViewport(int bufw, int bufh, int left, int top, int w, int h, unsigned int flags);
    void SetExternalInterfaceRetVal(const Scaleform::GFx::Value &);
    static float GetRenderPixelScale();
    void Release();
    Scaleform::Ptr<Scaleform::GFx::ASMovieRootBase> pASMovieRoot;  // 0x18
};

class ExternalLibPtr {
public:
    virtual ~ExternalLibPtr();
    ExternalLibPtr(Scaleform::GFx::MovieImpl *);
protected:
    Scaleform::GFx::MovieImpl * pOwner;  // 0x8
};

}  // namespace GFx

}  // namespace Scaleform
