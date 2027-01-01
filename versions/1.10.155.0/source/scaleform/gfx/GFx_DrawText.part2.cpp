#include "f4_common.h"
#include <windows.h>
#include <new>

// @f4 0x1422eaed0
// Scaleform::GFx::DrawTextManager::CheckFontStatesChange   gfx_drawtext.cpp:955
namespace f4m_1422eaee0 {
namespace Scaleform {
namespace GFx {
class State {
public:
    void Scaleform_RefCountImpl_Release() const;
};
class Translator : public State {};
class FontLib : public State {};
class FontProvider : public State {};
class FontMap : public State {};

template<class T> class StateRef {
    T* pState;
public:
    explicit StateRef(State* acquired) : pState(static_cast<T*>(acquired)) {}
    ~StateRef()
    {
        if (pState)
            pState->Scaleform_RefCountImpl_Release(); // Release the reference acquired by GetStateAddRef.
    }
    T* GetPtr() const { return pState; }
};

class StateBag {
public:
    enum StateType {
        State_Translator = 1,
        State_FontLib = 0x14,
        State_FontProvider = 0x16,
        State_FontMap = 0x17
    };

    virtual ~StateBag();
    virtual StateBag* GetStateBagImpl() const;
    virtual void SetState(StateType type, State* state);
    virtual State* GetStateAddRef(StateType type) const;
};

class FontManagerStates {
public:
    unsigned char CheckStateChange(FontLib*, FontMap*, FontProvider*, Translator*);
};

struct DrawTextManagerImpl {
    unsigned char managerState[0x28];
    FontManagerStates* pFontManagerStates;
};

class DrawTextManagerRefCount {
    unsigned char referenceState[8];
public:
    virtual ~DrawTextManagerRefCount();
};

class DrawTextManager : public DrawTextManagerRefCount, public StateBag {
    DrawTextManagerImpl* pImpl;

protected:
    void CheckFontStatesChange();
};

// src: PC_PDB_2019 0x1422eaee0
void DrawTextManager::CheckFontStatesChange()
{
    const StateRef<Translator> translator(GetStateAddRef(State_Translator));
    const StateRef<FontProvider> provider(GetStateAddRef(State_FontProvider));
    const StateRef<FontMap> map(GetStateAddRef(State_FontMap));
    const StateRef<FontLib> library(GetStateAddRef(State_FontLib));
    pImpl->pFontManagerStates->CheckStateChange(library.GetPtr(), map.GetPtr(), provider.GetPtr(), translator.GetPtr());
}
}
}
}   // namespace f4m_1422eaee0

// @f4 0x1422eb030
// Scaleform::GFx::DrawTextManager::CreateHtmlText   gfx_drawtext.cpp:787
namespace f4m_1422eb040 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(size_t size, int flags);   // 0x50
};

class String
{
public:
    void* pData;
};

namespace Render {

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

namespace Text {
class DocView;
class TextFormat;
class ParagraphFormat;
}

class TreeNode
{
public:
    void* pad[3];
};

class TreeText : public TreeNode
{
public:
    Text::DocView* GetDocView() const;
};

class TreeContainer
{
public:
    bool Add(TreeNode* node);
    bool Insert(size_t index, TreeNode* node);
};

}

namespace GFx {

class DrawTextManager;

class DrawText
{
public:
    virtual void v0();
    virtual void v1();
    virtual void SetText(const wchar_t* ptext, size_t len);   // 0x10
    virtual void v3();
    virtual void v4();
    virtual void SetHtmlText(const String& str);   // 0x28
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void SetRect(const Render::Rect<float>& viewRect);   // 0x98
    void* pad08;
};

class DrawTextImpl : public DrawText
{
public:
    DrawTextImpl(DrawTextManager* pmgr);

    DrawTextManager* pDrawTextCtxt;    // 0x10
    Render::TreeText* pTextNode;       // 0x18
    void* pHeap;                       // 0x20
};

class DrawTextManagerImpl;

class DrawTextManager
{
public:
    struct TextParams
    {
        uint32_t TextColor;
        int HAlignment;
        int VAlignment;
        int FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

    DrawText* CreateHtmlText(const String& str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, unsigned depth);
protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& params, const Render::Text::TextFormat* ptxtFmt, const Render::Text::ParagraphFormat* pparaFmt);

public:
    void* pad[3];
    DrawTextManagerImpl* pImpl;   // 0x18
    MemoryHeap* pHeap;            // 0x20
};

class DrawTextManagerImpl
{
public:
    Render::TreeContainer* pRoot;
    char pad[0x38 - 8];
    DrawTextManager::TextParams DefaultParams;
};

// src: PC_PDB_2019 0x1422eb040
DrawText* DrawTextManager::CreateHtmlText(const String& str, const Render::Rect<float>& viewRect, const DrawTextManager::TextParams* ptxtParams, unsigned depth)
{
    void* mem = pHeap->Alloc(0x28, 0);
    DrawTextImpl* ptext = mem ? new (mem) DrawTextImpl(this) : 0;
    ptext->SetRect(viewRect);
    if (!ptxtParams)
        ptxtParams = &pImpl->DefaultParams;
    SetTextParams(ptext->pTextNode->GetDocView(), *ptxtParams, 0, 0);
    ptext->SetHtmlText(str);
    if (depth == (unsigned)-1)
        pImpl->pRoot->Add(ptext->pTextNode);
    else
        pImpl->pRoot->Insert(depth, ptext->pTextNode);
    return ptext;
}

}
}
}   // namespace f4m_1422eb040

// @f4 0x1422eb200
// Scaleform::GFx::DrawTextManager::CreateHtmlText   gfx_drawtext.cpp:774
namespace f4m_1422eb210 {
namespace Scaleform {

class MemoryHeap {
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();

public:
    struct AllocInfo;
    virtual void* Alloc(size_t size, const AllocInfo* info);
};

namespace Render {
template <class T> class Rect {
    T x1, y1, x2, y2;
};

namespace Text {
class DocView;
class TextFormat;
class ParagraphFormat;
}

class TreeNode;
class TreeText {
public:
    Text::DocView* GetDocView() const;
};

class TreeContainer {
public:
    bool Add(TreeNode* node);
    bool Insert(size_t index, TreeNode* node);
};
}

namespace GFx {
class DrawTextManager;

class DrawText {
    long RefCount;

public:
    virtual ~DrawText();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void SetHtmlText(const wchar_t* text, size_t length);
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void SetRect(const Render::Rect<float>& rect);
};

class DrawTextImpl : public DrawText {
    DrawTextManager* pManager;

public:
    Render::TreeText* pText;

private:
    MemoryHeap* pHeap;

public:
    explicit DrawTextImpl(DrawTextManager* manager);
};

class DrawTextManagerImpl;

class DrawTextManager {
public:
    struct TextParams;
    DrawText* CreateHtmlText(const wchar_t* text, const Render::Rect<float>& viewRect,
                             const TextParams* params, unsigned int depth);

protected:
    void SetTextParams(Render::Text::DocView* doc, const TextParams& params,
                       const Render::Text::TextFormat* textFormat,
                       const Render::Text::ParagraphFormat* paragraphFormat);

private:
    unsigned char managerBases[0x18];
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
};

class DrawTextManagerImpl {
public:
    Render::TreeContainer* pRoot;
    unsigned char otherState[0x30];
    struct DefaultParamsStorage {
        unsigned __int64 data[5];
    } DefaultParams;
};
}
}

namespace Scaleform {
namespace GFx {

// src: PC_PDB_2019 0x1422eb210
DrawText* DrawTextManager::CreateHtmlText(const wchar_t* text, const Render::Rect<float>& viewRect,
                                         const TextParams* params, unsigned int depth)
{
    DrawTextImpl* drawText = new (pHeap->Alloc(sizeof(DrawTextImpl), nullptr)) DrawTextImpl(this);
    drawText->SetRect(viewRect);
    if (!params)
        params = reinterpret_cast<const TextParams*>(&pImpl->DefaultParams);
    SetTextParams(drawText->pText->GetDocView(), *params, nullptr, nullptr);
    drawText->SetHtmlText(text, size_t(-1));
    if (depth == unsigned(-1))
        pImpl->pRoot->Add(reinterpret_cast<Render::TreeNode*>(drawText->pText));
    else
        pImpl->pRoot->Insert(depth, reinterpret_cast<Render::TreeNode*>(drawText->pText));
    return drawText;
}

}
}
}   // namespace f4m_1422eb210

// @f4 0x1422eb460
// Scaleform::GFx::DrawTextManager::CreateText   gfx_drawtext.cpp:748
namespace f4m_1422eb470 {
namespace Scaleform {

class String;

// src: Scaleform SDK (MemoryHeap::Alloc is virtual slot 10)
class MemoryHeap
{
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void* Alloc(uint64_t size, const void* info);
};

namespace Render {

template <class T> class Rect
{
public:
    T x1, y1, x2, y2;
};

namespace Text { class DocView; class TextFormat; class ParagraphFormat; }

// src: PC_PDB_2019 (Scaleform::Render::TreeNode)
class TreeNode
{
};

// src: PC_PDB_2019 (Scaleform::Render::TreeText)
class TreeText : public TreeNode
{
public:
    Text::DocView* GetDocView() const;
};

// src: PC_PDB_2019 (Scaleform::Render::TreeContainer)
class TreeContainer : public TreeNode
{
public:
    bool Add(TreeNode* node);
    bool Insert(uint64_t index, TreeNode* node);
};

}  // namespace Render

namespace GFx {

class DrawTextManager;

// src: Scaleform SDK (DrawText: SetText(const String&) is slot 1, SetRect slot 19)
class DrawText
{
public:
    virtual ~DrawText();
    virtual void SetText(const String& str);
    virtual void Unk02();
    virtual void Unk03();
    virtual void Unk04();
    virtual void Unk05();
    virtual void Unk06();
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void SetRect(const Render::Rect<float>& viewRect);

    int32_t RefCount;  // 08
};

// src: PC_PDB_2019 (Scaleform::GFx::DrawTextImpl)
class DrawTextImpl : public DrawText
{
public:
    DrawTextImpl(DrawTextManager* pmgr);

    void* pDrawTextCtxt;           // 10
    Render::TreeText* pTextNode;   // 18
    void* pDocView;                // 20
};

// src: PC_PDB_2019 (Scaleform::GFx::DrawTextManagerImpl)
struct DrawTextManagerImpl;

// src: PC_PDB_2019 (Scaleform::GFx::DrawTextManager)
class DrawTextManager
{
public:
    // src: PC_PDB_2019 (Scaleform::GFx::DrawTextManager::TextParams)
    struct TextParams
    {
        uint32_t TextColor;     // 00
        int32_t HAlignment;     // 04
        int32_t VAlignment;     // 08
        int32_t FontStyle;      // 0C
        float FontSize;         // 10
        String* FontName;       // 18
        bool Underline;         // 20
        bool Multiline;         // 21
        bool WordWrap;          // 22
    };

    DrawText* CreateText(const String& str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, unsigned int depth);

protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& params, const Render::Text::TextFormat* tfmt, const Render::Text::ParagraphFormat* pfmt);

public:
    void* vtable;                    // 00 (RefCountBaseNTS)
    int32_t RefCount;                // 08
    void* pStateBagImpl;             // 10 (StateBag)
    DrawTextManagerImpl* pImpl;      // 18
    MemoryHeap* pHeap;               // 20
};

struct DrawTextManagerImpl
{
    Render::TreeContainer* pRootNode;          // 00
    char Pad08[0x30];
    DrawTextManager::TextParams DefaultTextParams;  // 38
};

// src: PC_PDB_2019 0x1422eb470
DrawText* DrawTextManager::CreateText(const String& str, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, unsigned int depth)
{
    void* mem = pHeap->Alloc(sizeof(DrawTextImpl), 0);
    DrawTextImpl* ptext = new (mem) DrawTextImpl(this);
    ptext->SetRect(viewRect);
    ptext->SetText(str);
    if (!ptxtParams)
        ptxtParams = &pImpl->DefaultTextParams;
    SetTextParams(ptext->pTextNode->GetDocView(), *ptxtParams, 0, 0);
    if (depth == ~0u)
        pImpl->pRootNode->Add(ptext->pTextNode);
    else
        pImpl->pRootNode->Insert(depth, ptext->pTextNode);
    return ptext;
}

}  // namespace GFx
}  // namespace Scaleform
}   // namespace f4m_1422eb470

// @f4 0x1422eb630
// Scaleform::GFx::DrawTextManager::CreateText   gfx_drawtext.cpp:735
namespace f4m_1422eb640 {
namespace Scaleform {

class MemoryHeap
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void* Alloc(size_t size, int flags);   // 0x50
};

class String
{
public:
    void* pData;
};

namespace Render {

template <class T>
struct Rect
{
    T x1, y1, x2, y2;
};

namespace Text {
class DocView;
class TextFormat;
class ParagraphFormat;
}

class TreeNode
{
public:
    void* pad[3];
};

class TreeText : public TreeNode
{
public:
    Text::DocView* GetDocView() const;
};

class TreeContainer
{
public:
    bool Add(TreeNode* node);
    bool Insert(size_t index, TreeNode* node);
};

}

namespace GFx {

class DrawTextManager;

class DrawText
{
public:
    virtual void v0();
    virtual void v1();
    virtual void SetText(const wchar_t* ptext, size_t len);   // 0x10
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void SetRect(const Render::Rect<float>& viewRect);   // 0x98
    void* pad08;
};

class DrawTextImpl : public DrawText
{
public:
    DrawTextImpl(DrawTextManager* pmgr);

    DrawTextManager* pDrawTextCtxt;    // 0x10
    Render::TreeText* pTextNode;       // 0x18
    void* pHeap;                       // 0x20
};

class DrawTextManagerImpl;

class DrawTextManager
{
public:
    struct TextParams
    {
        uint32_t TextColor;
        int HAlignment;
        int VAlignment;
        int FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

    DrawText* CreateText(const wchar_t* pwstr, const Render::Rect<float>& viewRect, const TextParams* ptxtParams, unsigned depth);
protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& params, const Render::Text::TextFormat* ptxtFmt, const Render::Text::ParagraphFormat* pparaFmt);

public:
    void* pad[3];
    DrawTextManagerImpl* pImpl;   // 0x18
    MemoryHeap* pHeap;            // 0x20
};

class DrawTextManagerImpl
{
public:
    Render::TreeContainer* pRoot;
    char pad[0x38 - 8];
    DrawTextManager::TextParams DefaultParams;
};

// src: PC_PDB_2019 0x1422eb640
DrawText* DrawTextManager::CreateText(const wchar_t* pwstr, const Render::Rect<float>& viewRect, const DrawTextManager::TextParams* ptxtParams, unsigned depth)
{
    void* mem = pHeap->Alloc(0x28, 0);
    DrawTextImpl* ptext = mem ? new (mem) DrawTextImpl(this) : 0;
    ptext->SetRect(viewRect);
    ptext->SetText(pwstr, (size_t)-1);
    if (!ptxtParams)
        ptxtParams = &pImpl->DefaultParams;
    SetTextParams(ptext->pTextNode->GetDocView(), *ptxtParams, 0, 0);
    if (depth == (unsigned)-1)
        pImpl->pRoot->Add(ptext->pTextNode);
    else
        pImpl->pRoot->Insert(depth, ptext->pTextNode);
    return ptext;
}

}
}
}   // namespace f4m_1422eb640

// @f4 0x1422ed3c0
// Scaleform::GFx::DrawTextManager::SetTextParams   gfx_drawtext.cpp:654
namespace f4m_1422ed3d0 {
namespace Scaleform {

typedef uint8_t UInt8;
typedef uint16_t UInt16;
typedef int16_t SInt16;
typedef uint32_t UInt32;
typedef size_t UPInt;

static const UPInt SF_MAX_UPINT = ~UPInt(0);

class MemoryHeap;

class String {
public:
    void* pData;
};

class StringDH {
public:
    void* pData;
    MemoryHeap* pHeap;
};

namespace Render {

struct Color {
    UInt32 Raw;
};

namespace Text {

class Allocator;

class TextFormat {
public:
    enum {
        PresentMask_Color = 1,
        PresentMask_FontSize = 8
    };

    TextFormat(MemoryHeap* pheap);
    ~TextFormat();
    TextFormat& operator=(const TextFormat& src);

    void SetBold(bool bold);
    void SetItalic(bool italic);
    void SetUnderline(bool underline);
    void SetFontName(const String& fontName);

    void SetColor(Color c) {
        ColorV = c.Raw;
        PresentMask |= PresentMask_Color;
    }
    void SetFontSize(float fontSize) {
        FontSize = (fontSize < 3276.8f) ? UInt16(fontSize * 20) : UInt16(65535);
        PresentMask |= PresentMask_FontSize;
    }

    Allocator* pAllocator;
    unsigned RefCount;
    StringDH FontList;
    StringDH Url;
    void* pImageDesc;
    void* pFontHandle;
    UInt32 ColorV;
    SInt16 LetterSpacing;
    UInt16 FontSize;
    UInt8 FormatFlags;
    UInt16 PresentMask;
};

class ParagraphFormat {
public:
    enum AlignType {
        Align_Left = 0,
        Align_Right = 1,
        Align_Justify = 2,
        Align_Center = 3
    };
    enum {
        PresentMask_Alignment = 1,
        Mask_Align = 0x600,
        Shift_Align = 9
    };

    ParagraphFormat()
        : pAllocator(0), RefCount(1), pTabStops(0), BlockIndent(0), Indent(0), Leading(0), LeftMargin(0),
          RightMargin(0), PresentMask(0) {}
    ~ParagraphFormat();
    ParagraphFormat& operator=(const ParagraphFormat& src);

    void SetAlignment(AlignType align) {
        PresentMask = UInt16((PresentMask & ~Mask_Align) | ((align << Shift_Align) & Mask_Align));
        PresentMask |= PresentMask_Alignment;
    }

    Allocator* pAllocator;
    unsigned RefCount;
    unsigned* pTabStops;
    UInt16 BlockIndent;
    SInt16 Indent;
    SInt16 Leading;
    UInt16 LeftMargin;
    UInt16 RightMargin;
    UInt16 PresentMask;
};

class StyledText {
public:
    void SetDefaultTextFormat(const TextFormat& defaultTextFmt);
    void SetDefaultParagraphFormat(const ParagraphFormat& defaultParagraphFmt);
};

class DocView {
public:
    enum ViewVAlignment {
        VAlign_None = 0,
        VAlign_Top = 1,
        VAlign_Bottom = 2,
        VAlign_Center = 3
    };
    enum {
        Flags_Multiline = 4,
        RTFlags_ReformatReq = 1
    };

    class DocumentText : public StyledText {
    };

    void SetTextFormat(const TextFormat& fmt, UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT);
    void SetParagraphFormat(const ParagraphFormat& fmt, UPInt startPos = 0, UPInt endPos = SF_MAX_UPINT);
    void SetWordWrap();

    void SetMultiline() { Flags |= Flags_Multiline; }
    void SetVAlignment(ViewVAlignment valign) {
        AlignProps = UInt8((AlignProps & ~0xC) | ((valign & 3) << 2));
        RTFlags |= RTFlags_ReformatReq;
    }
    StyledText* GetStyledText() const { return pDocument; }

    void* pVTable;
    UInt32 RefCount;
    DocumentText* pDocument;
    UInt8 Pad18[0x130];
    UInt8 Flags;
    UInt8 AlignProps;
    UInt8 FlagsEx;
    UInt8 RTFlags;
};

}
}

namespace GFx {

class DrawText {
public:
    enum Alignment {
        Align_Left,
        Align_Right,
        Align_Center,
        Align_Justify
    };
    enum VAlignment {
        VAlign_Top,
        VAlign_Center,
        VAlign_Bottom
    };
    enum FontStyle {
        Normal,
        Bold,
        Italic,
        BoldItalic
    };
};

class DrawTextManagerImpl;

class DrawTextManager {
public:
    struct TextParams {
        Render::Color TextColor;
        DrawText::Alignment HAlignment;
        DrawText::VAlignment VAlignment;
        DrawText::FontStyle FontStyle;
        float FontSize;
        String FontName;
        bool Underline;
        bool Multiline;
        bool WordWrap;
    };

protected:
    void SetTextParams(Render::Text::DocView* pdoc, const TextParams& txtParams, const Render::Text::TextFormat* tfmt,
                       const Render::Text::ParagraphFormat* pfmt);

    void* pVTable;
    UInt32 RefCount;
    void* pStateBag;
    DrawTextManagerImpl* pImpl;
    MemoryHeap* pHeap;
};

// src: PC_PDB_2019 0x1422ed3d0
void DrawTextManager::SetTextParams(Render::Text::DocView* pdoc, const TextParams& txtParams,
                                    const Render::Text::TextFormat* tfmt, const Render::Text::ParagraphFormat* pfmt)
{
    Render::Text::TextFormat textFmt(pHeap);
    Render::Text::ParagraphFormat paraFmt;
    if (tfmt)
        textFmt = *tfmt;
    if (pfmt)
        paraFmt = *pfmt;

    textFmt.SetColor(txtParams.TextColor);
    switch (txtParams.FontStyle) {
    case DrawText::Normal:
        textFmt.SetBold(false);
        textFmt.SetItalic(false);
        break;
    case DrawText::Bold:
        textFmt.SetBold(true);
        textFmt.SetItalic(false);
        break;
    case DrawText::Italic:
        textFmt.SetBold(false);
        textFmt.SetItalic(true);
        break;
    case DrawText::BoldItalic:
        textFmt.SetBold(true);
        textFmt.SetItalic(true);
        break;
    }
    textFmt.SetFontName(txtParams.FontName);
    textFmt.SetFontSize(txtParams.FontSize);
    textFmt.SetUnderline(txtParams.Underline);

    Render::Text::ParagraphFormat::AlignType align;
    switch (txtParams.HAlignment) {
    case DrawText::Align_Right:
        align = Render::Text::ParagraphFormat::Align_Right;
        break;
    case DrawText::Align_Center:
        align = Render::Text::ParagraphFormat::Align_Center;
        break;
    case DrawText::Align_Justify:
        align = Render::Text::ParagraphFormat::Align_Justify;
        break;
    default:
        align = Render::Text::ParagraphFormat::Align_Left;
    }
    paraFmt.SetAlignment(align);

    Render::Text::DocView::ViewVAlignment valign;
    switch (txtParams.VAlignment) {
    case DrawText::VAlign_Center:
        valign = Render::Text::DocView::VAlign_Center;
        break;
    case DrawText::VAlign_Bottom:
        valign = Render::Text::DocView::VAlign_Bottom;
        break;
    default:
        valign = Render::Text::DocView::VAlign_Top;
    }
    pdoc->SetVAlignment(valign);

    if (txtParams.Multiline) {
        pdoc->SetMultiline();
        if (txtParams.WordWrap)
            pdoc->SetWordWrap();
    }
    pdoc->SetTextFormat(textFmt);
    pdoc->SetParagraphFormat(paraFmt);
    pdoc->GetStyledText()->SetDefaultTextFormat(textFmt);
    pdoc->GetStyledText()->SetDefaultParagraphFormat(paraFmt);
}

}
}
}   // namespace f4m_1422ed3d0
