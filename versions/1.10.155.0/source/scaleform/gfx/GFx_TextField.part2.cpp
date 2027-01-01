#include "f4_common.h"
#include <new>
#include <string.h>
#include <intrin.h>
#include <stddef.h>

// @f4 0x14228f8a0
// Scaleform::GFx::TextField::TextDocumentListener::TextDocumentListener   gfx_textfield.cpp:2639
namespace f4m_14228f8b0 {
extern void* DAT_142ee02d0;
void Scaleform_RefCountImpl_Release(void* pObj);

namespace Scaleform {

class RefCountVImpl {
public:
    virtual void v0();
    virtual uint32_t GetCaps() const;

    int32_t RefCount;
};

class Translator : public RefCountVImpl {
public:
    uint64_t unk10;
    uint32_t wwMode;

    bool IsBidirectional() const {
        return (static_cast<uint8_t>(GetCaps() >> 2) & 1) != 0;
    }
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    ~Ptr() {
        if (pObject) {
            Scaleform_RefCountImpl_Release(pObject);
        }
    }

    T*& GetRawRef() { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

class StateBag {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Translator* GetStateAddRef(int32_t stateType) const;
};

class MovieStateHolder {
public:
    uint64_t unk00;
    uint64_t unk08;
    StateBag stateBag;
};

class MovieImpl {
public:
    uint64_t unk00;
    uint64_t unk08;
    MovieStateHolder* pStateHolder;
};

namespace Render {
namespace Text {
class DocView {
public:
    class DocumentListener {
    public:
        void* vftable;
        int32_t RefCount;
        uint32_t pad0C;
        uint8_t HandlersMask;

        DocumentListener(uint8_t mask) : RefCount(1), HandlersMask(mask) {}
    };
};
}
}

namespace GFx {

class TextField {
public:
    MovieImpl* pMovieImpl;
    uint64_t unk08[33];

    class TextDocumentListener : public Render::Text::DocView::DocumentListener {
    public:
        TextDocumentListener();

        TextField* GetTextField() {
            return reinterpret_cast<TextField*>(reinterpret_cast<char*>(this) - 0x110);
        }
    };

    TextDocumentListener DocumentListener;
};

// src: PC_PDB_2019 0x14228f8b0
TextField::TextDocumentListener::TextDocumentListener()
    : Render::Text::DocView::DocumentListener(0x0e) {
    vftable = &DAT_142ee02d0;
    Ptr<Translator> pTranslator;
    pTranslator.GetRawRef() = GetTextField()->pMovieImpl->pStateHolder->stateBag.GetStateAddRef(1);
    if (pTranslator) {
        if (pTranslator->wwMode != 0) {
            HandlersMask |= 0x01;
        }
        if (pTranslator->IsBidirectional()) {
            HandlersMask |= 0x10;
        }
    }
}

}
}
}   // namespace f4m_14228f8b0

// @f4 0x14228f920
// Scaleform::GFx::TextField::TextField   gfx_textfield.cpp:37
namespace f4m_14228f930 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::TextField
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.h, Src/GFx/GFx_TextFieldDef.h, Src/Render/Text/Text_DocView.h (layouts)
// src: PC_PDB_2019 0x14228f930 (Scaleform::GFx::TextField::TextField, GFx_TextField.obj)
// Local type stand-ins (Q5): only the members and virtual slots this constructor touches; the rest is padding.

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef unsigned char    UByte;
typedef unsigned char    UInt8;
typedef unsigned short   UInt16;
typedef unsigned int     UInt32;

struct AllocInfo;

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_Memory.h, MemoryHeap (virtual slots 0-9 precede Alloc)
class MemoryHeap
{
public:
    virtual ~MemoryHeap();
    virtual void  CreateArena(UPInt arena, void* sysAlloc) = 0;
    virtual void  DestroyArena(UPInt arena) = 0;
    virtual bool  ArenaIsEmpty(UPInt arena) = 0;
    virtual MemoryHeap* CreateHeap(const char* name, const void* desc) = 0;
    virtual void  SetLimitHandler(void* handler) = 0;
    virtual void  SetLimit(UPInt newLimit) = 0;
    virtual void  AddRef() = 0;
    virtual void  Release() = 0;
    virtual void* Alloc(UPInt size, const AllocInfo* info = 0) = 0;
    virtual void* Alloc(UPInt size, UPInt align, const AllocInfo* info = 0) = 0;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h
class RefCountImplCore
{
protected:
    int RefCount;
public:
    virtual ~RefCountImplCore();
};

class RefCountImpl : public RefCountImplCore
{
public:
    void Release();
};

class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    virtual ~RefCountNTSImplCore();
};

class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

class WeakPtrProxy;

class RefCountWeakSupportImpl : public RefCountNTSImpl
{
protected:
    mutable WeakPtrProxy* pWeakProxy;
};

template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    void* operator new(UPInt sz, MemoryHeap* heap) { return heap->Alloc(sz); }
    void  operator delete(void* p, MemoryHeap* heap);
};

template<class C, int Stat> class RefCountBase            : public RefCountBaseStatImpl<RefCountImpl, Stat> {};
template<class C, int Stat> class RefCountBaseNTS         : public RefCountBaseStatImpl<RefCountNTSImpl, Stat> {};
template<class C, int Stat> class RefCountBaseWeakSupport : public RefCountBaseStatImpl<RefCountWeakSupportImpl, Stat> {};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_RefCount.h, Ptr
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) {}
    Ptr(C* pobj)
    {
        if (pobj) pobj->AddRef();
        pObject = pobj;
    }
    ~Ptr()
    {
        if (pObject) pObject->Release();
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
    operator C*() const   { return pObject; }
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_AutoPtr.h, AutoPtr
template<class T>
class AutoPtr
{
public:
    AutoPtr(T* p = 0) : pObject(p), Owner(true) {}
private:
    T*   pObject;
    bool Owner;
};

// src: Scaleform GFx 4.3.28, Src/Kernel/SF_String.h, StringLH
class StringLH
{
    void* pData;
public:
    StringLH();
};

class Log;

namespace Render {

template<class T> class RectData;
template<>
class RectData<float>
{
public:
    __declspec(align(16)) float x1;
    float y1, x2, y2;
};
template<class T> class Rect : public RectData<T> {};
typedef Rect<float> RectF;

// src: Scaleform GFx 4.3.28, Src/Render/Render_Color.h, Color (union verbatim)
class Color
{
public:
    struct Rgb32
    {
        UByte Blue;
        UByte Green;
        UByte Red;
        UByte Alpha;
    };
    union
    {
        Rgb32  Channels;
        UInt32 Raw;
    };
    Color(UByte red, UByte green, UByte blue, UByte a8 = 0) { SetRGBA(red, green, blue, a8); }
    UInt32 ToColor32() const { return Raw; }
    void SetRGBA(UByte r, UByte g, UByte b, UByte a)
    {
        Channels.Red   = r;
        Channels.Green = g;
        Channels.Blue  = b;
        Channels.Alpha = a;
    }
};

class TreeNode {};

class TreeText : public TreeNode
{
public:
    void NotifyLayoutChanged();
};

class FilterSet : public RefCountBase<FilterSet, 1> {};

namespace Text {

class Allocator : public RefCountBaseNTS<Allocator, 1> {};
class FontManagerBase : public RefCountBase<FontManagerBase, 1> {};

// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_StyledText.h, StyledText
class StyledText : public RefCountBaseNTS<StyledText, 1>
{
protected:
    void* StyledTextData[6];      // pTextAllocator, Paragraphs, default formats
    enum
    {
        RTFlags_MayHaveUrl = 0x1,
        RTFlags_NewLine0D  = 0x2
    };
    UByte RTFlags;
public:
    void SetNewLine0D() { RTFlags |= RTFlags_NewLine0D; }
};

class EditorKitBase : public RefCountBase<EditorKitBase, 1>
{
public:
    virtual void AddDrawCursorInfo(void* bld) = 0;
    virtual bool IsReadOnly() const = 0;
};

// src: Scaleform GFx 4.3.28, Src/Render/Text/Text_DocView.h, DocView
class DocView : public RefCountBase<DocView, 1>
{
public:
    class DocumentListener : public RefCountBaseNTS<DocumentListener, 1> {};
    class DocumentText : public StyledText {};
    enum UseType { UseInternally, UseExternally };

    DocView(Allocator* pallocator, FontManagerBase* pfontMgr, Log* plog);

    StyledText* GetStyledText() const { return pDocument; }
    void SetDocumentListener(DocumentListener* pdocumentListener) { pDocumentListener = pdocumentListener; }
    void SetBorderColor(UInt32 c)     { BorderColor = c; }
    void SetBackgroundColor(UInt32 c) { BackgroundColor = c; }
    void SetMultiline()               { Flags |= Flags_Multiline; }
    void ClearMultiline()             { Flags &= (~Flags_Multiline); }
    void SetWordWrap();
    void SetPasswordMode()            { Flags |= Flags_PasswordMode; }
    void SetUseDeviceFont()           { Flags |= Flags_UseDeviceFont; }
    void SetAAForReadability()        { Flags |= Flags_AAReadability; }
    void EnableBidirectionalText()    { FlagsEx |= FlagsEx_BidiEnabled; }
    void SetViewRect(const RectF& rect) { SetViewRect(rect, UseExternally); }
    void SetMaxLength(UPInt maxLen)   { MaxLength = unsigned(maxLen); }
    EditorKitBase* GetEditorKit()     { return pEditorKit; }
protected:
    void SetViewRect(const RectF& rect, UseType ut);

    Ptr<DocumentText>      pDocument;
    Ptr<FontManagerBase>   pFontManager;
    Ptr<DocumentListener>  pDocumentListener;
    UByte                  ViewData[0xc8 - 0x28];    // highlight, selection, line buffer, view rect, text size
    unsigned               MaxLength;
    unsigned               MaxVScroll[2];
    Ptr<EditorKitBase>     pEditorKit;
    UByte                  FilterData[0x130 - 0xe0]; // TextFilter Filter
    Ptr<Log>               pLog;
    UInt32                 BorderColor, BackgroundColor;
    UInt16                 FormatCounter;
    float                  Outline;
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
    UInt8                  Flags;
    UInt8                  AlignProps;
    enum
    {
        FlagsEx_FauxBold    = 0x1,
        FlagsEx_FauxItalic  = 0x2,
        FlagsEx_BidiEnabled = 0x4,
        FlagsEx_ForceVector = 0x8
    };
    UInt8                  FlagsEx;
    UByte                  RunTimeData[0x150 - 0x14b];
};

} // namespace Text
} // namespace Render

namespace GFx {

namespace Text {
class EditorKit : public Render::Text::EditorKitBase {};
}

class FontManager : public Render::Text::FontManagerBase {};
class MovieImpl;
class InteractiveObject;
class CharacterDef;
class MovieDefImpl;
class ResourceBinding {};

class ResourceId
{
    UInt32 Id;
public:
    ResourceId(const ResourceId& src) { Id = src.Id; }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_Resource.h, Resource
class Resource
{
    int   RefCount;
    void* pLib;
public:
    void AddRef();
    void Release();
    virtual ~Resource();
};

class CharacterDef : public Resource
{
    ResourceId Id;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextFieldDef.h, TextFieldDef
struct TextFieldDef : public CharacterDef
{
    void*           pFontHandle[2];  // ResourcePtr<FontResource> pFont
    ResourceId      FontId;
    StringLH        FontClass;
    Render::RectF   TextRect;
    float           TextHeight;
    Render::Color   ColorV;
    int             MaxLength;
    float           LeftMargin;
    float           RightMargin;
    float           Indent;
    float           Leading;
    StringLH        DefaultText;
    StringLH        VariableName;
    enum
    {
        Flags_WordWrap      = 0x1,
        Flags_Multiline     = 0x2,
        Flags_Password      = 0x4,
        Flags_ReadOnly      = 0x8,
        Flags_AutoSize      = 0x10,
        Flags_Selectable    = 0x20,
        Flags_Border        = 0x40,
        Flags_Html          = 0x80,
        Flags_UseDeviceFont = 0x100,
        Flags_HasLayout     = 0x200,
        Flags_AAReadability = 0x400,
        Flags_EmptyTextDef  = 0x800,
        Flags_WasStatic     = 0x1000
    };
    UInt16          Flags;
    enum alignment
    {
        ALIGN_LEFT = 0,
        ALIGN_RIGHT,
        ALIGN_CENTER,
        ALIGN_JUSTIFY
    };
    alignment       Alignment;

    bool IsWordWrap() const         { return (Flags & Flags_WordWrap) != 0; }
    bool IsMultiline() const        { return (Flags & Flags_Multiline) != 0; }
    bool IsPassword() const         { return (Flags & Flags_Password) != 0; }
    bool IsReadOnly() const         { return (Flags & Flags_ReadOnly) != 0; }
    bool IsAutoSize() const         { return (Flags & Flags_AutoSize) != 0; }
    bool IsSelectable() const       { return (Flags & Flags_Selectable) != 0; }
    bool IsBorder() const           { return (Flags & Flags_Border) != 0; }
    bool IsHtml() const             { return (Flags & Flags_Html) != 0; }
    bool DoesUseDeviceFont() const  { return (Flags & Flags_UseDeviceFont) != 0; }
    bool IsAAForReadability() const { return (Flags & Flags_AAReadability) != 0; }
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_MovieDef.h, MovieDefImpl::BindTaskData
class MovieDefImpl
{
public:
    class BindTaskData : public RefCountBase<BindTaskData, 1>
    {
        friend class MovieDefImpl;
        UByte           TaskData[0x30 - 0x10];   // pHeap, pDataDef, pDefImpl_Unsafe, LoadFlags
        ResourceBinding Binding;
    };
    ResourceBinding& GetResourceBinding() { return pBindData->Binding; }
private:
    UByte             MovieDefData[0x38];        // MovieDef bases, pStateBag, pLoaderImpl, pBindStates
    Ptr<BindTaskData> pBindData;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_PlayerImpl.h, MovieImpl
class MovieImpl
{
public:
    MemoryHeap* GetMovieHeap() const { return pHeap; }
    Render::Text::Allocator* GetTextAllocator();
    FontManager* FindFontManager(MovieDefImpl* pdefImpl = 0);
private:
    UByte       MovieData[0x40];
    MemoryHeap* pHeap;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_ASMovieRootBase.h (pMovieImpl)
class ASMovieRootBase : public RefCountBase<ASMovieRootBase, 1>
{
protected:
    MovieImpl* pMovieImpl;
public:
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

template<class Derived>
class LogBase
{
protected:
    virtual bool IsVerboseActionErrors() const;
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_DisplayObject.h, DisplayObjectBase (virtual slots 1-66 precede GetFontManager)
class DisplayObjectBase : public RefCountBaseWeakSupport<DisplayObjectBase, 322>,
                          public LogBase<DisplayObjectBase>
{
public:
    virtual void* CreateRenderNode(void* context) const = 0;
    virtual void Slot02(); virtual void Slot03(); virtual void Slot04(); virtual void Slot05(); virtual void Slot06();
    virtual void Slot07(); virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15(); virtual void Slot16();
    virtual void Slot17(); virtual void Slot18(); virtual void Slot19(); virtual void Slot20(); virtual void Slot21();
    virtual void Slot22(); virtual void Slot23(); virtual void Slot24(); virtual void Slot25(); virtual void Slot26();
    virtual void Slot27(); virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35(); virtual void Slot36();
    virtual void Slot37(); virtual void Slot38(); virtual void Slot39(); virtual void Slot40(); virtual void Slot41();
    virtual void Slot42(); virtual void Slot43(); virtual void Slot44(); virtual void Slot45(); virtual void Slot46();
    virtual void Slot47(); virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55(); virtual void Slot56();
    virtual void Slot57(); virtual void Slot58(); virtual void Slot59(); virtual void Slot60(); virtual void Slot61();
    virtual void Slot62(); virtual void Slot63(); virtual void Slot64();
    virtual CharacterDef* GetCharacterDef() const = 0;
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual FontManager*  GetFontManager() const;
    Render::TreeNode* GetRenderNode() const;
    virtual Log* GetLog() const;
};

class InteractiveObject : public DisplayObjectBase
{
public:
    InteractiveObject(MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot, InteractiveObject* pparent, ResourceId id);
    ~InteractiveObject();
private:
    UByte InteractiveData[0xd8 - 0x20];  // DisplayObjectBase, DisplayObject and InteractiveObject members
};

// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.h, TextField
class TextField : public InteractiveObject
{
public:
    class TextDocumentListener : public Render::Text::DocView::DocumentListener
    {
    public:
        TextDocumentListener();
    private:
        void* ListenerData[2];
    };
    struct ShadowParams;
    struct CSSHolderBase;

    TextField(TextFieldDef* def, MovieDefImpl* pbindingDefImpl, ASMovieRootBase* pasRoot,
              InteractiveObject* parent, ResourceId id);
    ~TextField();

    void SetHtml(bool v = true)              { (v) ? Flags |= Flags_Html : Flags &= (~Flags_Html); }
    void SetPassword(bool v = true)          { (v) ? Flags |= Flags_Password : Flags &= (~Flags_Password); }
    bool IsPassword() const                  { return (Flags & Flags_Password) != 0; }
    void SetMouseWheelEnabled(bool v = true) { (v) ? Flags |= Flags_MouseWheelEnabled : Flags &= (~Flags_MouseWheelEnabled); }
    void SetNeedUpdateLayoutFlag(bool v = true) { (v) ? Flags |= Flags_NeedUpdateLayout : Flags &= (~Flags_NeedUpdateLayout); }
    Ptr<Text::EditorKit> CreateEditorKit();
    Text::EditorKit* GetEditorKit() const    { return static_cast<Text::EditorKit*>(pDocument->GetEditorKit()); }
    TextFieldDef* GetTextFieldDef() const    { return pDef; }
    void SetInitialFormatsAsDefault();

protected:
    Ptr<TextFieldDef>              pDef;
    Ptr<Render::Text::DocView>     pDocument;
    ResourceBinding*               pBinding;
    mutable Ptr<Render::FilterSet> pFilters;
    enum
    {
        Flags_AutoSize          = 0x1,
        Flags_Html              = 0x2,
        Flags_Password          = 0x4,
        Flags_MouseWheelEnabled = 0x80,
        Flags_NeedUpdateLayout  = 0x10000
    };
    TextFieldDef::alignment        Alignment;
    UInt32                         Flags;
    StringLH                       OriginalTextValue;
private:
    AutoPtr<CSSHolderBase>         pCSSData;
    ShadowParams*                  pShadow;
    void*                          pImageDescAssoc;   // StringHashLH<Ptr<Text::ImageDesc> >*
    unsigned                       FocusedControllerIdx;
    TextDocumentListener           TextDocListener;
};

} // namespace GFx
} // namespace Scaleform

void Text_DocView_SetAutoSizeX(Scaleform::Render::Text::DocView* view);  // DocView::SetAutoSizeX (PDB 1.10.155)
void Text_DocView_SetAutoSizeY(Scaleform::Render::Text::DocView* view);  // DocView::SetAutoSizeY (PDB 1.10.155)

namespace Scaleform {
namespace GFx {

TextField::TextField(TextFieldDef* def,
                     MovieDefImpl* pbindingDefImpl,
                     ASMovieRootBase* pasRoot,
                     InteractiveObject* parent,
                     ResourceId id)
:
    InteractiveObject(pbindingDefImpl, pasRoot, parent, id),
    pDef(def)
{
    pImageDescAssoc = 0;
    if (pbindingDefImpl)
        pBinding = &pbindingDefImpl->GetResourceBinding();
    else
        pBinding = 0;

    Flags = 0;
    FocusedControllerIdx = ~0u;

    Alignment = def->Alignment;
    SetPassword(def->IsPassword());
    SetHtml(def->IsHtml());
    SetMouseWheelEnabled(true);
    pShadow = 0;

    MovieImpl* proot = pasRoot->GetMovieImpl();

    Ptr<Render::Text::Allocator> ptextAllocator = proot->GetTextAllocator();

    // First a font manager of the binding MovieDefImpl, then the parent's, then the first one in proot.
    FontManager* fontMgr = proot->FindFontManager(pbindingDefImpl);
    if (!fontMgr && parent)
        fontMgr = parent->GetFontManager();
    if (!fontMgr)
        fontMgr = proot->FindFontManager();

    pDocument =
        *new(proot->GetMovieHeap()) Render::Text::DocView(ptextAllocator, fontMgr, GetLog());
    pDocument->SetDocumentListener(&TextDocListener);
    pDocument->GetStyledText()->SetNewLine0D(); // Flash uses '\x0D' ('\r', #13) as a new-line char
    pDocument->EnableBidirectionalText();

    if (def->IsBorder())
    {
        // src: Scaleform GFx 4.3.28, GFx_TextField.cpp, TextField::SetBackgroundColor / SetBorderColor / SetDirtyFlag (inlined)
        pDocument->SetBackgroundColor(Render::Color(255, 255, 255, 255).ToColor32());
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
        pDocument->SetBorderColor(Render::Color(0, 0, 0, 255).ToColor32());
        static_cast<Render::TreeText*>(GetRenderNode())->NotifyLayoutChanged();
    }

    SetInitialFormatsAsDefault();

    if (def->MaxLength > 0)
        pDocument->SetMaxLength(UPInt(def->MaxLength));

    pDocument->SetViewRect(def->TextRect);
    if (def->DoesUseDeviceFont())
    {
        pDocument->SetUseDeviceFont();
        pDocument->SetAAForReadability();
    }
    if (def->IsMultiline())
        pDocument->SetMultiline();
    else
        pDocument->ClearMultiline();
    const bool autoSizeByX = (def->IsAutoSize() && !(def->IsWordWrap() && def->IsMultiline()));
    const bool autoSizeByY = def->IsAutoSize();
    if (autoSizeByX)
        Text_DocView_SetAutoSizeX(pDocument);
    if (autoSizeByY)
        Text_DocView_SetAutoSizeY(pDocument);
    if (def->IsWordWrap())
        pDocument->SetWordWrap();
    if (IsPassword())
        pDocument->SetPasswordMode();
    if (def->IsAAForReadability())
        pDocument->SetAAForReadability();
    // src: Scaleform GFx 4.3.28, GFx_TextField.cpp, TextField::IsReadOnly (inlined)
    const bool readOnly = GetEditorKit() ? GetEditorKit()->IsReadOnly() : GetTextFieldDef()->IsReadOnly();
    if (!readOnly || def->IsSelectable())
    {
        CreateEditorKit();
    }
    SetNeedUpdateLayoutFlag();
}

} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_14228f930

// @f4 0x1422915f0
// Scaleform::GFx::TextField::ChangeUrlFormat   gfx_textfield.cpp:2112
namespace f4m_142291600 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp, TextField::ChangeUrlFormat (GFX_ENABLE_CSS branch)
// src: PC_PDB_2019 0x142291600

namespace Scaleform {

typedef unsigned __int64 UPInt;
typedef __int64 SPInt;

class MemoryHeap
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual MemoryHeap* GetHeapByAddress(const void* p);
};

class Range
{
public:
    SPInt Index;
    UPInt Length;
    SPInt NextIndex() const { return Index + Length; }
    SPInt LastIndex() const { return Index + Length - 1; }
    SPInt FirstIndex() const { return Index; }
    bool  Intersects(const Range& r) const { return (r.LastIndex() >= FirstIndex()) && (LastIndex() >= r.FirstIndex()); }
};

namespace Render { namespace Text {

class TextFormat
{
    unsigned char data[0x50];
public:
    TextFormat(MemoryHeap* pheap);
    ~TextFormat();
    TextFormat  Merge(const TextFormat& fmt) const;
    TextFormat& operator=(const TextFormat& fmt);
};

class Style
{
public:
    TextFormat mTextFormat;
};

class StyleManagerBase
{
public:
    enum KeyType { CSS_Tag = 0, CSS_Class = 1, CSS_None = 2 };
    virtual ~StyleManagerBase() {}
    virtual const Style* GetStyle1(KeyType type, const void* name) const = 0;
    virtual const Style* GetStyle(KeyType type, const char* name, UPInt len = (UPInt)-1) const = 0;
};

class StyledText
{
public:
    void Remove(UPInt startPos, UPInt length);
    UPInt InsertStyledText(const StyledText& text, UPInt startPos, UPInt strLen);
};

class DocView
{
    unsigned char pad[0x10];
public:
    StyledText* pDocument;
    StyledText* GetStyledText() const { return pDocument; }
    void SetTextFormat(const TextFormat& fmt, UPInt startPos, UPInt endPos);
    void RemoveText(UPInt startPos, UPInt endPos)
    {
        UPInt len = (endPos >= startPos) ? endPos - startPos : 0;
        pDocument->Remove(startPos, len);
    }
    UPInt InsertStyledText(const StyledText& text, UPInt startPos, UPInt strLen = (UPInt)-1)
    {
        return pDocument->InsertStyledText(text, startPos, strLen);
    }
};

} }

namespace GFx {

class AvmTextFieldBase;

class AvmDisplayObjBase
{
public:
    virtual ~AvmDisplayObjBase() {}
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual AvmTextFieldBase* ToAvmTextFieldBase();
};

class TextField
{
public:
    enum LinkEvent { Link_press, Link_release, Link_rollover, Link_rollout };
    bool ChangeUrlFormat(LinkEvent event, unsigned mouseIndex, const Scaleform::Range* purlRange);
};

class AvmTextFieldBase
{
public:
    virtual ~AvmTextFieldBase() {}
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4();
    virtual void s5(); virtual void s6(); virtual void s7(); virtual void s8();
    virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12();
    virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
    virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
    virtual void s21(); virtual void s22();
    virtual bool HasStyleSheet() const;
    virtual void NotifyChanged();
    virtual void OnLinkEventEx(TextField::LinkEvent event, unsigned pos, unsigned controllerIndex);
};

}
}

extern unsigned char DAT_142ddd15c[];
extern const char DAT_142ee0940[];
extern const char DAT_142ee0930[];
extern const char DAT_142ee0928[];
extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap;

namespace Scaleform {

template<class C> class Ptr
{
public:
    C* pObject;
    C* GetPtr() const { return pObject; }
    C& operator*() const { return *pObject; }
    C* operator->() const { return pObject; }
    operator C*() const { return pObject; }
};

template<class T> struct ArrayData
{
    T*    Data;
    UPInt Size;
    UPInt Policy;
};

template<class T> class ArrayBase
{
public:
    ArrayData<T> Data;
    UPInt GetSize() const { return Data.Size; }
    T& operator[](UPInt index) { return Data.Data[index]; }
    const T& operator[](UPInt index) const { return Data.Data[index]; }
};

template<class T> class RangeData : public Range
{
    T Data;
public:
    T& GetData() { return Data; }
    const T& GetData() const { return Data; }
};

template<class T> class RangeDataArray
{
public:
    typedef RangeData<T> TypedRangeData;
    ArrayBase<TypedRangeData> Ranges;
    TypedRangeData& operator[](UPInt position) { return Ranges[position]; }
    const TypedRangeData& operator[](UPInt position) const { return Ranges[position]; }
    UPInt Count() const { return Ranges.GetSize(); }
};

namespace GFx {

struct CSSHolderBase
{
    virtual ~CSSHolderBase() {}

    struct UrlZone
    {
        Ptr<Render::Text::StyledText> SavedFmt;
        unsigned HitCount;
        unsigned OverCount;
    };
    RangeDataArray<UrlZone> UrlZones;
    struct MouseStateType
    {
        unsigned UrlZoneIndex;
        bool OverBit;
        bool HitBit;
    } MouseState[4];

    virtual bool HasASStyleSheet() const = 0;
    virtual const Render::Text::StyleManagerBase* GetTextStyleManager() const = 0;
};

template<class T> struct AutoPtr
{
    T* pObject;
    T* operator->() const { return pObject; }
};

class TextFieldImpl
{
public:
    unsigned char pad0[0x6d];
    unsigned char AvmObjOffset;
    unsigned char pad1[0xe0 - 0x6e];
    Render::Text::DocView* pDocument;
    unsigned char pad2[0x108 - 0xe8];
    AutoPtr<CSSHolderBase> pCSSData;

    bool HasAvmObject() const { return AvmObjOffset != 0; }
    AvmDisplayObjBase* GetAvmObjImpl() { return (AvmDisplayObjBase*)((unsigned*)this + AvmObjOffset); }
    AvmTextFieldBase* GetAvmTextField() { return GetAvmObjImpl()->ToAvmTextFieldBase(); }
    bool HasStyleSheet()
    {
        if (HasAvmObject())
            return GetAvmTextField()->HasStyleSheet();
        return false;
    }
};

} }

bool Scaleform::GFx::TextField::ChangeUrlFormat(LinkEvent event, unsigned mouseIndex, const Scaleform::Range* purlRange)
{
    TextFieldImpl* self = (TextFieldImpl*)this;
    using namespace Scaleform::Render::Text;

    if (!self->HasStyleSheet())
        return false;

    bool needsUpdate = false;
    const char* styleName = 0;

    RangeData<CSSHolderBase::UrlZone>* purlZone = 0;
    switch (event)
    {
    case Link_press:
        if (self->pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            if (self->pCSSData->MouseState[mouseIndex].HitBit)
                return needsUpdate;
            self->pCSSData->MouseState[mouseIndex].HitBit = true;
            UPInt urlZoneIdx = self->pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            purlZone = &self->pCSSData->UrlZones[urlZoneIdx];
            if (purlZone->GetData().HitCount > 0)
            {
                ++purlZone->GetData().HitCount;
                return needsUpdate;
            }
        }
        else
        {
            for (unsigned i = 0, zonesNum = (unsigned)self->pCSSData->UrlZones.Count(); i < zonesNum; ++i)
            {
                if (self->pCSSData->UrlZones[i].Intersects(*purlRange))
                {
                    purlZone = &self->pCSSData->UrlZones[i];
                    self->pCSSData->MouseState[mouseIndex].UrlZoneIndex = i + 1;
                    self->pCSSData->MouseState[mouseIndex].HitBit = true;
                    break;
                }
            }
        }
        if (purlZone)
        {
            if (purlZone->GetData().HitCount++ == 0)
            {
                styleName = DAT_142ee0930;
            }
            else
                return needsUpdate;
        }
        break;
    case Link_release:
        if (self->pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            CSSHolderBase::MouseStateType* msa = self->pCSSData->MouseState;
            if (!msa[mouseIndex].HitBit)
                return needsUpdate;
            msa[mouseIndex].HitBit = false;
            UPInt urlZoneIdx = self->pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            if (!self->pCSSData->MouseState[mouseIndex].OverBit)
                self->pCSSData->MouseState[mouseIndex].UrlZoneIndex = 0;
            purlZone = &self->pCSSData->UrlZones[urlZoneIdx];
            if (purlZone->GetData().HitCount > 0)
            {
                --purlZone->GetData().HitCount;
                if (purlZone->GetData().HitCount != 0)
                    return needsUpdate;
                if (purlZone->GetData().OverCount > 0)
                    styleName = DAT_142ee0940;
            }
        }
        break;
    case Link_rollover:
        if (self->pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            if (self->pCSSData->MouseState[mouseIndex].OverBit)
                return needsUpdate;
            self->pCSSData->MouseState[mouseIndex].OverBit = true;
            UPInt urlZoneIdx = self->pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            purlZone = &self->pCSSData->UrlZones[urlZoneIdx];
            if (purlZone->GetData().OverCount > 0)
            {
                ++purlZone->GetData().OverCount;

                if (self->HasAvmObject()) self->GetAvmTextField()->OnLinkEventEx(event, (unsigned)purlZone->FirstIndex(), mouseIndex);
                return needsUpdate;
            }
        }
        else
        {
            for (unsigned i = 0, zonesNum = (unsigned)self->pCSSData->UrlZones.Count(); i < zonesNum; ++i)
            {
                if (self->pCSSData->UrlZones[i].Intersects(*purlRange))
                {
                    purlZone = &self->pCSSData->UrlZones[i];
                    self->pCSSData->MouseState[mouseIndex].UrlZoneIndex = i + 1;
                    self->pCSSData->MouseState[mouseIndex].OverBit = true;

                    if (self->HasAvmObject()) self->GetAvmTextField()->OnLinkEventEx(event, (unsigned)purlZone->FirstIndex(), mouseIndex);
                    break;
                }
            }
        }
        if (purlZone)
        {
            if (purlZone->GetData().HitCount == 0 && purlZone->GetData().OverCount++ == 0)
            {
                styleName = DAT_142ee0940;
            }
            else
                return needsUpdate;
        }
        break;
    case Link_rollout:
        if (self->pCSSData->MouseState[mouseIndex].UrlZoneIndex > 0)
        {
            CSSHolderBase::MouseStateType* msa = self->pCSSData->MouseState;
            if (!msa[mouseIndex].OverBit)
                return needsUpdate;
            msa[mouseIndex].OverBit = false;
            UPInt urlZoneIdx = self->pCSSData->MouseState[mouseIndex].UrlZoneIndex - 1;
            purlZone = &self->pCSSData->UrlZones[urlZoneIdx];
            if (!self->pCSSData->MouseState[mouseIndex].HitBit)
                self->pCSSData->MouseState[mouseIndex].UrlZoneIndex = 0;
            if (purlZone->GetData().OverCount > 0)
            {
                --purlZone->GetData().OverCount;

                if (self->HasAvmObject()) self->GetAvmTextField()->OnLinkEventEx(event, (unsigned)purlZone->FirstIndex(), mouseIndex);

                if (purlZone->GetData().OverCount != 0)
                    return needsUpdate;
                if (purlZone->GetData().HitCount > 0)
                    styleName = DAT_142ee0930;
            }
        }
        break;
    }

    if (purlZone && purlZone->GetData().SavedFmt)
    {
        UPInt stPos = (UPInt)purlZone->FirstIndex();
        UPInt enPos = (UPInt)purlZone->NextIndex();
        self->pDocument->RemoveText(stPos, enPos);
        self->pDocument->InsertStyledText(*purlZone->GetData().SavedFmt.GetPtr(), stPos);
        needsUpdate = true;
    }

    if (styleName)
    {
        const Style* pstyle =
            self->pCSSData->GetTextStyleManager()->GetStyle(StyleManagerBase::CSS_Tag, styleName);
        if (pstyle && purlZone)
        {
            const Style* pAstyle =
                self->pCSSData->GetTextStyleManager()->GetStyle(StyleManagerBase::CSS_Tag, (const char*)DAT_142ddd15c);

            const Style* pALinkStyle =
                self->pCSSData->GetTextStyleManager()->GetStyle(StyleManagerBase::CSS_Tag, DAT_142ee0928);

            TextFormat fmt(Scaleform_Memory_pGlobalHeap->GetHeapByAddress(this));
            if (pAstyle)
                fmt = fmt.Merge(pAstyle->mTextFormat);
            if (pALinkStyle)
                fmt = fmt.Merge(pALinkStyle->mTextFormat);
            fmt = fmt.Merge(pstyle->mTextFormat);

            UPInt stPos = (UPInt)purlZone->FirstIndex(), endPos = (UPInt)purlZone->NextIndex();

            self->pDocument->SetTextFormat(fmt, stPos, endPos);
            needsUpdate = true;
        }
    }
    return needsUpdate;
}
}   // namespace f4m_142291600

// @f4 0x1422920a0
// Scaleform::GFx::TextField::CollectUrlZones   gfx_textfield.cpp:999
namespace f4m_1422920b0 {
struct ScaleformHeap;
extern ScaleformHeap *Scaleform_Memory_pGlobalHeap;
struct ScaleformHeap {
  void Free(void *p) {
    typedef void (*FreeFn)(ScaleformHeap *, void *);
    (*reinterpret_cast<FreeFn **>(this))[12](this, p);
  }
};
struct RefObject {
  void *methods;
  int refs;
};
extern void Scaleform_RefCountNTSImpl_Release(RefObject *);
struct StringData {
  size_t length;
  long refs;
  char text[1];
};
struct UrlString;
extern void Scaleform_String_ctor(UrlString *);
extern void Scaleform_String_Clear(UrlString *);
extern void Scaleform_String_op_assign(UrlString *, const UrlString &);
extern size_t Scaleform_String_GetLength(const UrlString *);
struct UrlString {
  size_t value;
  StringData *data() const {
    return reinterpret_cast<StringData *>(value & ~size_t(3));
  }
  bool empty() const { return !(data()->length & (~size_t(0) >> 1)); }
  ~UrlString() {
    StringData *s = data();
    if (!_InterlockedDecrement(&s->refs))
      Scaleform_Memory_pGlobalHeap->Free(s);
  }
};
struct TextFormat {
  void *methods;
  int refs;
  char fields[20];
  UrlString url;
  char style[0x4a - 0x28];
  unsigned short flags;
};
extern void Text_TextFormat_dtor(TextFormat *);
struct StyledTextRun {
  void *text;
  size_t index, length;
  TextFormat *format;
};
struct TextBuffer {
  void *data;
  size_t size;
};
struct FormatRunIterator {
  StyledTextRun run;
  char state[24];
  TextBuffer *buffer;
  size_t index;
  ~FormatRunIterator() {
    TextFormat *f = run.format;
    if (f && !--f->refs) {
      Text_TextFormat_dtor(f);
      Scaleform_Memory_pGlobalHeap->Free(f);
    }
  }
};
struct Paragraph {
  char layout[0x38];
  size_t start;
};
extern void Text_Paragraph_GetIterator(Paragraph *, FormatRunIterator *);
extern const StyledTextRun &Paragraph_FormatRunIterator_op_times(FormatRunIterator *);
extern void Paragraph_FormatRunIterator_op_increment(FormatRunIterator *);
struct StyledText : RefObject {
  char document[8];
  Paragraph **paragraphs;
  unsigned count;
};
extern StyledText *Text_StyledText_CopyStyledText(StyledText *, size_t, size_t);
struct UrlRange {
  size_t start, length;
  StyledText *text;
  unsigned HitCount, OverCount;
  ~UrlRange() {
    if (text)
      Scaleform_RefCountNTSImpl_Release(text);
  }
};
struct ZoneArray {
  void *data;
  size_t size, capacity;
};
extern void Scaleform_ArrayDataBase_ResizeNoConstruct(ZoneArray *, const void *, size_t);
extern void Scaleform_RangeDataArray_ExpandRange(ZoneArray *, __int64, size_t);
extern void Scaleform_RangeDataArray_SetRange(ZoneArray *, const UrlRange &);
struct Holder {
  void *methods;
  ZoneArray zones;
  struct MouseStateType {
    unsigned UrlZoneIndex;
    bool OverBit, HitBit;
  } MouseState[1];
};
struct DocView {
  char view[16];
  StyledText *text;
  StyledText *GetStyledText() const { return text; }
};
struct TextField {
  char display[0xe0];
  DocView *doc;
  char state[0x20];
  Holder *css;
};
// Rebuild the clickable URL ranges from the document's format runs.
void GFx_TextField_CollectUrlZones(TextField *field) {
  if (!field->css)
    return;
  memset(field->css->MouseState, 0, sizeof(field->css->MouseState));
  ZoneArray &zones = field->css->zones;
  Scaleform_ArrayDataBase_ResizeNoConstruct(&zones, &zones, 0);
  StyledText *doc = field->doc->GetStyledText();
  UrlString current;
  Scaleform_String_ctor(&current);
  size_t start = 0, length = 0;
  unsigned count = doc->count;
  for (unsigned i = 0; i < count; ++i) {
    Paragraph *para = i < doc->count ? doc->paragraphs[i] : 0;
    FormatRunIterator it;
    Text_Paragraph_GetIterator(para, &it);
    for (; it.index < it.buffer->size; Paragraph_FormatRunIterator_op_increment(&it)) {
      size_t pos = Paragraph_FormatRunIterator_op_times(&it).index + para->start;
      TextFormat *format = Paragraph_FormatRunIterator_op_times(&it).format;
      if (!(format->flags & 256) || !Scaleform_String_GetLength(&format->url))
        continue;
      if (!current.empty()) {
        if (pos == start + length &&
            !strcmp(current.data()->text,
                    Paragraph_FormatRunIterator_op_times(&it).format->url.data()->text))
          length += Paragraph_FormatRunIterator_op_times(&it).length;
        else {
          StyledText *copy =
              Text_StyledText_CopyStyledText(field->doc->GetStyledText(), start, start + length);
          ZoneArray &zones = field->css->zones;
          Scaleform_RangeDataArray_ExpandRange(&zones, start, length);
          {
            UrlRange range;
            range.start = start;
            range.length = length;
            if (copy)
              ++copy->refs;
            range.text = copy;
            range.HitCount = 0;
            range.OverCount = 0;
            Scaleform_RangeDataArray_SetRange(&zones, range);
          }
          Scaleform_String_Clear(&current);
          if (copy)
            Scaleform_RefCountNTSImpl_Release(copy);
        }
      }
      if (current.empty()) {
        start = pos;
        length = Paragraph_FormatRunIterator_op_times(&it).length;
        Scaleform_String_op_assign(&current, Paragraph_FormatRunIterator_op_times(&it).format->url);
      }
    }
  }
  if (!current.empty()) {
    StyledText *copy =
        Text_StyledText_CopyStyledText(field->doc->GetStyledText(), start, start + length);
    ZoneArray &zones = field->css->zones;
    Scaleform_RangeDataArray_ExpandRange(&zones, start, length);
    {
      UrlRange range;
      range.start = start;
      range.length = length;
      if (copy)
        ++copy->refs;
      range.text = copy;
      range.HitCount = 0;
      range.OverCount = 0;
      Scaleform_RangeDataArray_SetRange(&zones, range);
    }

    if (copy)
      Scaleform_RefCountNTSImpl_Release(copy);
  }
}
}   // namespace f4m_1422920b0

// @f4 0x142292790
// Scaleform::GFx::TextField::CreateEditorKit   gfx_textfield.cpp:234
namespace f4m_1422927a0 {
namespace Scaleform {
class MemoryHeap {
public:
    struct AllocInfo {
        unsigned StatId;
        explicit AllocInfo(unsigned statId) : StatId(statId) {}
    };

private:
    virtual ~MemoryHeap();
    virtual void GetNameSlot();
    virtual void HeapSlot02();
    virtual void HeapSlot03();
    virtual void HeapSlot04();
    virtual void HeapSlot05();
    virtual void HeapSlot06();
    virtual void HeapSlot07();
    virtual void HeapSlot08();
    virtual void HeapSlot09();
    virtual void HeapSlot10();
    virtual void HeapSlot11();

public:
    virtual void Free(void*);

private:
    virtual void HeapSlot13();

public:
    virtual void* AllocAutoHeap(const void*, size_t, const AllocInfo*);
};

extern "C" MemoryHeap* Scaleform_Memory_pGlobalHeap;

class RefCountImplCore {
public:
    virtual ~RefCountImplCore();

protected:
    int RefCount;
};

class RefCountVImpl : public RefCountImplCore {
public:
    void AddRef();
    void Release();
};

template <class T> class Ptr {
    T* pObject;

public:
    Ptr(T* object)
    {
        if (object)
            object->AddRef();
        pObject = object;
    }
    Ptr(T& object) : pObject(&object) {}
    Ptr(const Ptr& other) : pObject(other.pObject) { if (pObject) pObject->AddRef(); }
    ~Ptr() { if (pObject) pObject->Release(); }

    Ptr& operator=(T& object)
    {
        if (pObject)
            pObject->Release();
        pObject = &object;
        return *this;
    }

    Ptr& operator=(T* object)
    {
        if (object)
            object->AddRef();
        if (pObject)
            pObject->Release();
        pObject = object;
        return *this;
    }

    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
    operator T*() const { return pObject; }
};

namespace Render { namespace Text {
class EditorKitBase : public RefCountVImpl {};

class DocView {
    unsigned char documentState[0xd8];
    Ptr<EditorKitBase> pEditorKit;

public:
    EditorKitBase* GetEditorKit() const { return pEditorKit.GetPtr(); }
};
}}

namespace GFx {
class State : public RefCountVImpl {
public:
    enum StateType { State_Clipboard = 0x19, State_TextKeyMap = 0x1a };
};
class Clipboard : public State {};
class TextKeyMap : public State {};

class StateBag {
public:
    virtual StateBag* GetStateBagImpl() const;
    virtual ~StateBag();
    virtual void SetState(State::StateType, State*);
    virtual State* GetStateAddRef(State::StateType) const;

    Ptr<Clipboard> GetClipboard() const
    {
        return *static_cast<Clipboard*>(GetStateAddRef(State::State_Clipboard));
    }

    Ptr<TextKeyMap> GetTextKeyMap() const
    {
        return *static_cast<TextKeyMap*>(GetStateAddRef(State::State_TextKeyMap));
    }
};

class Movie : public RefCountVImpl, public StateBag {};
class MovieImpl : public Movie {};

class ASMovieRootBase {
    unsigned char rootState[0x10];

public:
    MovieImpl* pMovieImpl;
};

class TextFieldDef {
    unsigned char definitionState[0x80];
    unsigned short Flags;

    enum FlagBits { ReadOnlyBit = 3, SelectableBit = 5 };

public:
    bool IsReadOnly() const { return (static_cast<unsigned char>(Flags >> ReadOnlyBit) & 1) != 0; }
    bool IsSelectable() const { return (static_cast<unsigned char>(Flags >> SelectableBit) & 1) != 0; }
};

namespace Text {
class EditorKit : public Render::Text::EditorKitBase {
    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
    Ptr<TextKeyMap> pKeyMap;
    unsigned char editorState[0x78];
    unsigned short Flags;
    unsigned char editorTail[0xe];

    enum EditorFlags { Flag_ReadOnly = 1, Flag_Selectable = 2, Flag_RichClipboard = 4 };

public:
    EditorKit(Render::Text::DocView* document);

    void* operator new(size_t size, const void* owner, unsigned statId)
    {
        const MemoryHeap::AllocInfo info(statId);
        return Scaleform_Memory_pGlobalHeap->AllocAutoHeap(owner, size, &info);
    }

    void operator delete(void* storage, const void*, unsigned)
    {
        Scaleform_Memory_pGlobalHeap->Free(storage);
    }

    void SetReadOnly(bool value)
    {
        if (value)
            Flags |= Flag_ReadOnly;
        else
            Flags &= ~Flag_ReadOnly;
    }

    void SetSelectable(bool value)
    {
        if (value)
            Flags |= Flag_Selectable;
        else
            Flags &= ~Flag_Selectable;
    }

    void SetClipboard(Clipboard* clipboard) { pClipboard = clipboard; }
    void SetKeyMap(TextKeyMap* keyMap) { pKeyMap = keyMap; }

    void SetRichClipboard(bool value)
    {
        if (value)
            Flags |= Flag_RichClipboard;
        else
            Flags &= ~Flag_RichClipboard;
    }
};
}

class DisplayObjectBase {
    unsigned char displayState[0x20];
    ASMovieRootBase* pASRoot;

protected:
    MovieImpl* GetMovieImpl() const { return pASRoot->pMovieImpl; }
};

class TextField : public DisplayObjectBase {
    unsigned char textFieldState[0xb0];
    TextFieldDef* pDef;
    Render::Text::DocView* pDocument;
    unsigned char documentState[0x14];
    unsigned int : 8;
    unsigned int RichClipboard : 1;

    bool IsRichClipboard() const { return RichClipboard; }

public:
    Ptr<Text::EditorKit> CreateEditorKit();
};

// src: PC_PDB_2019 0x1422927a0
Ptr<Text::EditorKit> TextField::CreateEditorKit()
{
    Ptr<Text::EditorKit> editor = static_cast<Text::EditorKit*>(pDocument->GetEditorKit());
    if (!editor) {
        editor = *new (this, 0x4a) Text::EditorKit(pDocument);
        if (pDef->IsReadOnly())
            editor->SetReadOnly(true);
        if (pDef->IsSelectable())
            editor->SetSelectable(true);
        const Ptr<Clipboard> clipboard = GetMovieImpl()->GetStateBagImpl()->GetClipboard();
        editor->SetClipboard(clipboard);
        const Ptr<TextKeyMap> keyMap = GetMovieImpl()->GetStateBagImpl()->GetTextKeyMap();
        editor->SetKeyMap(keyMap);
        if (IsRichClipboard())
            editor->SetRichClipboard(true);
        else
            editor->SetRichClipboard(false);
    }
    return editor;
}
}
}
}   // namespace f4m_1422927a0

// @f4 0x142293a90
// Scaleform::GFx::TextField::GetFontResource   gfx_textfield.cpp:1858
namespace f4m_142293aa0 {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual ~RefCountVImpl();
    void AddRef();
    void Release();
    volatile int RefCount;
};

class Log : public RefCountVImpl {
public:
    void LogError(const char* pfmt, ...);
};

template <class C>
class Ptr {
public:
    Ptr() : pObject(0) {}
    Ptr(C* psrc) : pObject(psrc)
    {
        if (psrc)
            psrc->AddRef();
    }
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    Ptr<C>& operator=(const Ptr<C>& src)
    {
        if (src.pObject)
            src.pObject->AddRef();
        if (pObject)
            pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    Ptr<C>& operator=(C* psrc)
    {
        if (psrc)
            psrc->AddRef();
        if (pObject)
            pObject->Release();
        pObject = psrc;
        return *this;
    }
    C* operator->() const { return pObject; }
    C* GetPtr() const { return pObject; }
    operator bool() const { return pObject != 0; }

    C* pObject;
};

class String {
public:
    struct DataDesc {
        size_t Size;
        volatile int RefCount;
        char Data[1];
    };
    const char* ToCStr() const { return GetData()->Data; }
    DataDesc* GetData() const { return (DataDesc*)(HeapTypeData & ~(size_t)3); }
    size_t HeapTypeData;
};

namespace GFx {

class ResourceBinding;

class Resource {
public:
    enum ResourceType { RT_None, RT_Image, RT_Font };
    enum { RT_TypeCode_Mask = 0xFF00, RT_TypeCode_Shift = 8 };

    virtual ~Resource();
    virtual void* GetKey();
    virtual unsigned GetResourceTypeCode() const;
    ResourceType GetResourceType() const { return (ResourceType)((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift); }

    void AddRef();
    void Release();
};

class FontResource : public Resource {};

struct ResourceBindData {
    Ptr<Resource> pResource;
    ResourceBinding* pBinding;
    ResourceBindData() : pBinding(0) {}
};

class ResourceBinding {
public:
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned index) const;
    void GetResourceData(ResourceBindData* pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }

    void* pOwnerDefImpl;
    volatile unsigned ResourceCount;      // +0x08
    ResourceBindData* volatile pResources;   // +0x10
    char Lock[0x40 - 0x18];
    volatile bool Frozen;                 // +0x40 (set by the loading thread when binding completes)
};

class ResourceHandle {
public:
    enum HandleType { RH_Pointer, RH_Index };
    bool IsIndex() const { return HType == RH_Index; }
    unsigned GetBindIndex() const { return BindIndex; }
    Resource* GetResourcePtr() const { return (HType == RH_Pointer) ? pResource : 0; }

    HandleType HType;   // +0x00
    union {
        unsigned BindIndex;
        Resource* pResource;
    };                  // +0x08
};

class ResourceId {
public:
    enum { IdIndex_Mask = 0xFFFF };
    unsigned GetIdIndex() const { return Id & IdIndex_Mask; }
    unsigned long Id;
};

class TextFieldDef {
public:
    char unmodelled00[0x20];
    ResourceHandle pFont;    // +0x20
    ResourceId FontId;       // +0x30
    char unmodelled34[0x70 - 0x34];
    String DefaultText;      // +0x70
};

class TextField {
public:
    virtual void VSlot00();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual void VSlot09();
    virtual void VSlot10();
    virtual void VSlot11();
    virtual void VSlot12();
    virtual void VSlot13();
    virtual void VSlot14();
    virtual void VSlot15();
    virtual void VSlot16();
    virtual void VSlot17();
    virtual void VSlot18();
    virtual void VSlot19();
    virtual void VSlot20();
    virtual void VSlot21();
    virtual void VSlot22();
    virtual void VSlot23();
    virtual void VSlot24();
    virtual void VSlot25();
    virtual void VSlot26();
    virtual void VSlot27();
    virtual void VSlot28();
    virtual void VSlot29();
    virtual void VSlot30();
    virtual void VSlot31();
    virtual void VSlot32();
    virtual void VSlot33();
    virtual void VSlot34();
    virtual void VSlot35();
    virtual void VSlot36();
    virtual void VSlot37();
    virtual void VSlot38();
    virtual void VSlot39();
    virtual void VSlot40();
    virtual void VSlot41();
    virtual void VSlot42();
    virtual void VSlot43();
    virtual void VSlot44();
    virtual void VSlot45();
    virtual void VSlot46();
    virtual void VSlot47();
    virtual void VSlot48();
    virtual void VSlot49();
    virtual void VSlot50();
    virtual void VSlot51();
    virtual void VSlot52();
    virtual void VSlot53();
    virtual void VSlot54();
    virtual void VSlot55();
    virtual void VSlot56();
    virtual void VSlot57();
    virtual void VSlot58();
    virtual void VSlot59();
    virtual void VSlot60();
    virtual void VSlot61();
    virtual void VSlot62();
    virtual void VSlot63();
    virtual void VSlot64();
    virtual void VSlot65();
    virtual void VSlot66();
    virtual void VSlot67();
    virtual void VSlot68();
    virtual void VSlot69();
    virtual void VSlot70();
    virtual void VSlot71();
    virtual void VSlot72();
    virtual void VSlot73();
    virtual void VSlot74();
    virtual void VSlot75();
    virtual Log* GetLog() const;   // slot 0x260

    FontResource* GetFontResource();

    char unmodelled08[0x28 - 0x08];
    ResourceId Id;                 // +0x28
    char unmodelled2c[0xd8 - 0x2c];
    Ptr<TextFieldDef> pDef;        // +0xd8
    void* pDocument;               // +0xe0
    ResourceBinding* pBinding;     // +0xe8

    ResourceId GetId() const { return Id; }
};

// src: PC_PDB_2019 0x142293aa0
FontResource* TextField::GetFontResource()
{
    if (!pDef->FontId.GetIdIndex())
        return 0;
    ResourceBinding* pbinding = pBinding;
    ResourceBindData fontData;
    if (pDef->pFont.IsIndex()) {
        pbinding->GetResourceData(&fontData, pDef->pFont.GetBindIndex());
    } else {
        fontData.pBinding = pbinding;
        fontData.pResource = pDef->pFont.GetResourcePtr();
    }
    if (!fontData.pResource) {
        Ptr<Log> plog = GetLog();
        if (plog)
            plog->LogError("Resource for font id = %d is not found in text field id = %d, def text = '%s'",
                           pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
    } else if (fontData.pResource->GetResourceType() != Resource::RT_Font) {
        Ptr<Log> plog = GetLog();
        if (plog)
            plog->LogError("Font id = %d is referring to non-font resource in text field id = %d, def text = '%s'",
                           pDef->FontId.GetIdIndex(), GetId().GetIdIndex(), pDef->DefaultText.ToCStr());
    } else {
        return (FontResource*)fontData.pResource.GetPtr();
    }
    return 0;
}

}   // GFx
}   // Scaleform
}   // namespace f4m_142293aa0

// @f4 0x142293d50
// Scaleform::GFx::TextField::GetInitialFormats   gfx_textfield.cpp:264
namespace f4m_142293d60 {
// src: Scaleform GFx 4.3.28, Src/GFx/GFx_TextField.cpp:263, TextField::GetInitialFormats

namespace Scaleform {

typedef unsigned char       UInt8;
typedef short               SInt16;
typedef unsigned short      UInt16;
typedef unsigned int        UInt32;
typedef unsigned __int64    UPInt;

enum StatBasicValues
{
    StatGroup_Default = 0,
    StatGroup_Core    = 16,
    Stat_Mem          = StatGroup_Default + 1,
    Stat_Default_Mem  = Stat_Mem + 1,
};

enum GStatRenderer
{
    StatGroup_Renderer = 1 << 6,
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

class MemoryHeap
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* Alloc(UPInt size, const void* info = 0);
};

} // Scaleform

extern Scaleform::MemoryHeap* Scaleform_Memory_pGlobalHeap; // src: Scaleform::Memory::pGlobalHeap, Kernel/SF_Memory.h:107

namespace Scaleform {

// src: Kernel/SF_RefCount.h:67
class RefCountImplCore
{
protected:
    volatile int RefCount; // src: Kernel/SF_RefCount.h:70
public:
    RefCountImplCore() : RefCount(1) { }
    virtual ~RefCountImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:143
class RefCountImpl : public RefCountImplCore
{
public:
    void AddRef();
    void Release();
};

// src: Kernel/SF_RefCount.h:103
class RefCountNTSImplCore
{
protected:
    mutable int RefCount;
public:
    RefCountNTSImplCore() : RefCount(1) { }
    virtual ~RefCountNTSImplCore();
    int GetRefCount() const { return RefCount; }
};

// src: Kernel/SF_RefCount.h:166
class RefCountNTSImpl : public RefCountNTSImplCore
{
public:
    void AddRef() const { RefCount++; }
    void Release() const;
};

// src: Kernel/SF_Memory.h:165 (SF_MEMORY_REDEFINE_NEW_IMPL, operator new(UPInt) via SF_ALLOC)
// src: Kernel/SF_Memory.h:123 (Memory::Alloc -> pGlobalHeap->Alloc(size))
template<class Base, int StatType>
class RefCountBaseStatImpl : public Base
{
public:
    RefCountBaseStatImpl() { }
    void* operator new(UPInt sz) { return Scaleform_Memory_pGlobalHeap->Alloc(sz, 0); }
    void operator delete(void* p) { }
};

// src: Kernel/SF_RefCount.h:241
template<class C, int Stat>
class RefCountBase : public RefCountBaseStatImpl<RefCountImpl, Stat>
{
public:
    RefCountBase() : RefCountBaseStatImpl<RefCountImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:272
template<class C, int Stat>
class RefCountBaseNTS : public RefCountBaseStatImpl<RefCountNTSImpl, Stat>
{
public:
    RefCountBaseNTS() : RefCountBaseStatImpl<RefCountNTSImpl, Stat>() { }
};

// src: Kernel/SF_RefCount.h:364 (Ptr)
template<class C>
class Ptr
{
protected:
    C* pObject;
public:
    Ptr() : pObject(0) { }
    Ptr(C& robj) : pObject(&robj) { }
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
    ~Ptr()
    {
        if (pObject) pObject->Release();
    }
    const Ptr<C>& operator = (const Ptr<C>& src)
    {
        if (src.pObject) src.pObject->AddRef();
        if (pObject) pObject->Release();
        pObject = src.pObject;
        return *this;
    }
    const Ptr<C>& operator = (C* psrc)
    {
        if (psrc) psrc->AddRef();
        if (pObject) pObject->Release();
        pObject = psrc;
        return *this;
    }
    const Ptr<C>& operator = (C& src)
    {
        if (pObject) pObject->Release();
        pObject = &src;
        return *this;
    }
    C* GetPtr() const { return pObject; }
    C& operator * () const { return *pObject; }
    C* operator -> () const { return pObject; }
    operator C* () const { return pObject; }
};

// src: Kernel/SF_String.h:60
class String
{
    friend class StringLH;
    friend class StringDH;
protected:
    enum FlagConstants
    {
        Flag_LengthIsSizeShift = (sizeof(UPInt) * 8 - 1)
    };
    struct DataDesc
    {
        UPInt         Size;
        volatile int  RefCount;
        char          Data[1];
        static UPInt GetLengthFlagBit() { return UPInt(1) << Flag_LengthIsSizeShift; }
        UPInt GetSize() const { return Size & ~GetLengthFlagBit(); }
    };
    enum HeapType
    {
        HT_Global  = 0,
        HT_Local   = 1,
        HT_Dynamic = 2,
        HT_Mask    = 3
    };
    union
    {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    };
    typedef union
    {
        DataDesc* pData;
        UPInt     HeapTypeBits;
    } DataDescUnion;
    inline DataDesc* GetData() const
    {
        DataDescUnion u;
        u.pData    = pData;
        u.HeapTypeBits = (u.HeapTypeBits & ~(UPInt)HT_Mask);
        return u.pData;
    }
public:
    static int CompareNoCase(const char* a, const char* b); // src: Kernel/SF_String.h:256
    const char* ToCStr() const          { return GetData()->Data; } // src: Kernel/SF_String.h:199
    UPInt       GetSize() const         { return GetData()->GetSize(); } // src: Kernel/SF_String.h:202
};

// src: Kernel/SF_String.h:426
class StringLH : public String
{
public:
    StringLH(); // src: Kernel/SF_String.h:440
    void operator = (const char* str);
};

// src: Kernel/SF_String.h:462
class StringDH : public String
{
    MemoryHeap* pHeap;
public:
    StringDH(MemoryHeap* pheap = 0);
};

// src: Kernel/SF_Log.h:153
class Log : public RefCountBase<Log, Stat_Default_Mem>
{
public:
    Log() { }
    virtual ~Log();
    void LogError(const char* fmt, ...); // src: Kernel/SF_Log.h:189
};

// src: Kernel/SF_Atomic.h:927 (Lock holds a CRITICAL_SECTION on Windows, 0x28 bytes)
class Lock
{
    char cs[0x28];
public:
    Lock() { }
    ~Lock() { }
};

} // Scaleform

namespace Scaleform { namespace Render {

// src: Render/Render_Color.h:70
class Color
{
public:
    struct Rgb32
    {
        UInt8 Blue;
        UInt8 Green;
        UInt8 Red;
        UInt8 Alpha;
    };
    union
    {
        Rgb32  Channels;
        UInt32 Raw;
    };
    Color() { }
    Color(UInt32 raw32) { SetColor(raw32); }
    const Color& operator = (const Color& c) { Raw = c.Raw; return *this; }
    void SetColor(UInt32 raw) { Raw = raw; }
    void SetRGBA(UInt8 r, UInt8 g, UInt8 b, UInt8 a)
    {
        Channels.Red   = r;
        Channels.Green = g;
        Channels.Blue  = b;
        Channels.Alpha = a;
    }
    UInt32 ToColor32() const { return Raw; } // src: Render/Render_Color.h:216
};

// src: Render/Render_Twips.h:28
template <typename T> T TwipsToPixels(T x) { return T((x) / T(20.)); }
template <> inline float TwipsToPixels(float x) { return x * 0.05f; }

struct RectF
{
    float x1;
    float y1;
    float x2;
    float y2;
};

// src: Render/Render_Font.h:103
class Font : public RefCountBase<Font, StatRender_Font_Mem>
{
public:
    enum FontFlags
    {
        FF_Italic        = 0x0001,
        FF_Bold          = 0x0002,
        FF_NotResolved   = 0x0040,
    };
    Font(unsigned fontFlags = 0);
    virtual ~Font();
    virtual const char* GetName() const = 0;
    bool IsItalic() const   { return (Flags & FF_Italic) != 0; }
    bool IsBold() const     { return (Flags & FF_Bold) != 0; }
    bool IsResolved() const { return (Flags & FF_NotResolved) == 0; }
protected:
    float    Ascent;
    float    Descent;
    float    Leading;
    unsigned Flags;
};

}} // Scaleform::Render

namespace Scaleform { namespace Render { namespace Text {

class Allocator;
class DocView;
class FontManagerBase;

// src: Render/Text/Text_FontManager.h:29
class FontHandle : public RefCountBase<FontHandle, StatRender_Text_Mem>
{
protected:
    FontManagerBase* pFontManager;
    unsigned         OverridenFontFlags;
    StringLH         FontName;
    float            FontScaleFactor;
    Ptr<Font>        pFont;
public:
    FontHandle(FontManagerBase* pmanager, Font* pfont,
               const char* pfontName = 0, unsigned overridenFontFlags = 0)
        : pFontManager(pmanager), OverridenFontFlags(overridenFontFlags),
          FontScaleFactor(1.0f), pFont(pfont)
    {
        if (pfontName && (String::CompareNoCase(pfont->GetName(), pfontName) != 0))
            FontName = pfontName;
    }
    virtual ~FontHandle();
    Font* GetFont() const { return pFont; }
};

// src: Render/Text/Text_Core.h:85
struct ImageDesc : public RefCountBaseNTS<ImageDesc, StatRender_Text_Mem>
{
};

// src: Render/Text/Text_Core.h:109
struct HTMLImageTagDesc : public ImageDesc
{
};

// src: Render/Text/Text_Core.h:137
class TextFormat
{
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    StringDH                        FontList;
    StringDH                        Url;
    Ptr<HTMLImageTagDesc>           pImageDesc;
    Ptr<FontHandle>                 pFontHandle;
    UInt32                          ColorV;
    SInt16                          LetterSpacing;
    UInt16                          FontSize;
    UInt8                           FormatFlags;
    enum
    {
        PresentMask_Color         = 1,
        PresentMask_LetterSpacing = 2,
        PresentMask_FontList      = 4,
        PresentMask_FontSize      = 8,
        PresentMask_Bold          = 0x10,
        PresentMask_Italic        = 0x20,
        PresentMask_Underline     = 0x40,
        PresentMask_Kerning       = 0x80,
        PresentMask_Url           = 0x100,
        PresentMask_ImageDesc     = 0x200,
        PresentMask_Alpha         = 0x400,
        PresentMask_FontHandle    = 0x800,
        PresentMask_SingleFontName = 0x1000
    };
    UInt16                          PresentMask;
public:
    void InitByDefaultValues();
    void SetBold(bool bold = true);
    void SetItalic(bool italic = true);
    void SetColor(const Color& color) { ColorV = color.ToColor32(); PresentMask |= PresentMask_Color; }
    void SetFontSizeInFixp(unsigned fontSize)
    {
        FontSize = (fontSize <= 65536) ? (UInt16)fontSize : (UInt16)65535u;
        PresentMask |= PresentMask_FontSize;
    }
    void SetFontName(const String& fontName);
    void SetFontName(const char* pfontName, UPInt fontNameSz = (UPInt)-1);
    void SetFontHandle(FontHandle* pfontHandle);
};

// src: Render/Text/Text_Core.h:324
class ParagraphFormat
{
public:
    enum AlignType
    {
        Align_Left    = 0,
        Align_Right   = 1,
        Align_Justify = 2,
        Align_Center  = 3
    };
private:
    class Allocator* pAllocator;
    mutable unsigned RefCount;
protected:
    unsigned*  pTabStops;
    UInt16     BlockIndent;
    SInt16     Indent;
    SInt16     Leading;
    UInt16     LeftMargin;
    UInt16     RightMargin;
    enum
    {
        PresentMask_Alignment     = 0x01,
        PresentMask_BlockIndent   = 0x02,
        PresentMask_Indent        = 0x04,
        PresentMask_Leading       = 0x08,
        PresentMask_LeftMargin    = 0x10,
        PresentMask_RightMargin   = 0x20,
        PresentMask_TabStops      = 0x40,
        PresentMask_Bullet        = 0x80,
        PresentMask_Display       = 0x100,
        Mask_Align      = 0x600,
        Shift_Align     = 9,
        Mask_Display    = 0x1800,
        Shift_Display   = 11,
        Mask_Bullet     = 0x8000
    };
    UInt16     PresentMask;
public:
    ParagraphFormat() :
        pAllocator(NULL),
        RefCount(1), pTabStops(NULL), BlockIndent(0), Indent(0), Leading(0),
        LeftMargin(0), RightMargin(0), PresentMask(0)
    {}
    ~ParagraphFormat();
    void InitByDefaultValues();
    void SetAlignment(AlignType align)
    {
        PresentMask = (UInt16)((PresentMask & (~Mask_Align)) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }
    void SetIndent(int value)       { Indent = (SInt16)value; PresentMask |= PresentMask_Indent; }
    void SetLeading(int value)      { Leading = (SInt16)value; PresentMask |= PresentMask_Leading; }
    void SetLeftMargin(unsigned value)  { LeftMargin = (UInt16)value; PresentMask |= PresentMask_LeftMargin; }
    void SetRightMargin(unsigned value) { RightMargin = (UInt16)value; PresentMask |= PresentMask_RightMargin; }
};

}}} // Scaleform::Render::Text

namespace Scaleform { namespace GFx {

class MovieDefImpl;
class ResourceBinding;
struct ResourceBindData;
class FontResource;

// src: GFx/GFx_Resource.h:62
class ResourceId
{
    UInt32 Id;
public:
    enum IdTypeConstants
    {
        IdType_Bit_IndexMask = 0x0000FFFFu,
        InvalidId            = (1 << 18)
    };
    explicit ResourceId() { Id = InvalidId; }
    explicit ResourceId(UInt32 resId) { Id = resId; }
    unsigned GetIdIndex() const { return Id & IdType_Bit_IndexMask; }
};

class ResourceLibBase;
class ResourceReport;
struct ResourceKey
{
};

// src: GFx/GFx_Resource.h:357
class Resource
{
    int              RefCount;
    ResourceLibBase* pLib;
public:
    Resource() : RefCount(1), pLib(0) { }
    virtual ~Resource();
    virtual ResourceKey GetKey();
    virtual unsigned    GetResourceTypeCode() const;
    virtual ResourceReport* GetResourceReport();
    void AddRef();
    void Release();
    enum ResourceType
    {
        RT_None = 0,
        RT_Image,
        RT_Font,
        RT_TypeCode_Mask  = 0xFF00,
        RT_TypeCode_Shift = 8
    };
    ResourceType GetResourceType() const
    {
        return (ResourceType)((GetResourceTypeCode() & RT_TypeCode_Mask) >> RT_TypeCode_Shift);
    }
};

// src: GFx/GFx_Player.h:177
class MovieDef : public Resource
{
};

// src: GFx/GFx_MovieDef.h:1159
class MovieDefImpl : public MovieDef
{
};

class MovieImpl
{
public:
    bool FindExportedResource(MovieDefImpl* localDef, ResourceBindData* pdata, const String& symbol);
};

// src: GFx/GFx_ResourceHandle.h:49
class ResourceHandle
{
protected:
    enum HandleType
    {
        RH_Pointer,
        RH_Index
    };
    HandleType HType;
    union
    {
        unsigned BindIndex;
        Resource* pResource;
    };
public:
    ResourceHandle()
    {
        HType     = RH_Pointer;
        pResource = 0;
    }
    explicit ResourceHandle(Resource* presource)
    {
        HType     = RH_Pointer;
        pResource = presource;
        if (presource)
            presource->AddRef();
    }
    ResourceHandle(const ResourceHandle& src)
    {
        HType     = src.HType;
        pResource = src.pResource;
        if ((HType == RH_Pointer) && pResource)
            pResource->AddRef();
    }
    ~ResourceHandle()
    {
        if ((HType == RH_Pointer) && pResource)
            pResource->Release();
    }
    bool         IsIndex() const { return (HType == RH_Index); }
    unsigned     GetBindIndex() const { return BindIndex; }
    Resource*    GetResourcePtr() const { return (HType == RH_Pointer) ? pResource : 0; }
};

// src: GFx/GFx_ResourceHandle.h:138
template<class C>
class ResourcePtr : public ResourceHandle
{
public:
    ResourcePtr() : ResourceHandle() { }
    ResourcePtr(C* pres) : ResourceHandle(pres) { }
    ResourcePtr(const ResourcePtr& src) : ResourceHandle(src) { }
};

// src: GFx/GFx_ResourceHandle.h:186
struct ResourceBindData
{
    Ptr<Resource>    pResource;
    ResourceBinding* pBinding;
    ResourceBindData()
    {
        pBinding = 0;
    }
    ResourceBindData(const ResourceBindData& src)
    {
        pResource = src.pResource;
        pBinding  = src.pBinding;
    }
    ResourceBindData& operator = (const ResourceBindData& src)
    {
        pResource = src.pResource;
        pBinding  = src.pBinding;
        return *this;
    }
};

// src: GFx/GFx_ResourceHandle.h:214
class ResourceBinding
{
    MemoryHeap*                     pHeap;
    volatile unsigned               ResourceCount;
    ResourceBindData* volatile      pResources;
    mutable Lock                    ResourceLock;
    volatile bool                   Frozen;
    union
    {
        Resource*        pOwnerDefRes;
        MovieDefImpl*    pOwnerDefImpl;
    };
public:
    MovieDefImpl* GetOwnerDefImpl() const { return pOwnerDefImpl; }
    void GetResourceData_Locked(ResourceBindData* pdata, unsigned index) const;
    void GetResourceData(ResourceBindData* pdata, unsigned index) const
    {
        if (Frozen && (index < ResourceCount))
            *pdata = pResources[index];
        else
            GetResourceData_Locked(pdata, index);
    }
    ResourceBindData GetResourceData(const ResourceHandle& h)
    {
        ResourceBindData bd;
        if (h.IsIndex())
            GetResourceData(&bd, h.GetBindIndex());
        else
        {
            bd.pBinding  = this;
            bd.pResource = h.GetResourcePtr();
        }
        return bd;
    }
};

// src: GFx/GFx_FontResource.h:544
class FontResource : public Resource
{
    Ptr<Render::Font> pFont;
public:
    Render::Font* GetFont() const { return pFont; }
};

// src: GFx/GFx_CharacterDef.h:70
class CharacterDef : public Resource
{
    ResourceId Id;
};

// src: GFx/GFx_TextFieldDef.h:31
struct TextFieldDef : public CharacterDef
{
    ResourcePtr<FontResource> pFont;
    ResourceId              FontId;
    StringLH                FontClass;
    Render::RectF           TextRect;
    float                   TextHeight;
    Render::Color           ColorV;
    int                     MaxLength;
    float                   LeftMargin;
    float                   RightMargin;
    float                   Indent;
    float                   Leading;
    StringLH                DefaultText;
    StringLH                VariableName;
    enum
    {
        Flags_WordWrap      = 0x1,
        Flags_Multiline     = 0x2,
        Flags_Password      = 0x4,
        Flags_ReadOnly      = 0x8,
        Flags_AutoSize      = 0x10,
        Flags_Selectable    = 0x20,
        Flags_Border        = 0x40,
        Flags_Html          = 0x80,
        Flags_UseDeviceFont = 0x100,
        Flags_HasLayout     = 0x200
    };
    UInt16                  Flags;
    enum alignment
    {
        ALIGN_LEFT = 0,
        ALIGN_RIGHT,
        ALIGN_CENTER,
        ALIGN_JUSTIFY
    };
    alignment Alignment;

    bool IsHtml() const            { return (Flags & Flags_Html) != 0; }
    bool DoesUseDeviceFont() const { return (Flags & Flags_UseDeviceFont) != 0; }
    bool HasLayout() const         { return (Flags & Flags_HasLayout) != 0; }
};

class ASMovieRootBase
{
    char pad[0x10];
public:
    MovieImpl* pMovieImpl;
    MovieImpl* GetMovieImpl() const { return pMovieImpl; }
};

// src: GFx/GFx_DisplayObject.h:118
class DisplayObjectBase
{
public:
    virtual void* v00();
    virtual void* v01();
    virtual void* v02();
    virtual void* v03();
    virtual void* v04();
    virtual void* v05();
    virtual void* v06();
    virtual void* v07();
    virtual void* v08();
    virtual void* v09();
    virtual void* v10();
    virtual void* v11();
    virtual void* v12();
    virtual void* v13();
    virtual void* v14();
    virtual void* v15();
    virtual void* v16();
    virtual void* v17();
    virtual void* v18();
    virtual void* v19();
    virtual void* v20();
    virtual void* v21();
    virtual void* v22();
    virtual void* v23();
    virtual void* v24();
    virtual void* v25();
    virtual void* v26();
    virtual void* v27();
    virtual void* v28();
    virtual void* v29();
    virtual void* v30();
    virtual void* v31();
    virtual void* v32();
    virtual void* v33();
    virtual void* v34();
    virtual void* v35();
    virtual void* v36();
    virtual void* v37();
    virtual void* v38();
    virtual void* v39();
    virtual void* v40();
    virtual void* v41();
    virtual void* v42();
    virtual void* v43();
    virtual void* v44();
    virtual void* v45();
    virtual void* v46();
    virtual void* v47();
    virtual void* v48();
    virtual void* v49();
    virtual void* v50();
    virtual void* v51();
    virtual void* v52();
    virtual void* v53();
    virtual void* v54();
    virtual void* v55();
    virtual void* v56();
    virtual void* v57();
    virtual void* v58();
    virtual void* v59();
    virtual void* v60();
    virtual void* v61();
    virtual void* v62();
    virtual void* v63();
    virtual void* v64();
    virtual void* v65();
    virtual MovieDefImpl* GetResourceMovieDef() const;
    virtual void* v67();
    virtual void* v68();
    virtual void* v69();
    virtual void* v70();
    virtual void* v71();
    virtual void* v72();
    virtual void* v73();
    virtual void* v74();
    virtual void* v75();
    virtual Log* GetLog() const;
    char             pad[0x20 - 8];
    ASMovieRootBase* pASRoot;
    ResourceId       Id;
    char             padToDef[0xd8 - 0x2c];
    MovieImpl* GetMovieImpl() const { return pASRoot->GetMovieImpl(); }
    ResourceId GetId() const { return Id; }
};

// src: GFx/GFx_FontManager.h:33
class FontHandle : public Render::Text::FontHandle
{
public:
    Ptr<MovieDef> pSourceMovieDef;
    FontHandle(Render::Text::FontManagerBase* pmanager, Render::Font* pfont,
               const char* pfontName = 0, unsigned overridenFontFlags = 0,
               MovieDef* pdefImpl = 0)
        : Render::Text::FontHandle(pmanager, pfont, pfontName, overridenFontFlags),
          pSourceMovieDef(pdefImpl)
    {
    }
    virtual ~FontHandle();
};

// src: GFx/GFx_TextField.h:39
class TextField : public DisplayObjectBase
{
public:
    Ptr<TextFieldDef>             pDef;
    Ptr<Render::Text::DocView>    pDocument;
    ResourceBinding*              pBinding;
    TextFieldDef* GetTextFieldDef() const { return pDef; }
    void GetInitialFormats(Render::Text::TextFormat* ptextFmt, Render::Text::ParagraphFormat* pparaFmt);
};

}} // Scaleform::GFx

namespace Scaleform { namespace GFx {

// src: GFx/GFx_TextField.cpp:263
void TextField::GetInitialFormats(Render::Text::TextFormat* ptextFmt, Render::Text::ParagraphFormat* pparaFmt)
{
    ptextFmt->InitByDefaultValues();
    pparaFmt->InitByDefaultValues();

    ResourceBindData fontData;
    bool lookForResource = true;

    // get font params and use them as initial text format params.
    if (GetTextFieldDef()->FontId.GetIdIndex())
    {
        // resolve font name, if possible
        fontData = pBinding->GetResourceData(GetTextFieldDef()->pFont);
    }
    else if (GetTextFieldDef()->FontClass.GetSize() > 0)
    {
        // If font class is used when we need to look through exports and imports
        // to resolve font name.
        Ptr<MovieDefImpl> md = GetResourceMovieDef();
        if (!GetMovieImpl()->FindExportedResource(md, &fontData, GetTextFieldDef()->FontClass))
        {
            // if font class not found as exported resource, try to use it as a font name;
            // this may happen when fontlib is in use.
            ptextFmt->SetFontName(GetTextFieldDef()->FontClass);
            lookForResource = false;
        }
    }
    if (lookForResource && (GetTextFieldDef()->FontId.GetIdIndex() || GetTextFieldDef()->FontClass.GetSize() > 0))
    {
        if (!fontData.pResource)
        {
            Ptr<Log> plog = GetLog();
            if (plog)
            {
                if (GetTextFieldDef()->FontId.GetIdIndex())
                    plog->LogError("Resource for font id = %d is not found in text field id = %d, def text = '%s'",
                        GetTextFieldDef()->FontId.GetIdIndex(), GetId().GetIdIndex(), GetTextFieldDef()->DefaultText.ToCStr());
                else
                    plog->LogError("Resource for font class = '%s' is not found in text field id = %d, def text = '%s'",
                        GetTextFieldDef()->FontClass.ToCStr(), GetId().GetIdIndex(), GetTextFieldDef()->DefaultText.ToCStr());
            }
        }
        else if (fontData.pResource->GetResourceType() != Resource::RT_Font)
        {
            Ptr<Log> plog = GetLog();
            if (plog)
            {
                plog->LogError("Font id = %d is referring to non-font resource in text field id = %d, def text = '%s'",
                    GetTextFieldDef()->FontId.GetIdIndex(), GetId().GetIdIndex(), GetTextFieldDef()->DefaultText.ToCStr());
            }
        }
        else
        {
            FontResource* pfontRes = (FontResource*)fontData.pResource.GetPtr();
            if (pfontRes)
            {
                Render::Font* pfont = pfontRes->GetFont();
                ptextFmt->SetFontName(pfont->GetName());

                // Don't set bold and italic as part of initial format, if HTML is used.
                // Also, don't use font handle, since HTML should to set its own font by name.
                if (!GetTextFieldDef()->IsHtml() ||
                    GetTextFieldDef()->FontClass.GetSize() > 0)
                {
                    ptextFmt->SetBold(pfont->IsBold());
                    ptextFmt->SetItalic(pfont->IsItalic());
                    if (!GetTextFieldDef()->DoesUseDeviceFont() && pfont->IsResolved() )
                    {
                        Ptr<FontHandle> pfontHandle =
                            *new FontHandle(NULL, pfont, 0, 0, fontData.pBinding->GetOwnerDefImpl());
                        ptextFmt->SetFontHandle(pfontHandle);
                    }
                }
            }
        }
    }
    ptextFmt->SetFontSizeInFixp(unsigned(GetTextFieldDef()->TextHeight));
    ptextFmt->SetColor(GetTextFieldDef()->ColorV);

    Render::Text::ParagraphFormat defaultParagraphFmt;
    switch (GetTextFieldDef()->Alignment)
    {
    case TextFieldDef::ALIGN_LEFT:
        pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Left);
        break;
    case TextFieldDef::ALIGN_RIGHT:
        pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Right);
        break;
    case TextFieldDef::ALIGN_CENTER:
        pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Center);
        break;
    case TextFieldDef::ALIGN_JUSTIFY:
        pparaFmt->SetAlignment(Render::Text::ParagraphFormat::Align_Justify);
        break;
    }
    if (GetTextFieldDef()->HasLayout())
    {
        pparaFmt->SetLeftMargin((unsigned)Render::TwipsToPixels(GetTextFieldDef()->LeftMargin));
        pparaFmt->SetRightMargin((unsigned)Render::TwipsToPixels(GetTextFieldDef()->RightMargin));
        pparaFmt->SetIndent((int)Render::TwipsToPixels(GetTextFieldDef()->Indent));
        pparaFmt->SetLeading((int)Render::TwipsToPixels(GetTextFieldDef()->Leading));
    }
}

}} // namespace Scaleform::GFx
}   // namespace f4m_142293d60

// @f4 0x142294650
// Scaleform::GFx::TextField::GetShadowStyle   gfx_textfield.cpp:2577
namespace f4m_142294660 {
namespace Scaleform
{
	namespace GFx
	{
		struct ASStringNode
		{
			void ReleaseNode();
			void AddRef() { ++RefCount; }
			void Release()
			{
				if (--RefCount == 0)
					ReleaseNode();
			}
			uint8_t unk00[0x18];
			int RefCount;  // 18
		};

		class ASString
		{
		public:
			explicit ASString(ASStringNode* node) : pNode(node) { pNode->AddRef(); }
			ASString(const ASString& src) : pNode(src.pNode) { pNode->AddRef(); }
			~ASString() { pNode->Release(); }
			ASStringNode* pNode;
		};

		class ASStringManager
		{
		public:
			ASString CreateEmptyString() { return ASString(&EmptyStringNode); }
			uint8_t unk00[0x40];
			ASStringNode EmptyStringNode;  // 40
		};

		class InteractiveObject
		{
		public:
			ASStringManager* GetStringManager() const;
		};

		class TextField : public InteractiveObject
		{
		public:
			struct ShadowParams
			{
				uint64_t unk00;
				ASString ShadowStyleStr;  // 08
			};
			ASString GetShadowStyle() const;
			uint8_t unk00[0x118];
			ShadowParams* pShadow;  // 118
		};

		// src: PC_PDB_2019 0x142294660
		ASString TextField::GetShadowStyle() const
		{
			return pShadow ? pShadow->ShadowStyleStr : GetStringManager()->CreateEmptyString();
		}
	}
}
}   // namespace f4m_142294660

// @f4 0x142299080
// Scaleform::GFx::TextField::SetRestrict   gfx_textfield.cpp:2588
namespace f4m_142299090 {
class Allocator_142299090
{
public:
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v0a();
    virtual void v0b();
    virtual void Free(void* block);     // 0x60
};

extern Allocator_142299090* Scaleform_Memory_pGlobalHeap;
inline Allocator_142299090& GetAllocator_142299090() { return *Scaleform_Memory_pGlobalHeap; }

inline long AtomicDecrement(volatile long* v)
{
    long count = _InterlockedDecrement(v);
    return count;
}

namespace Scaleform {

class String
{
public:
    struct DataDesc
    {
        volatile long RefCount;         // hidden above
    };
    struct Data
    {
        char pad[8];
        volatile long RefCount;         // 0x08
    };

    String(const char* s);
    ~String() throw()
    {
        Data* d = (Data*)(HeapTypeBits & ~(size_t)3);
        if (AtomicDecrement(&d->RefCount) == 0)
            GetAllocator_142299090().Free(d);
    }

    size_t HeapTypeBits;
};

namespace GFx { namespace Text { class EditorKit; } }

template <class T>
class Ptr
{
public:
    Ptr() throw() : pObject(0) {}
    ~Ptr() throw()
    {
        if (pObject)
            Scaleform_RefCountImpl_Release(pObject);
    }
    T* pObject;
    static void Scaleform_RefCountImpl_Release(T* p) throw();
};

namespace GFx {

class ASStringNode
{
public:
    const char* pData;
};

class ASString
{
public:
    const char* ToCStr() const { return pNode->pData; }
    ASStringNode* pNode;
};

namespace Text {
class EditorKit
{
public:
    bool SetRestrict(const String& restrStr);
};
}

struct DocView
{
    char pad[0xd8];
    Text::EditorKit* pEditorKit;        // 0xd8
};

class TextField
{
public:
    Ptr<Text::EditorKit> CreateEditorKit();
    bool SetRestrict(const ASString& restrStr);

    char pad00[0xe0];
    DocView* pDocument;                 // 0xe0
};

// src: PC_PDB_2019 0x142299090
bool TextField::SetRestrict(const ASString& restrStr)
{
    if (!pDocument->pEditorKit)
        CreateEditorKit();
    const char* text = restrStr.ToCStr();
    Text::EditorKit* kit = pDocument->pEditorKit;
    return kit->SetRestrict(String(text));
}

}
}
}   // namespace f4m_142299090

// @f4 0x142299920
// Scaleform::GFx::TextField::SetTextColor   gfx_textfield.cpp:2465
namespace f4m_142299930 {
struct Manager_142290290;
struct Outer_142297c60;

struct SubComponent_142299930 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    void* data;      
};

struct Component_142299930 {
    uint64_t unk00;               
    uint64_t unk08;               
    SubComponent_142299930* sub;  
};

struct MainObject_142299930 {
    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint64_t unk40;  
    uint64_t unk48;  
    uint64_t unk50;  
    uint64_t unk58;  
    uint64_t unk60;  
    uint64_t unk68;  
    uint64_t unk70;  
    uint64_t unk78;  
    uint64_t unk80;  
    uint64_t unk88;  
    uint64_t unk90;  
    uint64_t unk98;  
    uint64_t unka0;  
    uint64_t unka8;  
    uint64_t unkb0;  
    uint64_t unkb8;  
    uint64_t unkc0;  
    uint64_t unkc8;  
    uint64_t unkd0;  
    uint64_t unkd8;  
    Component_142299930* component;  
    uint64_t unke8;  
    uint64_t unkf0;  
    uint32_t unkf8;  
    uint32_t flags;  
};

struct Provider_142299930 {
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void unk05();
    virtual void unk06();
    virtual void unk07();
    virtual void unk08();
    virtual void unk09();
    virtual void unk0a();
    virtual void unk0b();
    virtual void unk0c();
    virtual void unk0d();
    virtual void unk0e();
    virtual void* unk78(MainObject_142299930* object);
};

extern Manager_142290290* Scaleform_Memory_pGlobalHeap;

void Text_TextFormat_ctor(void* state, void* source);
void Text_TextFormat_dtor(void* state);
void Text_DocView_SetTextFormat(Component_142299930* component, void* state, uint32_t arg3, int64_t arg4);
void Text_TextFormat_op_assign(void* state, void* data);
void Text_StyledText_SetDefaultTextFormat(SubComponent_142299930* sub, void* state);
void* GFx_DisplayObjectBase_GetRenderNode(Outer_142297c60*);
void* Render_TreeText_NotifyLayoutChanged(void*);

struct ColorState_142299930 {
    ColorState_142299930(void* source) { Text_TextFormat_ctor(this, source); }
    ~ColorState_142299930() { Text_TextFormat_dtor(this); }

    uint64_t unk00;  
    uint64_t unk08;  
    uint64_t unk10;  
    uint64_t unk18;  
    uint64_t unk20;  
    uint64_t unk28;  
    uint64_t unk30;  
    uint64_t unk38;  
    uint32_t color;  
    uint32_t unk44;  
    uint16_t unk48;  
    uint16_t flags;  
};

static inline void UpdateColor_142299930(ColorState_142299930* state, uint32_t rgb)
{
    uint32_t color = state->color;
    state->flags |= 1;
    state->color = (color & 0xff000000) | (rgb & 0xffffff);
}

void GFx_TextField_SetTextColor(MainObject_142299930* object, uint32_t rgb)
{
    ColorState_142299930 state((*reinterpret_cast<Provider_142299930**>(&Scaleform_Memory_pGlobalHeap))->unk78(object));

    UpdateColor_142299930(&state, rgb);
    Text_DocView_SetTextFormat(object->component, &state, 0, -1);

    Text_TextFormat_op_assign(&state, object->component->sub->data);

    UpdateColor_142299930(&state, rgb);
    Text_StyledText_SetDefaultTextFormat(object->component->sub, &state);

    object->flags |= 0x10000;
    Render_TreeText_NotifyLayoutChanged(GFx_DisplayObjectBase_GetRenderNode(reinterpret_cast<Outer_142297c60*>(object)));
}
}   // namespace f4m_142299930

// @f4 0x14229aab0
// Scaleform::GFx::TextField::TextDocumentListener::TranslatorChanged   gfx_textfield.cpp:2655
namespace f4m_14229aac0 {
namespace Scaleform { namespace GFx {

class Translator
{
public:
    virtual void v0();
    virtual unsigned int GetCaps();
    char pad08[0x18 - 0x08];
    int WordWrapping;           // 0x18
};

void Scaleform_RefCountImpl_Release(Translator* t);      // Release

class TranslatorSource
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual Translator* GetTranslator(int flag);
};

struct MovieHolder
{
    char pad00[0x10];
    TranslatorSource source;            // 0x10
};

struct MovieRoot
{
    char pad00[0x10];
    MovieHolder* pMovie;                // 0x10
};

class TextField
{
public:
    char pad00[0x20];
    MovieRoot* pRoot;                   // 0x20
    char pad28[0x130 - 0x28];

    class TextDocumentListener
    {
    public:
        void TranslatorChanged();

        void* vptr;
        char pad08[0x10 - 0x08];
        unsigned char Flags;            // 0x10
    };
    TextDocumentListener TextDocListener;   // 0x130
};

struct TranslatorPtr
{
    Translator* p;
    TranslatorPtr(Translator* t) throw() : p(t) {}
    ~TranslatorPtr() throw()
    {
        if (p)
            Scaleform_RefCountImpl_Release(p);
    }
};

// src: PC_PDB_2019 0x14229aac0
void TextField::TextDocumentListener::TranslatorChanged()
{
    TextField* field = (TextField*)((char*)this - 0x130);
    TranslatorPtr ptr(field->pRoot->pMovie->source.GetTranslator(1));
    Translator* trans = ptr.p;
    if (trans && trans->WordWrapping)
        Flags |= 1;
    else
        Flags &= 0xfe;
    if (trans && (bool)((trans->GetCaps() >> 2) & 1))
        Flags |= 0x10;
    else
        Flags &= 0xef;
}

} }
}   // namespace f4m_14229aac0

// @f4 0x14229b2c0
// Scaleform::GFx::TextField::UpdateUrlStyles   gfx_textfield.cpp:2077
namespace f4m_14229b2d0 {
// src: PC_PDB_2019 0x14229b2d0 (function name, class names)
// src: PDB 1.10.155 (members, parameter and local names, layouts, base classes, virtual slots, enum values, helpers)
namespace Scaleform
{
    // src: PDB 1.10.155 (slot 15)
    class MemoryHeap
    {
    public:
        virtual ~MemoryHeap();
        virtual void unknown008();
        virtual void unknown010();
        virtual void unknown018();
        virtual void unknown020();
        virtual void unknown028();
        virtual void unknown030();
        virtual void unknown038();
        virtual void unknown040();
        virtual void unknown048();
        virtual void unknown050();
        virtual void unknown058();
        virtual void unknown060();
        virtual void unknown068();
        virtual void unknown070();
        virtual MemoryHeap* GetAllocHeap(const void* p) = 0;
    };

    extern MemoryHeap* Scaleform_Memory_pGlobalHeap;   // Memory::pGlobalHeap (src: PDB 1.10.155)

    // src: PDB 1.10.155 (GetHeapByAddress)
    class Memory
    {
    public:
        static MemoryHeap* GetHeapByAddress(const void* p) { return Scaleform_Memory_pGlobalHeap->GetAllocHeap(p); }
    };

    // src: PDB 1.10.155 (Release)
    class RefCountNTSImpl
    {
    public:
        void Release() const;

        uint8_t unknown000[0x8];
    };

    // src: PDB 1.10.155 (member, assignment that takes over the object, Release)
    template <class T>
    class Ptr
    {
    public:
        T* operator->() const { return pObject; }

        // the new object's reference passes to this pointer; the old one is released
        Ptr& operator=(T& obj)
        {
            if (pObject)
            {
                pObject->Release();
            }
            pObject = &obj;
            return *this;
        }

        T* pObject;
    };

    // src: PDB 1.10.155 (members, operator->, conversion)
    template <class T>
    class AutoPtr
    {
    public:
        T* operator->() const { return pObject; }
        operator T*() const { return pObject; }

        T* pObject;
        bool Owner;
    };

    // src: PDB 1.10.155 (member)
    struct ArrayDefaultPolicy
    {
        unsigned __int64 Capacity;
    };

    template <class T, int Id>
    struct AllocatorGH
    {
    };

    // src: PDB 1.10.155 (members)
    template <class T, class Allocation, class Sizing>
    struct ArrayDataBase
    {
        T* Data;
        unsigned __int64 Size;
        Sizing Policy;
    };

    template <class T, class Allocation, class Sizing>
    struct ArrayData : public ArrayDataBase<T, Allocation, Sizing>
    {
    };

    template <class Storage> class ArrayBase;

    // src: PDB 1.10.155 (member, GetSize, operator[])
    template <class T, class Allocation, class Sizing>
    class ArrayBase<ArrayData<T, Allocation, Sizing> >
    {
    public:
        unsigned __int64 GetSize() const { return Data.Size; }
        T& operator[](unsigned __int64 index) { return Data.Data[index]; }

        ArrayData<T, Allocation, Sizing> Data;
    };

    template <class T, int Id = 2, class Sizing = ArrayDefaultPolicy>
    class Array : public ArrayBase<ArrayData<T, AllocatorGH<T, Id>, Sizing> >
    {
    };

    // src: PDB 1.10.155 (members, FirstIndex, NextIndex)
    struct Range
    {
        __int64 FirstIndex() const { return Index; }
        __int64 NextIndex() const { return Index + Length; }

        __int64 Index;
        unsigned __int64 Length;
    };

    // src: PDB 1.10.155 (base, member, GetData)
    template <class T>
    struct RangeData : public Range
    {
        T& GetData() { return Data; }

        T Data;
    };

    // src: PDB 1.10.155 (member, Count, operator[])
    template <class T, class ArrayType>
    class RangeDataArray
    {
    public:
        unsigned __int64 Count() const { return Ranges.GetSize(); }
        RangeData<T>& operator[](unsigned __int64 index) { return Ranges[index]; }

        ArrayType Ranges;
    };

    namespace Render
    {
        namespace Text
        {
            // src: PDB 1.10.155 (members, constructor, destructor, assignment, Merge)
            class TextFormat
            {
            public:
                TextFormat(MemoryHeap* heap);
                ~TextFormat();
                TextFormat& operator=(const TextFormat& src);
                TextFormat Merge(const TextFormat& fmt) const;

                void* pAllocator;
                unsigned int RefCount;
                uint8_t unknown010[0x40];
            };

            // src: PDB 1.10.155 (member)
            struct Style
            {
                TextFormat mTextFormat;
            };

            // src: PDB 1.10.155 (KeyType, slot 2)
            class StyleManagerBase
            {
            public:
                enum KeyType
                {
                    CSS_Tag = 0
                };

                virtual ~StyleManagerBase();
                virtual void unknown008();
                virtual const Style* GetStyle(KeyType type, const char* name, unsigned __int64 len = 0xffffffffffffffff) const = 0;
            };

            // src: PDB 1.10.155 (base, CopyStyledText)
            class StyledText : public RefCountNTSImpl
            {
            public:
                StyledText* CopyStyledText(unsigned __int64 startPos, unsigned __int64 endPos) const;
            };

            // src: PDB 1.10.155 (members, SetTextFormat, GetStyledText)
            class DocView
            {
            public:
                class DocumentText : public StyledText
                {
                };

                void SetTextFormat(const TextFormat& fmt, unsigned __int64 startPos, unsigned __int64 endPos);
                StyledText* GetStyledText() const { return pDocument.pObject; }

                uint8_t unknown000[0x10];
                Ptr<DocumentText> pDocument;
            };
        }
    }

    namespace GFx
    {
        // src: PDB 1.10.155 (members, UrlZones, UrlZone, slots 0-2)
        class TextField
        {
        public:
            class CSSHolderBase
            {
            public:
                struct UrlZone
                {
                    Ptr<Render::Text::StyledText> SavedFmt;
                    unsigned int HitCount;
                    unsigned int OverCount;
                };

                virtual ~CSSHolderBase();
                virtual bool HasASStyleSheet() const = 0;
                virtual const Render::Text::StyleManagerBase* GetTextStyleManager() const = 0;

                RangeDataArray<UrlZone, Array<RangeData<UrlZone> > > UrlZones;
                uint8_t unknown020[0x8];
            };

            void UpdateUrlStyles();

            uint8_t unknown000[0xe0];
            Ptr<Render::Text::DocView> pDocument;
            uint8_t unknown0e8[0x20];
            AutoPtr<CSSHolderBase> pCSSData;
        };

        void TextField::UpdateUrlStyles()
        {
            if (pCSSData)
            {
                const unsigned zoneCount = (unsigned)pCSSData->UrlZones.Count();
                for (unsigned i = 0; i < zoneCount; ++i)
                {
                    if (pCSSData->HasASStyleSheet())
                    {
                        // the sheet's plain link style, then its unvisited-link style, over a default format
                        const Render::Text::Style* linkStyle =
                            pCSSData->GetTextStyleManager()->GetStyle(Render::Text::StyleManagerBase::CSS_Tag, "a");
                        const Render::Text::Style* unvisitedStyle =
                            pCSSData->GetTextStyleManager()->GetStyle(Render::Text::StyleManagerBase::CSS_Tag, "a:link");

                        Render::Text::TextFormat fmt(Memory::GetHeapByAddress(this));
                        if (linkStyle)
                        {
                            fmt = fmt.Merge(linkStyle->mTextFormat);
                        }
                        if (unvisitedStyle)
                        {
                            fmt = fmt.Merge(unvisitedStyle->mTextFormat);
                        }

                        // apply it to the link's span, then keep a copy of the span's styled text
                        unsigned __int64 spanStart = (unsigned __int64)pCSSData->UrlZones[i].FirstIndex();
                        unsigned __int64 spanEnd = (unsigned __int64)pCSSData->UrlZones[i].NextIndex();
                        pDocument->SetTextFormat(fmt, spanStart, spanEnd);
                        pCSSData->UrlZones[i].GetData().SavedFmt = *pDocument->GetStyledText()->CopyStyledText(spanStart, spanEnd);
                    }
                }
            }
        }
    }
}
}   // namespace f4m_14229b2d0

// @f4 0x14229b520
// Scaleform::GFx::TextField::TextDocumentListener::View_OnLineFormat   gfx_textfield.cpp:2691
namespace f4m_14229b530 {
namespace Scaleform {
class RefCountVImpl {
    int RefCount;

public:
    virtual ~RefCountVImpl();
    void Release();
};

template <class T> class Ptr {
    T* pObject;

public:
    explicit Ptr(T* acquired) : pObject(acquired) {}
    ~Ptr()
    {
        if (pObject)
            pObject->Release();
    }
    T* GetPtr() const { return pObject; }
    T* operator->() const { return pObject; }
};

namespace Render { namespace Text {
class DocView {
public:
    struct LineFormatDesc {
        const wchar_t* pParaText;
        size_t ParaTextLength;
        float* pWidths;
        size_t LineStart;
        size_t NumCharsInLine;
        float VisibleWidth;
        float LineWidth;
        float LineWidthBeforeWrap;
        float DashWidth;
        bool Hyphenate;
        size_t WrapPoint;
        bool UseDash;
    };

    class DocumentListener : public RefCountVImpl {
    public:
        virtual ~DocumentListener();
        virtual bool View_OnLineFormat(DocView& view, LineFormatDesc& line);
    };
};
}}

namespace GFx {
class State : public RefCountVImpl {
public:
    enum StateType { State_Translator = 1 };
};

class Translator : public State {
public:
    struct LineFormatDesc {
        const wchar_t* pParaText;
        size_t ParaTextLength;
        float* pWidths;
        size_t LineStart;
        size_t NumCharsInLine;
        float VisibleWidth;
        float LineWidth;
        float LineWidthBeforeWrap;
        float DashWidth;
        bool Hyphenate;
        size_t WrapPoint;
        bool UseDash;
    };

    class TranslateInfo;
    virtual unsigned GetCaps() const;
    virtual void Translate(TranslateInfo* info);
    virtual bool OnWordWrapping(LineFormatDesc* line);
};

class StateBag {
public:
    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(State::StateType type, State* state);
    virtual State* GetStateAddRef(State::StateType type) const;
};

class MovieImpl : public RefCountVImpl, public StateBag {};

class ASMovieRootBase {
    unsigned char rootState[0x10];

public:
    MovieImpl* pMovieImpl;
};

class TextField {
    unsigned char displayState[0x20];
    ASMovieRootBase* pASRoot;
    unsigned char textState[0x108];

public:
    class TextDocumentListener : public Render::Text::DocView::DocumentListener {
        TextField* GetTextField() const
        {
            return reinterpret_cast<TextField*>(reinterpret_cast<char*>(const_cast<TextDocumentListener*>(this)) -
                                                offsetof(TextField, Listener));
        }
    public:
        bool View_OnLineFormat(Render::Text::DocView& view, Render::Text::DocView::LineFormatDesc& line) override;
    };

private:
    TextDocumentListener Listener;
};

// src: PC_PDB_2019 0x14229b530
bool TextField::TextDocumentListener::View_OnLineFormat(Render::Text::DocView&, Render::Text::DocView::LineFormatDesc& line)
{
    MovieImpl* movie = GetTextField()->pASRoot->pMovieImpl;
    Ptr<Translator> translator(static_cast<Translator*>(movie->GetStateAddRef(State::State_Translator)));
    if (translator.GetPtr()) {
        const float twipsToPixels = 0.05f;
        Translator::LineFormatDesc pixelLine;
        pixelLine.LineStart = line.LineStart;
        pixelLine.LineWidth = line.LineWidth * twipsToPixels;
        pixelLine.pWidths = line.pWidths;
        pixelLine.DashWidth = line.DashWidth * twipsToPixels;
        pixelLine.pParaText = line.pParaText;
        pixelLine.NumCharsInLine = line.NumCharsInLine;
        pixelLine.LineWidthBeforeWrap = line.LineWidthBeforeWrap * twipsToPixels;
        pixelLine.ParaTextLength = line.ParaTextLength;
        pixelLine.VisibleWidth = line.VisibleWidth * twipsToPixels;
        pixelLine.WrapPoint = line.WrapPoint;
        pixelLine.UseDash = line.UseDash;
        pixelLine.Hyphenate = line.Hyphenate;
        for (size_t i = 0; i < pixelLine.NumCharsInLine; ++i)
            line.pWidths[i] *= twipsToPixels;
        if (translator->OnWordWrapping(&pixelLine)) {
            line.WrapPoint = pixelLine.WrapPoint;
            line.UseDash = pixelLine.UseDash;
            return true;
        }
    }
    return false;
}
}
}
}   // namespace f4m_14229b530

// @f4 0x14229b710
// Scaleform::GFx::TextField::TextDocumentListener::View_PrepareBidiText   gfx_textfield.cpp:2733
namespace f4m_14229b720 {
namespace Scaleform {

class RefCountVImpl {
public:
    virtual void v0();
    virtual unsigned int GetCaps(); // +0x08
    virtual void v2();
    virtual void v3();
    virtual bool Load(void* a1, void* a2, void* a3, void* a4, void* a5); // +0x20

    bool CanLoad() {
        return (GetCaps() & 4) != 0;
    }

    void Release();
};

template <class T>
class Ptr {
public:
    T* pObject;

    Ptr() : pObject(0) {}
    ~Ptr() {
        if (pObject)
            pObject->Release();
    }
};

class StateBag {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual RefCountVImpl* GetStateAddRef(int state) const; // +0x18
};

struct BagHolder {
    char pad00[0x10];
    StateBag Bag;
};

struct Outer {
    char pad00[0x10];
    BagHolder* pHolder;
};

struct Base1 {
    Outer* pOuter;
    char pad08[0x108];
};

struct Derived : public Base1 {
    bool DoLoad(void* unused, void* a3, void* a4, void* a5, void* a6, void* a7);
};

bool Derived::DoLoad(void* unused, void* a3, void* a4, void* a5, void* a6, void* a7) {
    Outer* outer = *reinterpret_cast<Outer**>(reinterpret_cast<char*>(this) - 0x110);
    Ptr<RefCountVImpl> h;
    h.pObject = outer->pHolder->Bag.GetStateAddRef(1);
    if (h.pObject && h.pObject->CanLoad()) {
        return h.pObject->Load(a3, a4, a5, a6, a7);
    }
    return false;
}

}
}   // namespace f4m_14229b720
