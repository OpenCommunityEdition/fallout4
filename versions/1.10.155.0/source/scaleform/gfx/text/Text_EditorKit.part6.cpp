#include "f4_common.h"
#include <atomic>
#include <intrin.h>
#include <stdint.h>
#include <stddef.h>
#include <new>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <math.h>

// @f4 0x1423ec7e0
// Scaleform::GFx::Text::EditorKit::RestrictParams::RestrictParams
namespace f4m_1423ec7f0 {
struct Object;

struct Member18_Object
{
	char data[0x8];
};

struct Object
{
	unsigned __int64 u0;
	unsigned __int64 u8;
	unsigned __int64 u10;
	Member18_Object k18;
};

void Scaleform_StringLH_ctor(void*);

Object* EditorKit_RestrictParams_ctor(Object* apThis)
{
	apThis->u0 = 0;
	apThis->u8 = 0;
	apThis->u10 = 0;
	Scaleform_StringLH_ctor(&apThis->k18);
	return apThis;
}
}   // namespace f4m_1423ec7f0

// @f4 0x1423ec950
// Scaleform::GFx::Text::CompositionString::~CompositionString   text_editorkit.cpp:1543
namespace f4m_1423ec960 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct FormatEntry;

struct Object
{
    uint8_t pad0[0x10];
    void* m10;
    Object4* m18;
    void* m20;
    uint8_t pad28[0x18];
    void* m40;
    void* m48;
    unsigned __int64 m50;
    uint8_t pad58[0x78];
    uint8_t md0;
    void Text_CompositionString_dtor();
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12(void*);
};

struct Object3
{
    uint8_t pad0[0x8];
    int m8;
};

struct Object4
{
    uint8_t pad0[0x10];
    void* m10;
};

struct Object5
{
    int m0;
};

struct FormatEntry
{
    uint8_t pad0[0x10];
    void* m10;
};

extern Object2* Scaleform_Memory_pGlobalHeap;
extern unsigned char DAT_142f0f7d0[];
void* Text_DocView_CreateHighlighterManager(void*);
bool Text_Highlighter_FreeHighlighter(void*, int);
void Paragraph_TextBuffer_Free(void*, void*);
void Text_TextFormat_dtor(void*);
void Text_ParagraphFormat_dtor(void*);
void Paragraph_TextBuffer_dtor(void*);
void Scaleform_RefCountNTSImpl_Release(void*);
void Scaleform_RefCountImplCore_dtor(void*);

void Object::Text_CompositionString_dtor()
{
    ((void**)this)[0] = (void*)DAT_142f0f7d0;
    void* highlighter;
    auto t2 = this->m18->m10;
    highlighter = Text_DocView_CreateHighlighterManager(t2);
    Object5* __restrict entry = (Object5*)((uint8_t*)this + 0xd0);
    for (unsigned __int64 i = 10; 0 != i; i--)
    {
        Text_Highlighter_FreeHighlighter(highlighter, entry->m0);
        entry = (Object5*)((uint8_t*)entry + 4);
    }
    Paragraph_TextBuffer_Free((uint8_t*)this + 0x28, this->m20);
    FormatEntry* pFormats = (FormatEntry*)this->m48;
    unsigned __int64 count = this->m50;
    FormatEntry* pEntry = &pFormats[count - 1];
    if (0 != count)
    {
        do
        {
            Object3* node = (Object3*)pEntry->m10;
            if (0 != node)
            {
                if (--node->m8 == 0)
                {
                    Text_TextFormat_dtor(node);
                    Scaleform_Memory_pGlobalHeap->vf12(node);
                }
            }
            pEntry--;
            count--;
        } while (count);
    }
    Scaleform_Memory_pGlobalHeap->vf12(this->m48);
    Object3* para = (Object3*)this->m40;
    if (para != 0)
    {
        if (--para->m8 == 0)
        {
            Text_ParagraphFormat_dtor(para);
            Scaleform_Memory_pGlobalHeap->vf12(para);
        }
    }
    auto t1 = (uint8_t*)this;
    Paragraph_TextBuffer_dtor(t1 + 0x28);
    if (this->m20 != 0)
    {
        Scaleform_RefCountNTSImpl_Release(this->m20);
    }
    Object3* fmt = (Object3*)this->m10;
    if (fmt != 0)
    {
        if (--fmt->m8 == 0)
        {
            Text_TextFormat_dtor(fmt);
            Scaleform_Memory_pGlobalHeap->vf12(fmt);
        }
    }
    Scaleform_RefCountImplCore_dtor(this);
}
}   // namespace f4m_1423ec960

// @f4 0x1423ecba0
// Scaleform::AutoPtr<Scaleform::GFx::Text::EditorKit::RestrictParams>::operator=   sf_autoptr.h:57
namespace f4m_1423ecbb0 {
class DispatchInterface1423ecbb0_54 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423ecbb0_64 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423ecbb0_44 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

uint64_t Scaleform_AutoPtr_op_assign(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value151 = *reinterpret_cast<const uint64_t*>(arg1);
    if (!(value151 == arg2)) {
        if (!(value151 == 0)) {
            const uint8_t value341 = *reinterpret_cast<const uint8_t*>(arg1 + 0x8);
            if (!(value341 == 0)) {
                *reinterpret_cast<uint8_t*>(arg1 + 0x8) = 0;
                const uint64_t value441 = *reinterpret_cast<const uint64_t*>(value151 + 0x18);
                const uint32_t atomicValue521 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value441 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
                if (!(atomicValue521 != 0)) {
                    const uint64_t value581 = Scaleform_Memory_pGlobalHeap;
                    const uint64_t value651 = *reinterpret_cast<const uint64_t*>(value581);
                    reinterpret_cast<DispatchInterface1423ecbb0_44*>(value581)->Invoke((value441 & 0xfffffffffffffffcULL));
                }
                const uint64_t value711 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value151);
                const uint64_t value811 = *reinterpret_cast<const uint64_t*>(value711);
                reinterpret_cast<DispatchInterface1423ecbb0_54*>(value711)->Invoke(value781);
                const uint64_t value871 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value971 = *reinterpret_cast<const uint64_t*>(value871);
                reinterpret_cast<DispatchInterface1423ecbb0_64*>(value871)->Invoke(value151);
            }
        }
        *reinterpret_cast<uint64_t*>(arg1) = arg2;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x8) = static_cast<uint8_t>(arg2 != 0);
    return arg1;
}
}   // namespace f4m_1423ecbb0

// @f4 0x1423ecf10
// Scaleform::GFx::Text::CompositionString::`scalar deleting destructor'
namespace f4m_1423ecf20 {
class MemoryHeap
{
public:
	virtual void Unknown00();
	virtual void Unknown01();
	virtual void Unknown02();
	virtual void Unknown03();
	virtual void Unknown04();
	virtual void Unknown05();
	virtual void Unknown06();
	virtual void Unknown07();
	virtual void Unknown08();
	virtual void Unknown09();
	virtual void Unknown10();
	virtual void Unknown11();
	virtual void Deallocate(void* apMemory);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;
void Text_CompositionString_dtor(void* apThis);

void* Text_CompositionString_scalar_deleting_destructor(void* apThis, unsigned int auiFlags)
{
	Text_CompositionString_dtor(apThis);
	if (auiFlags & 1)
		Scaleform_Memory_pGlobalHeap->Deallocate(apThis);
	return apThis;
}
}   // namespace f4m_1423ecf20

// @f4 0x1423ecf50
// Scaleform::Render::Text::CompositionStringBase::`scalar deleting destructor'
namespace f4m_1423ecf60 {
// The engine's global memory heap. Only the slot this code calls is known; the others keep placeholder names.
struct MemoryHeap {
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
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Free(void* block);
};

extern MemoryHeap* Scaleform_Memory_pGlobalHeap;

void Scaleform_RefCountImplCore_dtor(void* object);

// Deleting destructor: destroys the object, then returns its memory to the global heap when bit 0 of flags is set.
void* Text_CompositionStringBase_scalar_deleting_destructor(void* object, uint32_t flags) {
    Scaleform_RefCountImplCore_dtor(object);
    if (flags & 1) {
        Scaleform_Memory_pGlobalHeap->Free(object);
    }
    return object;
}
}   // namespace f4m_1423ecf60

// @f4 0x1423ed3b0
// Scaleform::GFx::Text::EditorKit::Advance   text_editorkit.cpp:120
namespace f4m_1423ed3c0 {
// src: PC_PDB_2019 0x1423ed3c0 (function name, class names)
// src: PDB 1.10.155 (member, parameter and helper names, layouts, base classes, virtual slots)
namespace Scaleform
{
    // src: PDB 1.10.155 (member, operator->)
    template <class T>
    class Ptr
    {
    public:
        operator T*() const { return pObject; }
        T* operator->() const { return pObject; }

        T* pObject;
    };

    namespace Render
    {
        template <class T> class Rect;
        template <class T> class Point;

        // src: PDB 1.10.155 (members)
        template <>
        class Rect<float>
        {
        public:
            float x1;
            float y1;
            float x2;
            float y2;
        };

        // src: PDB 1.10.155 (members)
        template <>
        class Point<float>
        {
        public:
            float x;
            float y;
        };

        namespace TextLayout
        {
            class Builder;
        }

        namespace Text
        {
            class EditorKitBase;

            // src: PDB 1.10.155 (member)
            class LineBufferGeometry
            {
            public:
                unsigned int FirstVisibleLinePos;
            };

            // src: PDB 1.10.155 (members, GetFirstVisibleLineIndex)
            class LineBuffer
            {
            public:
                unsigned int GetFirstVisibleLineIndex() const { return Geom.FirstVisibleLinePos; }

                uint8_t unknown000[0x20];
                LineBufferGeometry Geom;
            };

            // src: PDB 1.10.155 (members, accessors, listener slots)
            class DocView
            {
            public:
                struct LineFormatDesc;

                class DocumentListener
                {
                public:
                    virtual ~DocumentListener();
                    virtual bool View_OnLineFormat(DocView& view, LineFormatDesc& desc);
                    virtual bool View_PrepareBidiText(DocView& view, const wchar_t* text, unsigned __int64 length,
                                                      wchar_t* result, unsigned int* indices, bool* flags);
                    virtual void View_OnHScroll(DocView& view, unsigned int value);
                    virtual void View_OnVScroll(DocView& view, unsigned int value);
                    virtual void View_OnMaxScrollChanged(DocView& view);
                    virtual void View_OnChanged(DocView& view);
                    virtual unsigned int Editor_OnKey(EditorKitBase& editor, unsigned int keyCode);
                    virtual wchar_t Editor_OnCharacter(EditorKitBase& editor, wchar_t ch);
                    virtual void Editor_OnChanged(EditorKitBase& editor);
                    virtual void Editor_OnCursorMoved(EditorKitBase& editor);
                    virtual void Editor_OnCursorBlink(EditorKitBase& editor, bool cursorState);
                };

                DocumentListener* GetDocumentListener() const { return pDocumentListener; }
                unsigned int GetVScrollOffsetValue() const { return mLineBuffer.GetFirstVisibleLineIndex(); }
                const Rect<float>& GetViewRect();
                unsigned __int64 GetCursorPosInLine(unsigned int lineIndex, float x);
                unsigned int GetBottomVScroll();
                unsigned int GetLinesCount();

                uint8_t unknown000[0x20];
                Ptr<DocumentListener> pDocumentListener;
                uint8_t unknown028[0x28];
                LineBuffer mLineBuffer;
            };

            // src: PDB 1.10.155 (slots)
            class EditorKitBase
            {
            public:
                virtual ~EditorKitBase();
                virtual void AddDrawCursorInfo(TextLayout::Builder& builder) = 0;
                virtual bool IsReadOnly() const = 0;

                uint8_t unknown008[0x8];
            };
        }
    }

    namespace GFx
    {
        namespace Text
        {
            // src: PDB 1.10.155 (base, members, flag helpers, SetCursorPos)
            class EditorKit : public Render::Text::EditorKitBase
            {
            public:
                virtual void AddDrawCursorInfo(Render::TextLayout::Builder& builder);
                virtual bool IsReadOnly() const;

                void Advance(double timer);

                bool HasCursor() const { return !IsReadOnly(); }
                bool IsSelectable() const { return (Flags & 0x2) != 0; }
                void SetCursorBlink() { Flags |= 0x8; }
                void ClearCursorBlink() { Flags &= ~0x8; }
                bool IsCursorBlink() const { return (Flags & 0x8) != 0; }
                void ClearCursorTimerBlocked() { Flags &= ~0x10; }
                bool IsCursorTimerBlocked() const { return (Flags & 0x10) != 0; }
                bool IsMouseCaptured() const { return (Flags & 0x20) != 0; }

                void SetCursorPos(unsigned __int64 pos, bool selectionAllowed);
                void SetCursorPos(unsigned __int64 pos) { SetCursorPos(pos, IsSelectable()); }

                Ptr<Render::Text::DocView> pDocView;
                uint8_t unknown018[0x28];
                unsigned __int64 CursorPos;
                uint8_t unknown048[0x28];
                double CursorTimer;
                double LastAdvanceTime;
                float LastHorizCursorPos;
                Render::Point<float> LastMousePos;
                uint8_t unknown08c[0x14];
                unsigned short Flags;
            };

            void EditorKit::Advance(double timer)
            {
                double delta = timer - LastAdvanceTime;
                LastAdvanceTime = timer;

                if (HasCursor())
                {
                    if (CursorTimer + delta > 0.5)
                    {
                        if (!IsCursorTimerBlocked())
                        {
                            if (IsCursorBlink())
                            {
                                ClearCursorBlink();
                            }
                            else
                            {
                                SetCursorBlink();
                            }
                            if (pDocView->GetDocumentListener())
                            {
                                pDocView->GetDocumentListener()->Editor_OnCursorBlink(*this, IsCursorBlink());
                            }
                        }
                        CursorTimer = 0.0;
                        ClearCursorTimerBlocked();
                    }
                    else
                    {
                        CursorTimer += delta;
                    }
                }

                if (IsMouseCaptured())
                {
                    if (LastMousePos.y <= pDocView->GetViewRect().y1)
                    {
                        unsigned int line = pDocView->GetVScrollOffsetValue();
                        if (line > 0)
                        {
                            unsigned __int64 pos = pDocView->GetCursorPosInLine(line - 1, LastMousePos.y);
                            if (pos != CursorPos)
                            {
                                SetCursorPos(pos);
                            }
                        }
                    }
                    else if (LastMousePos.y >= pDocView->GetViewRect().y2)
                    {
                        unsigned int line = pDocView->GetBottomVScroll() + 1;
                        if (line < pDocView->GetLinesCount())
                        {
                            unsigned __int64 pos = pDocView->GetCursorPosInLine(line, LastMousePos.y);
                            if (pos != CursorPos)
                            {
                                SetCursorPos(pos);
                            }
                        }
                    }
                }
            }
        }
    }
}
}   // namespace f4m_1423ed3c0

// @f4 0x1423eda10
// Scaleform::GFx::Text::EditorKit::CheckRestrict   text_editorkit.cpp:1497
namespace f4m_1423eda20 {
namespace Scaleform {
class RefCountImplCore {
public:
    virtual ~RefCountImplCore();
private:
    int RefCount;
};

template<class T> class Ptr {
    T* pObject;
};
template<class T> class AutoPtr {
public:
    T* pObject;
    bool Owner;
};
struct ArrayDefaultPolicy { size_t Capacity; };
template<class T, int Stat, class Policy> class ArrayLH {
public:
    T* Data;
    size_t Size;
    Policy CapacityPolicy;
};
template<class T> class RangeData {
    ptrdiff_t Index;
    size_t Length;
    T Data;
};

template<class T, class Array> class RangeDataArray {
    Array Ranges;
    size_t FindRangeIndex(ptrdiff_t index) const;
public:
    class Iterator {
        RangeDataArray* pArray;
        ptrdiff_t Index;
    public:
        Iterator() : pArray(0), Index(-1) {}
        Iterator(RangeDataArray* array, ptrdiff_t index) : pArray(array), Index(0) {
            if (index < 0)
                Index = 0;
            else if (size_t(index) >= array->Ranges.Size)
                Index = array->Ranges.Size - 1;
            else
                Index = index;
        }
        bool IsFinished() const { return Index < 0 || size_t(Index) >= pArray->Ranges.Size; }
    };
    Iterator GetIteratorAt(ptrdiff_t index) {
        size_t range = FindRangeIndex(index);
        if (range == size_t(-1))
            return Iterator();
        return Iterator(this, range);
    }
};

class String;
namespace Render { namespace Text { class DocView; }}
namespace GFx {
class Clipboard;
class TextKeyMap;
namespace Text {
class CompositionString;
class EditorKit : public RefCountImplCore {
    struct RestrictParams {
        RangeDataArray<void*, ArrayLH<RangeData<void*>, 2, ArrayDefaultPolicy> > Ranges;
    };
    Ptr<Render::Text::DocView> pDocView;
    Ptr<Clipboard> pClipboard;
    Ptr<TextKeyMap> pKeyMap;
    Ptr<CompositionString> pCompositionString;
    AutoPtr<RestrictParams> pRestrict;
public:
    bool CheckRestrict(wchar_t character) const;
};

// src: PC_PDB_2019 0x1423eda20
bool EditorKit::CheckRestrict(wchar_t character) const
{
    if (pRestrict.pObject)
        return !pRestrict.pObject->Ranges.GetIteratorAt(character).IsFinished();
    return true;
}
}}}
}   // namespace f4m_1423eda20

// @f4 0x1423edf00
// Scaleform::GFx::Text::EditorKit::ClearRestrict   text_editorkit.cpp:1491
namespace f4m_1423edf10 {
class DispatchInterface1423edf10_48 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423edf10_58 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1423edf10_38 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern uint64_t Scaleform_Memory_pGlobalHeap;

void Text_EditorKit_ClearRestrict(uint64_t arg1)
{
    const uint64_t value101 = *reinterpret_cast<const uint64_t*>(arg1 + 0x30);
    if (!(value101 == 0)) {
        const uint8_t value221 = *reinterpret_cast<const uint8_t*>(arg1 + 0x38);
        if (!(value221 == 0)) {
            *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
            const uint64_t value321 = *reinterpret_cast<const uint64_t*>(value101 + 0x18);
            const uint32_t atomicValue401 = static_cast<uint32_t>(reinterpret_cast<std::atomic<uint32_t>*>((value321 & 0xfffffffffffffffcULL) + 0x8)->fetch_sub(1) - 1);
            if (!(atomicValue401 != 0)) {
                const uint64_t value461 = Scaleform_Memory_pGlobalHeap;
                const uint64_t value531 = *reinterpret_cast<const uint64_t*>(value461);
                reinterpret_cast<DispatchInterface1423edf10_38*>(value461)->Invoke((value321 & 0xfffffffffffffffcULL));
            }
            const uint64_t value591 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value661 = *reinterpret_cast<const uint64_t*>(value101);
            const uint64_t value691 = *reinterpret_cast<const uint64_t*>(value591);
            reinterpret_cast<DispatchInterface1423edf10_48*>(value591)->Invoke(value661);
            const uint64_t value751 = Scaleform_Memory_pGlobalHeap;
            const uint64_t value851 = *reinterpret_cast<const uint64_t*>(value751);
            reinterpret_cast<DispatchInterface1423edf10_58*>(value751)->Invoke(value101);
        }
        *reinterpret_cast<uint64_t*>(arg1 + 0x30) = 0;
    }
    *reinterpret_cast<uint8_t*>(arg1 + 0x38) = 0;
}
}   // namespace f4m_1423edf10

// @f4 0x1423edfa0
// Scaleform::GFx::Text::EditorKit::ClearWideCursor   text_editorkit.cpp:331
namespace f4m_1423edfb0 {
extern "C" void* Text_Highlighter_GetHighlighterPtr(void* self, uint32_t id);
extern "C" void Text_DocView_UpdateHighlight(void* self, void* ptr);

struct Cls_1423edfb0 {
    uint8_t unk00[0x10];
    void* ptr10;
    uint8_t unk18[0x88];
    uint16_t flagsA0;
};

extern "C" void Text_EditorKit_ClearWideCursor(Cls_1423edfb0* self)
{
    self->flagsA0 &= 0xFEFF;
    void* p = *reinterpret_cast<void**>(static_cast<uint8_t*>(self->ptr10) + 0x28);
    if (p == nullptr) {
        return;
    }
    void* r = Text_Highlighter_GetHighlighterPtr(p, 0x7FFFFFFE);
    if (r == nullptr) {
        return;
    }
    if (*reinterpret_cast<void**>(static_cast<uint8_t*>(r) + 8) == nullptr) {
        return;
    }
    *reinterpret_cast<void**>(static_cast<uint8_t*>(r) + 8) = nullptr;
    Text_DocView_UpdateHighlight(self->ptr10, r);
}
}   // namespace f4m_1423edfb0

// @f4 0x1423ee070
// Scaleform::GFx::Text::EditorKit::CopyToClipboard   text_editorkit.cpp:1167
namespace f4m_1423ee080 {
extern "C" const char DAT_142e0f314[];

struct TextBuffer_FUN_1422f69c0
{
    const char* data;
    void* length;
    void* reserved[2];
    const char* c_str() const { return data ? data : DAT_142e0f314; }
};

struct TextDocument_FUN_1423ee080
{
    void* Text_StyledText_CopyStyledText(uint64_t start, uint64_t end);
};

void Text_StyledText_GetText(TextDocument_FUN_1423ee080* owner, TextBuffer_FUN_1422f69c0* text, uint64_t start, uint64_t end);
void GFx_Clipboard_SetTextAndStyledText(void* target, const char* text, void* length, void* extra);
void GFx_Clipboard_SetText(void* target, const char* text, void* length);
void Scaleform_RefCountNTSImpl_Release(void* extra);
void Scaleform_WStringBuffer_dtor(TextBuffer_FUN_1422f69c0* text);

struct ExtraRef_FUN_14210ecb0
{
    void* p;
    ExtraRef_FUN_14210ecb0(void* v) : p(v) {}
};

struct TextSource_FUN_1423ee080
{
    void* pad[2];
    TextDocument_FUN_1423ee080* document;
    uint8_t pad2[0x130];
    uint8_t flags;
};

struct TextRange_FUN_1423ee080
{
    void* pad[2];
    TextSource_FUN_1423ee080* source;
    void* target;
};

// Copies the text between two positions of the source to the target, optionally with extra data.
void Text_EditorKit_CopyToClipboard(TextRange_FUN_1423ee080* self, uint64_t start, uint64_t end, bool withExtra)
{
    if (self->target == 0)
        return;
    TextSource_FUN_1423ee080* source = self->source;
    if (source->flags & 0x10)
        return;
    if (end < start)
    {
        uint64_t t = start;
        start = end;
        end = t;
    }
    TextBuffer_FUN_1422f69c0 text = { 0, 0, { 0, 0 } };
    Text_StyledText_GetText(source->document, &text, start, end);
    if (withExtra)
    {
        TextDocument_FUN_1423ee080* document = self->source->document;
        ExtraRef_FUN_14210ecb0 extra(document->Text_StyledText_CopyStyledText(start, end));
        GFx_Clipboard_SetTextAndStyledText(self->target, text.c_str(), text.length, extra.p);
        if (extra.p)
            Scaleform_RefCountNTSImpl_Release(extra.p);
    }
    else
    {
        GFx_Clipboard_SetText(self->target, text.c_str(), text.length);
    }
    Scaleform_WStringBuffer_dtor(&text);
}
}   // namespace f4m_1423ee080

// @f4 0x1423ee180
// Scaleform::GFx::Text::EditorKit::CreateCompositionString   text_editorkit.cpp:1354
namespace f4m_1423ee190 {
struct Object;
class Type_146577eb0;
struct Local8;

struct Object
{
	char pad00[0x28];
	unsigned __int64 u28;
};

class Type_146577eb0
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13();
	virtual unsigned __int64 V14(Object*, unsigned int, void*);
};

struct Local8
{
	unsigned int u0;
	char pad04[0x4];
};

extern Type_146577eb0* Scaleform_Memory_pGlobalHeap;
unsigned __int64 Text_CompositionString_ctor(unsigned __int64, Object*);
void Scaleform_RefCountImpl_Release(unsigned __int64);

unsigned __int64 Text_EditorKit_CreateCompositionString(Object* apThis)
{
	Local8 kLocal8;
	Type_146577eb0* v0 = (Type_146577eb0*)Scaleform_Memory_pGlobalHeap;
	kLocal8.u0 = 0x4a;
	unsigned __int64 r0 = v0->V14(apThis, 0x100, &kLocal8);
	unsigned __int64 v1;
	if (r0)
	{
	unsigned __int64 r1 = Text_CompositionString_ctor(r0, apThis);
	v1 = r1;
	}
	else
	{
	v1 = 0;
	}
	unsigned __int64 v2 = apThis->u28;
	if (v2)
	{
	Scaleform_RefCountImpl_Release(v2);
	}
	apThis->u28 = v1;
	return v1;
}
}   // namespace f4m_1423ee190

// @f4 0x1423ee980
// Scaleform::GFx::Text::CompositionString::GetSourceParagraph   text_editorkit.cpp:1573
namespace f4m_1423ee990 {
struct IndexedArray_1423ee990
{
    void** items;
    int32_t count;
};

struct Lookup_1423ee990
{
    uint8_t unk00[0x10];
    void* unk10;
};

struct Holder_1423ee990
{
    uint8_t unk00[0x10];
    Lookup_1423ee990* lookup;
};

struct Source_1423ee990
{
    virtual void unk00() = 0;
    virtual uint64_t unk08() = 0;

    uint8_t unk10[0x10];
    Holder_1423ee990* holder;
};

struct Result_1423ee990
{
    IndexedArray_1423ee990* array;
    int64_t index;
};

void Text_StyledText_GetParagraphByIndex(void* lookup, Result_1423ee990* result, uint64_t key, int flags);

void* Text_CompositionString_GetSourceParagraph(Source_1423ee990* source)
{
    uint64_t key = source->unk08();
    Result_1423ee990 result;
    Text_StyledText_GetParagraphByIndex(source->holder->lookup->unk10, &result, key, 0);

    IndexedArray_1423ee990* array = result.array;
    if (array == 0 || result.index < 0 || result.index >= array->count)
    {
        return 0;
    }
    return array->items[result.index];
}
}   // namespace f4m_1423ee990

// @f4 0x1423eea90
// Scaleform::GFx::Text::EditorKit::HasCompositionString   text_editorkit.h:339
namespace f4m_1423eeaa0 {
struct Object;
class Type1_28;

struct Object
{
	char pad00[0x28];
	Type1_28* p28;
};

class Type1_28
{

public:
	virtual void V0();
	virtual void V1();
	virtual unsigned __int64 V2();
};



unsigned char Text_EditorKit_HasCompositionString(Object* apThis)
{
	Type1_28* v0 = apThis->p28;
	if (v0)
	{
	unsigned __int64 r0 = v0->V2();
	unsigned __int64 v1 = r0;
	if (v1)
	{
	return 1;
	}
	}
	return 0;
}
}   // namespace f4m_1423eeaa0

// @f4 0x1423eeae0
// Scaleform::GFx::Text::CompositionString::HighlightText   text_editorkit.cpp:1620
namespace f4m_1423eeaf0 {
// src: PC_PDB_2019 0x1423eeaf0

namespace Scaleform {

template <typename T>
struct Ptr {
    T* pObject;
};

namespace Render {
namespace Text {

class TextFormat;
class Allocator;

struct HighlightInfo {
    uint32_t TextColor;
    uint32_t BackgroundColor;
    uint32_t UnderlineColor;
    uint8_t Flags;

    HighlightInfo& operator=(const HighlightInfo& o) {
        TextColor = o.TextColor;
        BackgroundColor = o.BackgroundColor;
        UnderlineColor = o.UnderlineColor;
        Flags = o.Flags;
        return *this;
    }
};

struct HighlightDesc {
    uint64_t StartPos;
    uint64_t Length;
    uint64_t Offset;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t Id;
    HighlightInfo Info;
};

class Highlighter {
public:
    HighlightDesc* GetHighlighterPtr(unsigned int id);
};

class DocView {
public:
    Highlighter* CreateHighlighterManager();
    void UpdateHighlight(const HighlightDesc& desc);
};

class Paragraph {
    uint8_t pad[72];
};

class CompositionStringBase {
public:
    virtual ~CompositionStringBase() {}
    virtual uint64_t GetPosition() const = 0;
    uint64_t unk08;
};

} // namespace Text
} // namespace Render

namespace GFx {
namespace Text {

class EditorKit {
public:
    uint8_t pad00[0x10];
    Render::Text::DocView* pDocView;
    uint8_t pad18[0x89];
    uint8_t Flags;

    bool ScrollToPosition(uint64_t pos, bool b1, bool b2);
};

struct IMEStyle {
    enum Category {
        SC_CompositionSegment = 0
    };
    Render::Text::HighlightInfo Styles[5];
    uint32_t Flags;
};

class CompositionString : public Render::Text::CompositionStringBase {
public:
    Ptr<Render::Text::TextFormat> pDefaultFormat;
    EditorKit* pEditorKit;
    Ptr<Render::Text::Allocator> pAllocator;
    Render::Text::Paragraph String;
    uint64_t CursorPos;
    bool HasHighlightingFlag;
    IMEStyle Styles;
    unsigned int HighlightIds[10];
    unsigned char HighlightIdsUsed;

    void HighlightText(unsigned __int64 pos, unsigned __int64 len, IMEStyle::Category styleCategory);
};

void CompositionString::HighlightText(unsigned __int64 pos, unsigned __int64 len, IMEStyle::Category styleCategory) {
    HasHighlightingFlag = true;
    if (HighlightIdsUsed >= 10) {
        return;
    }
    Render::Text::DocView* docView = pEditorKit->pDocView;
    Render::Text::Highlighter* highlighter = docView->CreateHighlighterManager();
    unsigned int id = HighlightIds[HighlightIdsUsed++];
    Render::Text::HighlightDesc* desc = highlighter->GetHighlighterPtr(id);
    desc->StartPos = GetPosition();
    desc->Offset = pos;
    desc->Length = len;
    desc->Info = Styles.Styles[styleCategory];
    pEditorKit->pDocView->UpdateHighlight(*desc);
    if (len) {
        pEditorKit->ScrollToPosition(pos + GetPosition() + len, false, (pEditorKit->Flags & 1) != 0);
        pEditorKit->ScrollToPosition(pos + GetPosition(), false, (pEditorKit->Flags & 1) != 0);
    }
}

} // namespace Text
} // namespace GFx
} // namespace Scaleform
}   // namespace f4m_1423eeaf0

// @f4 0x1423ef8a0
// Scaleform::GFx::Text::EditorKit::OnKeyUp   text_editorkit.cpp:641
namespace f4m_1423ef8b0 {
// What a lookup finds; its kind comes first.
struct LookupResult {
    uint32_t kind;
};

struct Scope;
LookupResult* GFx_TextKeyMap_Find(Scope* scope, void* name, void* context, uint32_t searchParents) throw();

struct Member {
    bool IsChecked() const throw() { return (flags >> 1) & 1; }
    bool IsPending() const throw() { return (flags >> 6) & 1; }

    bool Text_EditorKit_OnKeyUp(void* name, void* context) throw();

    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    Scope* scope;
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
    uint16_t flags;
};

// When the name resolves to something of kind 3 in the scope, a checked member stops being pending.
bool Member::Text_EditorKit_OnKeyUp(void* name, void* context) throw()
{
    if (scope) {
        LookupResult* result = GFx_TextKeyMap_Find(scope, name, context, 1);
        if (result && result->kind == 3) {
            if (IsChecked() && IsPending()) {
                flags &= ~0x40;
            }
        }
    }
    return true;
}
}   // namespace f4m_1423ef8b0

// @f4 0x1423ef940
// Scaleform::GFx::Text::EditorKit::OnMouseDown   text_editorkit.cpp:528
namespace f4m_1423ef950 {
struct Rect { float x1, y1, x2, y2; };
struct Point { float x, y; };

extern const Rect &Text_DocView_GetViewRect(void *self);
extern unsigned __int64 Scaleform_Timer_GetTicks();
extern unsigned __int64 Text_DocView_GetCursorPosAtPoint(void *self, float x, float y);
extern void Text_EditorKit_SetCursorPos(void *self, unsigned __int64 pos, bool selectionAllowed);
extern void Text_DocView_SetSelection(void *self, unsigned __int64 startPos, unsigned __int64 endPos, bool highlightSelection);
extern unsigned __int64 Text_Paragraph_GetLength(void *self);
extern int Scaleform_SFiswspace(wchar_t charCode);
extern int Scaleform_SFiswalnum(wchar_t charCode);

extern const unsigned short Scaleform_UnicodeSpaceBits[];
extern const unsigned short Scaleform_UnicodeAlnumBits[];

struct ParagraphPtrWrapper;
struct ParagraphArray {
  ParagraphPtrWrapper **Data;
  __int64 Size;
};
struct ParagraphIterator {
  ParagraphArray *pArray;
  __int64 CurIndex;
};
struct Paragraph {
  wchar_t *pText;
  char pad[0x30];
  unsigned __int64 StartIndex;
};
struct StyledText;
struct DocView {
  char pad[0x10];
  StyledText *pText;
};

extern void *Text_StyledText_GetParagraphByIndex(void *self, ParagraphIterator *ret, unsigned __int64 index, unsigned __int64 *pindexInParagraph);

static __forceinline int TableTest(const unsigned short *t, wchar_t c)
{
  unsigned v = t[c >> 8];
  if (v == 0)
    return false;
  if (v == 1)
    return true;
  return (t[v + ((c >> 4) & 0xF)] & (1 << (c & 0xF))) != 0;
}

namespace Scaleform { namespace GFx { namespace Text {
struct EditorKit {
  void *vtbl;
  char pad[8];
  DocView *pDocView;
  char pad2[0x4C - 0x18];
  int SelectPos;
  char pad3[0x84 - 0x50];
  Point LastMousePos;
  unsigned LastClickTime;
  char pad4[0xA0 - 0x8C - 4 + 0];
  unsigned short Flags;

  void OnMouseDown(float x, float y, int buttons);
};


}}}
// src: PC_PDB_2019 0x1423ef950
void Scaleform::GFx::Text::EditorKit::OnMouseDown(float x, float y, int buttons)
{
  if (!(buttons & 1))
    return;
  const Rect &viewRect = Text_DocView_GetViewRect(pDocView);
  x = floorf(x - viewRect.x1);
  y = floorf(y - viewRect.y1);
  unsigned curTime = (unsigned)(Scaleform_Timer_GetTicks() / 1000);
  bool doubleClick = false, tripleClick = false;
  if (LastMousePos.x == x && LastMousePos.y == y && curTime <= LastClickTime + 300) {
    bool was = (bool)((Flags >> 9) & 1);
    if (was)
      tripleClick = true;
    else
      doubleClick = true;
    Flags |= 0x200;
  } else {
    Flags &= 0xFDFF;
  }
  LastMousePos.x = x;
  LastMousePos.y = y;
  LastClickTime = curTime;
  unsigned __int64 pos = Text_DocView_GetCursorPosAtPoint(pDocView, x, y);
  if (pos == (unsigned __int64)-1)
    return;
  Text_EditorKit_SetCursorPos(this, pos, ((Flags >> 1) & 1));
  if (!(bool)((Flags >> 1) & 1) || (bool)((Flags >> 5) & 1))
    return;
  Flags |= 0x20;
  if (!doubleClick && !tripleClick) {
    if (!(bool)((Flags >> 6) & 1))
      Text_DocView_SetSelection(pDocView, pos, pos, true);
    return;
  }
  unsigned __int64 indexInPara;
  ParagraphIterator it;
  Text_StyledText_GetParagraphByIndex(pDocView->pText, &it, pos, &indexInPara);
  if (!it.pArray || it.CurIndex < 0 || it.CurIndex >= (int)it.pArray->Size)
    return;
  Paragraph *para = (Paragraph *)it.pArray->Data[it.CurIndex];
  unsigned __int64 len = Text_Paragraph_GetLength(para);
  unsigned __int64 end = indexInPara, start = indexInPara;
  if (doubleClick) {
    const wchar_t *text = para->pText;
    while (start > 0) {
      wchar_t c = text[start - 1];
      if (Scaleform_SFiswspace(c) || !Scaleform_SFiswalnum(c))
        break;
      --start;
    }
    while (end < len) {
      wchar_t c = text[end];
      if (TableTest(Scaleform_UnicodeSpaceBits, c) || !TableTest(Scaleform_UnicodeAlnumBits, c))
        break;
      ++end;
    }
  } else {
    start = 0;
    end = len;
  }
  unsigned __int64 base = para->StartIndex;
  Text_EditorKit_SetCursorPos(this, end + base, ((Flags >> 1) & 1));
  Text_DocView_SetSelection(pDocView, base + start, end + base, true);
}
}   // namespace f4m_1423ef950

// @f4 0x1423efcc0
// Scaleform::GFx::Text::EditorKit::OnMouseMove   text_editorkit.cpp:618
namespace f4m_1423efcd0 {
struct GridMap {
    char pad[0x38];
    void* handle;
};

struct GridView {
    char pad0[0x10];
    GridMap* map;
    char pad1[0x84 - 0x18];
    float cellX;
    float cellY;
    char pad2[0xa0 - 0x8c];
    volatile unsigned char bits;
    bool Test(int n) const { unsigned char t = (unsigned char)(bits >> n); return (t & 1) != 0; }
};

float* Text_DocView_GetViewRect(GridMap* m);
long long Text_DocView_GetCursorPosAtPoint(GridMap* m, float x, float y);
void Text_EditorKit_SetCursorPos(GridView* v, long long id, bool b);
void Text_DocView_SetSelection(GridMap* m, void* h, long long id, bool b);

void Text_EditorKit_OnMouseMove(GridView* v, float x, float y)
{
    if (v->Test(5)) {
        float* origin = Text_DocView_GetViewRect(v->map);
        float cx = floorf(x - origin[0]);
        float cy = floorf(y - origin[1]);
        v->cellY = cy;
        v->cellX = cx;
        long long id = Text_DocView_GetCursorPosAtPoint(v->map, v->cellX, v->cellY);
        if (id != -1) {
            Text_EditorKit_SetCursorPos(v, id, v->Test(1));
            if (v->Test(1))
                Text_DocView_SetSelection(v->map, v->map->handle, id, true);
        }
    }
}
}   // namespace f4m_1423efcd0

// @f4 0x1423f04b0
// Scaleform::GFx::Text::CompositionString::Reformat   text_editorkit.cpp:1583
namespace f4m_1423f04c0 {
struct Item_1423f04c0
{
    char pad00[0x44];
    uint16_t refCount;                // 0x44
};

struct ItemArray_1423f04c0
{
    Item_1423f04c0** data;            // 0x00
    int size;                         // 0x08
};

struct Result_1423f04c0
{
    ItemArray_1423f04c0* array;       // 0x00
    int64_t index;                    // 0x08
};

struct Inner_1423f04c0
{
    char pad00[0x10];
    void* context;                    // 0x10
    char pad18[0x14b - 0x18];
    uint8_t flags;                    // 0x14b
};

struct Middle_1423f04c0
{
    char pad00[0x10];
    Inner_1423f04c0* inner;           // 0x10
};

struct Owner_1423f04c0
{
    char pad00[0x18];
    Middle_1423f04c0* middle;         // 0x18
};

class Base_1423f04c0
{
public:
    virtual void Dummy0();
    virtual void* GetKey();
    char pad08[0x18 - 0x8];
    Middle_1423f04c0* middle;         // 0x18

    void Text_CompositionString_Reformat();
};

void Text_StyledText_GetParagraphByIndex(void* context, Result_1423f04c0* out, void* key, int flag);

void Base_1423f04c0::Text_CompositionString_Reformat()
{
    Result_1423f04c0 result;
    void* key = GetKey();
    Inner_1423f04c0* inner = middle->inner;
    Text_StyledText_GetParagraphByIndex(inner->context, &result, key, 0);
    if (result.array && result.index >= 0 && result.index < result.array->size)
    {
        Item_1423f04c0* item = result.array->data[result.index];
        if (item)
        {
            ++item->refCount;
            middle->inner->flags |= 1;
        }
    }
}
}   // namespace f4m_1423f04c0

// @f4 0x1423f0530
// Scaleform::GFx::Text::EditorKit::ReleaseCompositionString   text_editorkit.cpp:1360
namespace f4m_1423f0540 {
extern "C" void Scaleform_RefCountImpl_AddRef(void* self);
extern "C" void Scaleform_RefCountImpl_Release(void* self);
extern "C" void Text_CompositionString_Reformat(void* self);

struct Cls_1423f0540 {
    uint8_t unk00[0x28];
    void* ptr28;
};

extern "C" void Text_EditorKit_ReleaseCompositionString(Cls_1423f0540* self)
{
    void* p = self->ptr28;
    if (p != nullptr) {
        Scaleform_RefCountImpl_AddRef(p);
        void* q = self->ptr28;
        if (q != nullptr) {
            Scaleform_RefCountImpl_Release(q);
        }
        self->ptr28 = nullptr;
        Text_CompositionString_Reformat(q);
        if (q != nullptr) {
            Scaleform_RefCountImpl_Release(q);
        }
    }
}
}   // namespace f4m_1423f0540

// @f4 0x1423f06f0
// Scaleform::AutoPtr<Scaleform::GFx::Text::EditorKit::RestrictParams>::Reset   sf_autoptr.h:74
namespace f4m_1423f0700 {
extern "C" void* Scaleform_Memory_pGlobalHeap;

struct Cls_1423f0700 {
    void* ptr;
    uint8_t flag;
};

struct RefCounted_1423f0700 {
    uint8_t unk00[8];
    volatile long refCount;
};

extern "C" void Scaleform_AutoPtr_Reset(Cls_1423f0700* self, void* value, bool owned)
{
    void* old = self->ptr;
    if (old != value) {
        if (old != nullptr && self->flag != 0) {
            self->flag = 0;
            RefCounted_1423f0700* rc = reinterpret_cast<RefCounted_1423f0700*>(
                reinterpret_cast<uintptr_t>(*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(old) + 0x18)) & 0xfffffffffffffffcULL);
            if (_InterlockedDecrement(&rc->refCount) == 0) {
                void** vtbl = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
                reinterpret_cast<void(*)(void*, void*)>(vtbl[0xc])(Scaleform_Memory_pGlobalHeap, rc);
            }
            void** vtbl2 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            reinterpret_cast<void(*)(void*, void*)>(vtbl2[0xc])(Scaleform_Memory_pGlobalHeap, *reinterpret_cast<void**>(old));
            void** vtbl3 = *reinterpret_cast<void***>(Scaleform_Memory_pGlobalHeap);
            reinterpret_cast<void(*)(void*, void*)>(vtbl3[0xc])(Scaleform_Memory_pGlobalHeap, old);
        }
        self->ptr = value;
    }
    if (value != nullptr && owned) {
        self->flag = 1;
    } else {
        self->flag = 0;
    }
}
}   // namespace f4m_1423f0700

// @f4 0x1423f0800
// Scaleform::ArrayData<Scaleform::RangeData<void *>,Scaleform::AllocatorLH<Scaleform::RangeData<void *>,2>,Scaleform::ArrayDefaultPolicy>::Resize   sf_array.h:234
namespace f4m_1423f0810 {
// Scaleform RangeData<void*> // src: PDB 1.10.155
struct RangeData
{
    __int64 Index;    // offset 0
    __int64 Length;   // offset 8
    void* Ptr;        // offset 0x10
};

// Scaleform ArrayData // src: PDB 1.10.155
struct ArrayData
{
    RangeData* Data;        // offset 0
    unsigned __int64 Size;  // offset 8
    unsigned __int64 Capacity; // offset 0x10
};

// Reserve callee // src: PDB 1.10.155
void Scaleform_ArrayDataBase_Reserve(ArrayData* pArrayData, ArrayData* pThis, unsigned __int64 newCapacity);

// Scaleform::ArrayData::Resize // src: PDB 1.10.155
void Scaleform_ArrayData_Resize(ArrayData* pThis, unsigned __int64 newSize)
{
    unsigned __int64 Size = pThis->Size;
    if (newSize < Size)
    {
        if (newSize >= pThis->Capacity >> 1)
        {
            goto skip_reserve;
        }
        Scaleform_ArrayDataBase_Reserve(pThis, pThis, newSize);
        goto skip_reserve;
    }
    if (newSize > pThis->Capacity)
    {
        unsigned __int64 v5 = newSize + (newSize >> 2);
        Scaleform_ArrayDataBase_Reserve(pThis, pThis, v5);
    }
skip_reserve:
    pThis->Size = newSize;
    if (newSize > Size)
    {
        RangeData* v6 = &pThis->Data[Size];
        for (__int64 i = newSize - Size; i != 0; --i)
        {
            if (v6 != nullptr)
            {
                v6->Index = 0;
                v6->Length = 0;
            }
            ++v6;
        }
    }
}
}   // namespace f4m_1423f0810

// @f4 0x1423f0b20
// Scaleform::GFx::Text::EditorKit::SetCursorPos   text_editorkit.cpp:48
namespace f4m_1423f0b30 {
namespace Scaleform {
namespace Render {
namespace Text {

class StyledText;

// src: PDB 1.10.155
struct GlyphEntry {
    unsigned int glyphIndex;
    unsigned short LenAndFontSize;
};

// src: PDB 1.10.155
class EditorKitBase {
public:
    virtual void ReleaseRef() = 0;
    virtual void AddDrawCursorInfo() = 0;
    virtual bool IsReadOnly() = 0;
    unsigned __int64 refCount;
};

class DocView;

// src: PDB 1.10.155
class DocumentListener {
public:
    virtual void ReleaseRef() = 0;
    virtual bool View_OnLineFormat() = 0;
    virtual bool View_PrepareBidiText() = 0;
    virtual void View_OnHScroll() = 0;
    virtual void View_OnVScroll() = 0;
    virtual void View_OnMaxScrollChanged() = 0;
    virtual void View_OnChanged() = 0;
    virtual unsigned int Editor_OnKey() = 0;
    virtual wchar_t Editor_OnCharacter() = 0;
    virtual void Editor_OnChanged() = 0;
    virtual void Editor_OnCursorMoved(void* editor) = 0;
};

// src: PDB 1.10.155
struct __declspec(align(16)) CachedCursorRect {
    float bounds[4];
    unsigned short FormatCounter;
    unsigned short reserved12;
    unsigned int reserved14;
    unsigned __int64 reserved18;
};

// src: PDB 1.10.155
class DocView {
public:
    void* vtable;
    unsigned __int64 refCount;
    StyledText* pDocument;
    void* reserved18;
    DocumentListener* pDocumentListener;
    void* reserved28;
    void* pImageSubstitutor;
    unsigned __int64 BeginSelection;
};

} // namespace Text
} // namespace Render
} // namespace Scaleform

namespace Scaleform {
namespace GFx {
namespace Text {

// src: PDB 1.10.155
class EditorKit : public Scaleform::Render::Text::EditorKitBase {
public:
    void SetCursorPos(unsigned __int64 pos, bool selectionAllowed); // src: PC_PDB_2019 0x1423f0b30

    Scaleform::Render::Text::DocView* pDocView;
    void* pClipboard;
    void* pKeyMap;
    void* pComposStr;
    void* pRestrict;
    unsigned __int64 reserved38;
    unsigned __int64 CursorPos;
    unsigned int CursorColor;
    int SelectPos;
    Scaleform::Render::Text::CachedCursorRect CursorRect;
    double CursorTimer;
    double LastAdvanceTime;
    float LastHorizCursorPos;
    unsigned char reserved84[0x1c];
    unsigned short Flags;
    unsigned char reservedA2[0x0e];
};

} // namespace Text
} // namespace GFx
} // namespace Scaleform

extern "C" {
unsigned __int64 Text_StyledText_GetLength(void* text);
const Scaleform::Render::Text::GlyphEntry* Text_EditorKit_GetGlyphEntryAtIndex(
    Scaleform::GFx::Text::EditorKit* kit, unsigned __int64 pos, unsigned __int64* textPos);
void Text_DocView_SetDefaultTextAndParaFormat(Scaleform::Render::Text::DocView* view, unsigned __int64 pos);
void Text_DocView_SetSelection(Scaleform::Render::Text::DocView* view, unsigned __int64 begin, unsigned __int64 end, bool extend);
bool Text_EditorKit_ScrollToPosition(Scaleform::GFx::Text::EditorKit* kit, unsigned __int64 pos, bool toCursor, bool force);
}

void Scaleform::GFx::Text::EditorKit::SetCursorPos(unsigned __int64 pos, bool selectionAllowed)
{
    unsigned __int64 newPos = pos;
    unsigned __int64 textPos;

    if (pos != (unsigned __int64)-1)
    {
        Scaleform::Render::Text::StyledText* text = this->pDocView->pDocument;
        unsigned __int64 length = Text_StyledText_GetLength(text);
        if (newPos > length)
            newPos = length;
        if (!this->IsReadOnly())
            this->Flags |= 8u;
        else
            this->Flags &= ~8u;
        Scaleform::Render::Text::DocView* docView = this->pDocView;
        this->CursorTimer = 0.0;
        if (docView->pImageSubstitutor != nullptr)
        {
            const Scaleform::Render::Text::GlyphEntry* glyph =
                Text_EditorKit_GetGlyphEntryAtIndex(this, newPos, &textPos);
            if (glyph != nullptr)
            {
                unsigned short lenAndFontSize = glyph->LenAndFontSize;
                if ((lenAndFontSize & 0xF000) != 0x1000 && textPos != newPos)
                {
                    if (newPos >= this->CursorPos)
                        newPos = textPos + ((unsigned __int64)lenAndFontSize >> 12);
                    else
                        newPos = textPos;
                }
            }
        }
    }

    unsigned __int64& cursor = this->CursorPos;
    this->CursorPos = newPos;
    unsigned short& formatCounter = this->CursorRect.FormatCounter;
    --formatCounter;
    this->LastHorizCursorPos = -1.f;
    if (cursor != (unsigned __int64)-1)
    {
        Text_EditorKit_ScrollToPosition(this, cursor, true, (this->Flags & 0x100) != 0);
        Text_DocView_SetDefaultTextAndParaFormat(this->pDocView, this->CursorPos);
    }

    unsigned short flags = this->Flags;
    if ((unsigned char)((unsigned int)flags >> 1) & 1)
    {
        if (selectionAllowed && ((unsigned char)((unsigned int)flags >> 6) & 1 || (unsigned char)((unsigned int)flags >> 5) & 1))
            Text_DocView_SetSelection(this->pDocView, this->pDocView->BeginSelection, this->CursorPos, true);
        else
            Text_DocView_SetSelection(this->pDocView, this->CursorPos, this->CursorPos, true);
    }

    Scaleform::Render::Text::DocumentListener* listener = this->pDocView->pDocumentListener;
    if (listener != nullptr)
        listener->Editor_OnCursorMoved(this);
}
}   // namespace f4m_1423f0b30

// @f4 0x1423f0c90
// Scaleform::GFx::Text::CompositionString::SetCursorPosition   text_editorkit.cpp:1612
namespace f4m_1423f0ca0 {
struct Target_1423f0ca0
{
    virtual void v0();
    virtual void v1();
    virtual bool Query();
    char pad[0x70 - 8];
    int64_t field70;
    char pad2[0xa0 - 0x78];
    union { uint16_t flags; uint8_t flagBytes[2]; };
};

void Text_EditorKit_ScrollToPosition(Target_1423f0ca0* t, int64_t pos, int64_t zero, uint8_t flag);

struct Owner_1423f0ca0
{
    virtual void v0();
    virtual int64_t GetBase();
    char pad[0x18 - 8];
    Target_1423f0ca0* target;
    char pad2[0x70 - 0x20];
    int64_t offset;

    void Text_CompositionString_SetCursorPosition(int64_t newOffset);
};

void Owner_1423f0ca0::Text_CompositionString_SetCursorPosition(int64_t newOffset)
{
    Target_1423f0ca0* t = target;
    offset = newOffset;
    if (!t->Query())
        t->flags |= 8;
    else
        t->flags &= 0xfff7;
    t->field70 = 0;
    uint8_t f = target->flagBytes[1] & 1;
    Text_EditorKit_ScrollToPosition(target, offset + GetBase(), 0, f);
}
}   // namespace f4m_1423f0ca0

// @f4 0x1423f1350
// Scaleform::GFx::Text::EditorKit::SetRestrict   text_editorkit.cpp:1476
namespace f4m_1423f1360 {
// Reference-counted string: the pointer's low two bits hold the heap type.
struct StringData
{
    size_t size;
    int refCount;
    char data[1];
};

struct String
{
    size_t heapTypeBits;

    StringData* GetData() const { return reinterpret_cast<StringData*>(heapTypeBits & ~static_cast<size_t>(3)); }
    size_t GetSize() const { return GetData()->size & ~(static_cast<size_t>(1) << 63); }
    const char* ToCStr() const { return GetData()->data; }

    void Scaleform_String_op_assign(const String& source);
};

struct TextEntry
{
    void* unk00;
    void* unk08;
    void* unk10;
    String text;
};

struct TextOwner
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    TextEntry* entry;

    bool Text_EditorKit_ParseRestrict(const char* text, size_t length);
    bool Text_EditorKit_SetRestrict(const String& text);
};

// Parses the text, then keeps a copy of it in the current entry.
bool TextOwner::Text_EditorKit_SetRestrict(const String& text)
{
    bool result = Text_EditorKit_ParseRestrict(text.ToCStr(), text.GetSize());
    entry->text.Scaleform_String_op_assign(text);
    return result;
}
}   // namespace f4m_1423f1360

// @f4 0x1423f13b0
// Scaleform::GFx::Text::EditorKit::SetSelection   text_editorkit.cpp:1158
namespace f4m_1423f13c0 {
struct Target_1423f13c0;

class Object_1423f13c0
{
public:
    virtual void v00();
    virtual void v01();
    virtual bool Query();               // 0x10

    void Text_EditorKit_SetSelection(void* a, void* b);
    bool Flag() const { return (flags >> 1) & 1; }

    char pad08[8];
    Target_1423f13c0* target;           // 0x10
    char pad18[0x88];
    uint16_t flags;                      // 0xa0
};

void Text_EditorKit_SetCursorPos(Object_1423f13c0* self, void* b, bool flag);
void Text_DocView_SetSelection(Target_1423f13c0* target, void* a, void* b, bool flag);

void Object_1423f13c0::Text_EditorKit_SetSelection(void* a, void* b)
{
    if (!Query() || Flag())
        Text_EditorKit_SetCursorPos(this, b, Flag());
    Text_DocView_SetSelection(target, a, b, Flag());
}
}   // namespace f4m_1423f13c0

// @f4 0x1423f1650
// Scaleform::GFx::Text::EditorKit::UpdateWideCursor   text_editorkit.cpp:297
namespace f4m_1423f1660 {
struct HighlightDesc_1423f1660
{
    uint64_t pos;
    uint64_t wide;
};

struct HighlightDescStorage_1423f1660
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint32_t unk28;
    uint32_t unk2c;
    uint32_t unk30;
    uint32_t unk34;
    uint8_t unk38;

    HighlightDescStorage_1423f1660()
        : unk18(0), unk20(0), unk34(0)
    {
        unk00 = 0;
        unk08 = 0;
        unk10 = 0;
        unk28 = 0x7ffffffe;
        unk2c = 0xff000000;
        unk30 = 0xffffffff;
        unk38 = 0x18;
    }
};

struct EditorKit_1423f1660
{
    virtual void vf00();
    virtual void vf08();
    virtual bool vf10();
    uint8_t pad08[8];
    void* docView;
    uint8_t pad18[0x28];
    uint64_t cursorPos;
    uint8_t pad48[0x58];
    union
    {
        uint16_t flags;
        struct
        {
            uint8_t flagsA0;
            uint8_t flagsA1;
        };
    };
};

void* Text_DocView_CreateHighlighterManager(void* docView);
HighlightDesc_1423f1660* Text_Highlighter_GetHighlighterPtr(void* manager, uint32_t pos);
HighlightDesc_1423f1660* Text_Highlighter_CreateHighlighter(void* manager, const HighlightDescStorage_1423f1660* desc);
void Text_DocView_UpdateHighlight(void* docView, const HighlightDesc_1423f1660* desc);

namespace Scaleform
{
namespace GFx
{
namespace Text
{
class EditorKit
{
public:
    void UpdateWideCursor();
};
}
}
}

// src: PC_PDB_2019 0x1423f1660
void Scaleform::GFx::Text::EditorKit::UpdateWideCursor()
{
    EditorKit_1423f1660* kit = (EditorKit_1423f1660*)this;
    if (kit->vf10())
        return;
    if ((kit->flagsA1 & 1) == 0)
        return;

    void* manager = Text_DocView_CreateHighlighterManager(kit->docView);
    HighlightDesc_1423f1660* desc = Text_Highlighter_GetHighlighterPtr(manager, 0x7ffffffe);
    bool wide;
    if (!desc)
    {
        HighlightDescStorage_1423f1660 storage;
        desc = Text_Highlighter_CreateHighlighter(manager, &storage);
        wide = false;
    }
    else
    {
        wide = desc->wide != 0;
    }

    if (desc->pos == kit->cursorPos && wide == ((kit->flagsA0 >> 3) & 1))
        return;

    desc->pos = kit->cursorPos;
    bool isWide = (kit->flags & 8) != 0;
    desc->wide = isWide ? 1 : 0;
    Text_DocView_UpdateHighlight(kit->docView, desc);
}
}   // namespace f4m_1423f1660

// @f4 0x142b364a0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   sf_hash.h:518
namespace f4m_142b364b0 {
struct Matrix3x4
{
    float rows[3][4];
};

extern Matrix3x4 Render_Matrix3x4_Identity;

// src: reasoned name, twin of 0x142b212d0 (zeroes a 3x4 float matrix and sets its diagonal to 1)
void InitIdentityMatrix142b364b0()
{
    memset(&Render_Matrix3x4_Identity, 0, sizeof(Render_Matrix3x4_Identity));
    Render_Matrix3x4_Identity.rows[0][0] = 1.0f;
    Render_Matrix3x4_Identity.rows[1][1] = 1.0f;
    Render_Matrix3x4_Identity.rows[2][2] = 1.0f;
}
}   // namespace f4m_142b364b0
