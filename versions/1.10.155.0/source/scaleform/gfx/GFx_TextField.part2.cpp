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
