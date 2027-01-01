#include "f4_common.h"


// @f4 0x1422eb2f0
// Scaleform::GFx::DrawTextManager::CreateTempDoc   gfx_drawtext.cpp:802
namespace f4m_1422eb300 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp (the library text, preprocessed with the Shipping x64 defines and reduced to what
//      this one function needs)
// src: PC_PDB_2019 0x1422eb300
namespace Scaleform {
typedef size_t              UPInt;
}
namespace Scaleform {
typedef unsigned char       UInt8;
typedef unsigned short      UInt16;
typedef unsigned long       UInt32;
}
namespace Scaleform {
template<class T>
class AtomicValueBase
{
};
}
namespace Scaleform {
enum StatBasicValues
{
    StatGroup_Default              = 0,
    StatGroup_Core                 = 16,
    Stat_Mem                       = StatGroup_Default + 1,
    Stat_Default_Mem               = Stat_Mem + 1,
    StatHeap_Start                 =  StatGroup_Core,
    Stat_MaxId         = 64 << 6,
    Stat_EntryCount    = 512,
    HeapId_Default     = 1
};
enum StatGroup
{
    StatGroup_Renderer             = 1 << 6,
    StatGroup_RenderGen            = 2 << 6,
    StatGroup_GFxFontCache         = 3 << 6,
    StatGroup_GFxMovieData         = 4 << 6,
    StatGroup_GFxMovieView         = 5 << 6,
    StatGroup_GFxRenderCache       = 6 << 6,
    StatGroup_GFxPlayer            = 7 << 6,
    StatGroup_GFxIME               = 8 << 6,
    StatGroup_GFxAmp               = 9 << 6,
    Stat_Image_Mem = Stat_Default_Mem + 1,
    Stat_String_Mem,
    Stat_Debug_Mem,
        Stat_DebugHUD_Mem,
        Stat_DebugTracker_Mem,
        Stat_StatBag_Mem,
};
}
namespace Scaleform {
template<class T>
struct ListNode
{
};
template<class T, class Accessor> class List2
{
};
}
namespace Scaleform {
class SysAllocBase
{
};
class SysAllocPaged : public SysAllocBase
{
};
}
namespace Scaleform {
struct AllocInfo
{
};
}
namespace Scaleform {
class MemoryHeap : public ListNode<MemoryHeap>
{
public:
    struct HeapDesc
    {
    };
    struct LimitHandler
    {
    };
protected:
    virtual ~MemoryHeap() ;
public:
    virtual void CreateArena(UPInt arena, SysAllocPaged* sysAlloc) = 0;
    virtual void DestroyArena(UPInt arena) = 0;
    virtual bool ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name,
                                   const HeapDesc& desc) = 0;
    virtual void    SetLimitHandler(LimitHandler* handler) = 0;
    virtual void    SetLimit(UPInt newLimit) = 0;
    virtual void    AddRef() = 0;
    virtual void    Release() = 0;
    virtual void*   Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void*   Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};
}
namespace Scaleform {
class Memory
{
public:
    static void* __stdcall AllocInHeap(MemoryHeap* heap, UPInt size)                                       { return heap->Alloc(size); }
};
struct MemAddressStub { };
typedef MemAddressStub* MemAddressPtr;
template<int Stat>
class NewOverrideBase
{
};
}
namespace Scaleform {
class RefCountImplCore
{
protected:
    int    RefCount;
public:
     virtual ~RefCountImplCore();
};
class RefCountNTSImplCore
{
protected:
    mutable int    RefCount;
public:
     virtual ~RefCountNTSImplCore();
};
class RefCountImpl : public RefCountImplCore
{
public:
     void    Release();
};
class RefCountVImpl : public RefCountImplCore
{
};
class RefCountNTSImpl : public RefCountNTSImplCore
{
};
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
     void* operator new(UPInt sz, Scaleform::MemoryHeap* heap) { void *p = Scaleform::Memory::AllocInHeap((heap),(sz)); return p; }            void operator delete(void *p, Scaleform::MemoryHeap*) ;
};
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
};
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
};
template<class C>
class Ptr
{
protected:
    C   *pObject;
public:
    inline ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    inline operator C* () const            { return pObject; }
};
}
namespace Scaleform { namespace Render {
template <class T>
class Size
{
public:
    T   Width;
    T   Height;
    inline Size(T width, T height)     { SetSize(width, height); }
    inline void SetSize(T w, T h)              { Width = w;   Height = h; }
};
template <class T>
class Point
{
};
template <class T>
class RectData
{
};
template <class T>
class Rect : public RectData<T>
{
public:
    inline Rect(T x, T y, const Size<T> &sz)               { SetRect(x, y, sz); }
    inline void SetRect(T l, T t, T r, T b)                      { x1=l; y1=t; x2=r; y2=b; }
    inline void SetRect(T x, T y, const Size<T> &sz)             { SetRect(x, y, x+sz.Width, y+sz.Height); }
};
typedef Point<float> PointF;
typedef Size<float>  SizeF;
typedef Rect<float>  RectF;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
}}
namespace Scaleform {
template<int SID = Stat_Default_Mem>
class AllocatorBaseLH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseDH
{
};
template<int SID = Stat_Default_Mem>
class AllocatorBaseGH
{
};
template<class T>
class ConstructorPOD
{
};
template<class T>
class ConstructorMov
{
};
template<class T, int SID = Stat_Default_Mem> struct AllocatorGH     : AllocatorBaseGH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorLH     : AllocatorBaseLH<SID>, ConstructorMov<T> {};
template<class T, int SID = Stat_Default_Mem> struct AllocatorDH     : AllocatorBaseDH<SID>, ConstructorMov<T> {};
}
namespace Scaleform {
struct ArrayDefaultPolicy
{
};
template<class T, class Allocator, class SizePolicy> struct ArrayDataBase
{
    typedef T                                           ValueType;
    ValueType*  Data;
    UPInt       Size;
    SizePolicy  Policy;
};
template<class T, class Allocator, class SizePolicy> struct ArrayData :
ArrayDataBase<T, Allocator, SizePolicy>
{
};
template<class ArrayData> class ArrayBase
{
protected:
    ArrayData   Data;
};
template<class T, int SID=Stat_Default_Mem, class SizePolicy=ArrayDefaultPolicy>
class ArrayLH : public ArrayBase<ArrayData<T, AllocatorLH<T, SID>, SizePolicy> >
{
};
}
namespace Scaleform {
class   AcquireInterface
{
};
class   Waitable : public RefCountBase<Waitable, Stat_Default_Mem>
{
};
}
namespace Scaleform {
class String
{
protected:
    struct DataDesc
    {
    };
    union {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
};
}
namespace Scaleform {
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
};
}
namespace Scaleform {
namespace GFx {
    class MovieDef;
}
}
namespace Scaleform {
enum GStatRenderer
{
    StatRender_Default = StatGroup_Renderer,
    StatRender_Mem,
        StatRender_MeshStaging_Mem,
        StatRender_RenderPipeline_Mem,
        StatRender_MeshCacheMgmt_Mem,
        StatRender_Context_Mem,
        StatRender_NodeData_Mem,
        StatRender_TreeCache_Mem,
        StatRender_TextureManager_Mem,
        StatRender_MatrixPool_Mem,
        StatRender_Text_Mem,
        StatRender_Font_Mem
};
}
namespace Scaleform { namespace Render {
enum EdgeAAMode
{
    EdgeAA_Inherit = 0x0000,
    EdgeAA_On      = 0x0004,
    EdgeAA_Off     = 0x0008,
    EdgeAA_Disable = 0x000C
};
}}
namespace Scaleform { namespace Render {
namespace ContextImpl {
    class Context;
    template <class C, class B> class ContextData_ImplMixin;
    template <class C> class DisplayHandle;
    template<class C> struct NonlocalCloneArg;
}
    using ContextImpl::Context;
    using ContextImpl::DisplayHandle;
}}
namespace Scaleform { namespace Render { namespace ContextImpl {
class EntryData;
class Entry
{
};
struct EntryListAccessor
{
};
class EntryData
{
public:
    enum EntryType
    {
        ET_Base,
        ET_Root,
        ET_Container,
        ET_Shape,
        ET_Mesh,
        ET_Text
    };
};
class Context
{
public:
    typedef ContextImpl::Entry          Entry;
    typedef ContextImpl::EntryData      EntryData;
};
}}}
namespace Scaleform { namespace Render {
class Color
{
public:
    struct Rgb32
    {
    };
    union
    {
        Rgb32   Channels;
        UInt32  Raw;
    };
};
}}
namespace Scaleform { namespace Render {
class TreeNode : public Context::Entry
{
};
class TreeContainer : public TreeNode
{
};
class TreeRoot : public TreeContainer
{
};
}}
namespace Scaleform {
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSetBase
{
};
template<class C, class HashF = FixedSizeHash<C>,
         class AltHashF = HashF,
         class Allocator = AllocatorGH<C>,
         class Entry = HashsetCachedEntry<C, HashF> >
class HashSet : public HashSetBase<C, HashF, AltHashF, Allocator, Entry>
{
};
}
namespace Scaleform { namespace Render {
struct BlurFilterParams
{
    unsigned            Mode;
    unsigned            Passes;
    float               BlurX, BlurY;
    PointF              Offset;
    float               Strength;
    Color               Colors[2];
};
}}
namespace Scaleform {
namespace Render {
namespace Text {
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
};
class FontManagerBase : public RefCountBase<FontManagerBase, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};
class TextFormat : public NewOverrideBase<StatRender_Text_Mem>
{
private:
    class Allocator*                pAllocator;
public:
    void InitByDefaultValues();
};
class ParagraphFormat : public NewOverrideBase<StatRender_Text_Mem>
{
public:
    void InitByDefaultValues();
};
template <typename T>
struct CachedPrimValue
{
    mutable T       Value;
    mutable UInt16  FormatCounter;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class StyledText : public RefCountBaseNTS<StyledText, StatRender_Text_Mem>
{
};
}}}
namespace Scaleform { namespace Render { namespace Text {
struct TextFilter : public RefCountBaseNTS<TextFilter, StatRender_Text_Mem>
{
    float            BlurX, BlurY;
    float            BlurStrength;
    BlurFilterParams ShadowParams;
    unsigned         ShadowFlags;
    float            ShadowAngle, ShadowDistance;
    UInt8            ShadowAlpha;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
struct LineBufferGeometry
{
    unsigned    FirstVisibleLinePos;
    RectF       VisibleRect;
    UInt8    Flags;
};
class LineBuffer
{
public:
    class Line
    {
    };
public:
    ArrayLH<Line*>          Lines;
    LineBufferGeometry      Geom;
    class TextLineAllocator
    {
    public:
    } LineAllocator;
};
}}}
namespace Scaleform {
namespace Render {
namespace Text {
class EditorKitBase : public RefCountBase<EditorKitBase, StatRender_Text_Mem>
{
};
class DocView : public RefCountBase<DocView, StatRender_Text_Mem>
{
public:
    class DocumentListener : public RefCountBaseNTS<DocumentListener, StatRender_Text_Mem>
    {
    };
    struct ImageSubstitutor : public NewOverrideBase<StatRender_Text_Mem>
    {
    };
protected:
    enum UseType { UseInternally, UseExternally };
    void SetViewRect(const RectF& rect, UseType ut);
public:
    DocView(Allocator* pallocator, FontManagerBase* pfontMgr, Log* plog);
    void Text_DocView_SetAutoSizeX();
    void Text_DocView_SetAutoSizeY();
    void SetMultiline()     { Flags |= Flags_Multiline; }
    void ClearMultiline()   { Flags &= (~Flags_Multiline); }
    void SetWordWrap();
    void ClearWordWrap();
    void SetViewRect(const RectF& rect) { SetViewRect(rect, UseExternally); }
public:
    class DocumentText : public StyledText
    {
    };
protected:
    Ptr<DocumentText>       pDocument;
    Ptr<FontManagerBase>    pFontManager;
    Ptr<DocumentListener>   pDocumentListener;
    struct HighlightDescLoc : public NewOverrideBase<StatRender_Text_Mem>
    {
    } *pHighlight;
    ImageSubstitutor*       pImageSubstitutor;
    UPInt                   BeginSelection, EndSelection;
    Text::LineBuffer        mLineBuffer;
    RectF                   ViewRect;
    unsigned                TextWidth;
    unsigned                TextHeight;
    unsigned                MaxLength;
    CachedPrimValue<unsigned> MaxVScroll;
    Ptr<EditorKitBase>      pEditorKit;
    TextFilter              Filter;
    Ptr<Log>                pLog;
    UInt32                  BorderColor, BackgroundColor;
    UInt16                  FormatCounter;
    float                   Outline;
    enum
    {
        Flags_AutoSizeX     = 0x1,
        Flags_AutoSizeY     = 0x2,
        Flags_Multiline     = 0x4,
        Flags_WordWrap      = 0x8,
        Flags_PasswordMode  = 0x10,
        Flags_UseDeviceFont = 0x20,
        Flags_AAReadability = 0x40,
        Flags_AutoFit       = 0x80
    };
    UInt8                   Flags;
};
}}}
namespace Scaleform { namespace Render {
class TreeText : public TreeNode
{
public:
    enum Alignment
    {
        Align_Left,
        Align_Default = Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top,
        VAlign_Default = VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle
    {
        Normal,
        Bold,
        Italic,
        BoldItalic,
        ItalicBold = BoldItalic
    };
};
}}
namespace Scaleform { namespace GFx {
enum StatMovieView
{
    StatMV_Default = StatGroup_GFxMovieView,
    StatMV_Mem,
      StatMV_MovieClip_Mem,
      StatMV_ActionScript_Mem,
          StatMV_ASString_Mem,
      StatMV_Text_Mem,
      StatMV_XML_Mem,
      StatMV_Other_Mem,
      StatMV_VM,
        StatMV_VM_VM_Mem,
        StatMV_VM_CallFrame_Mem,
        StatMV_VM_VTable_Mem,
        StatMV_VM_SlotInfo_Mem,
            StatMV_VM_SlotInfoHash_Mem,
        StatMV_VM_CTraits_Mem,
        StatMV_VM_Class_Mem,
        StatMV_VM_ITraits_Mem,
        StatMV_VM_Instance_Mem,
        StatMV_VM_AbcFile_Mem,
        StatMV_VM_AbcConstPool_Mem,
        StatMV_VM_VMAbcFile_Mem,
        StatMV_VM_Tracer_Mem,
    StatMV_Tks,
      StatMV_Advance_Tks,
        StatMV_Action_Tks,
          StatMV_Seek_Tks,
        StatMV_Timeline_Tks,
        StatMV_Input_Tks,
            StatMV_Mouse_Tks,
      StatMV_ScriptCommunication_Tks,
        StatMV_GetVariable_Tks,
        StatMV_SetVariable_Tks,
        StatMV_Invoke_Tks,
          StatMV_InvokeAction_Tks,
      StatMV_Display_Tks,
        StatMV_FontThrash_Tks,
        StatMV_GradientGen_Tks,
        StatMV_FontMiss_Tks,
    StatMV_Counters,
      StatMV_Invoke_Cnt,
      StatMV_MCAdvance_Cnt,
      StatMV_Tessellate_Cnt
};
}}
namespace Scaleform {
namespace GFx {
using Render::Color;
}}
namespace Scaleform { namespace GFx {
class FileTypeConstants
{
};
class Resource : public NewOverrideBase<Stat_Default_Mem>
{
};
}}
namespace Scaleform { namespace Render { namespace Text {
class WordWrapHelper
{
};
}}}
namespace Scaleform {
namespace GFx {
class State :  public RefCountBase<State, Stat_Default_Mem>
{
public:
    enum StateType
    {
        State_None,
        State_Translator,
        State_Log,
        State_ActionControl,
        State_UserEventHandler,
        State_FSCommandHandler,
        State_ExternalInterface,
		State_MultitouchInterface,
		State_ExtensionContextInterface,
        State_VirtualKeyboardInterface,
		State_AccelerometerInterface,
		State_GeolocationInterface,
        State_FileOpener,
        State_URLBuilder,
        State_ImageCreator,
        State_ImageFileHandlerRegistry,
        State_ParseControl,
        State_ProgressHandler,
        State_ImportVisitor,
        State_FontPackParams,
        State_FontLib,
        State_DefaultFontLibName,
        State_FontProvider,
        State_FontMap,
        State_TaskManager,
        State_Clipboard,
        State_TextKeyMap,
        State_IMEManager,
        State_XMLSupport,
        State_ZlibSupport,
        State_FontCompactorParams,
        State_ImagePackerParams,
        State_Audio,
        State_Video,
        State_TestStream,
        State_SharedObject,
        State_UrlNavigator,
        State_LocSupport,
        State_AS2Support,
        State_AS3Support
    };
};
class StateBag : public FileTypeConstants
{
public:
    virtual void        SetState(State::StateType state, State* pstate);
    Ptr<Log>                    GetLog() const;
};
}}
namespace Scaleform { namespace GFx {
namespace Text { using namespace Render::Text; }
class DrawText : public RefCountBaseNTS<DrawText, StatMV_Text_Mem>
{
public:
    enum FontStyle
    {
        Normal              = Render::TreeText::Normal,
        Bold                = Render::TreeText::Bold,
        Italic              = Render::TreeText::Italic,
        BoldItalic          = Render::TreeText::BoldItalic,
        ItalicBold          = Render::TreeText::ItalicBold
    };
    enum Alignment
    {
        Align_Left          = Render::TreeText::Align_Left,
        Align_Default       = Render::TreeText::Align_Default,
        Align_Right         = Render::TreeText::Align_Right,
        Align_Center        = Render::TreeText::Align_Center,
        Align_Justify       = Render::TreeText::Align_Justify
    };
    enum VAlignment
    {
        VAlign_Top          = Render::TreeText::VAlign_Top,
        VAlign_Default      = Render::TreeText::VAlign_Default,
        VAlign_Center       = Render::TreeText::VAlign_Center,
        VAlign_Bottom       = Render::TreeText::VAlign_Bottom
    };
};
class DrawTextManager : public RefCountBaseNTS<DrawTextManager, Stat_Default_Mem>, public StateBag
{
public:
    struct TextParams
    {
        Color                   TextColor;
        DrawText::Alignment     HAlignment;
        DrawText::VAlignment    VAlignment;
        DrawText::FontStyle     FontStyle;
        float                   FontSize;
        String                  FontName;
        bool                    Underline;
        bool                    Multiline;
        bool                    WordWrap;
    };
protected:
    class DrawTextManagerImpl*  pImpl;
    MemoryHeap*                 pHeap;
protected:
    Text::DocView* CreateTempDoc(const TextParams& txtParams,
                                  Text::TextFormat* tfmt, Text::ParagraphFormat *pfmt,
                                  float width, float height);
};
}}
namespace Scaleform { namespace GFx {
class FontManager : public Render::Text::FontManagerBase
{
};
}}
namespace Scaleform { namespace GFx {
template<class Derived>
class LogBase
{
};
}}
namespace Scaleform {
namespace GFx {
class StateBagImpl : public RefCountBase<StateBagImpl, Stat_Default_Mem>,
    public StateBag,
    public LogBase<StateBagImpl>
{
};
}}
namespace Scaleform { namespace GFx {
using namespace Scaleform::Render;
class DrawTextManagerImpl : public NewOverrideBase<StatMV_Text_Mem>
{
public:
    Ptr<TreeRoot>               pRootNode;
    Ptr<StateBagImpl>           pStateBag;
    Ptr<MovieDef>               pMovieDef;
    Ptr<Text::Allocator>        pTextAllocator;
    Ptr<FontManager>            pFontManager;
};
Text::DocView* DrawTextManager::CreateTempDoc(const TextParams& txtParams,
                                              Text::TextFormat* tfmt, Text::ParagraphFormat *pfmt,
                                              float width, float height)
{
    Text::DocView* ptempText = new(pHeap) Text::DocView(pImpl->pTextAllocator, pImpl->pFontManager, GetLog());
    tfmt->InitByDefaultValues();
    pfmt->InitByDefaultValues();
    SizeF sz(width, height);
    ptempText->SetViewRect(RectF(0, 0, sz));
    if (txtParams.Multiline)
        ptempText->SetMultiline();
    else
        ptempText->ClearMultiline();
    if (txtParams.WordWrap && width > 0)
    {
        ptempText->SetWordWrap();
        if (txtParams.Multiline)
            ptempText->Text_DocView_SetAutoSizeY();
    }
    else
    {
        ptempText->Text_DocView_SetAutoSizeX();
        ptempText->ClearWordWrap();
    }
    return ptempText;
}
}}
}   // namespace f4m_1422eb300

// @f4 0x1422ec6e0
// Scaleform::GFx::DrawTextImpl::ProcessImageTags   gfx_drawtext.cpp:378
namespace f4m_1422ec6f0 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DrawText.cpp, DrawTextImpl::ProcessImageTags
// src: PC_PDB_2019 0x1422ec6f0

namespace Scaleform {

typedef size_t UPInt;

class MemoryHeap;

class RefCountVImpl
{
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    int RefCount;
};

template<class C>
class Ptr
{
public:
    C* pObject;
    Ptr() : pObject(0) {}
    Ptr(C& robj) : pObject(&robj) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    Ptr(const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        pObject = src.pObject;
    }
    ~Ptr() { if (pObject) pObject->Release(); }
    const Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src) src->AddRef();
        if (pObject) pObject->Release();
        pObject = src;
        return *this;
    }
    const Ptr<C>& operator=(C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator=(C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator C*() const { return pObject; }
};

class Log : public RefCountVImpl
{
public:
    void LogWarning(const char* fmt, ...);
};

class LogMessageId
{
    int Id;
public:
    LogMessageId(int id = 0) : Id(id) {}
    LogMessageId(const LogMessageId& other) : Id(other.Id) {}
};
void LogDebugMessage(LogMessageId id, const char* fmt, ...);
enum { Log_Warning = 0x21000 };

class String
{
    UPInt HeapTypeBits;
public:
    const char* ToCStr() const { return (const char*)(HeapTypeBits & ~(UPInt)3) + 12; }
};
class StringDH : public String
{
    MemoryHeap* pHeap;
};

namespace Render {

struct ImageRect
{
    int x1, y1, x2, y2;
    unsigned Width() const { return x2 - x1; }
    unsigned Height() const { return y2 - y1; }
};

template<class T>
struct Matrix2x4
{
    T M[2][4];
    void AppendTranslation(T x, T y)
    {
        M[0][3] += x;
        M[1][3] += y;
    }
    void AppendScaling(T x, T y)
    {
        M[0][0] *= x; M[0][1] *= x; M[0][2] *= x; M[0][3] *= x;
        M[1][0] *= y; M[1][1] *= y; M[1][2] *= y; M[1][3] *= y;
    }
};

class Image
{
public:
    enum ImageType { Type_ImageBase };
    virtual ~Image();
    virtual void AddRef();
    virtual void Release();
    virtual int GetImageType() const;
    virtual void Reserved4();
    virtual void Reserved5();
    virtual ImageRect GetRect() const;
};

class ImageSource : public Image {};

namespace Text {

struct ImageDesc
{
    virtual ~ImageDesc();
    int RefCount;
    Ptr<Image> pImage;
    float BaseLineX, BaseLineY;
    float ScreenWidth, ScreenHeight;
    char pad[8];
    Matrix2x4<float> Matrix;
    void AddRef() { ++RefCount; }
    void Release() { if (--RefCount == 0) delete this; }
};

struct StyledText
{
    struct HTMLImageTagInfo
    {
        Ptr<ImageDesc> pTextImageDesc;
        StringDH Url;
        StringDH Id;
        unsigned Width, Height;
        int VSpace, HSpace;
        unsigned ParaId;
        unsigned char Alignment;
    };
    struct HTMLImageTagInfoArray
    {
        HTMLImageTagInfo* Data;
        UPInt Size;
        UPInt Policy;
        MemoryHeap* pHeap;
        UPInt GetSize() const { return Size; }
        HTMLImageTagInfo& operator[](UPInt i) { return Data[i]; }
    };
};

class DocView
{
public:
    char pad[0x14b];
    unsigned char RTFlags;
    void SetCompleteReformatReq() { RTFlags |= 2; }
};

}
}

namespace GFx {

class Resource
{
public:
    enum { RT_Image = 0x100 };
    virtual ~Resource();
    virtual void Reserved1();
    virtual unsigned GetResourceType() const;
    void AddRef();
    void Release();
};

class ImageResource : public Resource
{
public:
    char pad[0x10];
    Render::Image* pImage;
    Render::Image* GetImage() const { return pImage; }
};

struct ResourceBindData
{
    Ptr<Resource> pResource;
    void* pBinding;
    ResourceBindData() : pBinding(0) {}
};

class MovieDefImpl
{
public:
    bool GetExportedResource(ResourceBindData* pdata, const String& exportName, MovieDefImpl* pdefImpl = 0);
};

class LoaderImpl
{
public:
    static bool IsProtocolImage(const String& url, bool* pisImgProtocol = 0, bool* pisImgPsProtocol = 0);
};

class FileOpener : public RefCountVImpl {};
class ImageFileHandlerRegistry : public RefCountVImpl {};

class ImageCreateInfo
{
public:
    enum CreateType { Create_Protocol, Create_FileImage, Create_ExportImage, Create_SourceImage };
    CreateType Type;
    MemoryHeap* pHeap;
    unsigned Use;
    unsigned RUse;
    Log* pLog;
    FileOpener* pFileOpener;
    ImageFileHandlerRegistry* pIFHRegistry;
    void* pMovie;
    ImageCreateInfo(CreateType type, MemoryHeap* heap = 0, unsigned imageUse = 1, unsigned resourceUse = 1)
        : Type(type), pHeap(heap), Use(imageUse), RUse(resourceUse), pLog(0), pFileOpener(0), pIFHRegistry(0), pMovie(0) {}
    void SetStates(Log* log, FileOpener* opener, ImageFileHandlerRegistry* registry)
    {
        pFileOpener = opener;
        pLog = log;
        pIFHRegistry = registry;
    }
};

class ImageCreator : public RefCountVImpl
{
public:
    virtual Render::Image* LoadProtocolImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadImageFile(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* LoadExportedImage(const ImageCreateInfo& info, const String& url);
    virtual Render::Image* CreateImage(const ImageCreateInfo& info, Render::ImageSource* source);
};

class StateBagImpl;

class StateBag
{
public:
    virtual StateBagImpl* GetStateBagImpl() const;
    virtual void Reserved1();
    virtual void Reserved2();
    virtual RefCountVImpl* GetStateAddRef(int type) const;
    Ptr<Log> GetLog() const;
};

class StateBagImpl : public StateBag
{
public:
    Ptr<FileOpener> GetFileOpener() const { return *(FileOpener*)GetStateAddRef(12); }
    Ptr<ImageFileHandlerRegistry> GetImageFileHandlerRegistry() const { return *(ImageFileHandlerRegistry*)GetStateAddRef(15); }
};

struct WeakLib
{
    char pad[0x48];
    MemoryHeap* pImageHeap;
    MemoryHeap* GetImageHeap() const { return pImageHeap; }
};

struct DrawTextManagerImpl
{
    char pad0[0x10];
    Ptr<MovieDefImpl> pMovieDef;
    char pad1[0x18];
    WeakLib* pWeakLib;
};

class DrawTextManagerBase
{
public:
    virtual ~DrawTextManagerBase();
    int RefCount;
};

class DrawTextManager : public DrawTextManagerBase, public StateBag
{
public:
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
    inline Ptr<ImageCreator> GetImageCreator() const { return *(ImageCreator*)GetStateAddRef(14); }
};

}
}

using namespace Scaleform;
using namespace Scaleform::GFx;
using namespace Scaleform::Render;
using namespace Scaleform::Render::Text;

void GFx_DrawTextImpl_ProcessImageTags(DocView* ptextDocView, const DrawTextManager* pmgr, StyledText::HTMLImageTagInfoArray& imageInfoArray)
{
    UPInt numTags = imageInfoArray.GetSize();

    MovieDefImpl* pmdImpl = NULL;
    Ptr<ImageCreator> pimageCreator;

    if (pmgr->pImpl->pMovieDef)
        pmdImpl = (MovieDefImpl*)pmgr->pImpl->pMovieDef.GetPtr();

    if (pmgr->GetImageCreator())
        pimageCreator = pmgr->GetImageCreator();

    for (UPInt i = 0; i < numTags; ++i)
    {
        StyledText::HTMLImageTagInfo& imgTagInfo = imageInfoArray[i];

        bool userImageProtocol = LoaderImpl::IsProtocolImage(imgTagInfo.Url);

        ResourceBindData resBindData;
        Ptr<Image> img;
        if (!userImageProtocol)
        {
            if (!pmdImpl)
            {
                if (pmgr->GetLog())
                    pmgr->GetLog()->LogWarning("DrawText::ProcessImageTags: can't find a resource since there is no moviedef\n");
                continue;
            }
            if (!pmdImpl->GetExportedResource(&resBindData, imgTagInfo.Url))
            {
                if (pmgr->GetLog())
                    pmgr->GetLog()->LogWarning("DrawText::ProcessImageTags: can't find a resource for export name '%s'\n", imgTagInfo.Url.ToCStr());
                continue;
            }
        }

        if (userImageProtocol || (resBindData.pResource->GetResourceType() & 0xff00) == Resource::RT_Image)
        {
            if (!userImageProtocol)
            {
                Ptr<ImageResource> pimgRes = static_cast<ImageResource*>(resBindData.pResource.GetPtr());
                if (!pimgRes)
                {
                    if (pmgr->GetLog())
                        pmgr->GetLog()->LogWarning("DrawText::ProcessImageTags: can't load the image '%s'\n", imgTagInfo.Url.ToCStr());
                    continue;
                }
                if (pimgRes->GetImage()->GetImageType() != Image::Type_ImageBase)
                    img = static_cast<Image*>(pimgRes->GetImage());
                else
                {
                    if (!pimageCreator)
                    {
                        LogDebugMessage(Log_Warning, "ImageCreator is null in DrawText::ProcessImageTags");
                        return;
                    }
                    else
                    {
                        ImageCreateInfo cinfo(ImageCreateInfo::Create_SourceImage, pmgr->pHeap);
                        img = *pimageCreator->CreateImage(cinfo, static_cast<ImageSource*>(pimgRes->GetImage()));
                    }
                }
            }
            else
            {
                MemoryHeap* pimageHeap = pmgr->pImpl->pWeakLib->GetImageHeap();
                ImageCreateInfo cinfo(ImageCreateInfo::Create_FileImage, pimageHeap, 0);
                cinfo.SetStates(pmgr->GetLog(),
                    pmgr->GetStateBagImpl()->GetFileOpener().GetPtr(),
                    pmgr->GetStateBagImpl()->GetImageFileHandlerRegistry().GetPtr());

                if (pimageCreator)
                    img = *pimageCreator->LoadProtocolImage(cinfo, imgTagInfo.Url);
                else
                {
                    LogDebugMessage(Log_Warning, "Image resource creation failed - ImageCreator not installed");
                    return;
                }
            }
            if (!img)
            {
                LogDebugMessage(Log_Warning, "Image '%s' wasn't created in ProcessImageTags", imgTagInfo.Url.ToCStr());
                continue;
            }
            ImageRect dimr = img->GetRect();
            imgTagInfo.pTextImageDesc->pImage = img;
            float origWidth = (float)dimr.Width(), origHeight = (float)dimr.Height();
            float screenWidth = 0, screenHeight = 0;
            if (imgTagInfo.Width)
                screenWidth = float(imgTagInfo.Width);
            else
                screenWidth = (float)(dimr.Width() * 20);

            if (imgTagInfo.Height)
                screenHeight = float(imgTagInfo.Height);
            else
                screenHeight = (float)(dimr.Height() * 20);

            float baseLineY = origHeight * 20.0f;
            baseLineY += imgTagInfo.VSpace;
            imgTagInfo.pTextImageDesc->ScreenWidth = screenWidth;
            imgTagInfo.pTextImageDesc->ScreenHeight = screenHeight;
            imgTagInfo.pTextImageDesc->BaseLineY = baseLineY * 0.05f;
            imgTagInfo.pTextImageDesc->Matrix.AppendTranslation(0, -imgTagInfo.pTextImageDesc->BaseLineY);
            imgTagInfo.pTextImageDesc->Matrix.AppendScaling(screenWidth / origWidth, screenHeight / origHeight);

            ptextDocView->SetCompleteReformatReq();
        }
    }
}
}   // namespace f4m_1422ec6f0
