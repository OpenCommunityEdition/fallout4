#include "f4_common.h"
#include <intrin.h>
#include <stdint.h>
#include <stdarg.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>
#include <string.h>

// @f4 0x14211a960
// DebugText::Instance   debugtext.cpp:89
namespace f4m_14211a970 {
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;
extern unsigned __int64 DebugText_pInstance;
extern unsigned tls_index;
extern __declspec(thread) int etMemContextS;

extern "C" void MemoryManager_UpdateInitState(void* cbuffer, unsigned* fence);
extern "C" void* MemoryManager_Allocate(void* pool, unsigned __int64 size, unsigned alignment, bool aligned);
extern "C" void* DebugText_ctor(void* memory);

struct AllocationTagScope {
    int saved;
    AllocationTagScope(int aTag) : saved(etMemContextS) { etMemContextS = aTag; }
    ~AllocationTagScope() { etMemContextS = saved; }
};

// src: PC_PDB_2019 0x14211a970
unsigned __int64 DebugText_Instance(bool abCreate)
{
    AllocationTagScope scope(7);
    unsigned __int64 result = DebugText_pInstance;

    if (!result && abCreate)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);

        void* memory = MemoryManager_Allocate(DAT_1438cc980, 0x60, 0, false);
        if (memory)
        {
            result = reinterpret_cast<unsigned __int64>(DebugText_ctor(memory));
            DebugText_pInstance = result;
            return result;
        }

        DebugText_pInstance = 0;
        result = 0;
    }

    return result;
}
}   // namespace f4m_14211a970

// @f4 0x14211aa20
// DebugText::Free   debugtext.cpp:108
namespace f4m_14211aa30 {
class DispatchInterface14211aa30_18 {
public:

    virtual uint64_t Invoke(uint32_t) = 0;
};

extern uint64_t DebugText_pInstance;

void DebugText_Free()
{
    const uint64_t value1 = DebugText_pInstance;
    if (value1 == 0) {
        return;
    }
    reinterpret_cast<DispatchInterface14211aa30_18*>(value1)->Invoke(1);
    DebugText_pInstance = 0;
    return;
}
}   // namespace f4m_14211aa30

// @f4 0x14211aa90
// DebugText::ResetDebugMenu   debugtext.cpp:183
namespace f4m_14211aaa0 {
extern __declspec(thread) uint32_t etMemContextS;   // thread memory context

struct ScopedMemoryContext_14211aaa0
{
    explicit ScopedMemoryContext_14211aaa0(uint32_t context) throw() : saved(etMemContextS) { etMemContextS = context; }
    ~ScopedMemoryContext_14211aaa0() throw() { etMemContextS = saved; }

    uint32_t saved;
};

class BSFixedString;

enum UI_MESSAGE_TYPE { UI_MESSAGE_TYPE_SHOW = 1, UI_MESSAGE_TYPE_HIDE = 3 };

class UIMessageQueue
{
public:
    void AddMessage(const BSFixedString& aMenuName, UI_MESSAGE_TYPE aType) throw();
};

namespace InterfaceStrings
{
    const BSFixedString& QDebugTextMenu() throw();
}

extern bool DebugText_bFullHelp;
extern bool DebugText_bDebugPages;
extern UIMessageQueue* DAT_1458d0ac8;

class DebugText
{
public:
    static DebugText* Instance(bool abCreate) throw();
    void DeleteAllDebugText() throw();
    static void ResetDebugMenu();
};

// src: PC_PDB_2019 0x14211aaa0
void DebugText::ResetDebugMenu()
{
    ScopedMemoryContext_14211aaa0 context(7);
    Instance(true)->DeleteAllDebugText();
    UI_MESSAGE_TYPE type;
    if (DebugText_bFullHelp || DebugText_bDebugPages)
        type = UI_MESSAGE_TYPE_SHOW;
    else
        type = UI_MESSAGE_TYPE_HIDE;
    UIMessageQueue* queue = DAT_1458d0ac8;
    queue->AddMessage(InterfaceStrings::QDebugTextMenu(), type);
}
}   // namespace f4m_14211aaa0

// @f4 0x14211ab30
// DebugText::GetDebugTextFontHeight   debugtext.cpp:194
namespace f4m_14211ab40 {
// A refcounted object looked up once.
struct Object;

// A pair of floats produced by the lookup.
struct Float2
{
    float x;                  // 0x00
    float y;                  // 0x04
};

extern "C" void* DAT_1458de410;
extern "C" uint8_t binitialized;
extern "C" float DebugText_fFontHeight;

extern "C" void BSScaleformManager_GetTextManager(void* manager, Object** out);
extern "C" void Scaleform_RefCountNTSImpl_Release(Object* object);
extern "C" Float2* GFx_DrawTextManager_GetTextExtent(Object* object, Float2* out, const char* name, float value, void* extra);

// Looks the setting up once and caches it.
extern "C" float DebugText_GetDebugTextFontHeight()
{
    if (binitialized == 0)
    {
        Object* object = 0;
        BSScaleformManager_GetTextManager(DAT_1458de410, &object);
        Float2 result;
        GFx_DrawTextManager_GetTextExtent(object, &result, "Test", 0.0f, 0);
        binitialized = 1;
        DebugText_fFontHeight = result.y;
        if (object != 0)
            Scaleform_RefCountNTSImpl_Release(object);
    }
    return DebugText_fFontHeight;
}
}   // namespace f4m_14211ab40

// @f4 0x14211abb0
// DebugText::Reset   debugtext.cpp:338
namespace f4m_14211abc0 {
extern char DebugText_bFullHelp;
extern int DAT_143867c10;
extern int DAT_143867c28;
extern int DAT_146541f68;

class DebugText
{
public:
    virtual void Unk00();
    virtual void DebugText_Reset();

    float DebugText_GetDebugTextFontHeight();

    char pad08[0x38];
    int cellSize;           // 0x40
    int columns[3];         // 0x44
    int field50;
    int field54;
    int field58;
};

void DebugText::DebugText_Reset()
{
    cellSize = (int)DebugText_GetDebugTextFontHeight();
    for (int i = 0; i < 3; ++i)
        columns[i] = (DebugText_bFullHelp ? 4 : 1) * cellSize + DAT_143867c10;
    int height = DAT_146541f68 - DAT_143867c28;
    field54 = height;
    field50 = DAT_143867c28;
    field58 = ((height - DAT_143867c28) >> 1) + DAT_143867c28;
}
}   // namespace f4m_14211abc0

// @f4 0x14211ac60
// DebugText::SkipLine   debugtext.cpp:373
namespace f4m_14211ac70 {
// Reasoned: adds count times the unit (0x40) to total i (0x44).
struct FUN_14211ac70_Object
{
    void DebugText_SkipLine(int32_t index, int32_t count);

    uint8_t unk00[0x40];
    int32_t unit;      // 0x40
    int32_t totals[1]; // 0x44
};

void FUN_14211ac70_Object::DebugText_SkipLine(int32_t index, int32_t count)
{
    totals[index] += unit * count;
}
}   // namespace f4m_14211ac70

// @f4 0x14211ac80
// DebugText::PrintX   debugtext.cpp:386
namespace f4m_14211ac90 {
struct Log_14211ac90
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual void unk04();
    virtual void Print(void* channel, int a, int b, const char* format, va_list args, void* extra); // slot 5
};

// printf-style front end for slot 5.
void DebugText_PrintX(Log_14211ac90* log, void* channel, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    log->Print(channel, 0, 1, format, args, NULL);
}
}   // namespace f4m_14211ac90

// @f4 0x14211acc0
// DebugText::PrintX   debugtext.cpp:406
namespace f4m_14211acd0 {
struct FUN_14211acd0_object
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(uint64_t first, uint64_t second, uint64_t third, uint64_t fourth, uint64_t* source, uint64_t reserved);
};

void DebugText_PrintX_2(FUN_14211acd0_object* object, uint64_t first, uint64_t second, uint64_t third, uint64_t fourth, uint64_t source)
{
    object->unknown028(first, second, third, fourth, &source, 0);
}
}   // namespace f4m_14211acd0

// @f4 0x14211ad00
// DebugText::VAPrintX   debugtext.cpp:426
namespace f4m_14211ad10 {
extern "C" __declspec(dllimport) int __cdecl _vsnprintf(char* buffer, size_t count, const char* format, va_list arguments);

struct DebugText
{
    const int32_t* RowPositions() const
    {
        const size_t rowPositionsOffset = 0x44;
        return reinterpret_cast<const int32_t*>(
            reinterpret_cast<const uint8_t*>(this) + rowPositionsOffset);
    }

    void DebugText_VAPrintX(int32_t x, int32_t row, uint32_t color,
                       const char* format, va_list arguments, void* context);
};

void DebugText_Print(DebugText* display, const char* text, float x, float y,
                   uint32_t color, int32_t font, float duration, uint32_t flags, void* context);

void DebugText::DebugText_VAPrintX(int32_t x, int32_t row, uint32_t color,
                             const char* format, va_list arguments, void* context)
{
    char buffer[256];
    _vsnprintf(buffer, sizeof(buffer), format, arguments);
    DebugText_Print(this, buffer, static_cast<float>(x), static_cast<float>(RowPositions()[row]),
                  color, -1, -1.0f, 0, context);
}
}   // namespace f4m_14211ad10

// @f4 0x14211adb0
// DebugText::PrintLine   debugtext.cpp:446
namespace f4m_14211adc0 {
class Object
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void Dispatch(void* a, void* b, uint64_t c, uint64_t* args, uint64_t extra);
    void DebugText_PrintLine(void* a, void* b, uint64_t c, ...);
};

void Object::DebugText_PrintLine(void* a, void* b, uint64_t c, ...)
{
    va_list ap;
    va_start(ap, c);
    Dispatch(a, b, c, (uint64_t*)ap, 0);
}
}   // namespace f4m_14211adc0

// @f4 0x14211ade0
// DebugText::VAPrintLine   debugtext.cpp:463
namespace f4m_14211adf0 {
// src: the C runtime (msvcr110), declared here without the deprecation the CRT header attaches
extern "C" __declspec(dllimport) int __cdecl _vsnprintf(char* buffer, size_t count, const char* format, va_list args);

// src: RTTI (.?AVDebugText@@, an IDebugText); fields from this function
struct DebugTextView {
    uint8_t unk00[0x40];
    int lineHeight;   // 40
    int lineY[3];     // 44 the next line's position for each corner
    int lineX[3];     // 50
};

uint32_t DebugText_Print(DebugTextView* text, const char* line, float x, float y, uint32_t color, int unk1, float duration,
                   int unk2, void* unk3);  // queues one line of debug text; returns its ID

// src: RTTI (slot 7 of DebugText's vtable); the function's name is not known. Formats the line,
// queues it at the corner's position, moves the corner down one line and returns the queued line's ID.
uint32_t DebugText_VAPrintLine(DebugTextView* text, int corner, uint32_t color, const char* format, va_list args, void* extra)
{
    char line[256];
    _vsnprintf(line, sizeof(line), format, args);
    uint32_t id = DebugText_Print(text, line, (float)text->lineX[corner], (float)text->lineY[corner], color, -1, -1.0f, 0, extra);
    text->lineY[corner] += text->lineHeight;
    return id;
}
}   // namespace f4m_14211adf0

// @f4 0x14211ae90
// DebugText::PrintXC   debugtext.cpp:475
namespace f4m_14211aea0 {
class Object {
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(void* context, int flag, int level, const char* format, va_list args, void* source);
};

void DebugText_PrintXC(Object* object, void* context, void* source, const char* format, ...)
{
    va_list args;
    va_start(args, format);
    object->unknown028(context, 0, 1, format, args, source);
    va_end(args);
}
}   // namespace f4m_14211aea0

// @f4 0x14211aed0
// DebugText::PrintXC   debugtext.cpp:485
namespace f4m_14211aee0 {
struct Callback
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028(uint64_t firstValue, uint32_t thirdValue, uint32_t fourthValue, uint64_t fifthValue, uint64_t* context, uint64_t secondValue);
};

void DebugText_PrintXC_2(Callback* object, uint64_t firstValue, uint64_t secondValue, uint32_t thirdValue, uint32_t fourthValue, uint64_t fifthValue, uint64_t contextValue)
{
    object->unknown028(firstValue, thirdValue, fourthValue, fifthValue, &contextValue, secondValue);
}
}   // namespace f4m_14211aee0

// @f4 0x14211af10
// DebugText::PrintLineC   debugtext.cpp:495
namespace f4m_14211af20 {
// The debug text object's vtable: slot 7 is the variadic formatter.
// src: RTTI (DebugText)
struct DebugTextVtbl {
    void* m_pad00[7];
    void (*slot7)(void* self, int iX, int iY, const char* pFormat,
                  va_list pArguments, int64_t iExtra);   // +0x38
};

// The debug text object.  src: RTTI (DebugText)
struct DebugText {
    DebugTextVtbl* m_pVTable;   // +0x00
};

// Formats text at a position and forwards the variadic arguments.
// src: RTTI (DebugText, virtual function slot 10)
//
// The function is variadic: `va_start` on the fifth named parameter makes the
// va_list point at the first stack argument (E+0x30), which is what the game
// stores as the callee's fifth argument.
void DebugText_PrintLineC(DebugText* self, int64_t iExtra, int iX, int iY,
                   const char* pFormat, ...)
{
    va_list kArguments;
    va_start(kArguments, pFormat);

    self->m_pVTable->slot7(self, iX, iY, pFormat, kArguments, iExtra);

    va_end(kArguments);
}
}   // namespace f4m_14211af20

// @f4 0x14211af50
// DebugText::GetCurrentLine   debugtext.cpp:510
namespace f4m_14211af60 {
struct Object_14211af60
{
    uint32_t DebugText_GetCurrentLine(int32_t index) const;

    uint8_t unk00[0x44];
    uint32_t values[1]; // 0x44
};

// Returns the value at the index.
uint32_t Object_14211af60::DebugText_GetCurrentLine(int32_t index) const
{
    return values[index];
}
}   // namespace f4m_14211af60

// @f4 0x14211af60
// DebugText::GetLineHeight   debugtext.cpp:517
namespace f4m_14211af70 {
struct Object_14211af70
{
    uint8_t unk00[0x40];
    uint32_t value; // 0x40
};

// Returns the 32-bit field at offset 0x40.
uint32_t DebugText_GetLineHeight(const Object_14211af70* object)
{
    return object->value;
}
}   // namespace f4m_14211af70

// @f4 0x14211af70
// DebugText::GetText   debugtext.cpp:527
namespace f4m_14211af80 {
// src: PC_PDB_2019 0x14211af80
struct DebugText
{
    uint8_t unk00[0x40];
    int base;         // 0x40
    uint32_t starts[0x3];    // 0x44
    int widths[0x4];    // 0x50
    const char* GetText(int32_t index, int line, int32_t offset);
};

const char* DebugText_GetDebugText(DebugText* self, float width, float offset, int64_t line);

const char* DebugText::GetText(int32_t index, int line, int32_t offset)
{
    float width = (float)this->widths[index];
    if (0 > offset)
        offset = this->starts[index] - (&this->base)[0];
    return DebugText_GetDebugText(this, width, (float)offset, (uint32_t)line);
}
}   // namespace f4m_14211af80

// @f4 0x14211bb00
// DebugText::SetColor   debugtext.cpp:267
namespace f4m_14211bb10 {
class NiColorA {
public:
    NiColorA(float red, float green, float blue, float alpha) : r(red), g(green), b(blue), a(alpha) {}
    float r, g, b, a;
};

union PackedRGBA {
    struct {
        unsigned char alpha, blue, green, red;
    } channels;
    unsigned short halves[2];
    uint32_t value;
};

extern "C" const PackedRGBA DAT_143867c40;

namespace Scaleform {
class String;
namespace Render {
class Color {
public:
    Color(unsigned int red, unsigned int green, unsigned int blue, unsigned int alpha)
    {
        channels.Red = static_cast<unsigned char>(red);
        channels.Green = static_cast<unsigned char>(green);
        channels.Blue = static_cast<unsigned char>(blue);
        channels.Alpha = static_cast<unsigned char>(alpha);
    }

    Color(const Color& other) : Raw(other.Raw) {}

private:
    union {
        uint32_t Raw;
        struct {
            unsigned char Blue, Green, Red, Alpha;
        } channels;
    };
};
}

namespace GFx {
class DrawText {
public:
    virtual ~DrawText();
    virtual void SetText(const String& text);
    virtual void SetText(const wchar_t* text, size_t length);
    virtual void SetText(const char* text, size_t length);
    virtual String GetText() const;
    virtual void SetHtmlText(const String& text);
    virtual void SetHtmlText(const wchar_t* text, size_t length);
    virtual void SetHtmlText(const char* text, size_t length);
    virtual String GetHtmlText() const;
    virtual void SetColor(Render::Color color, size_t begin, size_t end);
};
}
}

struct DebugTextData {
    char textState[0x2c];
    NiColorA color;
    Scaleform::GFx::DrawText* drawText;
};

class DebugText {
public:
    static void SetColor(DebugTextData& text, const NiColorA* color);
};

// src: PC_PDB_2019 0x14211bb10
void DebugText::SetColor(DebugTextData& text, const NiColorA* color)
{
    if (color) {
        text.color = *color;
    } else {
        const float normalize = 1.0f / 255.0f;
        text.color = NiColorA(static_cast<int>(DAT_143867c40.channels.red) * normalize,
                             static_cast<unsigned short>(DAT_143867c40.halves[1] & 0xFF) * normalize,
                             static_cast<int>(DAT_143867c40.channels.blue) * normalize,
                             static_cast<float>(DAT_143867c40.value & 0xFF) * normalize);
    }
    const float scale = 255.0f;
    const Scaleform::Render::Color packed(static_cast<unsigned int>(text.color.r * scale),
                                          static_cast<unsigned int>(text.color.g * scale),
                                          static_cast<unsigned int>(text.color.b * scale),
                                          static_cast<unsigned int>(text.color.a * scale));
    text.drawText->SetColor(packed, 0, size_t(-1));
}
}   // namespace f4m_14211bb10

// @f4 0x14211bc10
// DebugText::ClearFloatingText   debugtext.cpp:825
namespace f4m_14211bc20 {
extern "C" void DebugText_ClearFloatingText(void* self, uint32_t value);

struct Cls_14211bc20 {
    void** vtable;
    uint8_t unk08[0x20];
    void* ptr28;
};

extern "C" void DebugText_ClearFloatingText_2(Cls_14211bc20* self, uint32_t value)
{
    if (self == nullptr) {
        return;
    }
    void* result = reinterpret_cast<void*(*)(Cls_14211bc20*)>(self->vtable[4])(self);
    if (result == nullptr) {
        result = self->ptr28;
        if (result == nullptr) {
            return;
        }
    }
    DebugText_ClearFloatingText(result, value);
}
}   // namespace f4m_14211bc20

// @f4 0x14211bc60
// DebugText::ClearFloatingText   debugtext.cpp:844
namespace f4m_14211bc70 {
// src: PC_PDB_2019 0x14211bc70

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();
};

template <class T>
struct BSAutoLockReadLockPolicy {
    static void Lock(T& lock) { lock.LockForRead(); }
    static void Unlock(T& lock) { lock.UnlockRead(); }
};

struct ListNode {
    void* item;
    ListNode* next;
};

struct NodeVTable {
    void* reserved[2];
    ListNode* (*GetList)(void* self);
};

struct PrintData {
    NodeVTable* vtable;
    uint64_t reserved0[2];
    void* child;
    uint64_t reserved1[2];
    int height;
};

struct TargetVTable {
    void* reserved[61];
    void (*RemoveChild)(void* self, void* child);
};

class NiNode {
public:
    TargetVTable* vtable;
    uint64_t reserved[3];
    void* printData;
};

struct PrintDataArray {
    void** items;
    uint64_t reserved0;
    uint32_t count;
    uint32_t reserved1;
    BSReadWriteLock lock;
};

class DebugText {
public:
    static void ClearFloatingText(NiNode* apTarget, int aiHeight);
};

extern ListNode DebugTextExtraData_ms_RTTI;

// Walks a node chain looking for the sentinel; the sentinel test is at the
// head of the loop and the null test guards the back edge.
static inline bool ContainsSentinel(ListNode* node, ListNode* sentinel)
{
    do {
        if (node == sentinel)
            return true;
        node = node->next;
    } while (node);
    return false;
}

// Removes the floating-text entries whose node list contains the sentinel;
// a negative height removes all entries.
void DebugText::ClearFloatingText(NiNode* apTarget, int aiHeight)
{
    ListNode* const sentinel = &DebugTextExtraData_ms_RTTI;
    uint16_t index = 0;

    for (;;) {
        PrintDataArray* array = (PrintDataArray*)apTarget->printData;
        if (!array)
            return;

        uint32_t count;
        {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(array->lock);
            count = array->count;
        }
        if (index >= (uint16_t)count)
            return;

        PrintData* data;
        PrintDataArray* current = (PrintDataArray*)apTarget->printData;
        if (current) {
            BSAutoLock<BSReadWriteLock, BSAutoLockReadLockPolicy> guard(current->lock);
            data = (PrintData*)current->items[index];
        } else {
            data = 0;
        }
        ++index;
        if (!data)
            continue;

        ListNode* node = data->vtable->GetList(data);
        if (!node)
            continue;

        // Walk the list: test the sentinel at the head of the loop, advance at
        // the tail, and leave when the chain ends.
        if (!ContainsSentinel(node, sentinel))
            continue;

        if (aiHeight < 0) {
            apTarget->vtable->RemoveChild(apTarget, data->child);
            continue;
        }
        if (aiHeight != data->height)
            continue;
        apTarget->vtable->RemoveChild(apTarget, data->child);
        return;
    }
}
}   // namespace f4m_14211bc70

// @f4 0x14211bd80
// DebugText::AddFloatingText   debugtext.cpp:805
namespace f4m_14211bd90 {
class FUN_14211bd90_Object
{
public:
    virtual void Unk000();
    virtual void Unk001();
    virtual void Unk002();
    virtual void Unk003();    virtual void Stop(); // 0x20
};

// Reasoned: stops the object, if any; always returns false.
bool DebugText_AddFloatingText(FUN_14211bd90_Object* object)
{
    if (object)
        object->Stop();
    return false;
}
}   // namespace f4m_14211bd90

// @f4 0x14211bdb0
// DebugText::GetFloatingText   debugtext.cpp:882
namespace f4m_14211bdc0 {
struct SpinLock;
void BSReadWriteLock_LockForRead(SpinLock* lock);
void BSReadWriteLock_UnlockRead(SpinLock* lock);

struct SpinLock
{
    uint32_t ownerThread;
    uint32_t lockCount;
};

struct ReadScope
{
    SpinLock* lock;

    void Enter(SpinLock* lock)
    {
        this->lock = lock;
        BSReadWriteLock_LockForRead(lock);
    }

    void Leave()
    {
        if (lock)
            BSReadWriteLock_UnlockRead(lock);
    }
};

struct SceneType
{
    const char* name;
    const SceneType* base;
};

extern const SceneType DebugTextExtraData_ms_RTTI;

struct SceneChild
{
    virtual ~SceneChild();
    virtual void DeleteThis();
    virtual const SceneType* RuntimeType() const;

    uint32_t referenceCount;
    void* name;
    void* controller;
    void* parent;
    void* properties;
    uint32_t key;
    uint32_t value;

    bool IsType(const SceneType* expected) const
    {
        for (const SceneType* type = RuntimeType(); type; type = type->base)
        {
            if (type == expected)
                return true;
        }
        return false;
    }
};

struct ChildList
{
    SceneChild** entries;
    size_t capacity;
    uint32_t count;
    uint32_t allocationFlags;
    SpinLock lock;
};

struct SceneParent
{
    void* dispatch;
    void* name;
    void* controller;
    void* parent;
    ChildList* children;

    uint32_t ChildCount() const
    {
        ChildList* list = children;
        if (!list)
            return 0;
        ReadScope scope;
        scope.Enter(&list->lock);
        const uint32_t count = list->count;
        scope.Leave();
        return count;
    }

    SceneChild* ChildAt(uint16_t index) const
    {
        ChildList* list = children;
        if (list)
        {
            ReadScope scope;
            scope.Enter(&list->lock);
            SceneChild* child = list->entries[index];
            scope.Leave();
            return child;
        }
        return 0;
    }
};

SceneChild* DebugText_GetFloatingText(const SceneParent* parent, const void* searchContext, uint32_t key, uint32_t* value)
{
    if (!parent)
        return 0;

    uint16_t index = 0;
    SceneChild* result = 0;
    while (index < static_cast<uint16_t>(parent->ChildCount()))
    {
        SceneChild* child = parent->ChildAt(index);
        ++index;
        if (child && child->IsType(&DebugTextExtraData_ms_RTTI))
        {
            *value = child->value;
            result = child;
            if (key == child->key)
                break;
            result = 0;
        }
    }
    return result;
}
}   // namespace f4m_14211bdc0

// @f4 0x14211c250
// BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>::ForEach<<lambda_dd3fcfe441d15cffc82351d2fef0babf> >   bstarray.h:700
namespace f4m_14211c260 {
struct Item;
struct Context;

uint32_t lambda_dd3fcfe4_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_dd3fcfe4_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_14211c260

// @f4 0x14211c2c0
// BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>::BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_14211c2d0 {
// The allocator and the count are built by their own constructors, which the
// shared headers do not declare yet: they are called by placeholder.
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self);
void BSTArrayBase_ctor(BSTArrayBase* self);

// A record's dynamic array: the heap allocator first, its count at 0x10.
struct RecordArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

// Builds the allocator and the count of the array inside a record.
RecordArray* BSTArray_ctor(RecordArray* self)
{
    BSTArrayHeapAllocator_ctor(&self->allocator);
    BSTArrayBase_ctor(&self->count);
    return self;
}
}   // namespace f4m_14211c2d0

// @f4 0x14211c330
// Scaleform::Render::Color::Color   render_color.h:163
namespace f4m_14211c340 {
// Render_Color_ctor: returns its first register argument unchanged.
uint64_t Render_Color_ctor(uint64_t value)
{
    return value;
}
}   // namespace f4m_14211c340

// @f4 0x14211c490
// Scaleform::GFx::DrawTextManager::TextParams::TextParams
namespace f4m_14211c4a0 {
struct PropertyRecordStorage
{
    unsigned int identifier;
    unsigned int index;
    unsigned int type;
    unsigned int attributes;
    unsigned int count;
    unsigned int state;
    unsigned __int64 reference;
    unsigned char enabled;
    unsigned char visible;
    unsigned char active;
};

extern void Scaleform_String_ctor(unsigned __int64* destination, const unsigned __int64* source);

// src: reasoned name; copies property fields, its retained reference and three byte flags.
PropertyRecordStorage* CopyPropertyRecordStorage(
    PropertyRecordStorage* destination, const PropertyRecordStorage* source)
{
    destination->identifier = source->identifier;
    destination->index = source->index;
    destination->type = source->type;
    destination->attributes = source->attributes;
    destination->count = source->count;
    Scaleform_String_ctor(&destination->reference, &source->reference);
    destination->enabled = source->enabled;
    destination->visible = source->visible;
    destination->active = source->active;
    return destination;
}
}   // namespace f4m_14211c4a0

// @f4 0x14211c4f0
// BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>::~BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_14211c500 {
struct DebugText_sPrintData;  // DebugText::sPrintData
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<DebugText::sPrintData*, BSTArrayHeapAllocator>
struct DebugText_sPrintDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void DebugText_sPrintDataPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_14211c500

// @f4 0x14211c710
// DebugText::`scalar deleting destructor'
namespace f4m_14211c720 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class DebugText;

void DebugText_dtor(DebugText* object);  // DebugText's destructor

// src: RTTI (slot 0 of DebugText's vtable, .?AVDebugText@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(DebugText* object, unsigned int flags)
{
    DebugText_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14211c720

// @f4 0x14211c770
// DebugTextData::`scalar deleting destructor'
namespace f4m_14211c780 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void DebugTextData_dtor(void*, int);

void* DebugTextData_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    DebugTextData_dtor(apArg1, apArg2);
    if ((apArg2 & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg1, 0);
    }
    return apArg1;
}
}   // namespace f4m_14211c780

// @f4 0x14211c7d0
// IDebugText::`scalar deleting destructor'
namespace f4m_14211c7e0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVIDebugText@@)
class IDebugText {
public:
    virtual ~IDebugText() {}
};

// src: RTTI (slot 0 of IDebugText's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(IDebugText* object, unsigned int flags)
{
    object->IDebugText::~IDebugText();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_14211c7e0

// @f4 0x14211c820
// BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_14211c830 {
// The same machine code as BSTArray<BSTEventSink<AnimationDataCleanupEvent>*,BSTArrayHeapAllocator>::Add(BSTEventSink<AnimationDataCleanupEvent>*&) (0x14002e2d0); the declarations below are named after that copy's types.

struct BSTEventSinkAnimationDataCleanupEvent;  // BSTEventSink<AnimationDataCleanupEvent>

// BSTArray<BSTEventSink<AnimationDataCleanupEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkAnimationDataCleanupEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item);  // Add  // src: modding community (Buffout 4 PDB)
};

// Appends a copy of item, growing the block when it is full; returns its index, or -1 when it could not grow.
uint32_t BSTEventSinkAnimationDataCleanupEventPtrArray::BSTArray_Add(BSTEventSinkAnimationDataCleanupEvent* const& item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = AddUninitialized(allocator, capacity, sizeof(BSTEventSinkAnimationDataCleanupEvent*));
    if (index != (uint32_t)-1) {
        new (&static_cast<BSTEventSinkAnimationDataCleanupEvent**>(data)[index]) BSTEventSinkAnimationDataCleanupEvent*(item);
    }
    return index;
}
}   // namespace f4m_14211c830

// @f4 0x14211c880
// BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_14211c890 {
struct DebugText_sPrintData;  // DebugText::sPrintData

// BSTArray<DebugText::sPrintData*, BSTArrayHeapAllocator>
struct DebugText_sPrintDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t DebugText_sPrintDataPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(DebugText_sPrintData*));
}
}   // namespace f4m_14211c890

// @f4 0x14211c8c0
// BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_14211c8d0 {
struct DebugText_sPrintData;  // DebugText::sPrintData

// BSTArray<DebugText::sPrintData*, BSTArrayHeapAllocator>
struct DebugText_sPrintDataPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void DebugText_sPrintDataPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_14211c8d0

// @f4 0x14211c8f0
// DFALL<NiTListItem<DebugTextData *> >::Deallocate   nitdefaultallocator.h:34
namespace f4m_14211c900 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void DFALL_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_14211c900

// @f4 0x14211c930
// NiTPointerListBase<DFALL<NiTListItem<DebugTextData *> >,DebugTextData *>::DeleteItem   nitpointerlistbase.inl:50
namespace f4m_14211c940 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_14049c970_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
};

extern "C" void NiTPointerListBase_DeleteItem(void* self, FUN_14049c970_Struct* ptr)
{
    ptr->unk10 = 0;
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, ptr, false);
}
}   // namespace f4m_14211c940

// @f4 0x14211c9f0
// NiTPointerListBase<DFALL<NiTListItem<DebugTextData *> >,DebugTextData *>::Remove   nitpointerlistbase.inl:323
namespace f4m_14211ca00 {
struct DebugTextData;

typedef void* NiTListIterator;

template <class T>
class NiTListItem
{
public:
    NiTListItem* m_pkNext;      // 0x00
    NiTListItem* m_pkPrev;      // 0x08
    T m_element;                // 0x10
};

template <class T> class DFALL {};

template <class TheAllocator, class T>
class NiTPointerListBase
{
public:
    T Remove(const T& element);
    T RemovePos(NiTListIterator& kPos);

    NiTListIterator GetHeadPos() const { return m_pkHead; }
    T& GetNext(NiTListIterator& kPos) const
    {
        T& element = ((NiTListItem<T>*)kPos)->m_element;
        kPos = ((NiTListItem<T>*)kPos)->m_pkNext;
        return element;
    }
    NiTListIterator FindPos(const T& element, NiTListIterator kStart = 0) const
    {
        if (kStart == 0)
            kStart = GetHeadPos();
        while (kStart)
        {
            NiTListIterator kPos = kStart;
            if (element == GetNext(kStart))
                return kPos;
        }
        return 0;
    }

    NiTListItem<T>* m_pkHead;
};

typedef NiTPointerListBase<DFALL<NiTListItem<DebugTextData*> >, DebugTextData*> DebugTextList;

// src: PC_PDB_2019 0x14211ca00
template <>
DebugTextData* DebugTextList::Remove(DebugTextData* const& element)
{
    NiTListIterator kPos = FindPos(element);
    return kPos ? RemovePos(kPos) : element;
}
}   // namespace f4m_14211ca00

// @f4 0x14211ca40
// NiTPointerListBase<DFALL<NiTListItem<DebugTextData *> >,DebugTextData *>::RemoveAll   nitpointerlistbase.inl:16
namespace f4m_14211ca50 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

struct Node_14211ca50 {
    Node_14211ca50* next;
    uint8_t unk08[8];
    void* unk10;
};

struct List_14211ca50 {
    Node_14211ca50* head;
    void* unk08;
    uint32_t count;
};

void NiTPointerListBase_RemoveAll(List_14211ca50* list)
{
    Node_14211ca50* next = list->head;
    while (next)
    {
        Node_14211ca50* node = next;
        next = next->next;
        node->unk10 = 0;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        DAT_1438cc980.Deallocate(node, false);
    }
    list->count = 0;
    list->head = 0;
    list->unk08 = 0;
}
}   // namespace f4m_14211ca50

// @f4 0x14211cac0
// NiTPointerListBase<DFALL<NiTListItem<DebugTextData *> >,DebugTextData *>::RemoveHead   nitpointerlistbase.inl:100
namespace f4m_14211cad0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14211cad0 {
    Node_14211cad0* next;
    Node_14211cad0* prev;
    uint64_t unk10;
};

struct List_14211cad0 {
    Node_14211cad0* head;
    Node_14211cad0* tail;
    uint32_t count;
};

extern "C" void* NiTPointerListBase_RemoveHead(List_14211cad0* self)
{
    Node_14211cad0* node = self->head;
    Node_14211cad0* next = node->next;
    self->head = next;
    if (next != nullptr) {
        next->prev = nullptr;
    } else {
        self->tail = nullptr;
    }
    void* result = reinterpret_cast<void*>(node->unk10);
    node->unk10 = 0;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    --self->count;
    return result;
}
}   // namespace f4m_14211cad0

// @f4 0x14211cb40
// NiTPointerListBase<DFALL<NiTListItem<DebugTextData *> >,DebugTextData *>::RemovePos   nitpointerlistbase.inl:148
namespace f4m_14211cb50 {
extern char DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(void* manager, int* state);

struct Node_14211cb50
{
    Node_14211cb50* next;       // 0x00
    Node_14211cb50* prev;       // 0x08
    void* value;                // 0x10
};

struct List_14211cb50
{
    Node_14211cb50* head;       // 0x00
    Node_14211cb50* tail;       // 0x08
    int count;                  // 0x10

    void* NiTPointerListBase_RemovePos(Node_14211cb50** it);
};

void* NiTPointerListBase_RemoveHead(List_14211cb50* list, Node_14211cb50** it);
void* NiTPointerListBase_RemoveTail(List_14211cb50* list, Node_14211cb50** it);

static void FreeNode_14211cb50(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ((MemoryManager*)&DAT_1438cc980)->Deallocate(memory, false);
}

void* List_14211cb50::NiTPointerListBase_RemovePos(Node_14211cb50** it)
{
    Node_14211cb50* node = *it;
    if (node == head)
    {
        *it = node->next;
        return NiTPointerListBase_RemoveHead(this, it);
    }
    if (node == tail)
    {
        *it = 0;
        return NiTPointerListBase_RemoveTail(this, it);
    }
    Node_14211cb50* prev = node->prev;
    Node_14211cb50* next = node->next;
    *it = next;
    if (prev)
        prev->next = next;
    if (next)
        next->prev = prev;
    void* value = node->value;
    node->value = 0;
    FreeNode_14211cb50(node);
    --count;
    return value;
}
}   // namespace f4m_14211cb50

// @f4 0x14211cc00
// NiTPointerListBase<DFALL<NiTListItem<DebugTextData *> >,DebugTextData *>::RemoveTail   nitpointerlistbase.inl:124
namespace f4m_14211cc10 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Node_14211cc10 {
    Node_14211cc10* prev;
    Node_14211cc10* next;
    void* unk10;
};

struct List_14211cc10 {
    Node_14211cc10* head;
    Node_14211cc10* tail;
    uint32_t count;
};

extern "C" void* NiTPointerListBase_RemoveTail(List_14211cc10* self)
{
    Node_14211cc10* node = self->tail;
    Node_14211cc10* next = node->next;
    self->tail = next;
    if (next != nullptr) {
        next->prev = nullptr;
    } else {
        self->head = nullptr;
    }
    void* result = node->unk10;
    node->unk10 = nullptr;
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(&DAT_1438cc980, node, false);
    --self->count;
    return result;
}
}   // namespace f4m_14211cc10

// @f4 0x14211ccb0
// DebugText::SetCurrentLine   debugtext.h:104
namespace f4m_14211ccc0 {
// src: reasoned - assigns an indexed 32-bit slot after seventeen leading slots.
void SetIndexedDword(unsigned int* values, int index, unsigned int value)
{
    values[static_cast<__int64>(index) + 17] = value;
}
}   // namespace f4m_14211ccc0

// @f4 0x14211ccc0
// Scaleform::Render::Color::SetRGBAFloat   render_color.h:493
namespace f4m_14211ccd0 {
struct Object;

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
	unsigned char u3;
};



void Render_Color_SetRGBAFloat(Object* apThis, float afArg1, float afArg2, float afArg3, float afArg4)
{
	apThis->u2 = (unsigned char)((__int64)(afArg1 * 255.0f));
	apThis->u1 = (unsigned char)((__int64)(afArg2 * 255.0f));
	apThis->u0 = (unsigned char)((__int64)(afArg3 * 255.0f));
	apThis->u3 = (unsigned char)((__int64)(afArg4 * 255.0f));
}
}   // namespace f4m_14211ccd0

// @f4 0x14211cd00
// Scaleform::Render::Color::SetRGBFloat   render_color.h:499
namespace f4m_14211cd10 {
struct Object;

struct Object
{
	unsigned char u0;
	unsigned char u1;
	unsigned char u2;
};



void Render_Color_SetRGBFloat(Object* apThis, float afArg1, float afArg2, float afArg3)
{
	apThis->u2 = (unsigned char)((__int64)(afArg1 * 255.0f));
	apThis->u1 = (unsigned char)((__int64)(afArg2 * 255.0f));
	apThis->u0 = (unsigned char)((__int64)(afArg3 * 255.0f));
}
}   // namespace f4m_14211cd10

// @f4 0x14211cd30
// Scaleform::Render::Rect<float>::SetTopLeft   render_types2d.h:422
namespace f4m_14211cd40 {
// src: REASONED copies the observed fields in order.
void CopyDword0To0And4To4(uint32_t* dest, const uint32_t* src) {
    dest[0] = src[0];
    dest[1] = src[1];
}
}   // namespace f4m_14211cd40

// @f4 0x14211cd40
// BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>::begin   bstarray.inl:286
namespace f4m_14211cd50 {
// Copies a value or zero into the output slot depending on a flag. // src: reasoned name

struct Source_14211cd50 {
    void* value;
    int unused08;
    int unused0c;
    int flag;
};

void* BSTArray_begin(Source_14211cd50* self, void* out)
{
    if (self->flag == 0)
        *(void**)out = 0;
    else
        *(void**)out = self->value;
    return out;
}
}   // namespace f4m_14211cd50

// @f4 0x14211cd60
// BSTArray<DebugText::sPrintData *,BSTArrayHeapAllocator>::end   bstarray.inl:308
namespace f4m_14211cd70 {
struct SourceStruct {
    uint64_t unk_0x00;
    uint64_t unk_0x08;
    uint32_t unk_0x10;
    uint32_t unk_0x14;
};

extern "C" uint64_t* BSTArray_end(SourceStruct* self, uint64_t* dest) {
    uint32_t count = self->unk_0x10;

    if (count == 0) {
        *dest = 0;
    } else {
        uint64_t vtable_ptr = *reinterpret_cast<uint64_t*>(self);
        uint64_t offset = static_cast<uint64_t>(count) * 8;
        *dest = vtable_ptr + offset;
    }

    return dest;
}
}   // namespace f4m_14211cd70

// @f4 0x142b15b90
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   setting.h:345
namespace f4m_142b15ba0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142b15ba0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142b15ba0

// @f4 0x142b15be0
// `dynamic initializer for 'DebugTextExtraData::ms_RTTI''   debugtext.cpp:53
namespace f4m_142b15bf0 {
struct TypeRegistration;
struct TypeInfo;
extern TypeRegistration DebugTextExtraData_ms_RTTI;
extern TypeInfo NiExtraData_ms_RTTI;
void NiRTTI_ctor(TypeRegistration* registration, const char* name, TypeInfo* info);

// Registers the DebugTextExtraData type by name.  src: STRING "DebugTextExtraData"
void init_ms_RTTI()
{
    NiRTTI_ctor(&DebugTextExtraData_ms_RTTI, "DebugTextExtraData", &NiExtraData_ms_RTTI);
}
}   // namespace f4m_142b15bf0

// @f4 0x142b15d10
// `anonymous namespace'::`dynamic initializer for 'pDebugTextList''   debugtext.cpp:79
namespace f4m_142b15d20 {
extern unsigned char DAT_146578a30[];
void DebugTextData_ctor(void*);
void atexit_f(void (*)());
void destroy_pDebugTextList();

void init_pDebugTextList()
{
    void* cur = DAT_146578a30;
    int cur2 = 0xc7;
    do
    {
        DebugTextData_ctor(cur);
        cur = (uint8_t*)cur + 0x48;
        cur2 = cur2 - 1;
    } while ((cur2) >= 0);
    atexit_f(destroy_pDebugTextList);
}
}   // namespace f4m_142b15d20

// @f4 0x142c015f0
// `anonymous namespace'::`dynamic atexit destructor for 'pDebugTextList''
namespace f4m_142c01600 {
struct Element_142c01600 {
    char data[0x48];
};
extern Element_142c01600 DAT_146578a30[200];
void DebugTextData_dtor(Element_142c01600* element);  // destroys one element

// Destroys the 200 elements of the global array at 0x146578a30 at exit, last first.
void destroy_pDebugTextList()
{
    Element_142c01600* element = DAT_146578a30 + 200;
    int count = 199;
    do {
        --element;
        DebugTextData_dtor(element);
    } while (--count >= 0);
}
}   // namespace f4m_142c01600
