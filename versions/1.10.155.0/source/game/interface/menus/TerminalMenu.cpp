#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include <intrin.h>
#include "BSFixedString.h"
#include <string.h>
#include "BSScrapArray.h"
#include <new>
#include <cstdint>
#include "BSTArray_inst.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include <wchar.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140bc6cc0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bc6cd0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bc6cd0

// @f4 0x140bc6d10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bc6d20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bc6d20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bc6d20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bc6d20* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140bc6d20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140bc6d20** item)
{
    EntryManager140bc6d20* manager = DAT_1458cd0a0;
    Entry140bc6d20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bc6d20

// @f4 0x140bc6d60
// <lambda_c8d06e015735b6724992dc1d14c63e91>::operator()   bgsbasealias.h:166
namespace f4m_140bc6d70 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_c8d06e01_op_call: notify the optional object, then report success.
int lambda_c8d06e01_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140bc6d70

// @f4 0x140bc6d90
// <lambda_c8d06e015735b6724992dc1d14c63e91>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140bc6da0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_c8d06e01(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140bc6da0

// @f4 0x140bc70b0
// TerminalMenu::~TerminalMenu   terminalmenu.cpp:1356
namespace f4m_140bc70c0 {
// src: PC_PDB_2019 0x140bc70c0

class BSFixedString {
public:
    const char* data;
};

class ScaleformValue {
public:
    void* object;
    uint32_t flags;
    uint8_t pad0c[4];
    void* unk10;
    uint8_t unk18[8];
};

class IntrusiveHandle {
public:
    virtual void release(int flags) = 0;
    volatile long refCount;
    uint8_t pad0c[4];
    uint32_t state;
    void* payload;
};

class MaskedObject {
public:
    void** vtable;
    volatile long refCount;
};

class GlobalHolder {
public:
    uint8_t pad00[0x20];
    MaskedObject object;
};

class Renderer;

class SWFToCodeFunctionHandler {
public:
    virtual void handlerFn0();
    void* pad08;
};

class BSInputEventUser {
public:
    virtual void inputFn0();
};

class GameMenuBase : public SWFToCodeFunctionHandler, public BSInputEventUser {
protected:
    virtual ~GameMenuBase() throw();
    uint8_t pad18[0x30];
};

class TerminalMenu : public GameMenuBase {
public:
    virtual ~TerminalMenu() throw();

    BSFixedString menuName;                 // 0x48
    uint8_t pad50[0x90];
    ScaleformValue values[6];               // 0xe0
    BSTArrayHeapAllocator alloc1a0;
    BSTArrayBase base1b0;
    uint8_t culled1b8[0x18];
    BSTArrayHeapAllocator alloc1d0;
    BSTArrayBase base1e0;
    uint8_t map1e8[0x30];
    IntrusiveHandle* handle;                // 0x218
    uint8_t display220[8];
};

extern void* DAT_1459da210;
extern GlobalHolder* TerminalMenuUtils_spTerminalRef;
extern void* TerminalMenuUtils_pDefaultTerminalObj;
extern void* TerminalMenuUtils_pTerminalObj;
extern uint32_t DAT_145a68e68;
extern void* DAT_145a68e70;
extern ScaleformValue HackingGame_TerminalMenuObj;
extern void* TerminalMenuUtils_pHolotapeMovie;
extern void* DAT_1458d0ac8;

extern "C" void ControlMap_PopInputContext(void*, uint32_t);
extern "C" void* HUDMode_QTerminalMode();
extern "C" void SendHUDMessage_PopHudMode(void*);
extern "C" Renderer* Interface3D_Renderer_GetByName(const BSFixedString&);
extern "C" void Interface3D_Renderer_Release(Renderer*);
extern "C" const BSFixedString& InterfaceStrings_QTerminalMenu();
extern "C" const BSFixedString& InterfaceStrings_QTerminalRenderOverride();
extern "C" const BSFixedString& InterfaceStrings_QPipboyMenu();
extern "C" void BSUIMessageData_SendUIStringBoolMessage(const BSFixedString&, uint32_t, const BSFixedString&, bool);
extern "C" void Value_ObjectInterface_ObjectRelease(void*, ScaleformValue*, void*);
extern "C" void GFx_Movie_Release(void*);
extern "C" void UIMessageQueue_AddMessage(void*, const BSFixedString&, uint32_t);
extern "C" BSFixedString* BSFixedString_ctor(BSFixedString*, const char*);
extern "C" void BSFixedString_dtor(BSFixedString*);
extern "C" void BSScaleformExternalTexture_dtor(void*);
extern "C" void BSTScatterTableBase_dtor(void*);
extern "C" void BSTArray_dtor(void*);
extern "C" void BSTArrayBase_dtor(BSTArrayBase*);
extern "C" void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);
extern "C" void GameMenuBase_dtor(TerminalMenu*);

static inline void ReleaseHandle(IntrusiveHandle* handle, int flags)
{
    if (handle && _InterlockedDecrement(&handle->refCount) == 0)
        handle->release(flags);
}

static inline void DestroyArray(BSTArrayHeapAllocator* allocator, BSTArrayBase* base)
{
    if (allocator->data) {
        allocator->Deallocate();
        base->size = 0;
    }
    BSTArrayBase_dtor(base);
    BSTArrayHeapAllocator_dtor(allocator);
}

static inline void DestroyArrayDerived(BSTArrayHeapAllocator* allocator)
{
    BSTArrayBase* base = (BSTArrayBase*)((char*)allocator + 0x10);
    if (allocator->data) {
        allocator->Deallocate();
        base->size = 0;
    }
    BSTArrayBase_dtor(base);
    BSTArrayHeapAllocator_dtor(allocator);
}

TerminalMenu::~TerminalMenu()
{
    int32_t negativeOne = -1;

    IntrusiveHandle* first = this->handle;
    first->state = (uint32_t)negativeOne;
    first->payload = 0;
    IntrusiveHandle* handle = this->handle;
    if (handle) {
        this->handle = 0;
        if (_InterlockedDecrement(&handle->refCount) == 0)
            handle->release((int)(negativeOne + 2));
    }

    ControlMap_PopInputContext(DAT_1459da210, 3);
    SendHUDMessage_PopHudMode(HUDMode_QTerminalMode());

    GlobalHolder* holder = TerminalMenuUtils_spTerminalRef;
    if (holder) {
        TerminalMenuUtils_spTerminalRef = 0;
        MaskedObject* object = &holder->object;
        long oldValue = _InterlockedExchangeAdd(&object->refCount, (long)negativeOne);
        if (((oldValue - 1) & 0x3ff) == 0)
            ((void (*)(MaskedObject*))object->vtable[1])(object);
    }

    TerminalMenuUtils_pDefaultTerminalObj = 0;
    TerminalMenuUtils_pTerminalObj = 0;

    Renderer* renderer = Interface3D_Renderer_GetByName(this->menuName);
    if (renderer && this->menuName.data == InterfaceStrings_QTerminalMenu().data) {
        Interface3D_Renderer_Release(renderer);
    } else {
        const BSFixedString& overrideName = InterfaceStrings_QTerminalRenderOverride();
        const BSFixedString& pipboyName = InterfaceStrings_QPipboyMenu();
        BSUIMessageData_SendUIStringBoolMessage(pipboyName, 0, overrideName, false);
    }

    uint8_t globalBit = (uint8_t)(DAT_145a68e68 >> 6);
    if (globalBit & 1) {
        Value_ObjectInterface_ObjectRelease(HackingGame_TerminalMenuObj.object, &HackingGame_TerminalMenuObj, DAT_145a68e70);
        HackingGame_TerminalMenuObj.object = 0;
    }

    void* pending = TerminalMenuUtils_pHolotapeMovie;
    DAT_145a68e68 = 0;
    if (pending)
        GFx_Movie_Release(pending);
    TerminalMenuUtils_pHolotapeMovie = 0;

    void* queue = DAT_1458d0ac8;
    BSFixedString buttons;
    BSFixedString* result = BSFixedString_ctor(&buttons, "TerminalMenuButtons");
    UIMessageQueue_AddMessage(queue, *result, 3);
    BSFixedString_dtor(&buttons);

    BSScaleformExternalTexture_dtor((void*)((char*)this + 0x220));
    ReleaseHandle(this->handle, 1);

    BSTScatterTableBase_dtor((void*)((char*)this + 0x1f0));
    DestroyArray(&this->alloc1d0, &this->base1e0);

    BSTArray_dtor((void*)((char*)this + 0x1b8));
    DestroyArrayDerived(&this->alloc1a0);

    int index = 5;
    ScaleformValue* value = this->values + 6;
    do {
        uint32_t flags = (value - 1)->flags;
        --value;
        uint8_t bit = (uint8_t)(flags >> 6);
        if (bit & 1) {
            Value_ObjectInterface_ObjectRelease(value->object, value, value->unk10);
            value->object = 0;
        }
        --index;
        value->flags = 0;
    } while (index >= 0);
}
}   // namespace f4m_140bc70c0

// @f4 0x140bc7330
// TerminalMenu::MapCodeObjectFunctions   terminalmenu.cpp:1384
namespace f4m_140bc7340 {
struct TerminalMenu;

void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(TerminalMenu* menu, const char* name, int index);

void TerminalMenu_MapCodeObjectFunctions(TerminalMenu* menu)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "RegisterTerminalElements", 0);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "PlaySound", 1);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ActivateScrollSound", 2);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "OnMenuItemSelect", 3);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetHackingBoardCharWidth", 4);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetHackingBoardCharHeight", 5);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetDisplayImageTextureName", 6);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "SelectHackingWord", 7);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "ValidateHackingWord", 8);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetStartingListPosition", 9);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetNumGuesses", 11);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "GetDisplayRate", 12);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(menu, "HolotapeActivate", 13);
}
}   // namespace f4m_140bc7340

// @f4 0x140bc93d0
// TerminalMenu::SetElementVisibility   terminalmenu.cpp:2132
namespace f4m_140bc93e0 {
// src: PC_PDB_2019 0x140bc93e0 (function name, parameters and the local)
// src: PDB 1.10.155 (class, struct, enumeration, member and layout of the stand-in types; untouched ranges are gaps named by their offset)

namespace Scaleform
{
    namespace Render
    {
        // src: PDB 1.10.155 (enumeration)
        enum EdgeAAMode
        {
        };

        // src: PDB 1.10.155 (class template, the matrix data; the floats are 16-byte aligned)
        template <class T>
        class Matrix3x4Data
        {
        public:
            T M[3][4];
        };

        // src: PDB 1.10.155 (the float specialization: the rows are 16-byte aligned)
        template <>
        class Matrix3x4Data<float>
        {
        public:
            __declspec(align(16)) float M[3][4];
        };

        // src: PDB 1.10.155 (class template, base, the default constructor, Clear and SetIdentity). Written after the
        // Scaleform GFx 4.3 source, in our own words.
        template <class T>
        class Matrix3x4 : public Matrix3x4Data<T>
        {
        public:
            using Matrix3x4Data<T>::M;

            Matrix3x4() { SetIdentity(); }

            void Clear()
            {
                for (int aiRow = 0; aiRow < 3; ++aiRow)
                {
                    for (int aiColumn = 0; aiColumn < 4; ++aiColumn)
                        M[aiRow][aiColumn] = 0;
                }
            }

            void SetIdentity()
            {
                Clear();

                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
            }
        };

        // src: PDB 1.10.155 (class template, the matrix data; the floats are 16-byte aligned)
        template <class T>
        class Matrix4x4Data
        {
        public:
            T M[4][4];
        };

        // src: PDB 1.10.155 (the float specialization: the rows are 16-byte aligned)
        template <>
        class Matrix4x4Data<float>
        {
        public:
            __declspec(align(16)) float M[4][4];
        };

        // src: PDB 1.10.155 (class template, base, the default constructor, Clear and SetIdentity). Written after the
        // Scaleform GFx 4.3 source, in our own words.
        template <class T>
        class Matrix4x4 : public Matrix4x4Data<T>
        {
        public:
            using Matrix4x4Data<T>::M;

            Matrix4x4() { SetIdentity(); }

            void Clear()
            {
                for (int aiRow = 0; aiRow < 4; ++aiRow)
                {
                    for (int aiColumn = 0; aiColumn < 4; ++aiColumn)
                        M[aiRow][aiColumn] = 0;
                }
            }

            void SetIdentity()
            {
                Clear();

                M[0][0] = 1;
                M[1][1] = 1;
                M[2][2] = 1;
                M[3][3] = 1;
            }
        };    }

    namespace GFx
    {
        // src: PDB 1.10.155 (class Value: the script value, its nested DisplayInfo and ObjectInterface, and the layout)
        class Value
        {
        public:
            // src: PDB 1.10.155 (class: the display properties, the default constructor and SetVisible; the library forces
            // SetVisible and its flag setter inline). Written after the Scaleform GFx 4.3 source, in our own words.
            class DisplayInfo
            {
            public:
                enum Flags
                {
                    V_visible = 0x40
                };

                DisplayInfo() : VarsSet(0) {}

                __forceinline void SetVisible(bool abVisible)
                {
                    SetFlags(V_visible);
                    Visible = abVisible;
                }

            private:
                double X;
                double Y;
                double Rotation;
                double XScale;
                double YScale;
                double Alpha;
                double Z;
                double XRotation;
                double YRotation;
                double ZScale;
                double FOV;
                Render::Matrix3x4<float> ViewMatrix3D;
                Render::Matrix4x4<float> ProjectionMatrix3D;
                Render::EdgeAAMode EdgeAAMode;
                unsigned short VarsSet;
                bool Visible;

                __forceinline void SetFlags(unsigned int auiFlags) { VarsSet |= auiFlags; }
            };

        protected:
            // src: PDB 1.10.155 (class: the two display-info calls)
            class ObjectInterface
            {
            public:
                // src: PC_PDB_2019 0x1420a5240
                bool GetDisplayInfo(void* apData, DisplayInfo* apInfo) const;
                // src: PC_PDB_2019 0x1420ceef0
                bool SetDisplayInfo(void* apData, const DisplayInfo& arInfo);
            };

        public:
            // src: PDB 1.10.155 (the wrappers, forced inline by the library)
            __forceinline bool GetDisplayInfo(DisplayInfo* apInfo) const
            {
                return pObjectInterface->GetDisplayInfo(mValue.pData, apInfo);
            }

            __forceinline bool SetDisplayInfo(const DisplayInfo& arInfo)
            {
                return pObjectInterface->SetDisplayInfo(mValue.pData, arInfo);
            }

        protected:
            ObjectInterface* pObjectInterface;

            union ValueUnion
            {
                long IValue;
                unsigned long UIValue;
                double NValue;
                bool BValue;
                const char* pString;
                const char** pStringManaged;
                const wchar_t* pStringW;
                void* pData;
            };

            enum ValueType
            {
                VT_Undefined = 0x00
            };

            ValueType Type;
            unsigned char unknown00c[0x4];
            ValueUnion mValue;
            unsigned __int64 DataAux;
        };
    }
}

// src: PDB 1.10.155 (class: the base; the size, 0xE0)
class GameMenuBase
{
public:
    unsigned char unknown000[0xe0];
};

// src: PC_PDB_2019 0x140bc93e0; src: PDB 1.10.155 (class, base, the nested enumeration and member; the size, 0x268)
class TerminalMenu : public GameMenuBase
{
public:
    enum Element
    {
        TME_HEADER_TEXT = 0,
        TME_WELCOME_TEXT = 1,
        TME_DISPLAY_TEXT = 2,
        TME_RESPONSE_TEXT = 3,
        TME_MENUITEM_LIST = 4,
        TME_DISPLAY_IMAGE = 5,
        TME_NUM_ELEMENTS = 6
    };

    void SetElementVisibility(Element aeElement, bool abVisible);

private:
    Scaleform::GFx::Value gfxMenuElements[6]; // E0
    unsigned char unknown1a0[0xc8];
};

void TerminalMenu::SetElementVisibility(Element aeElement, bool abVisible)
{
    Scaleform::GFx::Value::DisplayInfo disp;
    gfxMenuElements[aeElement].GetDisplayInfo(&disp);
    disp.SetVisible(abVisible);
    gfxMenuElements[aeElement].SetDisplayInfo(disp);
}
}   // namespace f4m_140bc93e0

// @f4 0x140bc95a0
// TerminalMenu::SetWelcomeText   terminalmenu.cpp:2152
namespace f4m_140bc95b0 {
struct BGSNote;
struct ExtraDataList;
struct ExtraTextDisplayData;

struct BSString
{
    char* pString;
    uint16_t sLen;
    uint16_t sMaxLen;
};

struct BGSTerminal
{
    char unk00[0x1d8];
    BSString WelcomeText;
};

struct DataHolder
{
    char unk00[0xa40];
    BGSNote* pCurrHolotape;
};

struct GlobalObject
{
    char unk00[0xe0];
    BGSTerminal* pObjectReference;
    char unke8[0x18];
    ExtraDataList* pExtraList;
};

struct GFxValue
{
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk0c;
    const char* pString;

    bool IsStringManaged() const;
};

inline bool GFxValue::IsStringManaged() const
{
    return ((Type >> 6) & 1) != 0;
}

struct AutoScrapBuffer
{
    char* pPtr;
};

struct TerminalMenu
{
    char unk00[0x20];
    void* pObjectInterface;
    uint32_t Type;
    uint32_t unk2c;
    void* pStringManaged;
    void SetWelcomeText();
};

extern "C" {
extern BGSTerminal* TerminalMenuUtils_pDefaultTerminalObj;
struct GlobalRef
{
    GlobalObject* m_pObject;
};
extern GlobalRef TerminalMenuUtils_spTerminalRef;
extern DataHolder* pPlayer;
extern const char DAT_142c4bb83[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

void MemoryManager_AutoScrapBuffer_ctor(AutoScrapBuffer*, uint64_t, uint64_t);
void MemoryManager_AutoScrapBuffer_dtor(AutoScrapBuffer*);
void MemoryManager_UpdateInitState(void*, unsigned int*);
void MemoryManager_Deallocate(void*, void*, bool);
BGSTerminal* BGSNote_GetNoteTerminal(BGSNote*);
const char* BGSLocalizedString_QString(const BSString*);
bool BSStringT_Set(BSString*, const char*, uint64_t);
ExtraTextDisplayData* ExtraDataList_GetTextData(ExtraDataList*);
void ExtraTextDisplayData_ReplaceTagsInString(ExtraTextDisplayData*, BSString*);
void TerminalMenu_SetElementVisibility(TerminalMenu*, uint32_t, bool);
void Value_ObjectInterface_SetMember(void*, void*, const char*, const GFxValue&, bool);
void Value_ObjectInterface_ObjectRelease(void*, GFxValue*, const char*);
}

void TerminalMenu::SetWelcomeText() // src: PC_PDB_2019 0x140bc95b0
{
    BGSTerminal* terminal;
    if (TerminalMenuUtils_spTerminalRef.m_pObject != nullptr)
        terminal = TerminalMenuUtils_spTerminalRef.m_pObject->pObjectReference;
    else
    {
        terminal = TerminalMenuUtils_pDefaultTerminalObj;
        if (terminal == nullptr)
        {
            BGSNote* note = pPlayer->pCurrHolotape;
            if (note == nullptr)
                return;
            terminal = BGSNote_GetNoteTerminal(note);
            if (terminal == nullptr)
                return;
        }
    }
    if (terminal == nullptr)
        return;

    const char* localized = BGSLocalizedString_QString(&terminal->WelcomeText);

    int64_t v = 0;
    BSString welcomeText;
    welcomeText.pString = nullptr;
    welcomeText.sLen = 0;
    welcomeText.sMaxLen = 0;
    BSStringT_Set(&welcomeText, localized, 0);

    char* textPtr = welcomeText.pString;
    if (welcomeText.sLen == 0xffff)
    {
        v = -1;
        do
        {
            ++v;
        } while (textPtr[v] != 0);
    }
    else
        v = welcomeText.sLen;

    AutoScrapBuffer buffer;
    MemoryManager_AutoScrapBuffer_ctor(&buffer, (uint64_t)(uint32_t)v + 1, 8);

    const char* fallbackString = DAT_142c4bb83;
    const char* string = fallbackString;
    if (welcomeText.pString != nullptr)
        string = welcomeText.pString;
    char* output = buffer.pPtr;
    for (; string != nullptr; ++string)
    {
        char ch = *string;
        if (*string == 0)
            break;
        if (ch != 13)
            *output++ = ch;
    }
    *output = 0;

    BSStringT_Set(&welcomeText, buffer.pPtr, 0);
    MemoryManager_AutoScrapBuffer_dtor(&buffer);

    if (TerminalMenuUtils_spTerminalRef.m_pObject != nullptr)
    {
        ExtraDataList* extraList = TerminalMenuUtils_spTerminalRef.m_pObject->pExtraList;
        ExtraTextDisplayData* textData = ExtraDataList_GetTextData(extraList);
        if (textData != nullptr)
            ExtraTextDisplayData_ReplaceTagsInString(textData, &welcomeText);
    }

    const char* displayString = fallbackString;
    if (welcomeText.pString != nullptr)
        displayString = welcomeText.pString;

    GFxValue value;
    value.pObjectInterface = nullptr;
    value.Type = 6;
    value.pString = displayString;
    bool displayAsText = (Type & 0x8f) == 10;

    Value_ObjectInterface_SetMember(pObjectInterface, pStringManaged, "welcomeText", value, displayAsText);

    if (value.IsStringManaged())
        Value_ObjectInterface_ObjectRelease(value.pObjectInterface, &value, value.pString);

    TerminalMenu_SetElementVisibility(this, 1, true);

    char* oldString = welcomeText.pString;
    if (oldString != nullptr)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldString, false);
    }
}
}   // namespace f4m_140bc95b0

// @f4 0x140bc97b0
// TerminalMenu::SetBodyText   terminalmenu.cpp:2166
namespace f4m_140bc97c0 {
class ExtraDataList;
class ExtraTextDisplayData;
class TESObjectREFR {
    char referenceData[0x100];
public:
    ExtraDataList* spExtraList;
    ExtraDataList* GetExtraList() const { return spExtraList; }
};
class TESCondition {
    void* pHead;
public:
    bool IsTrue(TESObjectREFR*, TESObjectREFR*) const;
};
struct BGSLocalizedString : BSFixedString {};
extern const char* BGSLocalizedString_QString(const BGSLocalizedString*);
struct BGSTerminal {
    struct BodyTextItem {
        BGSLocalizedString text;
        TESCondition conditions;
    };
    char noteData[0x1a0];
    struct BodyTextArray : BSTArrayHeapAllocator, BSTArrayBase {
        bool empty() const { return size == 0; }
        BodyTextItem* begin() const { return empty() ? 0 : static_cast<BodyTextItem*>(data); }
        BodyTextItem* end() const { return empty() ? 0 : static_cast<BodyTextItem*>(data) + size; }
    } BodyTextItemA;
};
extern BGSTerminal* TerminalMenuUtils_pTerminalObj;
struct TerminalReference {
    TESObjectREFR* ptr;
    TESObjectREFR* get() const { return ptr; }
    TESObjectREFR* operator->() const { return ptr; }
    operator bool() const { return ptr != 0; }
};
extern TerminalReference TerminalMenuUtils_spTerminalRef;
extern TESObjectREFR* pPlayer;
extern const char DAT_142c4bb83[];
extern const char DAT_142d270d0[]; // disableInput
extern ExtraTextDisplayData* ExtraDataList_GetTextData(const ExtraDataList*);
class DynamicMemoryManagementPol;
template<class Char, int Limit, class Policy>
class BSStringT {
public:
    Char* pString;
    unsigned short sLen, sMaxLen;
    bool Set(const Char*, size_t);
    const Char* c_str() const { return pString ? pString : DAT_142c4bb83; }
    unsigned int length() const { return sLen == 0xffff ? static_cast<unsigned int>(strlen(pString)) : sLen; }
};
typedef BSStringT<char,-1,DynamicMemoryManagementPol> DisplayString;
class ExtraTextDisplayData {
public:
    void ReplaceTagsInString(DisplayString&) const;
};
namespace Scaleform { namespace GFx {
class Value {
public:
    class ObjectInterface {
    public:
        bool SetMember(void*, const char*, const Value&, bool);
        void ObjectRelease(Value*, void*);
    };
    ObjectInterface* pObjectInterface;
    unsigned int Type;
    union { bool boolean; void* object; } mValue;
    size_t DataAux;
    bool IsManagedValue() const { return (Type & 0x40) != 0; }
};
}}
class TerminalMenu {
public:
    enum Element { BodyText = 2 };
    char gameMenuBase[0xe0];
    Scaleform::GFx::Value gfxMenuElements[6];
    void SetBodyText() throw();
    void SetElementVisibility(Element, bool);
    void SetDisplayText(const char*);
};

// src: PC_PDB_2019 0x140bc97c0
void TerminalMenu::SetBodyText() throw()
{
    if (!TerminalMenuUtils_pTerminalObj)
        return;
    const char* text;
    BGSTerminal::BodyTextArray& items = TerminalMenuUtils_pTerminalObj->BodyTextItemA;
    for (BGSTerminal::BodyTextItem *item = items.begin(), *end = items.end(); item != end; ++item) {
        if (item->conditions.IsTrue(TerminalMenuUtils_spTerminalRef.get(), pPlayer)) {
            text = BGSLocalizedString_QString(&item->text);
            if (text) {
                if (*text)
                    goto display;
                break;
            }
        }
    }
    SetElementVisibility(BodyText, false);
    return;

display:
    DisplayString strdisplayText;
    strdisplayText.pString = 0;
    strdisplayText.sLen = strdisplayText.sMaxLen = 0;
    strdisplayText.Set(text, 0);
    {
        MemoryManager::AutoScrapBuffer buffer(size_t(strdisplayText.length()) + 1, 8);
        const char* in = strdisplayText.c_str();
        char* out = static_cast<char*>(buffer.pPtr);
        while (in && *in) {
            if (*in != '\r')
                *out++ = *in;
            ++in;
        }
        *out = 0;
        strdisplayText.Set(static_cast<char*>(buffer.pPtr), 0);
    }
    if (TerminalMenuUtils_spTerminalRef) {
        ExtraTextDisplayData* data = ExtraDataList_GetTextData(TerminalMenuUtils_spTerminalRef->GetExtraList());
        if (data)
            data->ReplaceTagsInString(strdisplayText);
    }
    Scaleform::GFx::Value& element = gfxMenuElements[4];
    Scaleform::GFx::Value value;
    value.pObjectInterface = 0;
    value.Type = 2;
    value.mValue.boolean = true;
    element.pObjectInterface->SetMember(element.mValue.object, DAT_142d270d0, value, (element.Type & 0x8f) == 10);
    if (value.IsManagedValue())
        value.pObjectInterface->ObjectRelease(&value, value.mValue.object);
    SetDisplayText(strdisplayText.c_str());
    char* allocation = strdisplayText.pString;
    if (allocation)
        MemoryManager::Instance().Deallocate(allocation, false);
}
}   // namespace f4m_140bc97c0

// @f4 0x140bca1d0
// TerminalMenu::SetResponseText   terminalmenu.cpp:2416
namespace f4m_140bca1e0 {
// addr: 0x140bca1e0
// src: PC_PDB_2019 0x140bca1e0
// src: public symbol name, PC_PDB_2019 0x140bca1e0
// TerminalMenu::SetResponseText(apText, auiHowLongMS)

struct GFxValue_140bca1e0 {
    void* pObjectInterface;
    uint32_t uiType;
    uint32_t uiPad0c;
    const char* pString;
};

struct TerminalMenu_140bca1e0 {
    uint8_t unk00[0x20];
    GFxValue_140bca1e0 kResponseRoot;
    uint64_t unk38;
    void* pMovie;
    uint8_t unk48[0x208];
    uint64_t uiResponseEndTime;
};

extern char DAT_142c4bb83;
extern char DAT_142d27170;
extern uint64_t DAT_145b5b6d8;

void UIUtils_CreateManagedString(void* apMovie, GFxValue_140bca1e0* apValue, const char* apText);
void Value_ObjectInterface_SetMember(void* apObjectInterface, const char* apData, const char* apName, GFxValue_140bca1e0* apValue, bool abIsDisplayObject);
void Value_ObjectInterface_ObjectRelease(void* apObjectInterface, GFxValue_140bca1e0* apValue, const char* apData);

void TerminalMenu_SetResponseText(TerminalMenu_140bca1e0* apThis, const char* apText, uint32_t auiHowLongMS)
{
    const char* text = (apText != 0) ? apText : &DAT_142c4bb83;

    GFxValue_140bca1e0 value;
    value.pObjectInterface = 0;
    value.uiType = 0;
    UIUtils_CreateManagedString(apThis->pMovie, &value, text);

    Value_ObjectInterface_SetMember(apThis->kResponseRoot.pObjectInterface, apThis->kResponseRoot.pString, &DAT_142d27170, &value, (apThis->kResponseRoot.uiType & 0x8F) == 0xA);
    if ((uint8_t)(value.uiType >> 6) & 1)
        Value_ObjectInterface_ObjectRelease(value.pObjectInterface, &value, value.pString);

    if (*text != 0)
        apThis->uiResponseEndTime = auiHowLongMS + DAT_145b5b6d8;
    else
        apThis->uiResponseEndTime = 0;
}
}   // namespace f4m_140bca1e0

// @f4 0x140bca4b0
// TerminalMenu::OnMenuItemPress   terminalmenu.cpp:2462
namespace f4m_140bca4c0 {
namespace detail
{
    template <class T, bool B>
    class BSFixedString
    {
    public:
        const T* data;
    };
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& a_string);

struct TerminalOwner
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

struct TerminalEntry
{
    uint64_t unk00;
    detail::BSFixedString<char, true> text;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

struct TerminalMenuItem
{
    TerminalEntry* entry;
    TerminalOwner* owner;
};

struct TerminalSoundState
{
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
    uint64_t time18;
};

struct TerminalTextMap
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
};

struct TerminalTextInserter
{
};

struct TerminalMenu
{
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    BSTArrayHeapAllocator items;  // 1a0
    BSTArrayBase itemCount;       // 1b0
    uint32_t unk1b4;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    TerminalTextMap textMap;      // 1f0
    uint64_t textMapKey;          // 210
    TerminalSoundState* soundState; // 218
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint32_t state;               // 240
    uint32_t unk244;
    uint64_t nextUpdateTime;      // 248
};

extern uint64_t DAT_145b5b6d8;
extern TerminalOwner* TerminalMenuUtils_pTerminalObj;
extern uint64_t TerminalMenuUtils_spTerminalRef;

uint32_t TerminalMenu_GetSelectedIndex(TerminalMenu* a_menu);
uint32_t BGSTerminal_MenuItem_GetResultType(TerminalEntry* a_entry, uint32_t a_arg);
uint32_t TerminalMenuUtils_GetCorrespondingMode(uint32_t a_value);
void TESObjectREFR_Events_SendTerminalMenuItemRun(uint32_t a_formID, uint16_t a_value, uint64_t a_arg, TerminalSoundState** a_out);
void UIUtils_PlayMenuSound(const char* a_sound);
bool BGSLocalizedString_QEmpty(const detail::BSFixedString<char, true>& a_string);
void TerminalMenu_SetResponseText(TerminalMenu* a_menu, const char* a_text, uint32_t a_time);
void BSCRC32_GenerateCRC(uint32_t* a_hash, uint64_t a_key, uint32_t a_seed);
bool BSTScatterTableKernel_SetAt(TerminalTextMap* a_map, uint64_t a_key, uint32_t a_hash, TerminalOwner** a_owner, uint32_t* a_index, TerminalTextInserter* a_out);
void BSTScatterTableBase_Rehash(TerminalTextMap* a_map);
void TerminalMenu_ActivateList(TerminalMenu* a_menu, uint32_t a_arg);
void TerminalMenu_UpdateBackButtonText(TerminalMenu* a_menu);

void TerminalMenu_OnMenuItemPress(TerminalMenu* a_menu)
{
    TerminalTextInserter result;
    uint32_t index;
    uint32_t hash;
    TerminalOwner* key;
    index = TerminalMenu_GetSelectedIndex(a_menu);
    if (index < a_menu->itemCount.size) {
        uint64_t selected = index;
        TerminalSoundState* sound = a_menu->soundState;
        TerminalEntry* entry = static_cast<TerminalMenuItem*>(a_menu->items.data)[selected].entry;
        sound->unk10 = TerminalMenuUtils_GetCorrespondingMode(BGSTerminal_MenuItem_GetResultType(entry, 0));
        sound->time18 = DAT_145b5b6d8 + 5000;
        TerminalOwner* owner = static_cast<TerminalMenuItem*>(a_menu->items.data)[selected].owner;
        TESObjectREFR_Events_SendTerminalMenuItemRun(owner ? owner->formID : TerminalMenuUtils_pTerminalObj->formID, entry->unk20, TerminalMenuUtils_spTerminalRef, &a_menu->soundState);
        UIUtils_PlayMenuSound("UITerminalCharEnter");
        UIUtils_PlayMenuSound("UITerminalHardDriveA");
        UIUtils_PlayMenuSound("UITerminalHardDriveB");
        a_menu->nextUpdateTime = DAT_145b5b6d8 + 500;
        if (!BGSLocalizedString_QEmpty(entry->text)) {
            TerminalMenu_SetResponseText(a_menu, GetTextAfterLocalizationId_1401b2e10(entry->text), 5000);
        }
        key = TerminalMenuUtils_pTerminalObj;
        BSCRC32_GenerateCRC(&hash, reinterpret_cast<uint64_t>(key), 0);
        uint32_t keyHash = hash;
        while (!BSTScatterTableKernel_SetAt(&a_menu->textMap, a_menu->textMapKey, keyHash, &key, &index, &result)) {
            BSTScatterTableBase_Rehash(&a_menu->textMap);
        }
        TerminalMenu_ActivateList(a_menu, 0);
        a_menu->state = 7;
        TerminalMenu_UpdateBackButtonText(a_menu);
    }
}
}   // namespace f4m_140bca4c0

// @f4 0x140bca690
// TerminalMenu::ShouldHandleEvent   terminalmenu.cpp:2621
namespace f4m_140bca6a0 {
class BSFixedString;

// src: modding community (UI: the menu manager; UI_GetMenuOpen is UI::GetMenuOpen)
class UI {
public:
    bool UI_GetMenuOpen(const BSFixedString& menu);
};

extern UI* DAT_1458d0898;  // the UI singleton (modding community: UI::GetSingleton)

// src: reasoned layout from this function: the Pipboy manager (flags at +0x1C6, +0x1C7, a count at +0x1A8)
struct TerminalPipboyState {
    uint8_t unk000[0x1a8];
    uint32_t unk1A8;         // 1A8
    uint8_t unk1AC[0x1a];
    bool unk1C6;             // 1C6
    bool unk1C7;             // 1C7
};

// src: modding community (InputEvent: a device-specific code at +0x10)
struct TerminalInputEvent {
    uint8_t unk00[0x10];
    uint32_t unk10;   // 10
};

class TerminalMenu;
extern TerminalPipboyState* DAT_1459d9dd0;                                      // the Pipboy manager
const BSFixedString& InterfaceStrings_QTerminalHolotapeMenu();                                          // the menu that blocks input
bool IMenu_ShouldHandleEvent(TerminalMenu* menu, TerminalInputEvent* event);             // the base menu's check
bool TerminalMenuUtils_IsCloseMenuButtonEvent(TerminalInputEvent* event);                                 // the terminal's own check

// src: RTTI (slot 1 of TerminalMenu's vtable for its input handler); the function's name is not known. Takes the
// event only while the Pipboy manager is idle and the blocking menu is closed, by the base check or (for code 0) the
// terminal's own check.
bool TerminalMenu_ShouldHandleEvent(TerminalMenu* menu, TerminalInputEvent* event)
{
    TerminalPipboyState* state = DAT_1459d9dd0;
    if (state->unk1C6 || state->unk1C7 || state->unk1A8) {
        return false;
    }
    UI* ui = DAT_1458d0898;
    if (ui->UI_GetMenuOpen(InterfaceStrings_QTerminalHolotapeMenu())) {
        return false;
    }
    if (!IMenu_ShouldHandleEvent(menu, event) && (event->unk10 != 0 || !TerminalMenuUtils_IsCloseMenuButtonEvent(event))) {
        return false;
    }
    return true;
}
}   // namespace f4m_140bca6a0

// @f4 0x140bcabf0
// TerminalMenu::CanHandleWhenDisabled   terminalmenu.cpp:2615
namespace f4m_140bcac00 {
void BSFixedString_ctor(char**, const char*);
void atexit_f(char*);
extern char QActivate_2_destroy_ActivateStr[];
extern char* DAT_145a65830;
extern uint32_t DAT_145a65838;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
bool TerminalMenu_CanHandleWhenDisabled(char* arg0, char* arg1)
{
    uint32_t value1 = DAT_145a65838;
    if ((value1 & 1) == 0) {
        uint32_t value2 = value1 | 1;
        DAT_145a65838 = value2;
        BSFixedString_ctor(&DAT_145a65830, "Activate");
        atexit_f(QActivate_2_destroy_ActivateStr);
    }
    char* value6 = DAT_145a65830;
    char* value7 = *reinterpret_cast<char**>((arg1 + 0x28));
    bool value8 = value7 == value6;
    return value8;
}
}   // namespace f4m_140bcac00

// @f4 0x140bcac50
// TerminalMenu::OnHolotapeActivate   terminalmenu.cpp:2739
namespace f4m_140bcac60 {
class MemoryManager;
class MessageMenuManager;
class BGSNote;
class TESObjectREFR;

extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];
extern void MemoryManager_UpdateInitState(char* apInstanceBuffer, unsigned int* apuiInitFence) throw();
extern void* MemoryManager_Allocate(MemoryManager* self, unsigned __int64 aSize, unsigned int auiAlignment, bool abAlignmentRequired) throw();
extern void BSTArrayBase_ctor(BSTArrayBase* self) throw();
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* self) throw();

struct ObjectRefHandle
{
    ObjectRefHandle() throw() : iBits(0) {}
    uint32_t iBits;
};

extern BGSNote* TerminalMenuUtils_GetCurrentHolotape(ObjectRefHandle& arhHolotapeOriginalRef, unsigned int& aruiCurrentHolotapeBaseID, unsigned short& arusCurrentHolotapeRefID) throw();

namespace SendHUDMessage
{
void ShowHUDMessage(const char* apcMessageA, const char* apcSoundA, bool abThrottle, bool abWarning) throw();
}

struct BSScrapArrayAllocator
{
    BSScrapArrayAllocator() throw() : pScrapHeap(0), pData(0), uiCapacity(0) {}
    void* pScrapHeap;
    void* pData;
    uint32_t uiCapacity;
};

struct ButtonArray : BSScrapArrayAllocator
{
    BSTArrayBase base;

    ButtonArray() throw() { BSTArrayBase_ctor(&base); }
    ~ButtonArray() throw();
};
extern void BSTArray_dtor_2(ButtonArray* self) throw();
inline ButtonArray::~ButtonArray() throw() { BSTArray_dtor_2(this); }

class IMessageBoxCallback;
extern void MessageMenuManager_Create_VariableButtons(MessageMenuManager* self, const char* apHeaderText, const char* apBodyText, IMessageBoxCallback* apCallback, int aWarningContext, const ButtonArray& arButtonNamesA, bool abModal, bool aEnsureUnique) throw();
extern const char DAT_142c4bb83[];

class __declspec(novtable) IMessageBoxCallback
{
public:
    IMessageBoxCallback() throw() : uiRefCount(0) {}
    virtual ~IMessageBoxCallback();
    long uiRefCount;
};

namespace TerminalMenuUtils
{
class HolotapeSelectionCallback : public IMessageBoxCallback
{
public:
    HolotapeSelectionCallback() throw()
    {
        BSTArrayHeapAllocator_ctor(&HolotapeAllocator);
        BSTArrayBase_ctor(&HolotapeBase);
    }
    virtual ~HolotapeSelectionCallback();

    BSTArrayHeapAllocator HolotapeAllocator;
    BSTArrayBase HolotapeBase;

    static void* operator new(size_t aSize) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(reinterpret_cast<MemoryManager*>(DAT_1438cc980), aSize, 0, false);
    }
    static void operator delete(void*) throw() {}
};
}

template <class T>
class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) throw() : pObject(apObject)
    {
        if (pObject)
            _InterlockedIncrement(&pObject->uiRefCount);
    }
    ~BSTSmartPointer() throw()
    {
        if (pObject && _InterlockedDecrement(&pObject->uiRefCount) == 0)
            delete pObject;
    }
    T* pObject;
};

struct HolotapeFunctor
{
    ButtonArray& ButtonA;
    TerminalMenuUtils::HolotapeSelectionCallback*& pholotapeSelectionPostProcessor;
};
extern int lambda_3b6d3d39_op_call(HolotapeFunctor* self, BGSNote* apNote) throw();

template <class T>
struct BSTArrayIterator
{
    T* pCurrent;
    explicit BSTArrayIterator(T* p) throw() : pCurrent(p) {}
    T& operator*() const throw() { return *pCurrent; }
    BSTArrayIterator& operator++() throw()
    {
        ++pCurrent;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& arOther) const throw() { return pCurrent != arOther.pCurrent; }
};

template <class T>
struct PtrArray : BSTArrayHeapAllocator, BSTArrayBase
{
    typedef BSTArrayIterator<T> Iterator;
    Iterator begin() throw() { return Iterator(!size ? 0 : static_cast<T*>(data)); }
    Iterator end() throw() { return Iterator(!size ? 0 : static_cast<T*>(data) + size); }
};

struct NoteOwner
{
    uint8_t pad00[0x4a8];
    PtrArray<BGSNote*> NoteA;
};

extern NoteOwner* DAT_1458d0af0;
extern MessageMenuManager* DAT_1458d0ae8;
extern const char* DAT_143731c30;
extern const char* DAT_143731c18;

class TerminalMenu
{
public:
    bool OnHolotapeActivate();
    void RemoveHolotape() throw();
    void PopulateList() throw();
};

// src: PC_PDB_2019 0x140bcac60
bool TerminalMenu::OnHolotapeActivate()
{
    unsigned short usRefID;
    ObjectRefHandle hHolotape;
    unsigned int uiBaseID;
    if (TerminalMenuUtils_GetCurrentHolotape(hHolotape, uiBaseID, usRefID)) {
        RemoveHolotape();
        PopulateList();
        return true;
    }

    ButtonArray ButtonA;
    TerminalMenuUtils::HolotapeSelectionCallback* pholotapeSelectionPostProcessor = new TerminalMenuUtils::HolotapeSelectionCallback;
    BSTSmartPointer<IMessageBoxCallback> spCallback(pholotapeSelectionPostProcessor);
    HolotapeFunctor functor = { ButtonA, pholotapeSelectionPostProcessor };
    for (BGSNote* pNote : DAT_1458d0af0->NoteA) {
        if (lambda_3b6d3d39_op_call(&functor, pNote) != 1)
            break;
    }
    if (!ButtonA.base.size)
        SendHUDMessage::ShowHUDMessage(DAT_143731c30, 0, true, true);
    else
        MessageMenuManager_Create_VariableButtons(DAT_1458d0ae8, DAT_142c4bb83, DAT_143731c18, pholotapeSelectionPostProcessor, 0x1a, ButtonA, false, false);
    return true;
}
}   // namespace f4m_140bcac60

// @f4 0x140bcafe0
// TerminalMenu::SwapMovies   terminalmenu.cpp:2815
namespace f4m_140bcaff0 {
extern "C" void* Interface3D_Renderer_GetByName(void* member);
extern "C" void Interface3D_Renderer_SetViewport(void* found, void* job, void* data);

// A constant two-float value passed to the callback.  src: reasoned name
extern "C" uint8_t TerminalMenuUtils_RenderArea[];

// The job object whose virtual slot 9 is toggled.  src: reasoned name
class Job {
public:
    virtual void unknown00();  // 0x00
    virtual void unknown08();  // 0x08
    virtual void unknown10();  // 0x10
    virtual void unknown18();  // 0x18
    virtual void unknown20();  // 0x20
    virtual void unknown28();  // 0x28
    virtual void unknown30();  // 0x30
    virtual void unknown38();  // 0x38
    virtual void unknown40();  // 0x40
    virtual void SetFlag(bool enabled);  // 0x48
};

// The owner carrying the lookup member at 0x48.  src: reasoned name
struct JobOwner {
    char pad00[0x48];
    char lookup[1];  // 0x48
};

// Toggles both jobs around the owner lookup, feeding the found entry to the callback.  src: reasoned name
void JobOwner_Sync(JobOwner* self, Job* job, Job* other)
{
    job->SetFlag(true);

    void* found = Interface3D_Renderer_GetByName(self->lookup);
    if (found != NULL)
        Interface3D_Renderer_SetViewport(found, job, TerminalMenuUtils_RenderArea);

    other->SetFlag(false);
}
}   // namespace f4m_140bcaff0

// @f4 0x140bcb180
// TerminalMenuButtons::MapCodeObjectFunctions   terminalmenu.cpp:2850
namespace f4m_140bcb190 {
void SWFToCodeFunctionHandler_MapCodeMethodToASFunction(void*, const char*, int);

void TerminalMenuButtons_MapCodeObjectFunctions(void* apArg1)
{
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "BackLevel", 0xa);
    SWFToCodeFunctionHandler_MapCodeMethodToASFunction(apArg1, "HolotapeActivate", 0xd);
}
}   // namespace f4m_140bcb190

// @f4 0x140bcb1c0
// TerminalMenuButtons::Call   terminalmenu.cpp:2858
namespace f4m_140bcb1d0 {
char* InterfaceStrings_QTerminalMenu();
void BSUIMessageData_SendUIStringMessage(char*, uint32_t, char*);
extern char TerminalMenuUtils_strBackLevel[];
extern char TerminalMenuUtils_strHolotapeActivate[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TerminalMenuButtons_Call(char* arg0, char* arg1)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg1 + 0x30));
    if (value1 != 0xA) {
        if (value1 == 0xD) {
            char* result3 = InterfaceStrings_QTerminalMenu();
            BSUIMessageData_SendUIStringMessage(result3, 6, TerminalMenuUtils_strHolotapeActivate);
        }
        return;
    }
    char* result2 = InterfaceStrings_QTerminalMenu();
    BSUIMessageData_SendUIStringMessage(result2, 6, TerminalMenuUtils_strBackLevel);
}
}   // namespace f4m_140bcb1d0

// @f4 0x140bcb4d0
// <lambda_d6076be813a2f0c16dc66e9e1863286d>::operator()   aiprocess.h:1380
namespace f4m_140bcb4e0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d6076be8_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140bcb4e0

// @f4 0x140bcb500
// <lambda_7c64538a00cce27acfe0d24565fa15a1>::operator()   aiprocess.h:1395
namespace f4m_140bcb510 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_7c64538a_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140bcb510

// @f4 0x140bcb520
// TerminalMenuUtils::GetTopLevel   terminalmenu.cpp:219
namespace f4m_140bcb530 {
struct Player140bcb530 {
    char pad000[0xe0];
    void* current;   // e0
};

struct Manager140bcb530 {
    char pad000[0xa40];
    void* handler;   // a40
};

extern Player140bcb530* TerminalMenuUtils_spTerminalRef;
extern void* TerminalMenuUtils_pDefaultTerminalObj;
extern Manager140bcb530* pPlayer;
void* BGSNote_GetNoteTerminal(void* handler);

void* TerminalMenuUtils_GetTopLevel()
{
    if (TerminalMenuUtils_spTerminalRef)
        return TerminalMenuUtils_spTerminalRef->current;
    void* v = TerminalMenuUtils_pDefaultTerminalObj;
    if (v)
        return v;
    void* h = pPlayer->handler;
    if (h)
        return BGSNote_GetNoteTerminal(h);
    return 0;
}
}   // namespace f4m_140bcb530

// @f4 0x140bcb570
// TerminalMenuUtils::GetCorrespondingMode   terminalmenu.cpp:236
namespace f4m_140bcb580 {
extern unsigned int DAT_145a68f30;

struct Pair0bcb {
    int k;
    int v;
};

extern Pair0bcb pTerminalFlagMapA[4];

int __fastcall fn_140bcb580(int x) {
    if (!(DAT_145a68f30 & 1)) {
        DAT_145a68f30 |= 1;
        pTerminalFlagMapA[0].k = 2;
        pTerminalFlagMapA[0].v = 3;
        pTerminalFlagMapA[1].k = 3;
        pTerminalFlagMapA[1].v = 4;
        pTerminalFlagMapA[2].k = 4;
        pTerminalFlagMapA[2].v = 5;
        pTerminalFlagMapA[3].k = 5;
        pTerminalFlagMapA[3].v = 6;
    }
    for (unsigned int i = 0; i < 4; ++i) {
        if (x == pTerminalFlagMapA[i].k) {
            return pTerminalFlagMapA[i].v;
        }
    }
    return -1;
}
}   // namespace f4m_140bcb580

// @f4 0x140bcb6a0
// TerminalMenuUtils::PrepareTextForDisplay   terminalmenu.cpp:276
namespace f4m_140bcb6b0 {
extern __int64 TerminalMenuUtils_spTerminalRef;
__int64 ExtraDataList_GetTextData(__int64);
__int64 ExtraTextDisplayData_ReplaceTagsInString(__int64, __int64);
void TerminalMenuUtils_StripCarriageReturns();

__int64 TerminalMenuUtils_PrepareTextForDisplay(__int64 value)
{
    TerminalMenuUtils_StripCarriageReturns();
    __int64 result = TerminalMenuUtils_spTerminalRef;
    if (result != 0) {
        result = ExtraDataList_GetTextData(*(__int64*)((char*)result + 0x100));
        if (result != 0) {
            return ExtraTextDisplayData_ReplaceTagsInString(result, value);
        }
    }
    return result;
}
}   // namespace f4m_140bcb6b0

// @f4 0x140bcb6f0
// TerminalMenuUtils::GetPasswordLength   terminalmenu.cpp:286
namespace f4m_140bcb700 {
// Returns the game setting object.  src: traced callee
extern "C" uint32_t BGSTerminal_GetHackDifficultyLockLevel(void* pFirst, void* pSecond);

// Clamps the slot index.  src: symbol (?GetClampedSlot@@YAII_N@Z)
uint32_t GetClampedSlot(uint32_t uSlot, bool bFlag);

// The first global object.  src: data in the executable
extern "C" void* TerminalMenuUtils_pTerminalObj;
// The second global object.  src: data in the executable
extern "C" void* TerminalMenuUtils_spTerminalRef;

// The object holding the flag word.  src: reasoned name
struct FlagObject {
    uint8_t m_pad00[0x14];
    volatile uint32_t m_uFlags14;   // +0x14
};

// Returns the clamped slot for the current setting.  src: reasoned name
//
// The flag word is volatile, so it keeps the game's 32-bit `mov ebx, [rdx+0x14]`
// plus byte-wide `and bl, 1` instead of cl's narrowed `movzx ebx, byte [...]`.
// Both globals are hoisted into locals first so the loads stay in the game's
// order (rdx, then rcx, then ebx).
uint32_t TerminalMenuUtils_GetPasswordLength()
{
    void* pFirst = TerminalMenuUtils_pTerminalObj;
    void* pSecond = TerminalMenuUtils_spTerminalRef;

    FlagObject* pObject = (FlagObject*)pSecond;
    bool bFlag = (pObject->m_uFlags14 & 1) != 0;

    uint32_t uSlot = BGSTerminal_GetHackDifficultyLockLevel(pFirst, pSecond);

    return GetClampedSlot(uSlot, bFlag);
}
}   // namespace f4m_140bcb700

// @f4 0x140bcb730
// TerminalMenuUtils::GetLoginScreenText   terminalmenu.cpp:290
namespace f4m_140bcb740 {
extern char TerminalMenuUtils_pcLoginScreenTextA[0x104];
extern char DAT_142d26d80[];
extern char* DAT_143730b20;
extern char* DAT_143731bd0;
extern unsigned __int64 uipwdpos;
extern void* TerminalMenuUtils_pTerminalObj;
extern void* TerminalMenuUtils_spTerminalRef;

int BSsprintf(char* buffer, size_t size, char const* format, ...);

enum LOCK_LEVEL
{
    LOCK_LEVEL_NONE = 0,
    LOCK_LEVEL_ADVANCED = 1
};

class TESObjectREFR
{
public:
    char pad00[0x14];
    unsigned int flags;
    unsigned int GetFlags() const { return flags; }
};

class BGSTerminal
{
public:
    LOCK_LEVEL GetHackDifficultyLockLevel(TESObjectREFR* ref);
};

namespace GamePlayFormulas
{
    unsigned int GetHackingWordLength(LOCK_LEVEL level, bool advanced);
}

inline unsigned __int64 GetPwdPos()
{
    return uipwdpos;
}

namespace TerminalMenuUtils
{
    char const* GetLoginScreenText();
}

// src: PC_PDB_2019 0x140bcb740
char const* TerminalMenuUtils::GetLoginScreenText()
{
    char* text = TerminalMenuUtils_pcLoginScreenTextA;
    if (!TerminalMenuUtils_pcLoginScreenTextA[0]) {
        BSsprintf(text, 0x104, DAT_142d26d80, DAT_143731bd0, DAT_143730b20);
        _strupr_s(text, 0x104);
        uipwdpos = strlen(text) - 1;
    }
    TESObjectREFR* ref = (TESObjectREFR*)TerminalMenuUtils_spTerminalRef;
    BGSTerminal* terminal = (BGSTerminal*)TerminalMenuUtils_pTerminalObj;
    bool advanced = (ref->GetFlags() & 1) != 0;
    unsigned int count = GamePlayFormulas::GetHackingWordLength(terminal->GetHackDifficultyLockLevel(ref), advanced);
    unsigned __int64 pos = GetPwdPos();
    memset(text + pos, '*', count);
    text[GetPwdPos() + count] = 0;
    return text;
}
}   // namespace f4m_140bcb740

// @f4 0x140bcb970
// <lambda_0be2aa1e9b2217c8178945811770cdaf>::operator()   terminalmenu.cpp:319
namespace f4m_140bcb980 {
void ExtraDataList_GetUniqueID(char*, char*, char*);
char* ExtraDataList_GetOriginalReference(char*, uint64_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t lambda_0be2aa1e_op_call(char* arg0, char* arg1)
{
    uint64_t out1;
    char* value1 = *reinterpret_cast<char**>(arg1);
    if (value1 != 0) {
        uint8_t value2 = *reinterpret_cast<uint8_t*>((value1 + 0x1A));
        if (value2 == 0x32) {
            char* value3 = *reinterpret_cast<char**>(arg0);
            *reinterpret_cast<char**>(value3) = value1;
            char* value4 = *reinterpret_cast<char**>((arg1 + 0x8));
            char* value5 = *reinterpret_cast<char**>((arg0 + 0x10));
            char* value6 = *reinterpret_cast<char**>((value4 + 0x18));
            char* value7 = *reinterpret_cast<char**>((arg0 + 0x8));
            ExtraDataList_GetUniqueID(value6, value7, value5);
            char* value9 = *reinterpret_cast<char**>((arg1 + 0x8));
            char* value10 = *reinterpret_cast<char**>((value9 + 0x18));
            char* result11 = ExtraDataList_GetOriginalReference(value10, &out1);
            char* value12 = *reinterpret_cast<char**>((arg0 + 0x18));
            uint32_t value13 = *reinterpret_cast<uint32_t*>(result11);
            *reinterpret_cast<uint32_t*>(value12) = value13;
        }
    }
    return 0;
}
}   // namespace f4m_140bcb980

// @f4 0x140bcb9e0
// TerminalMenuUtils::GetCurrentHolotape   terminalmenu.cpp:337
namespace f4m_140bcb9f0 {
void TerminalMenuUtils_GetCurrentHolotape(uint32_t* first, uint32_t* second, uint8_t* third);

// Calls the worker with three scratch values, the first zeroed.
void TerminalMenuUtils_GetCurrentHolotape_2()
{
    uint32_t first = 0;
    uint32_t second;
    uint8_t third;
    TerminalMenuUtils_GetCurrentHolotape(&first, &second, &third);
}
}   // namespace f4m_140bcb9f0

// @f4 0x140bcba10
// TerminalMenuUtils::HasHolotapeSlot   terminalmenu.cpp:346
namespace f4m_140bcba20 {
// src: PC_PDB_2019 0x140bcba20 (declaration types; members are read and written at byte offsets)

class TESObjectCONT;

class TESBoundObject140bcba20 {
public:
    uint8_t unk00[0x10];
};

class TESFurniture : public TESBoundObject140bcba20 {
public:
    TESObjectCONT* GetContainer() const;
};

class TESObjectREFR140bcba20 {
public:
    uint8_t unk00[0xe0];
    TESBoundObject140bcba20* objectReference;  // E0: base object

    TESBoundObject140bcba20* GetObjectReference() const { return objectReference; }
};

template <class T>
class NiPointer {
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }

    T* m_pObject;
};

extern NiPointer<TESObjectREFR140bcba20> TerminalMenuUtils_spTerminalRef;  // the terminal reference

namespace TerminalMenuUtils {
    bool HasHolotapeSlot();
}

bool TerminalMenuUtils::HasHolotapeSlot()
{
    return TerminalMenuUtils_spTerminalRef && static_cast<const TESFurniture*>(TerminalMenuUtils_spTerminalRef->GetObjectReference())->GetContainer();
}
}   // namespace f4m_140bcba20

// @f4 0x140bcba50
// TerminalMenuUtils::PlayHolotapeMovie   terminalmenu.cpp:352
namespace f4m_140bcba60 {
extern void* DAT_1458d0ac8;
extern void* TerminalMenuUtils_pHolotapeMovie;

void* InterfaceStrings_QTerminalMenu();
void UIMessageQueue_AddMessage(void*, void*, int);
void GFx_Movie_Release(void*);
void Scaleform_RefCountImpl_AddRef(void*);

void TerminalMenuUtils_PlayHolotapeMovie(void* object)
{
    if (object != 0) {
        Scaleform_RefCountImpl_AddRef(object);
    }
    if (TerminalMenuUtils_pHolotapeMovie != 0) {
        GFx_Movie_Release(TerminalMenuUtils_pHolotapeMovie);
    }
    TerminalMenuUtils_pHolotapeMovie = object;
    void* value = DAT_1458d0ac8;
    UIMessageQueue_AddMessage(value, InterfaceStrings_QTerminalMenu(), 3);
}
}   // namespace f4m_140bcba60

// @f4 0x140bcbab0
// TerminalMenuUtils::StopHolotapeMovie   terminalmenu.cpp:359
namespace f4m_140bcbac0 {
extern "C" void* TerminalMenuUtils_pHolotapeMovie;
extern "C" void* DAT_1458d0ac8;
extern "C" void* InterfaceStrings_QTerminalMenu();
extern "C" void UIMessageQueue_AddMessage(void* self, void* arg, int flag);

extern "C" void TerminalMenuUtils_StopHolotapeMovie(void* param)
{
    if (TerminalMenuUtils_pHolotapeMovie == param) {
        void* rbx = DAT_1458d0ac8;
        void* rax = InterfaceStrings_QTerminalMenu();
        UIMessageQueue_AddMessage(rbx, rax, 1);
    }
}
}   // namespace f4m_140bcbac0

// @f4 0x140bcbb00
// HackingGame::WordBucket::Shuffle   terminalmenu.cpp:1298
namespace f4m_140bcbb10 {
uint32_t BSRandom_UnsignedInt(uint32_t limit);

// An array of pointers, laid out as the engine's dynamic array.
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    void*& operator[](uint32_t index) { return static_cast<void**>(data)[index]; }
};

struct Owner {
    void HackingGame_WordBucket_Shuffle();

    void* unk00;
    PointerArray items;
};

// Shuffles the items: each one changes places with one picked by the number routine.
void Owner::HackingGame_WordBucket_Shuffle()
{
    for (uint32_t i = 0; i < items.size; ++i) {
        uint32_t other = BSRandom_UnsignedInt(items.size);
        if (i != other) {
            void*& first = items[i];
            void*& second = items[other];
            void* saved = first;
            first = second;
            second = saved;
        }
    }
}
}   // namespace f4m_140bcbb10

// @f4 0x140bcbb60
// HackingGame::ResetGuesses   terminalmenu.cpp:499
namespace f4m_140bcbb70 {
// Recomputes a count from the player's perks: starts from the default (DAT_142c4b1b4), lets entry point 0x7e adjust
// it for the perk owner in pPlayer (BGSEntryPoint_HandleEntryPoint), and stores it clamped to 1..5 in HackingGame_uiNumGuesses. Real
// names unknown.

struct Actor140bcbb70;
extern const float DAT_142c4b1b4;
extern Actor140bcbb70* pPlayer;
extern uint32_t HackingGame_uiNumGuesses;
void BGSEntryPoint_HandleEntryPoint(uint32_t entryPoint, Actor140bcbb70* perkOwner, float* value);

void UpdateCount140bcbb70()
{
    float value = DAT_142c4b1b4;
    BGSEntryPoint_HandleEntryPoint(0x7e, pPlayer, &value);
    uint32_t count = (uint32_t)value;
    count = count > 5 ? 5 : count;
    HackingGame_uiNumGuesses = count < 1 ? 1 : count;
}
}   // namespace f4m_140bcbb70

// @f4 0x140bcbbc0
// HackingGame::Reset   terminalmenu.cpp:507
namespace f4m_140bcbbd0 {
class Actor;
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(char *apInstanceBuffer, unsigned int *apuiInitFence);
class MemoryManager {
public:
  void *Allocate(size_t aSize, unsigned int auiAlignment, bool abAlignmentRequired);
  void Deallocate(void *apMem, bool abAlignmentRequired);
};
template <class T, int N> class DynamicMemoryManagementPol {
protected:
  size_t Allocate(size_t count, T *&buffer) {
    if (count > static_cast<size_t>(N))
      count = static_cast<size_t>(N);
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    buffer = static_cast<T *>(reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Allocate(count * sizeof(T), 0, false));
    return buffer ? count : 0;
  }
  void Deallocate(T *&buffer) {
    T *allocation = buffer;
    if (DAT_1438cce00 != 2)
      MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    reinterpret_cast<MemoryManager *>(DAT_1438cc980)->Deallocate(allocation, false);
    buffer = 0;
  }
};
template <class T, int N, template <class, int> class Policy> class BSStringT : public Policy<T, N> {
public:
  T *pString;
  unsigned short sLen;
  unsigned short sMaxLen;
  bool Set(const T *apString, unsigned __int64 auiMaxLen = 0) {
    size_t length = apString ? strlen(apString) : 0;
    size_t required = (auiMaxLen ? auiMaxLen : length) + 1;
    T *old = pString;
    if (required > sMaxLen) {
      size_t capacity = this->Allocate(required, pString);
      sMaxLen = static_cast<unsigned short>(capacity <= 65535 ? capacity : 65535);
      if (required > sMaxLen)
        required = sMaxLen;
    }
    if (required <= length)
      length = required - 1;
    if (pString) {
      if (apString && sMaxLen) {
        size_t bound = length > sMaxLen ? sMaxLen : length;
        if (apString + length > pString && pString + bound > apString)
          memmove_s(pString, bound, apString, length);
        else
          memcpy_s(pString, bound, apString, length);
        pString[length] = 0;
        sLen = static_cast<unsigned short>(length > 65535 ? 65535 : length);
      } else {
        if (!apString) {
          if (required) {
            *pString = 0;
            sLen = 0;
          } else {
            sLen = 0;
            sMaxLen = 0;
            pString = 0;
          }
        } else
          sLen = 0;
      }
      if (old != pString && old)
        this->Deallocate(old);
    }
    return length != 0;
  }
};
typedef BSStringT<char, -1, DynamicMemoryManagementPol> BSString;

class BSFixedStringCS {
public:
  ~BSFixedStringCS();
  const char *pData;
};
template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  void clear() {
    if (data) {
      T *p = static_cast<T *>(data);
      unsigned int n = size;
      for (unsigned int i = 0; i < n; ++i)
        p[i].~T();
      Deallocate();
      size = 0;
    }
  }
};
class BGSEntryPoint {
public:
  enum ENTRY_POINT { kModHackingGuesses = 0x7e };
  static bool HandleEntryPoint(ENTRY_POINT aeEntryPoint, Actor *apPerkOwner, ...);
};
template <class T> inline T Min(T a, T b) { return a > b ? b : a; }
template <class T> inline T Max(T a, T b) { return a < b ? b : a; }
namespace HackingGame {
struct GameWord {
  BSFixedStringCS Text;
  unsigned int uiPosition;
  bool bRemoved;
};
void Reset();
}
extern BSTArray<HackingGame::GameWord> HackingGame_GameWordMap;
extern BSTArray<unsigned int> HackingGame_PastGuesses;
extern BSTArray<unsigned int> HackingGame_UsedBonuses;
extern BSString HackingGame_strGameBoard;
extern unsigned int HackingGame_uiCurIndex, HackingGame_uiWordSize;
extern int HackingGame_uiPasswordIndex, HackingGame_uiCurWordIndex, HackingGame_uiBonusEndIndex;
extern unsigned int HackingGame_uiNumGuesses;
extern unsigned __int64 HackingGame_uiLockout;
extern unsigned char HackingGame_ucFlags;
extern Actor *pPlayer;
extern const float DAT_142c4b1b4;
// src: PC_PDB_2019 0x140bcbbd0
void HackingGame::Reset() {
  HackingGame_GameWordMap.clear();
  HackingGame_PastGuesses.clear();
  HackingGame_UsedBonuses.clear();
  HackingGame_strGameBoard.Set(0, 624);
  HackingGame_uiCurIndex = 0;
  HackingGame_uiWordSize = 0;
  float fGuesses = DAT_142c4b1b4;
  HackingGame_uiPasswordIndex = -1;
  HackingGame_uiCurWordIndex = -1;
  HackingGame_uiBonusEndIndex = -1;
  BGSEntryPoint::HandleEntryPoint(BGSEntryPoint::kModHackingGuesses, pPlayer, &fGuesses);
  HackingGame_uiLockout = 0;
  HackingGame_ucFlags = 0;
  HackingGame_uiNumGuesses = Max(Min((unsigned int)fGuesses, 5u), 1u);
}
}   // namespace f4m_140bcbbd0

// @f4 0x140bcd190
// HackingGame::UpdateSelectionData   terminalmenu.cpp:919
namespace f4m_140bcd1a0 {
struct TerminalWord {
  const char *text;
  unsigned position;
  bool removed;
};
extern TerminalWord *HackingGame_GameWordMap;
extern unsigned DAT_145a68ea8;
extern unsigned HackingGame_uiCurIndex;
extern unsigned HackingGame_uiWordSize;
extern unsigned HackingGame_uiCurWordIndex, HackingGame_uiBonusEndIndex;
extern unsigned *HackingGame_UsedBonuses;
extern unsigned DAT_145a68ed8;
extern unsigned HackingGame_uiPasswordIndex;
extern const char *HackingGame_strGameBoard;
extern unsigned HackingGame_ConvertCharIndex(unsigned);

void HackingGame_UpdateSelectionData() {
  unsigned position = HackingGame_uiCurIndex;
  int found = -1;
  bool onWord = false;
  if (DAT_145a68ea8 == 0) {
    found = 0;
  } else {
    int low = 0;
    int high = DAT_145a68ea8 - 1;
    TerminalWord *words = HackingGame_GameWordMap;
    while (low <= high && found == -1) {
      unsigned mid = low + ((high - low) >> 1);
      const TerminalWord &word = words[mid];
      int order =
          position < word.position
              ? -1
              : (position >= word.position + (word.removed ? 0 : HackingGame_uiWordSize)
                     ? 1
                     : 0);
      if (order > 0)
        low = mid + 1;
      else if (order < 0)
        high = mid - 1;
      else {
        found = mid;
        onWord = true;
      }
    }
    if (found == -1)
      found = low;
  }
  HackingGame_uiCurWordIndex = onWord ? found : -1;
  HackingGame_uiBonusEndIndex = -1;
  if (HackingGame_uiCurWordIndex < DAT_145a68ea8)
    return;

  unsigned used = -1;
  for (unsigned i = 0; i < DAT_145a68ed8 && used == -1; ++i)
    if (HackingGame_UsedBonuses[i] == position)
      used = i;
  if (used != -1)
    return;

  bool available = false;
  for (unsigned i = 0; !available && i < DAT_145a68ea8; ++i)
    available = i != HackingGame_uiPasswordIndex && !HackingGame_GameWordMap[i].removed;
  if (!available)
    return;

  const char *openings = "([{<";
  const char *text = HackingGame_strGameBoard ? HackingGame_strGameBoard : "";
  const char *open = strchr(openings, text[HackingGame_ConvertCharIndex(position)]);
  if (open) {
    char close = ")]}>"[open - openings];
    if (close) {
      unsigned end = (HackingGame_uiCurIndex / 12 + 1) * 12;
      const char *data = HackingGame_strGameBoard;
      bool valid = true;
      for (unsigned next = HackingGame_uiCurIndex + 1;
           valid && HackingGame_uiBonusEndIndex == -1 && next < end; ++next) {
        const char *line;
        if (data)
          line = data;
        else
          line = "";
        char c = line[HackingGame_ConvertCharIndex(next)];
        if (c == close)
          HackingGame_uiBonusEndIndex = next;
        else {
          if (!strchr("!@#$%^*()_+=-`[]{}|;':,./<>?\\\"", c))
            valid = false;
          data = HackingGame_strGameBoard;
        }
      }
    }
  }
}
}   // namespace f4m_140bcd1a0

// @f4 0x140bcdd30
// HackingGame::SetSelection   terminalmenu.cpp:1203
namespace f4m_140bcdd40 {
extern "C" float DAT_142d2727c;   // 0.025f
extern "C" float DAT_142c49180;   // 2.0f
extern "C" uint8_t HackingGame_ucFlags;
extern "C" int32_t HackingGame_uiCurIndex;

// Updates the cached grid value when the position falls in the next window.
// src: reasoned name
void HackingGame_SetSelection(int32_t a, int32_t b)
{
    int32_t x = a - b * 40;
    uint32_t k = (uint32_t)((float)x * DAT_142d2727c * DAT_142c49180);

    int32_t low = k * 20 + 7;
    if (x - low < 0)
        return;
    if (low - x + 11 < 0)
        return;

    int32_t value = (a - 7) + (k * 172 - b * 28);
    if (value == a)
        return;
    if (HackingGame_uiCurIndex == value)
        return;

    HackingGame_ucFlags |= 2;
    HackingGame_uiCurIndex = value;
}
}   // namespace f4m_140bcdd40

// @f4 0x140bcddb0
// HackingGame::ConvertCharIndex   terminalmenu.cpp:1218
namespace f4m_140bcddc0 {
// addr: 0x140bcddc0
// src: PC_PDB_2019 0x140bcddc0
// src: public symbol name, PC_PDB_2019 0x140bcddc0
extern "C" float DAT_142d27274, DAT_142c49180, DAT_142d27278, DAT_142c4b1bc;

// HackingGame
struct HackingGame_140bcddc0
{
    // column of a character index, or -1 when out of range
    static uint32_t GetColumn(uint32_t auiIndex)
    {
        uint32_t uiResult = 0xffffffff;
        if (auiIndex < 0x180)
            uiResult = (uint32_t)((float)auiIndex * DAT_142d27274 * DAT_142c49180);
        return uiResult;
    }

    // row of a character index within its column, or -1 when out of range
    static uint32_t GetRow(uint32_t auiIndex)
    {
        uint32_t uiResult = 0xffffffff;
        if (auiIndex < 0x180)
            uiResult = (uint32_t)((float)(auiIndex % 0xc0) * DAT_142d27278 * DAT_142c4b1bc);
        return uiResult;
    }

    // ConvertCharIndex
    static uint32_t HackingGame_ConvertCharIndex(uint32_t auiIndex);
};

uint32_t HackingGame_140bcddc0::HackingGame_ConvertCharIndex(uint32_t auiIndex)
{
    uint32_t uiColumn = GetColumn(auiIndex);
    uint32_t uiRow = GetRow(auiIndex);
    return auiIndex + 7 + (uiRow * 0x1c - uiColumn * 0xac);
}
}   // namespace f4m_140bcddc0

// @f4 0x140bcde40
// HackingGame::ConvertCharIndexInverse   terminalmenu.cpp:1234
namespace f4m_140bcde50 {
extern float DAT_142c49180;
extern float DAT_142d2727c;

int HackingGame_ConvertCharIndexInverse(int argument1,int argument2)
{
  int value1;
  int value2;
  int value3;

  value3 = argument1 + argument2 * -0x28;
  value2 = (int)(int64_t)((float)value3 * DAT_142d2727c * DAT_142c49180);
  value1 = value2 * 0x14 + 7;
  if ((value3 - value1 < 0) || ((value1 - value3) + 0xb < 0)) {
    return argument1;
  }
  return argument1 + -7 + value2 * 0xac + argument2 * -0x1c;
}
}   // namespace f4m_140bcde50

// @f4 0x140bcdeb0
// HackingGame::GetRowNum   terminalmenu.cpp:1256
namespace f4m_140bcdec0 {
extern float DAT_142d27278;
extern float DAT_142c4b1bc;

int HackingGame_GetRowNum(uint32_t index)
{
    if (index < 0x180)
    {
        uint32_t remainder = index % 0xC0;
        float value = (float)remainder;
        value = value * DAT_142d27278;
        value = value * DAT_142c4b1bc;
        return (uint32_t)value;
    }
    return -1;
}
}   // namespace f4m_140bcdec0

// @f4 0x140bcdf00
// HackingGame::GetColNum   terminalmenu.cpp:1270
namespace f4m_140bcdf10 {
extern float DAT_142d27274;
extern float DAT_142c49180;

int HackingGame_GetColNum(uint32_t value)
{
    if (value < 0x180)
    {
        float scaled = static_cast<float>(value);
        scaled = scaled * DAT_142d27274;
        scaled = scaled * DAT_142c49180;
        return static_cast<int64_t>(scaled);
    }
    return -1;
}
}   // namespace f4m_140bcdf10

// @f4 0x140bcdf40
// HackingGame::CommonPositions   terminalmenu.cpp:1284
namespace f4m_140bcdf50 {
extern "C" int HackingGame_CommonPositions(const char* str1, const char* str2)
{
    int count = 0;
    if (str1 != nullptr && str2 != nullptr) {
        uint32_t i = 0;
        if (*str1 != '\0') {
            do {
                char c = str2[i];
                if (c == '\0') {
                    break;
                }
                count += (str1[i] == c) ? 1 : 0;
                ++i;
            } while (str1[i] != '\0');
        }
    }
    return count;
}
}   // namespace f4m_140bcdf50

// @f4 0x140bcdf90
// <lambda_2ad3bb42a3097008d79d1668238150a4>::operator()   terminalmenu.cpp:712
namespace f4m_140bcdfa0 {
// lambda_2ad3bb42_op_call: 8 bytes.
// Difference of two 32-bit fields (byte offset 8) held in two pointers;
// the first argument is not read by the body.
int lambda_2ad3bb42_op_call(void* a, int* b, int* c)
{
    return b[2] - c[2];
}
}   // namespace f4m_140bcdfa0

// @f4 0x140bcdfa0
// <lambda_2ad3bb42a3097008d79d1668238150a4>::<helper_func_cdecl>   terminalmenu.cpp:712
namespace f4m_140bcdfb0 {
// lambda_2ad3bb42: compares two objects by the value at +0x08 (difference of the two).
// src: reasoned (name unknown)
struct Object_140bcdfb0 {
    uint64_t unk00;  // 00
    int32_t  key;    // 08
};

int32_t lambda_2ad3bb42(const Object_140bcdfb0* a_lhs, const Object_140bcdfb0* a_rhs)
{
    return a_lhs->key - a_rhs->key;
}
}   // namespace f4m_140bcdfb0

// @f4 0x140bcdfb0
// <lambda_2ad3bb42a3097008d79d1668238150a4>::operator int (__cdecl*)(HackingGame::WordMapping const &,HackingGame::WordMapping const &)   terminalmenu.cpp:712
namespace f4m_140bcdfc0 {
void lambda_2ad3bb42();

// Returns the callback.
void (*operator_int_cdecl_HackingGame_WordMapping_const_HackingGame_WordMapping_const())()
{
    return lambda_2ad3bb42;
}
}   // namespace f4m_140bcdfc0

// @f4 0x140bcdfc0
// <lambda_1c93480278bbdf914c77892f2bac9764>::operator()   terminalmenu.cpp:764
namespace f4m_140bcdfd0 {
uint32_t BSFixedStringCS_QLength(void*);

uint32_t lambda_1c934802_op_call(void*, void* object, void* object2)
{
    uint32_t result = BSFixedStringCS_QLength(object);
    return result - BSFixedStringCS_QLength(object2);
}
}   // namespace f4m_140bcdfd0

// @f4 0x140bce000
// <lambda_1c93480278bbdf914c77892f2bac9764>::<helper_func_cdecl>   terminalmenu.cpp:764
namespace f4m_140bce010 {
extern "C" int BSFixedStringCS_QLength(void* string);

// src: reasoned name — the difference of the two hashes.
int lambda_1c934802(void* a, void* b)
{
    return BSFixedStringCS_QLength(a) - BSFixedStringCS_QLength(b);
}
}   // namespace f4m_140bce010

// @f4 0x140bce120
// <lambda_bab6dcab47ecd49a5a4e5912ae5a0a11>::operator()   terminalmenu.cpp:1578
namespace f4m_140bce130 {
extern "C" bool BGSInventoryItem_IsQuestObject(void* self, uint32_t flags);

struct Obj_140bce130 {
    uint8_t unk00[0x260];
    uint8_t unk260;
};

struct Param_140bce130 {
    void* unk00;
};

extern "C" int32_t lambda_bab6dcab_op_call(Obj_140bce130** self, Param_140bce130* param)
{
    void* p = param->unk00;
    if (p != nullptr && *reinterpret_cast<uint8_t*>(reinterpret_cast<uint8_t*>(p) + 0x1A) == 0x32) {
        if (BGSInventoryItem_IsQuestObject(param, 0)) {
            (*self)->unk260 = 1;
            return 0;
        }
    }
    return 1;
}
}   // namespace f4m_140bce130

// @f4 0x140bce190
// <lambda_2b4f0ff9327b4c5010433ba299a5e863>::operator()   terminalmenu.cpp:1678
namespace f4m_140bce1a0 {
struct TESForm
{
    void* vtable;
    uint64_t unk08;
    uint32_t unk10;
    uint16_t unk14;
    uint16_t unk16;
    uint16_t unk18;
    uint8_t formType;
};

struct NamedNode
{
    void* unk00;
    void* unk08;
    void* unk10;
    uint32_t value;
};

struct ValueHolder
{
    NamedNode* node;
};

struct NamedEntry
{
    void* unk00;
    void* unk08;
    void* unk10;
    ValueHolder* holder;
};

struct Element;

struct SearchContext
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    int32_t id;
};

struct SearchResult
{
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    TESForm* form;
    uint32_t count;
    uint32_t kind;
    void* unk30;
};

struct FormMap;

extern char PipboyInventoryData_HandleIDKeySC;
extern char PipboyInventoryData_StackIDKeySC;
extern FormMap* DAT_1458d4980;
extern void* TerminalMenuUtils_spTerminalRef;

int32_t PipboyValue_GetId(Element* element);
NamedNode* PipboyObject_GetPrimitiveMember(Element* element, const void* name);
NamedEntry* PipboyObject_GetMember(Element* element, const void* name);
TESForm** BGSInventoryInterface_RequestInventoryItem(FormMap* map, const uint32_t* key);
void BSTArray_Add_3(SearchResult* result, const uint32_t* value);

struct FindFormVisitor
{
    SearchContext** context;
    SearchResult* result;

    int lambda_2b4f0ff9_op_call(Element* element);
};

int FindFormVisitor::lambda_2b4f0ff9_op_call(Element* element)
{
    int visit = 1;
    if (element && PipboyValue_GetId(element) == (*context)->id)
    {
        uint32_t key = PipboyObject_GetPrimitiveMember(element, &PipboyInventoryData_HandleIDKeySC)->value;
        NamedEntry* entry = PipboyObject_GetMember(element, &PipboyInventoryData_StackIDKeySC);
        if (entry)
        {
            TESForm** found = BGSInventoryInterface_RequestInventoryItem(DAT_1458d4980, &key);
            uint32_t value = entry->holder->node->value;
            if (found && (*found)->formType == 0x32)
            {
                result->form = *found;
                result->count = 1;
                result->kind = 4;
                BSTArray_Add_3(result, &value);
                result->unk30 = TerminalMenuUtils_spTerminalRef;
            }
        }
        visit = 0;
    }
    return visit;
}
}   // namespace f4m_140bce1a0

// @f4 0x140bce2a0
// <lambda_a6a7630a5f574fceefc5fcdb3b82e31c>::operator()   terminalmenu.cpp:2064
namespace f4m_140bce2b0 {
extern const char* TerminalMenuUtils_pTerminalCullObjNames[2];

// src: PC_PDB_2019 0x140bce2b0 -- callees bound by the shared symbol map
bool BSstrempty(const char* name);
const char* BSstristr(const char* name, const char* candidate);

struct EntryObject_140bce2b0 {
    virtual void unk00() = 0;
    virtual void unk08() = 0;
    virtual void unk10() = 0;
    virtual void unk18() = 0;
    virtual void unk20() = 0;
    virtual void unk28() = 0;
    virtual void unk30() = 0;
    virtual void unk38() = 0;
    virtual void unk40() = 0;
    virtual void unk48() = 0;
    virtual void unk50() = 0;
    virtual void unk58() = 0;
    virtual void unk60() = 0;
    virtual void unk68() = 0;
    virtual void unk70() = 0;
    virtual void unk78() = 0;
    virtual void unk80() = 0;
    virtual void unk88() = 0;
    virtual void unk90() = 0;
    virtual void unk98() = 0;
    virtual void unka0() = 0;
    virtual void unka8() = 0;
    virtual void unkb0() = 0;
    virtual void unkb8() = 0;
    virtual void unkc0() = 0;
    virtual void unkc8() = 0;
    virtual void unkd0() = 0;
    virtual void unkd8() = 0;
    virtual void unke0() = 0;
    virtual void unke8() = 0;
    virtual void unkf0() = 0;
    virtual void unkf8() = 0;
    virtual void unk100() = 0;
    virtual void unk108() = 0;
    virtual void unk110() = 0;
    virtual void unk118() = 0;
    virtual void unk120() = 0;
    virtual void unk128() = 0;
    virtual void unk130() = 0;
    virtual void unk138() = 0;
    virtual void unk140() = 0;
    virtual void unk148() = 0;
    virtual void unk150() = 0;
    virtual void unk158() = 0;
    virtual void unk160() = 0;
    virtual void setActive(bool active) = 0;

    uint32_t refCount;               
    uint32_t unk0c;                  
    BSFixedString nameSlot;               
};

struct EntryArray_140bce2b0 {
    BSTArrayHeapAllocator allocator; 
    BSTArrayBase base;               
};

struct Holder_140bce2b0 {
    uint64_t unk000;                 
    uint64_t unk008;                 
    uint64_t unk010;                 
    uint64_t unk018;                 
    uint64_t unk020;                 
    uint64_t unk028;                 
    uint64_t unk030;                 
    uint64_t unk038;                 
    uint64_t unk040;                 
    uint64_t unk048;                 
    uint64_t unk050;                 
    uint64_t unk058;                 
    uint64_t unk060;                 
    uint64_t unk068;                 
    uint64_t unk070;                 
    uint64_t unk078;                 
    uint64_t unk080;                 
    uint64_t unk088;                 
    uint64_t unk090;                 
    uint64_t unk098;                 
    uint64_t unk0a0;                 
    uint64_t unk0a8;                 
    uint64_t unk0b0;                 
    uint64_t unk0b8;                 
    uint64_t unk0c0;                 
    uint64_t unk0c8;                 
    uint64_t unk0d0;                 
    uint64_t unk0d8;                 
    uint64_t unk0e0;                 
    uint64_t unk0e8;                 
    uint64_t unk0f0;                 
    uint64_t unk0f8;                 
    uint64_t unk100;                 
    uint64_t unk108;                 
    uint64_t unk110;                 
    uint64_t unk118;                 
    uint64_t unk120;                 
    uint64_t unk128;                 
    uint64_t unk130;                 
    uint64_t unk138;                 
    uint64_t unk140;                 
    uint64_t unk148;                 
    uint64_t unk150;                 
    uint64_t unk158;                 
    uint64_t unk160;                 
    uint64_t unk168;                 
    uint64_t unk170;                 
    uint64_t unk178;                 
    uint64_t unk180;                 
    uint64_t unk188;                 
    uint64_t unk190;                 
    uint64_t unk198;                 
    uint64_t unk1a0;                 
    uint64_t unk1a8;                 
    uint64_t unk1b0;                 
    EntryArray_140bce2b0 array;      
};

struct Registry_140bce2b0 {
    Holder_140bce2b0* holder;              
    EntryObject_140bce2b0** screen;        
};

int lambda_a6a7630a_op_call(Registry_140bce2b0* self, EntryObject_140bce2b0* object)
{
    int status = 0;
    bool found = false;
    const char* name = object->nameSlot.QString();

    for (const char** it = TerminalMenuUtils_pTerminalCullObjNames; it != TerminalMenuUtils_pTerminalCullObjNames + 2; ++it) {
        if (BSstrempty(name))
            continue;
        found = BSstristr(name, *it) != 0;
        if (found) {
            object->setActive(true);

            Holder_140bce2b0* holder = self->holder;
            EntryArray_140bce2b0* array = &holder->array;
            uint32_t index = array->base.AddUninitialized(BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>(&array->allocator), array->allocator.capacity, sizeof(void*));
            if (index != 0xFFFFFFFF) {
                EntryObject_140bce2b0** slot = (EntryObject_140bce2b0**)array->allocator.data + index;
                if (slot != 0) {
                    *slot = object;
                    _InterlockedIncrement((long*)&object->refCount);
                }
            }
            status = 2;
            break;
        }
    }

    if (!found && strcmp(name, "Screen:0") == 0)
        *self->screen = object;
    return status;
}
}   // namespace f4m_140bce2b0

// @f4 0x140bce3d0
// <lambda_de62e156ba0df0f49bf3a5eb28552f5a>::operator()   terminalmenu.cpp:2171
namespace f4m_140bce3e0 {
struct ConditionList;
struct ConditionReference;
struct PlayerCharacter;

struct NamedEntry
{
    void* entryType;
    ConditionList* conditions;
};

extern PlayerCharacter* pPlayer;
extern ConditionReference* TerminalMenuUtils_spTerminalRef;

bool TESCondition_IsTrue(ConditionList** conditions, ConditionReference* reference, PlayerCharacter* player);
const char* BGSLocalizedString_QString(NamedEntry* entry);

struct EligibleNameVisitor
{
    const char** name;

    uint32_t lambda_de62e156_op_call(NamedEntry* entry);
};

uint32_t EligibleNameVisitor::lambda_de62e156_op_call(NamedEntry* entry)
{
    if (TESCondition_IsTrue(&entry->conditions, TerminalMenuUtils_spTerminalRef, pPlayer))
        *name = BGSLocalizedString_QString(entry);
    return *name == 0;
}
}   // namespace f4m_140bce3e0

// @f4 0x140bce760
// <lambda_8a3e806b19528292376bd8bea3d0ed45>::operator()   terminalmenu.cpp:2289
namespace f4m_140bce770 {
// src: reasoned (ForEach lambda body as free function)
struct Entry16 { void* pad; void* key; };

struct OwnerStub {
    char pad[0x1a0];
    Entry16* data;
    char pad2[0x1b0 - 0x1a8];
    unsigned int count;
};

struct CompStub { void* pad; void* target; };
struct FormStub {
    char pad0[0x10];
    unsigned int flags;
    char pad1[0xe0 - 0x14];
    void* pComponents;
};

struct TargetStub { char pad[0x1b8]; };

struct LambdaClosure {
    OwnerStub* pOwner;
    void* unused;
    TargetStub** pOut;
    void* pInner;
};

CompStub* TESForm_GetFormComponent(void* components, unsigned int type);
void BSTArray_ForEach(void* array, void* inner);

int lambda_8a3e806b_op_call(LambdaClosure* self, void* unusedArg, FormStub* form) {
    if (form && !((unsigned char)(form->flags >> 11) & 1)) {
        CompStub* comp = TESForm_GetFormComponent(form->pComponents, 0x52544e43);
        if (comp) {
            void* p = comp->target;
            if (p) {
                OwnerStub* owner = self->pOwner;
                int idx = -1;
                unsigned int n = owner->count;
                for (unsigned int i = 0; i < n && idx == -1; ++i) {
                    if (owner->data[i].key == p) idx = i;
                }
                if (idx == -1) {
                    *self->pOut = (TargetStub*)p;
                    BSTArray_ForEach((char*)*self->pOut + 0x1b8, self->pInner);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140bce770

// @f4 0x140bce830
// <lambda_3b6d3d398dc710432da1801cf3e1cafb>::operator()   terminalmenu.cpp:2757
namespace f4m_140bce840 {
// src: PC_PDB_2019 (callee signatures)
class BSFixedString;
class DynamicMemoryManagementPol;
class ExtraDataList;
template <class Char, int MaxSize, class MemoryPolicy>
class BSStringT;

// src: RTTI and PC_PDB_2019 (PipboyValue::GetId)
class PipboyValue
{
public:
    virtual ~PipboyValue();
    uint32_t GetId() const;

private:
    uint32_t id;
    bool dirty;
    bool newlyCreated;
    PipboyValue* parent;
};

// src: PC_PDB_2019 (PipboyObject member accessors)
template <class T>
class PipboyPrimitiveValue : public PipboyValue
{
public:
    T value;
};

class PipboyArray : public PipboyValue
{
public:
    PipboyValue** elements;
};

class PipboyObject : public PipboyValue
{
public:
    template <class T>
    const T* GetMember(const BSFixedString& name) const;

    template <class T>
    const PipboyPrimitiveValue<T>* GetPrimitiveMember(const BSFixedString& name) const;
};

// src: modding community (TESForm layout and holotape form type)
enum FormType : uint8_t
{
    kFormTypeHolotape = 0x32
};

class TESForm
{
public:
    virtual ~TESForm();

    const void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

// src: PC_PDB_2019 (BGSInventoryItem accessors) and modding community (stack layout)
class BGSInventoryItem
{
public:
    class Stack
    {
    public:
        virtual ~Stack();

        uint32_t refCount;
        Stack* nextStack;
        ExtraDataList* extra;
    };

    const Stack* GetStackAt(uint32_t index) const;
    const char* GetDisplayFullName(const ExtraDataList& extra) const;

    TESForm* form;
};

class BGSInventoryInterface
{
public:
    const BGSInventoryItem* RequestInventoryItem(const uint32_t& handleID) const;
};

// src: PC_PDB_2019 (BSTArray::Add) and reasoned from the heap array layout
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    template <class U>
    uint32_t Add(U value);
};

typedef BSTArray<BSStringT<char, -1, DynamicMemoryManagementPol>, BSScrapArrayAllocator> HolotapeNames;

// src: reasoned from the captured destination for the holotape entry IDs
class HolotapeList
{
public:
    virtual ~HolotapeList();

    uint32_t refCount;
    BSTArray<uint32_t, BSTArrayHeapAllocator> entryIDs;
};

struct lambda_3b6d3d398dc710432da1801cf3e1cafb
{
    int operator()(PipboyObject* apEntry) const;

    HolotapeNames& names;
    HolotapeList*& list;
};

extern "C" const BSFixedString PipboyInventoryData_HandleIDKeySC; // Inventory handle member
extern "C" const BSFixedString PipboyInventoryData_StackIDKeySC; // Stack index array member
extern "C" BGSInventoryInterface* DAT_1458d4980; // Inventory interface singleton

// src: PC_PDB_2019 0x140bce840
int lambda_3b6d3d398dc710432da1801cf3e1cafb::operator()(PipboyObject* apEntry) const
{
    if (apEntry) {
        uint32_t handleID = apEntry->GetPrimitiveMember<uint32_t>(PipboyInventoryData_HandleIDKeySC)->value;
        const PipboyArray* stackIndices = apEntry->GetMember<PipboyArray>(PipboyInventoryData_StackIDKeySC);
        if (stackIndices) {
            const uint32_t stackIndex =
                static_cast<const PipboyPrimitiveValue<uint32_t>*>(stackIndices->elements[0])->value;
            const BGSInventoryItem* item = DAT_1458d4980->RequestInventoryItem(handleID);
            if (item && item->form->formType == kFormTypeHolotape) {
                const BGSInventoryItem::Stack* stack = item->GetStackAt(stackIndex);
                if (stack) {
                    names.Add(item->GetDisplayFullName(*stack->extra));

                    const uint32_t entryID = apEntry->GetId();
                    BSTArray<uint32_t, BSTArrayHeapAllocator>& entryIDs = list->entryIDs;
                    const uint32_t capacity = entryIDs.capacity;
                    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&entryIDs);
                    const uint32_t index =
                        entryIDs.AddUninitialized(allocator, capacity, sizeof(entryID));
                    new (static_cast<uint32_t*>(entryIDs.data) + index) uint32_t(entryID);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140bce840

// @f4 0x140bce980
// <lambda_945222f2a9f0cb8b188d7a3b77d16a27>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bce990 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_945222f2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bce990

// @f4 0x140bcea00
// <lambda_d9eb38892195049cbc1f64dac7f809fb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bcea10 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_d9eb3889_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bcea10

// @f4 0x140bcea80
// <lambda_4fb0397741f15ef09f0e8d2585aeb924>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bcea90 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4fb03977_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bcea90

// @f4 0x140bceb00
// <lambda_71be04568616e8caded1c5a0700347e5>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bceb10 {
extern unsigned char* DAT_1458d0800;
void BSResource_Streamer_RescheduleEntry_4(void* apList, void* apObject, unsigned int auiValue);

bool lambda_71be0456_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_4(DAT_1458d0800 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bceb10

// @f4 0x140bceb80
// <lambda_58351bc37463869de2ac7648b08205f9>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140bceb90 {
extern unsigned char* DAT_1458cf070;
void BSResource_Streamer_RescheduleEntry_5(void* apList, void* apObject, unsigned int auiValue);

bool lambda_58351bc3_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_5(DAT_1458cf070 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140bceb90

// @f4 0x140bcec10
// <lambda_8d31610072572306a93d66d736d55b96>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bcec20 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140bcec20 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140bcec20 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140bcec20* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140bcec20* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_8d316100_op_call(void* context, Entry140bcec20** item)
{
    EntryManager140bcec20* manager = DAT_1438ccfd0;
    Entry140bcec20* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140bcec20

// @f4 0x140bcec60
// <lambda_8d31610072572306a93d66d736d55b96>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bcec70 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_8d316100(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bcec70

// @f4 0x140bcece0
// <lambda_df75aa3a3d0c6369a6ad7c8037cb59a5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bcecf0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_df75aa3a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140bcecf0

// @f4 0x140bced00
// <lambda_df75aa3a3d0c6369a6ad7c8037cb59a5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bced10 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_df75aa3a(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140bced10

// @f4 0x140bced50
// <lambda_468933603d5582004b956517bb76717d>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bced60 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_46893360_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bced60

// @f4 0x140bceda0
// <lambda_468933603d5582004b956517bb76717d>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bcedb0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_46893360(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140bcedb0

// @f4 0x140bcee00
// <lambda_8f876edf81b5b80035da32017bc4bb20>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bcee10 {
// The singleton is BSResource::EntryDB for BSTextureDB (src: constructor RTTI).
extern unsigned char* DAT_1458d0800;
extern void BSResource_EntryDB_Force_2(void* database, void** handle);

bool lambda_8f876edf_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, handle);
    return true;
}
}   // namespace f4m_140bcee10

// @f4 0x140bcee20
// <lambda_8f876edf81b5b80035da32017bc4bb20>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bcee30 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458d0800;
void BSResource_EntryDB_Force_2(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_8f876edf(EventSink* sink)
{
    BSResource_EntryDB_Force_2(DAT_1458d0800, sink);
    return true;
}
}   // namespace f4m_140bcee30

// @f4 0x140bcee50
// <lambda_6ff1789eaab3b6c8b42e1c1e5262ab70>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140bcee60 {
// The singleton is BSResource::EntryDB for BSMaterialDB (src: constructor RTTI).
extern unsigned char* DAT_1458cf070;
extern void BSResource_EntryDB_Force_3(void* database, void** handle);

bool lambda_6ff1789e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, handle);
    return true;
}
}   // namespace f4m_140bcee60

// @f4 0x140bcee70
// <lambda_6ff1789eaab3b6c8b42e1c1e5262ab70>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140bcee80 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1458cf070;
void BSResource_EntryDB_Force_3(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_6ff1789e(EventSink* sink)
{
    BSResource_EntryDB_Force_3(DAT_1458cf070, sink);
    return true;
}
}   // namespace f4m_140bcee80

// @f4 0x140bceec0
// <lambda_b5de0529028f694ae0e514ef0a038bb6>::operator()   aiprocess.h:1441
namespace f4m_140bceed0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_b5de0529_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bceed0

// @f4 0x140bcef00
// <lambda_515cab96af5abac769d67830fa9276c5>::operator()   aiprocess.h:1453
namespace f4m_140bcef10 {
void BSTArray_Add_2(void* apArg1);

int lambda_515cab96_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140bcef10

// @f4 0x140bcef40
// <lambda_8ca1b96e2a1cb43473b02f641bed68ba>::operator()   tesobjectrefr.h:1042
namespace f4m_140bcef50 {
class TESFile;
class TESObjectREFR;
class ContainerItemExtra;

class TESForm
{
public:
    enum FormType : uint8_t { kNote = 0x32 };
    virtual ~TESForm();

    TESFile** sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    FormType formType;
};

class TESBoundObject : public TESForm {};
class BGSNote : public TESBoundObject {};

class ContainerObject
{
public:
    int32_t count;
    TESBoundObject* obj;
    ContainerItemExtra* itemExtra;
};

template <unsigned IndexBits, unsigned AgeBits>
class BSUntypedPointerHandle
{
public:
    unsigned value;
};

template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public Handle
{
};

class ExtraDataList
{
public:
    void GetUniqueID(unsigned short& uniqueID, unsigned& baseID) const;
    BSPointerHandle<TESObjectREFR> GetOriginalReference() const;
};

template <class T>
class BSTSmartPointer
{
public:
    T* operator->() const { return pointer; }
    T* get() const { return pointer; }

private:
    T* pointer;
};

struct BGSInventoryItem
{
    struct Stack
    {
        virtual ~Stack();
        unsigned refCount;
        BSTSmartPointer<Stack> nextStack;
        BSTSmartPointer<ExtraDataList> extra;
        unsigned count;
        uint16_t flags;
    };

    TESBoundObject* object;
    BSTSmartPointer<Stack> stackData;
};

namespace BSContainer
{
enum ForEachResult { kStop, kContinue };
}

struct TerminalNoteResult
{
    BGSNote** note;
    unsigned short* uniqueID;
    unsigned* baseID;
    BSPointerHandle<TESObjectREFR>* originalReference;
};

struct TerminalNoteVisitor
{
    BGSInventoryItem* item;
    TerminalNoteResult* output;

    BSContainer::ForEachResult lambda_8ca1b96e_op_call(const ContainerObject* containerObject) const;
};

// src: PC_PDB_2019 0x140bcef50
BSContainer::ForEachResult TerminalNoteVisitor::lambda_8ca1b96e_op_call(const ContainerObject* containerObject) const
{
    BSContainer::ForEachResult status = BSContainer::kContinue;
    if (containerObject)
    {
        BGSInventoryItem& entry = *item;
        const unsigned count = static_cast<unsigned>(containerObject->count);
        entry.object = containerObject->obj;
        if (entry.stackData.get())
            entry.stackData->count = count < 1u ? 1u : count;

        BGSInventoryItem& savedEntry = *item;
        TerminalNoteResult& result = *output;
        if (savedEntry.object && savedEntry.object->formType == TESForm::kNote)
        {
            *result.note = static_cast<BGSNote*>(savedEntry.object);
            savedEntry.stackData->extra->GetUniqueID(*result.uniqueID, *result.baseID);
            *result.originalReference = savedEntry.stackData.get()->extra.get()->GetOriginalReference();
        }
        status = BSContainer::kStop;
    }
    return status;
}
}   // namespace f4m_140bcef50

// @f4 0x140bcf090
// <lambda_4ef44d26a407a55aa569b0e10f44a815>::operator()   tesobjectrefr.h:1042
namespace f4m_140bcf0a0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;
struct Object7;

struct Object
{
    Object3* m0;
    Object6* m8;
};

struct Object2
{
    int m0;
    uint8_t pad4[0x4];
    void* m8;
};

struct Object3
{
    Object5* m0;
    Object4* m8;
};

struct Object4
{
    uint8_t pad0[0x20];
    int m20;
};

struct Object5
{
    uint8_t pad0[0x1a];
    unsigned char m1a;
};

struct Object6
{
    Object7* m0;
};

struct Object7
{
    uint8_t pad0[0x260];
    unsigned char m260;
};

unsigned char BGSInventoryItem_IsQuestObject(void*, unsigned int);

int lambda_4ef44d26_op_call(Object* apArg1, Object2* apArg2)
{
    int value9 = 1;
    if (apArg2 != 0)
    {
        Object3* value = apArg1->m0;
        int value2 = apArg2->m0;
        value->m0 = (Object5*)apArg2->m8;
        if (value->m8 != 0)
        {
            value->m8->m20 = ((unsigned int)value2 < 1 ? 1 : value2);
        }
        Object3* value3 = apArg1->m0;
        Object6* value4 = apArg1->m8;
        int value7 = 1;
        if (value3->m0 != 0 && value3->m0->m1a == 0x32)
        {
            if ((BGSInventoryItem_IsQuestObject(value3, 0)) != 0)
            {
                value4->m0->m260 = 1;
                value7 = 0;
            }
        }
        value9 = value7;
    }
    return value9;
}
}   // namespace f4m_140bcf0a0

// @f4 0x140bcf170
// <lambda_e902a6b319690cac3f3beed3b166e19c>::operator()   aiprocess.h:1441
namespace f4m_140bcf180 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_e902a6b3_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_140bcf180

// @f4 0x140bcf1d0
// <lambda_9adff0596f5ec0793938b51355640afb>::operator()   extradataobjects.h:1304
namespace f4m_140bcf1e0 {
char* ExtraLinkedRef_GetReferenceFromData(char*, char*, uint8_t);
void lambda_8a3e806b_op_call(char*, char*, char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void lambda_9adff059_op_call(char* arg0, char* arg1)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x10));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x8));
    uint8_t value3 = *reinterpret_cast<uint8_t*>(value1);
    char* result4 = ExtraLinkedRef_GetReferenceFromData(value2, arg1, value3);
    char* value5 = *reinterpret_cast<char**>(arg1);
    char* value6 = *reinterpret_cast<char**>(arg0);
    lambda_8a3e806b_op_call(value6, value5, result4);
}
}   // namespace f4m_140bcf1e0

// @f4 0x140bcf250
// BSTArray<TerminalMenu::ListItem,BSTArrayHeapAllocator>::Add<BGSTerminal::MenuItem const &,BGSTerminal const *>   bstarray.inl:641
namespace f4m_140bcf260 {
// A pair of pointers, the item type of the array below.
struct PointerPair_140bcf260 {
    void* first;
    void* second;
};

// A BSTArray of pointer pairs on the heap allocator.
struct PointerPairArray_140bcf260 : BSTArrayHeapAllocator {
    BSTArrayBase base;

    uint32_t Add(const PointerPair_140bcf260& a_item)
    {
        BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
        uint32_t index = base.AddUninitialized(functor, capacity, sizeof(PointerPair_140bcf260));
        if (index != 0xFFFFFFFF)
            new (&static_cast<PointerPair_140bcf260*>(data)[index]) PointerPair_140bcf260(a_item);
        return index;
    }

    uint32_t BSTArray_Add_4(void* a_first, void* a_second);
};

// Appends the pair (a_first, a_second); returns its index, or -1 when the array could not grow.
uint32_t PointerPairArray_140bcf260::BSTArray_Add_4(void* a_first, void* a_second)
{
    PointerPair_140bcf260 item;
    item.second = a_second;
    item.first = a_first;
    return Add(item);
}
}   // namespace f4m_140bcf260

// @f4 0x140bcf2c0
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::Add<unsigned __int64>   bstarray.inl:629
namespace f4m_140bcf2d0 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;

extern uint32_t BSTArrayBase_AddUninitialized(void*, void*, uint32_t, uint32_t);
extern void BSTArrayHeapAllocator_ctor(void*);
extern void BSTArrayBase_ctor(void*);

struct Functor_140bcf2d0 {
    void* m_o00;
    void* m_o08;
};

uint32_t BSTArray_Add_5(void* arg1, uint64_t arg2) {
    uint32_t cap = *reinterpret_cast<uint32_t*>(reinterpret_cast<char*>(arg1) + 8);

    Functor_140bcf2d0 functor;
    functor.m_o00 = &DAT_142c4a948;
    functor.m_o08 = arg1;

    uint32_t idx = BSTArrayBase_AddUninitialized(
        reinterpret_cast<char*>(arg1) + 0x10,
        &functor,
        cap,
        0x20
    );

    functor.m_o00 = &DAT_142c496c8;

    if (idx != static_cast<uint32_t>(-1)) {
        char* data = *reinterpret_cast<char**>(arg1);
        char* elem = data + static_cast<uint64_t>(idx) * 0x20;
        if (elem != nullptr) {
            *reinterpret_cast<uint64_t*>(elem) = arg2;
            BSTArrayHeapAllocator_ctor(elem + 8);
            BSTArrayBase_ctor(elem + 0x18);
        }
    }

    return idx;
}
}   // namespace f4m_140bcf2d0

// @f4 0x140bcf480
// ArrayBuildHeap<BSFixedStringCS,<lambda_1c93480278bbdf914c77892f2bac9764>,BSScrapArrayAllocator>   bstarrayalg.inl:118
namespace f4m_140bcf490 {
struct BSFixedStringCS
{
    uint64_t opaque;
};

struct BSTArray
{
    uint8_t pad0[0x8];
    BSFixedStringCS* data;
};

struct Lambda {};

extern "C" void BSFixedStringCS_ctor(BSFixedStringCS* dest, const BSFixedStringCS* src);
extern "C" uint32_t BSFixedStringCS_QLength(const BSFixedStringCS* self);
extern "C" void BSFixedStringCS_op_assign(BSFixedStringCS* dest, const BSFixedStringCS* src);
extern "C" void BSFixedStringCS_dtor(const BSFixedStringCS* self);

void ArrayBuildHeap_f(BSTArray& arArray, unsigned int auiStart, unsigned int auiEnd, const Lambda& arFunctor)
{
    unsigned int start = auiStart * 2 + 1;
    BSFixedStringCS temp;
    BSFixedStringCS_ctor(&temp, &arArray.data[auiStart]);

    while (start < auiEnd)
    {
        if (start + 1 < auiEnd)
        {
            BSFixedStringCS* data = arArray.data;
            if ((int)(BSFixedStringCS_QLength(&data[start]) - BSFixedStringCS_QLength(&data[start + 1])) < 0)
                start = start + 1;
        }
        uint32_t childLength = BSFixedStringCS_QLength(&arArray.data[start]);
        if ((int)(childLength - BSFixedStringCS_QLength(&temp)) < 0)
            break;
        BSFixedStringCS_op_assign(&arArray.data[auiStart], &arArray.data[start]);
        auiStart = start;
        start = start * 2 + 1;
    }
    BSFixedStringCS_op_assign(&arArray.data[auiStart], &temp);
    BSFixedStringCS_dtor(&temp);
}
}   // namespace f4m_140bcf490

// @f4 0x140bcf570
// BSCRC32::CRC<void *>   bscrc32.h:107
namespace f4m_140bcf580 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140bcf580

// @f4 0x140bcf590
// BSCRC32::CRC<void *>   bscrc32.h:96
namespace f4m_140bcf5a0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

// Runs the 64-bit value behind `source` through the shared 32-bit mixing routine with the given seed and returns
// the result. The third parameter is not used; the stack layout shows the function takes one.
uint32_t BSCRC32_CRC_2(uint64_t* source, uint32_t seed, void* unused)
{
    uint32_t result;
    BSCRC32_GenerateCRC(&result, *source, seed);
    return result;
}
}   // namespace f4m_140bcf5a0

// @f4 0x140bcf5e0
// BSTArray<BSFixedStringCS,BSTArrayHeapAllocator>::ConstructItems<BSFixedStringCS const &>   bstarray.inl:1352
namespace f4m_140bcf5f0 {
class BSFixedStringCS {
    const char* data;
};
extern BSFixedStringCS* BSFixedStringCS_ctor(BSFixedStringCS*, const BSFixedStringCS&);

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    template<class Arg> void ConstructItems(unsigned aiStartIndex, unsigned aiCount, Arg aP0);
};

template<> template<>
// src: PC_PDB_2019 0x140bcf5f0
void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::ConstructItems<const BSFixedStringCS&>(
    unsigned aiStartIndex, unsigned aiCount, const BSFixedStringCS& aP0)
{
    BSFixedStringCS* next = static_cast<BSFixedStringCS*>(data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++next) {
        if (next)
            BSFixedStringCS_ctor(next, aP0);
    }
}
}   // namespace f4m_140bcf5f0

// @f4 0x140bcf660
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::ConstructItems<unsigned __int64>   bstarray.inl:1352
namespace f4m_140bcf670 {
void BSTArrayHeapAllocator_ctor(void* object);
void BSTArrayBase_ctor(void* object);

struct Entry32_140bcf670
{
    void* unk00;
    uint8_t unk08[0x10];
    uint8_t unk18[0x8];
};

struct Owner32_140bcf670
{
    Entry32_140bcf670* entries;
};

void BSTArray_ConstructItems(Owner32_140bcf670* owner, uint32_t index, uint32_t count, void* value)
{
    Entry32_140bcf670* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        if (entry)
        {
            entry->unk00 = value;
            BSTArrayHeapAllocator_ctor(&entry->unk08);
            BSTArrayBase_ctor(&entry->unk18);
        }
        ++entry;
    }
}
}   // namespace f4m_140bcf670

// @f4 0x140bcf6c0
// Find<TerminalMenu::ListItem,<lambda_f56ec4b9796df7816ab2b1557e08c0cc>,BSTArrayHeapAllocator,BGSTerminal const *>   bstarrayalg.h:197
namespace f4m_140bcf6d0 {
struct Entry
{
    uint64_t unknown000;
    uint64_t value;
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct SearchValue
{
    uint64_t value;
};

int Find_f(Object* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    while (startIndex < count)
    {
        if (result != -1)
            break;
        if (object->entries[startIndex].value == target->value)
            result = (int)startIndex;
        ++startIndex;
    }
    return result;
}
}   // namespace f4m_140bcf6d0

// @f4 0x140bcf710
// Find<HackingGame::WordBucket,ArrayEqualFunctor<HackingGame::WordBucket,unsigned int>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_140bcf720 {
struct Entry
{
    uint64_t first;
    uint8_t unknown008[0x18];
};

struct Object
{
    Entry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

int Find_2(Object* object, const uint32_t& key, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    if (startIndex < count)
    {
        do
        {
            if (result != -1)
                break;
            if (object->entries[startIndex].first == key)
                result = startIndex;
            ++startIndex;
        } while (startIndex < count);
    }
    return result;
}
}   // namespace f4m_140bcf720

// @f4 0x140bcf760
// Find<HackingGame::WordBucket,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.h:220
namespace f4m_140bcf770 {
struct FUN_140bcf770_Struct {
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t unk14;
};

extern "C" uint32_t Find_3(FUN_140bcf770_Struct* self, uint32_t* key)
{
    uint32_t count = self->unk10;
    uint32_t index = 0xFFFFFFFF;
    uint32_t i = 0;
    if (count != 0) {
        uint64_t offset = 0;
        do {
            if (index != 0xFFFFFFFF) {
                break;
            }
            uint64_t* data = reinterpret_cast<uint64_t*>(self->unk00);
            uint32_t value = *key;
            if (*(uint64_t*)(reinterpret_cast<uint8_t*>(data) + offset) == value) {
                index = i;
            }
            ++i;
            offset += 0x20;
        } while (i < count);
    }
    return index;
}
}   // namespace f4m_140bcf770

// @f4 0x140bcf7b0
// FindFirstGreaterEqualSorted<HackingGame::WordMapping,<lambda_c34bb0af4898ae4eeb1d27ec30cc136b>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:210
namespace f4m_140bcf7c0 {
extern unsigned int HackingGame_uiWordSize;

namespace HackingGame
{
    // Word entry on the terminal hacking board.  src: PC_PDB_2019
    struct WordMapping
    {
        BSFixedString strWord;
        unsigned int uiPosition;
        bool bRemoved;
    };
}

// Closure for the HackingGame word-position binary search comparator.  src: PC_PDB_2019
struct lambda_c34bb0af4898ae4eeb1d27ec30cc136b
{
    int operator()(const unsigned int& auiValue, const HackingGame::WordMapping& arMapping) const
    {
        if (auiValue < arMapping.uiPosition)
            return -1;
        return auiValue >= arMapping.uiPosition + (arMapping.bRemoved ? 0u : HackingGame_uiWordSize) ? 1 : 0;
    }
};

template <class T, class SortFunctor, class Allocator, class Key>
unsigned int FindFirstGreaterEqualSorted(
    const BSTArray<T, Allocator>& arArray,
    const Key& arValue,
    const SortFunctor& arFunctor,
    bool& arbFoundExact);

// src: PC_PDB_2019 0x140bcf7c0
template <>
unsigned int FindFirstGreaterEqualSorted<HackingGame::WordMapping, lambda_c34bb0af4898ae4eeb1d27ec30cc136b, BSTArrayHeapAllocator, unsigned int>(
    const BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>& arArray,
    const unsigned int& arValue,
    const lambda_c34bb0af4898ae4eeb1d27ec30cc136b& arFunctor,
    bool& arbFoundExact)
{
    arbFoundExact = false;
    int iResult = -1;
    int iLow = 0;
    unsigned int uiSize = arArray.size;
    if (!uiSize)
    {
        iResult = iLow;
    }
    else
    {
        // Q14: binding inner loop bounds preserves the shrink-wrapped rbx/rdi saves and entry register allocation.
        int iMin = iLow;
        int iMax = uiSize - 1;
        while (iMin <= iMax && iResult == -1)
        {
            int iMid = iMin + ((iMax - iMin) >> 1);
            const HackingGame::WordMapping* pBuffer = static_cast<const HackingGame::WordMapping*>(arArray.data);
            int iCmp = arFunctor(arValue, pBuffer[static_cast<unsigned int>(iMid)]);
            if (iCmp > 0)
                iMin = iMid + 1;
            else if (iCmp < 0)
                iMax = iMid - 1;
            else
            {
                iResult = iMid;
                arbFoundExact = true;
            }
        }
        if (iResult == -1)
            iResult = iMin;
    }
    return iResult;
}
}   // namespace f4m_140bcf7c0

// @f4 0x140bcf910
// BGSInventoryList::ForEach<<lambda_0be2aa1e9b2217c8178945811770cdaf> >   bgsinventorylist.h:151
namespace f4m_140bcf920 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140bcf920 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140bcf920* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140bcf920* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140bcf920 {
    explicit ReadLockGuard140bcf920(ReadWriteLock140bcf920* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140bcf920() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140bcf920* lock;
};

struct Collection140bcf920 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140bcf920 lock;  // 78

    void BGSInventoryList_ForEach(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_2(void* items, void* argument) throw();

// Run BSTArray_ForEach_2 on the items under the read lock.
void Collection140bcf920::BGSInventoryList_ForEach(void* argument)
{
    ReadLockGuard140bcf920 guard(&lock);
    BSTArray_ForEach_2(items, argument);
}
}   // namespace f4m_140bcf920

// @f4 0x140bcf960
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::ForEach<<lambda_3d3914177236ee1b3049dcf50b7e6f8c> >   bstarray.h:712
namespace f4m_140bcf970 {
// The callback tested for each element; returns 1 when the element passes.
int lambda_3b6d3d39_op_call(void* value, void* element);

// An array of pointers with the engine's begin()/end() accessors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSTArray_ForEach_3(PointerArray* array, void** value) {
    int result = 1;
    for (void* element : *array) {
        result = lambda_3b6d3d39_op_call(*value, element);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140bcf970

// @f4 0x140bcf9d0
// BSTArray<BGSTerminal::MenuItem,BSTArrayHeapAllocator>::ForEach<<lambda_592d46bb7b1b83f418d75362e79b92a8> >   bstarray.h:712
namespace f4m_140bcf9e0 {
struct Element
{
    uint8_t unknown000[0x28];
};

class Visitor
{
public:
    uint32_t lambda_592d46bb_op_call(Element* element);
};

class ElementArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    Element* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ElementArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    Element* begin = count == 0 ? 0 : data;
    Element* end = count == 0 ? 0 : data + count;
    for (Element* element = begin; element != end; ++element)
    {
        result = visitor->lambda_592d46bb_op_call(element);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bcf9e0

// @f4 0x140bcfa50
// BSTArray<PipboyObject *,BSTArrayHeapAllocator>::ForEach<<lambda_87f64408f8ff8503d1e1a0f0f59e56fb> >   bstarray.h:712
namespace f4m_140bcfa60 {
// The callback tested for each element; returns 1 when the element passes.
int lambda_2b4f0ff9_op_call(void* value, void* element);

// An array of pointers with the engine's begin()/end() accessors.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void** begin() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data); }
    void** end() const { return base.size == 0 ? 0 : static_cast<void**>(allocator.data) + base.size; }
};

int BSTArray_ForEach_4(PointerArray* array, void** value) {
    int result = 1;
    for (void* element : *array) {
        result = lambda_2b4f0ff9_op_call(*value, element);
        if (result != 1) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140bcfa60

// @f4 0x140bcfac0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<<lambda_9adff0596f5ec0793938b51355640afb> >   bstarray.h:700
namespace f4m_140bcfad0 {
// src: PC_PDB_2019 0x140bcfad0
// BSTArray<ExtraLinkedRef::LinkedRef,BSTSmallArrayHeapAllocator<16> >::ForEach<lambda>
namespace BSContainer { enum ForEachResult { kStop = 0, kContinue = 1 }; }

class BGSKeyword;
class TESObjectREFR;

class ExtraLinkedRef
{
public:
    struct LinkedRef
    {
        BGSKeyword* pKeyword;
        unsigned __int64 uiRefData;
    };
protected:
    TESObjectREFR* GetReferenceFromData(const LinkedRef& arData, bool abLoad) const;
    friend struct Functor_140bcfad0;
};

struct InnerFunctor_140bce770
{
    BSContainer::ForEachResult lambda_8a3e806b_op_call(BGSKeyword* apKeyword, TESObjectREFR* apRef) const; // <lambda_8a3e806b19528292376bd8bea3d0ed45>::operator()
};

struct Functor_140bcfad0
{
    const InnerFunctor_140bce770* pInner;
    const ExtraLinkedRef* pExtra;
    const bool* pbLoad;
    BSContainer::ForEachResult operator()(const ExtraLinkedRef::LinkedRef& arRef) const
    {
        return pInner->lambda_8a3e806b_op_call(arRef.pKeyword, pExtra->GetReferenceFromData(arRef, *pbLoad));
    }
};

template <unsigned int N> class BSTSmallArrayHeapAllocator
{
public:
    unsigned int uiCapacityAndFlag;
    unsigned int pad04;
    union
    {
        void* pHeap;
        char cBuffer[N];
    };
    void* GetData() const { return (uiCapacityAndFlag & 0x80000000) ? (void*)cBuffer : pHeap; }
};

template <class T, class Allocator> class LinkedRefArray_140bcfad0 : public Allocator
{
public:
    unsigned int uiSize; // +0x18
    T* begin() const { return uiSize == 0 ? NULL : (T*)Allocator::GetData(); }
    T* end() const { return uiSize == 0 ? NULL : (T*)Allocator::GetData() + uiSize; }
    template <class F> BSContainer::ForEachResult ForEach(F& arFunc) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (T* it = begin(), *last = end(); it != last; ++it)
        {
            eResult = arFunc(*it);
            if (eResult != BSContainer::kContinue)
                break;
        }
        return eResult;
    }
};

template BSContainer::ForEachResult LinkedRefArray_140bcfad0<ExtraLinkedRef::LinkedRef, BSTSmallArrayHeapAllocator<16> >::ForEach<Functor_140bcfad0>(Functor_140bcfad0&) const;
}   // namespace f4m_140bcfad0

// @f4 0x140bcfb80
// BSTArray<BGSInventoryItem,BSTArrayHeapAllocator>::ForEach<<lambda_bab6dcab47ecd49a5a4e5912ae5a0a11> >   bstarray.h:712
namespace f4m_140bcfb90 {
struct Form_140bcfb90
{
    char pad[0x1a];
    uint8_t type;               // 0x1a
};

struct Entry_140bcfb90
{
    Form_140bcfb90* form;
    void* extra;
};

struct Target_140bcfb90
{
    char pad[0x260];
    uint8_t flag;               // 0x260
};

bool BGSInventoryItem_IsQuestObject(Entry_140bcfb90* entry, void* arg) throw();

struct List_140bcfb90
{
    Entry_140bcfb90* data;      // 0x00
    uint32_t capacity;          // 0x08
    uint32_t pad0c;
    uint32_t size;              // 0x10

    Entry_140bcfb90* begin() { return size == 0 ? 0 : data; }
    Entry_140bcfb90* end() { return size == 0 ? 0 : data + size; }
};

static int Visit(Entry_140bcfb90* it, Target_140bcfb90** target)
{
    int result = 1;
    Form_140bcfb90* form = it->form;
    if (form && form->type == 0x32 && BGSInventoryItem_IsQuestObject(it, 0))
    {
        (*target)->flag = (uint8_t)result;
        result = 0;
    }
    return result;
}

int BSTArray_ForEach_5(List_140bcfb90* list, Target_140bcfb90** target)
{
    Entry_140bcfb90* it = list->begin();
    Entry_140bcfb90* last = list->end();
    int result = 1;
    for (; it != last; ++it)
    {
        result = Visit(it, target);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140bcfb90

// @f4 0x140bcfc30
// BGSInventoryList::ForEach<<lambda_bab6dcab47ecd49a5a4e5912ae5a0a11> >   bgsinventorylist.h:151
namespace f4m_140bcfc40 {
// The engine's read/write lock (BSReadWriteLock).
struct ReadWriteLock140bcfc40 {
    uint32_t writerThread;
    uint32_t lockCount;
};
void BSReadWriteLock_LockForRead(ReadWriteLock140bcfc40* lock) throw();  // lock for reading
void BSReadWriteLock_UnlockRead(ReadWriteLock140bcfc40* lock);          // unlock after reading

// Holds a read lock for the lifetime of the scope.
struct ReadLockGuard140bcfc40 {
    explicit ReadLockGuard140bcfc40(ReadWriteLock140bcfc40* lock) : lock(lock) { BSReadWriteLock_LockForRead(lock); }
    ~ReadLockGuard140bcfc40() { if (lock) BSReadWriteLock_UnlockRead(lock); }
    ReadWriteLock140bcfc40* lock;
};

struct Collection140bcfc40 {
    char pad00[0x58];
    char items[0x20];             // 58
    ReadWriteLock140bcfc40 lock;  // 78

    void BGSInventoryList_ForEach_2(void* argument);
};
// Work on the items with `argument`.
void BSTArray_ForEach_5(void* items, void* argument) throw();

// Run BSTArray_ForEach_5 on the items under the read lock.
void Collection140bcfc40::BGSInventoryList_ForEach_2(void* argument)
{
    ReadLockGuard140bcfc40 guard(&lock);
    BSTArray_ForEach_5(items, argument);
}
}   // namespace f4m_140bcfc40

// @f4 0x140bcfc80
// BSTArray<BGSTerminal::BodyTextItem,BSTArrayHeapAllocator>::ForEach<<lambda_de62e156ba0df0f49bf3a5eb28552f5a> >   bstarray.h:700
namespace f4m_140bcfc90 {
class TESObjectREFR;

namespace BSContainer {
    enum ForEachResult {
        kStop = 0,
        kContinue = 1
    };
}

namespace detail {
    template <class CharT, bool CaseSensitive>
    class BSFixedString {
    public:
        const CharT* data;
    };
}

class TESCondition {
public:
    bool IsTrue(TESObjectREFR* actionRef, TESObjectREFR* targetRef) const;

    void* head;
};

// src: PC_PDB_2019 0x1401b2e10
const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

extern TESObjectREFR* TerminalMenuUtils_spTerminalRef;
extern TESObjectREFR* pPlayer;

// One conditional text entry: the text is used when its conditions hold.
struct ConditionalText_140bcfc90 {
    detail::BSFixedString<char, true> text;
    TESCondition conditions;
};

// Stores the text of the first entry whose conditions hold.
struct FindConditionalText_140bcfc90 {
    BSContainer::ForEachResult operator()(const ConditionalText_140bcfc90& entry) const
    {
        if (entry.conditions.IsTrue(TerminalMenuUtils_spTerminalRef, pPlayer)) {
            *result = GetTextAfterLocalizationId_1401b2e10(entry.text);
        }
        return (BSContainer::ForEachResult)(*result == 0);
    }

    const char** result;
};

struct ConditionalTextArray_140bcfc90 {
    ConditionalText_140bcfc90* begin() const { return base.size == 0 ? 0 : static_cast<ConditionalText_140bcfc90*>(allocator.data); }
    ConditionalText_140bcfc90* end() const { return base.size == 0 ? 0 : static_cast<ConditionalText_140bcfc90*>(allocator.data) + base.size; }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Calls the functor on each entry until it asks to stop.
BSContainer::ForEachResult BSTArray_ForEach_6(const ConditionalTextArray_140bcfc90* entries, FindConditionalText_140bcfc90& functor)
{
    ConditionalText_140bcfc90* entry = entries->begin();
    ConditionalText_140bcfc90* last = entries->end();
    BSContainer::ForEachResult result = BSContainer::kContinue;
    for (; entry != last; ++entry) {
        result = functor(*entry);
        if (result != BSContainer::kContinue) {
            break;
        }
    }
    return result;
}
}   // namespace f4m_140bcfc90

// @f4 0x140bcfda0
// BGSInventoryList::ForEach<<lambda_e727f3b9d6bd9a36c41cd6cd87de8c78> >   bgsinventorylist.h:151
namespace f4m_140bcfdb0 {
class TESBoundObject;

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    struct Range {
        explicit Range(const BSTArray& arArray) {
            pFirst = pLast = nullptr;
            if (arArray.size) {
                pFirst = static_cast<T*>(arArray.data);
                pLast = pFirst + arArray.size;
            }
        }

        T* pFirst;
        T* pLast;
    };
};

class BSReadWriteLock {
public:
    void LockForRead();
    void UnlockRead();

    uint32_t uiWriterThread;
    int32_t iLock;
};

// Holds a read lock on a BSReadWriteLock for the lifetime of the scope.
class BSAutoReadLock {
public:
    explicit BSAutoReadLock(BSReadWriteLock* apLock) : pLock(apLock) { pLock->LockForRead(); }
    ~BSAutoReadLock() {
        if (pLock) {
            pLock->UnlockRead();
        }
    }

private:
    BSReadWriteLock* pLock;
};

class BGSInventoryItem {
public:
    TESBoundObject* pObject;
    void* pStackData;
};

namespace BSContainer {
enum ForEachResult {
    Continue = 0,
    Stop = 1,
};
}

// Holds the object the lambda looks for; only its object pointer at +0x8 is read.
struct InventorySearchTarget {
    void* pUnknown00;
    TESBoundObject* pObject;
};

// <lambda_e727f3b9d6bd9a36c41cd6cd87de8c78>: stops at the first item whose object is the searched one.
struct HasObjectFunctor {
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const {
        rbFound = arItem.pObject == rpTarget->pObject;
        return rbFound ? BSContainer::Stop : BSContainer::Continue;
    }

    bool& rbFound;
    InventorySearchTarget*& rpTarget;
};

template <class T>
class BSTEventSource {
public:
    void* pUnknown00;
    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    void* pUnknown50;
};

class BGSInventoryListEvent {
public:
    struct Event;
};

class BGSInventoryList : public BSTEventSource<BGSInventoryListEvent::Event> {
public:
    // BGSInventoryList::ForEach<<lambda_e727f3b9d6bd9a36c41cd6cd87de8c78> >
    void BGSInventoryList_ForEach_3(const HasObjectFunctor& arFunctor) const;

    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator> DataA;
    float fCachedWeight;
    uint32_t hOwner;
    mutable BSReadWriteLock RWLock;
};

// src: PC_PDB_2019 0x140bcfdb0
void BGSInventoryList::BGSInventoryList_ForEach_3(const HasObjectFunctor& arFunctor) const {
    BSAutoReadLock lock(&RWLock);
    BSTArray<BGSInventoryItem, BSTArrayHeapAllocator>::Range range(DataA);
    for (const BGSInventoryItem* it = range.pFirst; it != range.pLast; ++it) {
        if (arFunctor(*it) == BSContainer::Stop) {
            break;
        }
    }
}
}   // namespace f4m_140bcfdb0

// @f4 0x140bcfe50
// TESContainer::ForEachContainerObject<<lambda_2833ebb6757b88ebf637275fab8524f6> >   tescontainer.h:183
namespace f4m_140bcfe60 {
// src: PC_PDB_2019 0x140bcfe60 (TESContainer::ForEachContainerObject<lambda>, Game/Interface/Menus/TerminalMenu.cpp)
// Walks the container's objects. The lambda (modelled as a named functor; the real one is an anonymous lambda)
// fills a temporary inventory item from each object and checks whether it holds the wanted object; the walk stops once found.

namespace BSContainer
{
    // src: PC_PDB_2019 (BSContainer::ForEachResult)
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

class TESBoundObject;

// src: PC_PDB_2019 (ContainerObject)
struct ContainerObject
{
    int32_t count;              // 00
    TESBoundObject* pObject;    // 08
};

// src: PC_PDB_2019 (BGSInventoryItem)
class BGSInventoryItem
{
public:
    // src: PC_PDB_2019 (BGSInventoryItem::Stack)
    class Stack
    {
    public:
        char unk00[0x20];
        uint32_t uiCount;   // 20
    };

    void SetFromContainerObject(TESBoundObject* apObject, uint32_t auiCount)
    {
        pObject = apObject;
        if (pStackData)
            pStackData->uiCount = auiCount < 1 ? 1 : auiCount;
    }

    TESBoundObject* pObject;   // 00
    Stack* pStackData;         // 08
};

// The inner lambda of the caller: flags whether the item holds the wanted container object.  Reasoned name.
struct MatchContainerObject
{
    BSContainer::ForEachResult operator()(const BGSInventoryItem& arItem) const
    {
        rbFound = arItem.pObject == rpWanted->pObject;
        return rbFound ? BSContainer::kStop : BSContainer::kContinue;
    }

    bool& rbFound;
    ContainerObject*& rpWanted;
};

// The outer lambda: captures the temporary item and the inner lambda by reference.  Reasoned name.
struct ForEachContainerObjectMatch
{
    BSContainer::ForEachResult operator()(ContainerObject* apObject) const
    {
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        if (apObject)
        {
            rItem.SetFromContainerObject(apObject->pObject, apObject->count);
            eResult = rMatch(rItem);
        }
        return eResult;
    }

    BGSInventoryItem& rItem;
    const MatchContainerObject& rMatch;
};

// src: PC_PDB_2019 (TESContainer)
class TESContainer
{
public:
    template <class T>
    BSContainer::ForEachResult ForEachContainerObject(const T& arFunc);

    void* vtable;                           // 00 BaseFormComponent
    ContainerObject** pContainerObjectsA;   // 08
    uint32_t uiNumContainerObjects;         // 10
};

template <class T>
BSContainer::ForEachResult TESContainer::ForEachContainerObject(const T& arFunc)
{
    BSContainer::ForEachResult eResult = BSContainer::kContinue;
    for (uint32_t i = 0; i < uiNumContainerObjects; ++i)
    {
        ContainerObject* pObject = pContainerObjectsA[i];
        eResult = arFunc(pObject);
        if (eResult != BSContainer::kContinue)
            i = uiNumContainerObjects;
    }
    return eResult;
}

template BSContainer::ForEachResult TESContainer::ForEachContainerObject<ForEachContainerObjectMatch>(const ForEachContainerObjectMatch&);
}   // namespace f4m_140bcfe60

// @f4 0x140bcfee0
// TESContainer::ForEachContainerObject<<lambda_4ef44d26a407a55aa569b0e10f44a815> >   tescontainer.h:183
namespace f4m_140bcfef0 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESObjectREFR;
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
template<class T,class Handle>class BSPointerHandle:public Handle {
public:BSPointerHandle(){}BSPointerHandle(const BSPointerHandle& other){value=other.value;}
 BSPointerHandle& operator=(const BSPointerHandle& other){value=other.value;return *this;}
};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESBoundObject:public TESForm {};
class BGSNote:public TESBoundObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 bool IsQuestObject(unsigned int)const;
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};

class TerminalMenu {
 unsigned char menuState[608];
public:bool bAutoEjectHolotapeOnExit;
};
struct QuestHolotapeVisitor {
 TerminalMenu* menu;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  TESBoundObject* object=item.pObject;
  if(object&&object->cFormType==0x32&&item.IsQuestObject(0)) {
   menu->bAutoEjectHolotapeOnExit=true;
   result=BSContainer::kStop;
  }
  return result;
 }
};
struct ContainerQuestHolotapeVisitor {
 BGSInventoryItem& item;QuestHolotapeVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140bcfef0
// src: reasoned names for the quest-holotape visitor and captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerQuestHolotapeVisitor>(const ContainerQuestHolotapeVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_140bcfef0

// @f4 0x140bcffa0
// TESContainer::ForEachContainerObject<<lambda_8ca1b96e2a1cb43473b02f641bed68ba> >   tescontainer.h:183
namespace f4m_140bcffb0 {
namespace BSContainer { enum ForEachResult {kStop,kContinue}; }
class TESObjectREFR;
template<unsigned int Bits,unsigned int Flags>class BSUntypedPointerHandle {public:unsigned int value;};
template<class T,class Handle>class BSPointerHandle:public Handle {
public:BSPointerHandle(){}BSPointerHandle(const BSPointerHandle& other){value=other.value;}
 BSPointerHandle& operator=(const BSPointerHandle& other){value=other.value;return *this;}
};
class ExtraDataList {
public:
 void GetUniqueID(unsigned short&,unsigned int&)const;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> > GetOriginalReference()const;
};
struct BSTSmartPointerIntrusiveRefCount;
template<class T,class Manager=BSTSmartPointerIntrusiveRefCount>class BSTSmartPointer {public:T* pPtr;T* operator->()const{return pPtr;} T* get()const{return pPtr;}};
class BaseFormComponent {public:virtual ~BaseFormComponent();};
class TESForm:public BaseFormComponent {
public:void* SourceFiles;unsigned int iFormFlags,iFormID;unsigned short sInGameFormFlags;unsigned char cFormType;
};
class TESBoundObject:public TESForm {};
class BGSTerminal:public TESBoundObject {};
class BSIntrusiveRefCounted {public:unsigned int uiRefCount;};
class BGSInventoryItem {
public:
 class Stack:public BSIntrusiveRefCounted {
 public:virtual ~Stack();BSTSmartPointer<Stack> spNextStack;BSTSmartPointer<ExtraDataList> spExtra;unsigned int uiCount;unsigned short usFlags;
 };
 TESBoundObject* pObject;BSTSmartPointer<Stack> spStackData;
};
class ContainerObject {public:unsigned int uiCount;TESBoundObject* pObject;};
class TESContainer:public BaseFormComponent {
public:ContainerObject** pContainerObjectsA;unsigned int uiNumContainerObjects;
 template<class F>BSContainer::ForEachResult ForEachContainerObject(const F&);
};
// Capture names describe their measured use; the original closure has no source name.
struct TerminalIdentityVisitor {
 BGSTerminal*& terminal;unsigned short& uniqueID;unsigned int& ownerID;
 BSPointerHandle<TESObjectREFR,BSUntypedPointerHandle<21,5> >& originalReference;
 BSContainer::ForEachResult operator()(const BGSInventoryItem& item)const {
  TESBoundObject* object=item.pObject;
  if(object&&object->cFormType==0x32) {
   terminal=static_cast<BGSTerminal*>(object);
   item.spStackData->spExtra->GetUniqueID(uniqueID,ownerID);
   originalReference=item.spStackData->spExtra->GetOriginalReference();
  }
  return BSContainer::kStop;
 }
};
struct ContainerTerminalVisitor {
 BGSInventoryItem& item;TerminalIdentityVisitor& functor;
 BSContainer::ForEachResult operator()(const ContainerObject* entry)const {
  BSContainer::ForEachResult result=BSContainer::kContinue;
  if(entry) {
   unsigned int count=entry->uiCount;
   BGSInventoryItem& current=item;
   current.pObject=entry->pObject;
   if(current.spStackData.pPtr)current.spStackData.pPtr->uiCount=count<1?1:count;
   result=functor(item);
  }
  return result;
 }
};
// src: PC_PDB_2019 0x140bcffb0
// src: reasoned names for the terminal identity visitor and its captures
template<>
BSContainer::ForEachResult TESContainer::ForEachContainerObject<ContainerTerminalVisitor>(const ContainerTerminalVisitor& arFunc) {
 using namespace BSContainer;
 ForEachResult result=kContinue;
 for(unsigned int i=0;i<uiNumContainerObjects;++i) {
  result=arFunc(pContainerObjectsA[i]);
  if(result!=kContinue)i=uiNumContainerObjects;
 }
 return result;
}
}   // namespace f4m_140bcffb0

// @f4 0x140bd01b0
// TESObjectREFR::ForEachInventoryItem<<lambda_e727f3b9d6bd9a36c41cd6cd87de8c78> >   tesobjectrefr.h:1031
namespace f4m_140bd01c0 {
extern "C" void BGSInventoryList_ForEach_3(void* self, void* param);
extern "C" void* TESObjectREFR_HasContainer(void* self);
extern "C" void* BGSInventoryItem_GetScratchItem();
extern "C" void TESContainer_ForEachContainerObject(void* self, void* param);

struct FUN_140225990_Struct
{
    uint8_t unk00[0xf8];
    void* unkf8;
};

extern "C" void TESObjectREFR_ForEachInventoryItem(FUN_140225990_Struct* self, void* param_rdx, uint8_t param_r8)
{
    void* p = self->unkf8;
    if (p != nullptr) {
        BGSInventoryList_ForEach_3(p, param_rdx);
        return;
    }
    if (param_r8 != 0) {
        return;
    }
    void* obj = TESObjectREFR_HasContainer(self);
    if (obj != nullptr) {
        void* v = BGSInventoryItem_GetScratchItem();
        void* local[2];
        local[0] = v;
        local[1] = param_rdx;
        TESContainer_ForEachContainerObject(obj, local);
    }
}
}   // namespace f4m_140bd01c0

// @f4 0x140bd0220
// PipboyInventoryData::ForEachItem<<lambda_2b4f0ff9327b4c5010433ba299a5e863> >   pipboyinventorydata.h:444
namespace f4m_140bd0230 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_2b4f0ff9_op_call(Item* item);
};

class ItemArray
{
public:
    void PipboyInventoryData_ForEachItem(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::PipboyInventoryData_ForEachItem(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->lambda_2b4f0ff9_op_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_140bd0230

// @f4 0x140bd0290
// PipboyInventoryData::ForEachItem<<lambda_3b6d3d398dc710432da1801cf3e1cafb> >   pipboyinventorydata.h:444
namespace f4m_140bd02a0 {
class Item;

class ItemVisitor
{
public:
    uint32_t lambda_3b6d3d39_op_call(Item* item);
};

class ItemArray
{
public:
    void PipboyInventoryData_ForEachItem_2(ItemVisitor* visitor);

    uint8_t unknown000[0x150];
    Item** items;
    uint8_t unknown158[0x8];
    uint32_t count;
};

void ItemArray::PipboyInventoryData_ForEachItem_2(ItemVisitor* visitor)
{
    Item** begin = count == 0 ? 0 : items;
    Item** end = count == 0 ? 0 : items + count;
    for (Item** element = begin; element != end; ++element)
    {
        uint32_t result = visitor->lambda_3b6d3d39_op_call(*element);
        if (result != 1)
            break;
    }
}
}   // namespace f4m_140bd02a0

// @f4 0x140bd0390
// ExtraLinkedRef::ForEachPair<<lambda_8a3e806b19528292376bd8bea3d0ed45> >   extradataobjects.h:1302
namespace f4m_140bd03a0 {
struct Object
{
    uint8_t unknown000[0x18];
    uint8_t unknown018;
};

struct CallArgs
{
    void* unknown000;
    void* unknown008;
    uint8_t* flagPtr;
};

void BSTArray_ForEach_7(void* object, CallArgs* args);

void ExtraLinkedRef_ForEachPair(Object* object, void* source, uint8_t flag)
{
    CallArgs args;
    args.unknown000 = source;
    args.unknown008 = object;
    args.flagPtr = &flag;
    BSTArray_ForEach_7(&object->unknown018, &args);
}
}   // namespace f4m_140bd03a0

// @f4 0x140bd03c0
// BSTScatterTableKernel<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsign   bstscattertable.h:342
namespace f4m_140bd03d0 {
struct Entry {
    uint64_t key;
    uint32_t value;
    uint32_t pad;
    Entry* next;
};
struct Table {
    uint32_t pad0;
    uint32_t cap;
    void* pad8;
    Entry* sentinel;
};
bool BSTScatterTableKernel_GetAt(Table* t, Entry* entries, uint32_t hash, uint64_t* keyPtr, uint32_t* outVal) {
    Entry* found = 0;
    if (entries) {
        Entry* e = &entries[hash & (t->cap - 1)];
        if (e && e->next) {
            uint64_t k = *keyPtr;
            do {
                if (e->key == k) {
                    found = e;
                    break;
                }
                e = e->next;
            } while (e && e != t->sentinel);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->value;
    }
    return ok;
}
}   // namespace f4m_140bd03d0

// @f4 0x140bd0430
// HeapSort<HackingGame::WordMapping,<lambda_2ad3bb42a3097008d79d1668238150a4>,BSTArrayHeapAllocator>   bstarrayalg.inl:148
namespace f4m_140bd0440 {
struct SortEntry
{
    uint8_t unknown000[0x10];
};

struct SortArray
{
    SortEntry& operator[](uint32_t index) { return entries[index]; }

    SortEntry* entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

void ArrayBuildHeap_2(SortArray* array, int index, uint32_t count, void* compare);
void BSTArrayInternal_SwapElements(void* first, void* second, void* scratch, uint32_t size);

// Heap sort: builds the heap, then moves the largest entry to the end one at a time.
void HeapSort_f(SortArray* array, void* compare)
{
    if (array->count > 1)
    {
        for (int index = static_cast<int>(array->count / 2) - 1; index >= 0; --index)
            ArrayBuildHeap_2(array, index, array->count, compare);

        for (int last = array->count - 1; last > 0; --last)
        {
            SortEntry scratch;
            BSTArrayInternal_SwapElements(&(*array)[0], &(*array)[last], &scratch, sizeof(SortEntry));
            ArrayBuildHeap_2(array, 0, last, compare);
        }
    }
}
}   // namespace f4m_140bd0440

// @f4 0x140bd04c0
// HeapSort<BSFixedStringCS,<lambda_1c93480278bbdf914c77892f2bac9764>,BSScrapArrayAllocator>   bstarrayalg.inl:148
namespace f4m_140bd04d0 {
// Heap-sorts the pointer array (data at +0x08, count at +0x18) with a_compare: builds the heap, then repeatedly moves
// the top element to the end and sifts down the rest.

template <class T>
inline void Swap(T& a_lhs, T& a_rhs)
{
	T temp = a_lhs;
	a_lhs = a_rhs;
	a_rhs = temp;
}

struct HeapSortArray
{
	void HeapSort_2(void* a_compare);
	void ArrayBuildHeap_f(int32_t a_start, int32_t a_end, void* a_compare);

	uint64_t unk00;   // 00
	void** data;      // 08
	uint64_t unk10;   // 10
	uint32_t count;   // 18
};

void HeapSortArray::HeapSort_2(void* a_compare)
{
	uint32_t size = count;
	if (size > 1) {
		for (int32_t i = static_cast<int32_t>(size >> 1) - 1; i >= 0; --i)
			ArrayBuildHeap_f(i, count, a_compare);
		for (int32_t i = count - 1; i > 0; --i) {
			Swap(data[0], data[i]);
			ArrayBuildHeap_f(0, i, a_compare);
		}
	}
}
}   // namespace f4m_140bd04d0

// @f4 0x140bd0570
// IsInArray<TerminalMenu::ListItem,<lambda_f56ec4b9796df7816ab2b1557e08c0cc>,BSTArrayHeapAllocator,BGSTerminal const *>   bstarrayalg.h:305
namespace f4m_140bd0580 {
bool IsInArray_f(const void* arr, const uint64_t* key)
{
    const uint8_t* base = static_cast<const uint8_t*>(arr);
    uint32_t size = *reinterpret_cast<const uint32_t*>(base + 0x10);
    uint32_t idx = static_cast<uint32_t>(-1);
    for (uint32_t i = 0; i < size && idx == static_cast<uint32_t>(-1); ++i) {
        const uint8_t* p = *reinterpret_cast<const uint8_t* const*>(base) + i * 16ULL;
        if (*reinterpret_cast<const uint64_t*>(p + 0x8) == *key) {
            idx = i;
        }
    }
    return idx != static_cast<uint32_t>(-1);
}
}   // namespace f4m_140bd0580

// @f4 0x140bd05d0
// BSTScatterTableBase<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsigned   bstscattertable.h:962
namespace f4m_140bd05e0 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140bd05e0

// @f4 0x140bd0690
// HackingGame::MakeHexString<21>   terminalmenu.cpp:789
namespace f4m_140bd06a0 {
template <unsigned N>
class BSStaticStringT
{
public:
    char m_pBuffer[24];
    char* m_pData;
    unsigned short m_usLength;
    unsigned short m_usCapacity;

    bool Set(const char* apSrc, size_t auiMaxLen = 0)
    {
        size_t len = auiMaxLen ? auiMaxLen : strlen(apSrc);
        size_t needed = len + 1;
        if (needed > m_usCapacity)
        {
            m_pData = m_pBuffer;
            m_usCapacity = N;
            if (needed > N)
            {
                needed = N;
            }
        }
        if (needed <= len)
        {
            len = needed - 1;
        }
        if (!m_pData)
        {
            return false;
        }
        if (m_usCapacity >= 1)
        {
            size_t room = m_usCapacity < len ? m_usCapacity : len;
            if (apSrc + len > m_pData && m_pData + room > apSrc)
            {
                memmove_s(m_pData, room, apSrc, len);
            }
            else
            {
                memcpy_s(m_pData, room, apSrc, len);
            }
            m_pData[len] = 0;
            m_usLength = static_cast<unsigned short>(len <= 0xffff ? len : 0xffff);
        }
        else
        {
            m_usLength = 0;
        }
        return true;
    }

    BSStaticStringT& operator=(const char* apSrc)
    {
        Set(apSrc);
        return *this;
    }
};

static inline char HexDigit(int aiValue)
{
    unsigned char nibble = static_cast<unsigned char>(aiValue & 0xf);
    return static_cast<char>(nibble < 10 ? nibble + '0' : nibble + '7');
}

namespace HackingGame
{
    static inline char HexDigit(int aiValue)
    {
        unsigned char nibble = static_cast<unsigned char>(aiValue & 0xf);
        return static_cast<char>(nibble < 10 ? nibble + '0' : nibble + '7');
    }

    template <unsigned N>
    void MakeHexString(unsigned __int64 auiMemAddress, BSStaticStringT<N>& arStringOUT);

    // src: PC_PDB_2019 0x140bd06a0
    template <>
    void MakeHexString<21>(unsigned __int64 auiMemAddress, BSStaticStringT<21>& arStringOUT)
    {
        char tempBuf[7] = "0x";
        for (int i = 0; i < 4; ++i)
        {
            tempBuf[5 - i] = HexDigit(static_cast<int>(auiMemAddress & 0xffff) >> (4 * i));
        }
        tempBuf[6] = 0;
        arStringOUT = tempBuf;
    }
}
}   // namespace f4m_140bd06a0

// @f4 0x140bd0810
// BSTScatterTableKernel<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsign   bstscattertable.h:438
namespace f4m_140bd0820 {
struct HashEntry
{
    uint64_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

inline void Construct(HashEntry* entry, const uint64_t* key, const uint32_t* value, HashEntry* next)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint64_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint64_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Construct(bucket, key, value, table->chainEnd);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Construct(freeEntry, key, value, bucket->next);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Construct(bucket, key, value, table->chainEnd);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140bd0820

// @f4 0x140bd0980
// BSTScatterTableBase<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsigned   bstscattertable.h:1058
namespace f4m_140bd0990 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140bd0990

// @f4 0x140bd0a10
// SortedFind<HackingGame::WordMapping,<lambda_c34bb0af4898ae4eeb1d27ec30cc136b>,BSTArrayHeapAllocator,unsigned int>   bstarrayalg.inl:372
namespace f4m_140bd0a20 {
uint32_t FindFirstGreaterEqualSorted_f(uint32_t, char*, char*, uint8_t*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t SortedFind_f(uint32_t arg0, char* arg1, char* arg2)
{
    uint8_t out1;
    out1 = 0x0;
    uint32_t result1 = FindFirstGreaterEqualSorted_f(arg0, arg1, arg2, &out1);
    uint32_t value2 = arg0 | 0xffffffff;
    uint8_t value3 = out1;
    uint32_t value4 = value3 != 0 ? result1 : value2;
    return value4;
}
}   // namespace f4m_140bd0a20

// @f4 0x140bd0a40
// BSVisit::TraverseScenegraphAVObjects<<lambda_a6a7630a5f574fceefc5fcdb3b82e31c> >   bsnodevisitation.h:431
namespace f4m_140bd0a50 {
struct TraversalChildren {
    char pad_000[0x128];
    void** children;
    char pad_130[2];
    unsigned short childCount;
};

struct TraversalNode {
    virtual void slot0();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual TraversalChildren* GetChildren();
};

struct TraversalVisitor;

int lambda_a6a7630a_op_call(TraversalVisitor* visitor, TraversalNode* node);

// Visit a node, then its children in order, stopping early on a result of 1; a result of 2 skips the node.
int BSVisit_TraverseScenegraphAVObjects(TraversalNode* node, TraversalVisitor* visitor)
{
    unsigned int index = 0;
    int result = 0;
    if (node) {
        result = lambda_a6a7630a_op_call(visitor, node);
        if (result == 2) {
            result = 0;
        } else {
            TraversalChildren* group = node->GetChildren();
            if (group) {
                unsigned int count = group->childCount;
                for (; index < count && result != 1; ++index) {
                    TraversalNode* child = static_cast<TraversalNode*>(group->children[index]);
                    result = BSVisit_TraverseScenegraphAVObjects(child, visitor);
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140bd0a50

// @f4 0x140bd0b20
// BSScrapArray<BSFixedStringCS>::BSScrapArray<BSFixedStringCS>   bsscraparray.inl:23
namespace f4m_140bd0b30 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls140bd0b30 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls140bd0b30* BSScrapArray_ctor();
};

extern void BSTArrayBase_ctor(void*);

Cls140bd0b30* Cls140bd0b30::BSScrapArray_ctor()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140bd0b30

// @f4 0x140bd0b70
// BSTArray<BGSTerminal *,BSTArrayHeapAllocator>::BSTArray<BGSTerminal *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bd0b80 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bd0b80

// @f4 0x140bd0b90
// BSTArray<TerminalMenu::ListItem,BSTArrayHeapAllocator>::BSTArray<TerminalMenu::ListItem,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bd0ba0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bd0ba0

// @f4 0x140bd0bb0
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bd0bc0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bd0bc0

// @f4 0x140bd0bd0
// BSTArray<BSFixedStringCS,BSScrapArrayAllocator>::BSTArray<BSFixedStringCS,BSScrapArrayAllocator>   bstarray.inl:43
namespace f4m_140bd0be0 {
// Stand-in (Q5 flagged until include/ has the class).
class Cls141db1380 {
public:
    void* f00;          // +0x00
    void* f08;          // +0x08
    uint32_t f10;       // +0x10
    char pad[4];        // +0x14 .. +0x17 (Q4 debt)
    void* f18;          // +0x18

    Cls141db1380* BSTArray_ctor_4();
};

extern void BSTArrayBase_ctor(void*);

Cls141db1380* Cls141db1380::BSTArray_ctor_4()
{
    f00 = 0;
    f08 = 0;
    f10 = 0;
    BSTArrayBase_ctor(&f18);
    return this;
}
}   // namespace f4m_140bd0be0

// @f4 0x140bd0c00
// BSTArray<BSFixedStringCS,BSTArrayHeapAllocator>::BSTArray<BSFixedStringCS,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bd0c10 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bd0c10

// @f4 0x140bd0c20
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140bd0c30 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_6(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140bd0c30

// @f4 0x140bd0ca0
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>   bstobjectarena.h:145
namespace f4m_140bd0cb0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140bd0cb0

// @f4 0x140bd0da0
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::ConcreteEventCallbackFactory<TerminalRunResultsCallback>   tesobjectrefr_events.h:92
namespace f4m_140bd0db0 {
uint64_t REFREventCallbacks_IEventCallbackFactory_RegisterFactory(uint64_t);

extern unsigned char DAT_142d26d30[];

uint64_t REFREventCallbacks_ConcreteEventCallbackFactory_ctor(uint64_t arg1, uint64_t arg2)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x58) = 0;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142d26d30);
    static_cast<uint32_t>(strncpy_s(reinterpret_cast<char*>((arg1 + 8)), static_cast<size_t>(static_cast<uint32_t>(static_cast<uint64_t>(0x4f) + 0x1)), reinterpret_cast<const char*>(arg2), static_cast<size_t>(0x4f)));
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(arg1);
    return arg1;
}
}   // namespace f4m_140bd0db0

// @f4 0x140bd0e20
// TMenuFactory<TerminalMenu,&g_pTerminalMenuNameA>::TMenuFactory<TerminalMenu,&g_pTerminalMenuNameA>   tmenufactory.h:39
namespace f4m_140bd0e30 {
struct TerminalMenuRegistration;
struct UIRegistry;
struct UIRegistryStorage;
struct MenuOpenContext;
struct Menu;
struct MenuContext;

extern UIRegistry* DAT_1458d0898;
extern UIRegistryStorage DAT_145a66dd0;
UIRegistry* UI_ctor(UIRegistryStorage* storage);
Menu* TMenuFactory_CreateMenu(const MenuContext& context);
void UI_RegisterMenu(UIRegistry* registry, const char* name, Menu* (*create)(const MenuContext&), MenuOpenContext* context);

inline UIRegistry* GetMenuRegistry()
{
    UIRegistry* registry = DAT_1458d0898;
    if (!registry)
    {
        registry = UI_ctor(&DAT_145a66dd0);
        DAT_1458d0898 = registry;
    }
    return registry;
}

TerminalMenuRegistration* TMenuFactory_ctor(TerminalMenuRegistration* registration, MenuOpenContext* context)
{
    UI_RegisterMenu(GetMenuRegistry(), "TerminalMenu", TMenuFactory_CreateMenu, context);
    return registration;
}
}   // namespace f4m_140bd0e30

// @f4 0x140bd0e80
// TMenuFactory<TerminalMenuButtons,&g_pTerminalMenuButtonsNameA>::TMenuFactory<TerminalMenuButtons,&g_pTerminalMenuButtonsNameA>   tmenufactory.h:39
namespace f4m_140bd0e90 {
struct UI;
struct UIPool;
struct Menu;
struct Registration;
struct Argument;

extern UI* DAT_1458d0898;
extern UIPool DAT_145a66dd0;
UI* UI_ctor(UIPool* pool);
Menu* TMenuFactory_CreateMenu_2(Argument* argument);
void UI_RegisterMenu(UI* ui, const char* name, Menu* (*create)(Argument*), Argument* argument);

// Registers the TerminalMenuButtons creator with the UI, creating the UI on first use.  src: STRING "TerminalMenuButtons"
Registration* TMenuFactory_ctor_2(Registration* registration, Argument* argument)
{
    if (!DAT_1458d0898)
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    UI_RegisterMenu(DAT_1458d0898, "TerminalMenuButtons", TMenuFactory_CreateMenu_2, argument);
    return registration;
}
}   // namespace f4m_140bd0e90

// @f4 0x140bd0ee0
// HolotapeMenuItemHandler::HolotapeMenuItemHandler   terminalmenu.cpp:86
namespace f4m_140bd0ef0 {
void BGSTerminal_MenuItem_ctor(void* apThis);

void* HolotapeMenuItemHandler_ctor(void* apThis)
{
	BGSTerminal_MenuItem_ctor(apThis);
	return apThis;
}
}   // namespace f4m_140bd0ef0

// @f4 0x140bd0f00
// TerminalMenuUtils::HolotapeSelectionCallback::HolotapeSelectionCallback
namespace f4m_140bd0f10 {
// BSTArrayBase::BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_ctor(void* array);
// BSTArrayHeapAllocator::BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_ctor(void* allocator);

// An array on the heap.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSTArray {
    BSTArray() { BSTArrayHeapAllocator_ctor(&allocator); BSTArrayBase_ctor(&base); }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A count of the owners of an object.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
struct BSIntrusiveRefCounted {
    BSIntrusiveRefCounted() : refCount(0) {}

    uint32_t refCount;
};

namespace TerminalMenuUtils {
// Called when a holotape is chosen.  src: modding community (Buffout 4 PDB, name); layout src: reasoned
class HolotapeSelectionCallback : public BSIntrusiveRefCounted {
public:
    HolotapeSelectionCallback();

    virtual ~HolotapeSelectionCallback();
    BSTArray holotapes;
};

// src: modding community (Buffout 4 PDB)
HolotapeSelectionCallback::HolotapeSelectionCallback()
{
}
}
}   // namespace f4m_140bd0f10

// @f4 0x140bd0fc0
// HackingGame::WordBucket::WordBucket   terminalmenu.cpp:415
namespace f4m_140bd0fd0 {
struct Task
{
    uint8_t unknown000[0x10];
    uint64_t state;
};

struct Object
{
    void* unknown000;
    Task task;
};

void BSTArrayHeapAllocator_ctor(Task* task);
void BSTArrayBase_ctor(uint64_t* state);

Object* HackingGame_WordBucket_ctor(Object* object, void* source)
{
    Task* task = &object->task;
    object->unknown000 = source;
    BSTArrayHeapAllocator_ctor(task);
    BSTArrayBase_ctor(&task->state);
    return object;
}
}   // namespace f4m_140bd0fd0

// @f4 0x140bd0ff0
// HackingGame::WordMapping::WordMapping
namespace f4m_140bd1000 {
void BSFixedStringCS_ctor(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* HackingGame_WordMapping_ctor(char* arg0, char* arg1)
{
    BSFixedStringCS_ctor(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value2;
    uint8_t value3 = *reinterpret_cast<uint8_t*>((arg1 + 0xC));
    *reinterpret_cast<uint8_t*>((arg0 + 0xC)) = value3;
    return arg0;
}
}   // namespace f4m_140bd1000

// @f4 0x140bd1020
// HackingGame::WordMapping::WordMapping   terminalmenu.cpp:405
namespace f4m_140bd1030 {
struct FixedString
{
    const void* entry;
};

struct NamedEntry
{
    FixedString name;
    uint32_t index;
    bool initialized;
};

FixedString* BSFixedStringCS_ctor(FixedString* destination, const FixedString& source);

NamedEntry* HackingGame_WordMapping_ctor_2(NamedEntry* entry, const FixedString& name, uint32_t index)
{
    BSFixedStringCS_ctor(&entry->name, name);
    entry->index = index;
    entry->initialized = false;
    return entry;
}
}   // namespace f4m_140bd1030

// @f4 0x140bd1090
// BSTArray<BGSTerminal *,BSTArrayHeapAllocator>::~BSTArray<BGSTerminal *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bd10a0 {
struct BGSTerminal;  // BGSTerminal
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSTerminal*, BSTArrayHeapAllocator>
struct BGSTerminalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSTerminalPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140bd10a0

// @f4 0x140bd10d0
// BSTArray<TerminalMenu::ListItem,BSTArrayHeapAllocator>::~BSTArray<TerminalMenu::ListItem,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bd10e0 {
struct TerminalMenu_ListItem;  // TerminalMenu::ListItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>
struct TerminalMenu_ListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TerminalMenu_ListItemArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140bd10e0

// @f4 0x140bd1110
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::~BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bd1120 {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_5(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x10;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140bd1120

// @f4 0x140bd1180
// BSTArray<BSFixedStringCS,BSTArrayHeapAllocator>::~BSTArray<BSFixedStringCS,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bd1190 {
extern void BSFixedStringCS_dtor(void* elem);
extern void BSTArrayBase_dtor(void* base);
extern void BSTArrayHeapAllocator_dtor(void* alloc);

void BSTArray_dtor_6(BSTArrayHeapAllocator* self)
{
    uint8_t* data = static_cast<uint8_t*>(self->data);
    if (data != nullptr) {
        uint32_t count = *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10);
        if (count != 0) {
            uint64_t n = count;
            do {
                BSFixedStringCS_dtor(data);
                data += 0x8;
                --n;
            } while (n != 0);
        }
        self->Deallocate();
        *reinterpret_cast<uint32_t*>(reinterpret_cast<uint8_t*>(self) + 0x10) = 0;
    }
    BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(self) + 0x10);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140bd1190

// @f4 0x140bd11f0
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::~BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140bd1200 {
void BSTArray_Clear(void*, unsigned char);
void BSTArrayBase_dtor(unsigned char*);
void BSTArrayHeapAllocator_dtor(void*);

void BSTArray_dtor_7(void* apArg1)
{
    BSTArray_Clear(apArg1, 1);
    BSTArrayBase_dtor(reinterpret_cast<unsigned char*>(apArg1) + 0x10);
    BSTArrayHeapAllocator_dtor(apArg1);
}
}   // namespace f4m_140bd1200

// @f4 0x140bd1380
// BSTScatterTableBase<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsigned   bstscattertable.h:1024
namespace f4m_140bd1390 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140bd1390

// @f4 0x140bd14a0
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::~ConcreteEventCallbackFactory<TerminalRunResultsCallback>   tesobjectrefr_events.h:96
namespace f4m_140bd14b0 {
extern void* DAT_142d26d30[];
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* apThis);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* apThis);

void REFREventCallbacks_ConcreteEventCallbackFactory_dtor(void** apThis)
{
	*apThis = DAT_142d26d30;
	REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(apThis);
	REFREventCallbacks_IEventCallbackFactory_dtor(apThis);
}
}   // namespace f4m_140bd14b0

// @f4 0x140bd1500
// TerminalMenuUtils::HolotapeSelectionCallback::~HolotapeSelectionCallback
namespace f4m_140bd1510 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

extern "C" void* DAT_142c632f8[];
extern "C" void BSTArrayBase_dtor(void* p);
extern "C" void BSTArrayHeapAllocator_dtor(void* p);

struct _140bb4e30_Arr {
    BSTArrayHeapAllocator alloc;
    BSTArrayBase base;
    uint32_t pad14;

    void Clear() {
        if (alloc.data) {
            alloc.Deallocate();
            base.size = 0;
        }
    }
};

struct _140bb4e30_ExtraObj_140bd1510 {
    void* vtbl;
    uint64_t pad08[1];
    _140bb4e30_Arr arr;

    // Releases array storage and restores the base vtable.
    // src: reasoned name
    ~_140bb4e30_ExtraObj_140bd1510();
};

_140bb4e30_ExtraObj_140bd1510::~_140bb4e30_ExtraObj_140bd1510() {
    arr.Clear();
    BSTArrayBase_dtor(&arr.base);
    BSTArrayHeapAllocator_dtor(&arr.alloc);
    vtbl = DAT_142c632f8;
}
}   // namespace f4m_140bd1510

// @f4 0x140bd1570
// HackingGame::WordBucket::~WordBucket
namespace f4m_140bd1580 {
struct BSFixedStringCS
{
    void* value;
};

void BSFixedStringCS_dtor(BSFixedStringCS*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

struct WordBucketData
{
    BSFixedStringCS* data;
    uint8_t pad08[8];
    uint32_t size;
};

namespace HackingGame
{
    class WordBucket
    {
    public:
        uint64_t uiID;
        WordBucketData DataA;
        ~WordBucket();
    };
}

// src: PC_PDB_2019 0x140bd1580
HackingGame::WordBucket::~WordBucket()
{
    WordBucketData* data = &DataA;
    BSFixedStringCS* item = data->data;
    if (item != 0)
    {
        uint32_t count = data->size;
        if (count != 0)
        {
            uint64_t remaining = count;
            do
            {
                BSFixedStringCS_dtor(item);
                ++item;
                --remaining;
            } while (remaining != 0);
        }
        BSTArrayHeapAllocator_Deallocate(data);
        data->size = 0;
    }
    BSTArrayBase_dtor(&data->size);
    BSTArrayHeapAllocator_dtor(data);
}
}   // namespace f4m_140bd1580

// @f4 0x140bd1600
// HackingGame::WordMapping::operator=
namespace f4m_140bd1610 {
void BSFixedStringCS_op_assign(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
char* HackingGame_WordMapping_op_assign(char* arg0, char* arg1)
{
    BSFixedStringCS_op_assign(arg0);
    uint32_t value2 = *reinterpret_cast<uint32_t*>((arg1 + 0x8));
    *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value2;
    uint8_t value3 = *reinterpret_cast<uint8_t*>((arg1 + 0xC));
    *reinterpret_cast<uint8_t*>((arg0 + 0xC)) = value3;
    return arg0;
}
}   // namespace f4m_140bd1610

// @f4 0x140bd1770
// TESObjectREFRDef::NativeLinkFunctor<<lambda_8a3e806b19528292376bd8bea3d0ed45> >::operator()   terminalmenu.cpp:2226
namespace f4m_140bd1780 {
class PinnedArrayAllocator;
void lambda_8a3e806b_op_call(PinnedArrayAllocator* allocator);

class PinnedArrayAllocatorFunctor
{
public:
    void TESObjectREFRDef_NativeLinkFunctor_op_call();

private:
    const void* vtable;
    PinnedArrayAllocator* allocator;
};

void PinnedArrayAllocatorFunctor::TESObjectREFRDef_NativeLinkFunctor_op_call()
{
    lambda_8a3e806b_op_call(allocator);
}
}   // namespace f4m_140bd1780

// @f4 0x140bd1780
// TerminalMenuUtils::HolotapeSelectionCallback::operator()   terminalmenu.cpp:381
namespace f4m_140bd1790 {
// TerminalMenuUtils::HolotapeSelectionCallback is the terminal's holotape list callback.
// src: RTTI (class and vtable); the method name is reasoned from what the callback does.
namespace TerminalMenuUtils {

class HolotapeSelectionCallback {
public:
    // Reports the holotape chosen at `index` from the menu's selection table.
    void HandleHolotapeSelection(signed char index);

    uint32_t unk00[4];      // 0x00
    int32_t* selections;    // 0x10
    uint32_t unk18[2];      // 0x18
    uint32_t count;         // 0x20
};

}

// Returns the terminal menu that holotape selection messages are sent to.
void* InterfaceStrings_QTerminalMenu();

// Queues one UI message of the given type, carrying one integer value.
void BSUIMessageData_SendUIMessage(void* target, uint32_t type, int32_t value);

void TerminalMenuUtils::HolotapeSelectionCallback::HandleHolotapeSelection(signed char index)
{
    uint32_t slot = (uint32_t)index;
    if (slot >= this->count)
        return;
    int32_t* selections = this->selections;
    BSUIMessageData_SendUIMessage(InterfaceStrings_QTerminalMenu(), 6, selections[slot]);
}
}   // namespace f4m_140bd1790

// @f4 0x140bd17d0
// TerminalRunResultsCallback::operator()   terminalmenu.cpp:153
namespace f4m_140bd17e0 {
void TerminalRunResultsCallback_Run();
extern char* DAT_145b5b6d8;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void TerminalRunResultsCallback_op_call(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    if (value1 != 0) {
        char* value2 = DAT_145b5b6d8;
        if (value2 < value1) {
            TerminalRunResultsCallback_Run();
        }
        return;
    }
    TerminalRunResultsCallback_Run();
}
}   // namespace f4m_140bd17e0

// @f4 0x140bd17f0
// BSStaticStringT<21>::operator+=   bsstring.h:978
namespace f4m_140bd1800 {
void BSStringT_op_add(void* apThis);

void* BSStaticStringT_op_add(void* apThis)
{
	BSStringT_op_add(apThis);
	return apThis;
}
}   // namespace f4m_140bd1800

// @f4 0x140bd1810
// BSStringT<char,21,FixedLengthMemoryManagementPol>::operator+=   bsstring.h:869
namespace f4m_140bd1820 {
extern "C" {
bool __fastcall BSStringT_Set_2(void* self, const char* str, size_t minSize);
}

struct BSStringT_140bd1820 {
    uint8_t kBuf[0x18];
    char* pData;
    uint16_t usLen;
    uint16_t usMax;

    uint32_t Length() const {
        if (usLen == 0xffff) {
            return static_cast<uint32_t>(strlen(pData));
        }
        return usLen;
    }

    BSStringT_140bd1820& Append(const char* apStr);
};

// Appends a null-terminated string to a BSStringT buffer, resizing if necessary.
// src: PC_PDB_2019 0x140bd1820
BSStringT_140bd1820& BSStringT_140bd1820::Append(const char* apStr) {
    if (apStr) {
        size_t addLen = strlen(apStr);
        size_t newLen = static_cast<size_t>(Length()) + addLen;
        size_t maxLen = usMax;
        if (newLen >= maxLen) {
            BSStringT_Set_2(this, pData, newLen);
            maxLen = usMax;
            size_t cap = maxLen - 1;
            newLen = (newLen < cap) ? newLen : cap;
            addLen = newLen - Length();
        }
        if (pData) {
            uint32_t curLen = Length();
            size_t remain = maxLen - curLen;
            char* dst = pData + curLen;
            size_t dstSize = (remain < addLen) ? remain : addLen;
            if (apStr + addLen > dst && pData + dstSize > apStr) {
                memmove_s(dst, dstSize, apStr, addLen);
            } else {
                memcpy_s(dst, dstSize, apStr, addLen);
            }
            pData[newLen] = 0;
            usLen = static_cast<uint16_t>(newLen <= 0xffff ? newLen : 0xffff);
        } else {
            BSStringT_Set_2(this, apStr, 0);
        }
    }
    return *this;
}
}   // namespace f4m_140bd1820

// @f4 0x140bd19a0
// BSTScatterTableEntry<void *,unsigned int,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140bd19b0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140bd19b0

// @f4 0x140bd19f0
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::`scalar deleting destructor'
namespace f4m_140bd1a00 {
void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
extern const void* const DAT_142d26d30[];
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteEventCallbackFactoryOfTerminalRunResultsCallback; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteEventCallbackFactoryOfTerminalRunResultsCallback(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d26d30;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(object);
    REFREventCallbacks_IEventCallbackFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140bd1a00

// @f4 0x140bd1a60
// TESObjectREFRDef::NativeLinkFunctor<<lambda_8a3e806b19528292376bd8bea3d0ed45> >::`scalar deleting destructor'
namespace f4m_140bd1a70 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142c51f90[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* TESObjectREFRDef_NativeLinkFunctor_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142c51f90;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140bd1a70

// @f4 0x140bd1ab0
// TerminalMenuUtils::HolotapeSelectionCallback::`scalar deleting destructor'
namespace f4m_140bd1ac0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    void* m10; // +0x10
    uint8_t pad18[0x8];
    int m20; // +0x20
};

extern int DAT_1438cce00;
extern unsigned char DAT_142c632f8[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, Object*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_Deallocate(void*, int);
void* BSTArrayHeapAllocator_dtor(void*);

Object* TerminalMenuUtils_HolotapeSelectionCallback_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    if (apArg1->m10 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m10, apArg2);
        apArg1->m20 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m20);
    BSTArrayHeapAllocator_dtor(&apArg1->m10);
    apArg1->m0 = DAT_142c632f8;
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
}   // namespace f4m_140bd1ac0

// @f4 0x140bd1b40
// TerminalMenu::`scalar deleting destructor'
namespace f4m_140bd1b50 {
extern "C" void TerminalMenu_dtor(void *obj);

struct AllocatorStub
{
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
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *TerminalMenu_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::TerminalMenu_scalar_deleting_destructor(unsigned int flag)
{
    TerminalMenu_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140bd1b50

// @f4 0x140bd1b80
// TerminalMenuButtons::`scalar deleting destructor'
namespace f4m_140bd1b90 {
extern "C" void GameMenuBase_dtor(void *obj);

struct AllocatorStub
{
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
    virtual void v10();
    virtual void v11();
    virtual void Free(void *block);
};

extern "C" AllocatorStub *Scaleform_Memory_pGlobalHeap;

struct ObjectStub
{
    // src: reasoned name - runs the base teardown and then, when the flag asks, returns the block to the global allocator.
    void *TerminalMenuButtons_scalar_deleting_destructor(unsigned int flag);
};

void *ObjectStub::TerminalMenuButtons_scalar_deleting_destructor(unsigned int flag)
{
    GameMenuBase_dtor(this);

    if (flag & 1)
        Scaleform_Memory_pGlobalHeap->Free(this);

    return this;
}
}   // namespace f4m_140bd1b90

// @f4 0x140bd1bc0
// TerminalRunResultsCallback::`scalar deleting destructor'
namespace f4m_140bd1bd0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class TerminalRunResultsCallback;

void REFREventCallbacks_IEventCallback_dtor(TerminalRunResultsCallback* object);  // TerminalRunResultsCallback's destructor

// src: RTTI (slot 0 of TerminalRunResultsCallback's vtable, .?AVTerminalRunResultsCallback@@: its scalar deleting destructor, written out). Destroys the object and
// returns its memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(TerminalRunResultsCallback* object, unsigned int flags)
{
    REFREventCallbacks_IEventCallback_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140bd1bd0

// @f4 0x140bd1c20
// HackingGame::WordBucket::`scalar deleting destructor'
namespace f4m_140bd1c30 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void HackingGame_WordBucket_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* HackingGame_WordBucket_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    HackingGame_WordBucket_dtor(apArg1, apArg2);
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
}   // namespace f4m_140bd1c30

// @f4 0x140bd1c80
// HackingGame::WordMapping::`scalar deleting destructor'
namespace f4m_140bd1c90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSFixedStringCS_dtor(void*, int);

void* HackingGame_WordMapping_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BSFixedStringCS_dtor(apArg1, apArg2);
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
}   // namespace f4m_140bd1c90

// @f4 0x140bd1d20
// BSTArray<BGSTerminal *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140bd1d30 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140bd1d30

// @f4 0x140bd1d80
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140bd1d90 {
extern void* DAT_142c4a948;
extern void* DAT_142c496c8;
extern unsigned int BSTArrayBase_AddUninitialized(void* pThis, void* pFunctor, unsigned int uiCapacity, unsigned int uiElementSize);
extern void BSFixedStringCS_ctor(void* pDst, void* pSrc);

struct Elem_140bd1d90 {
    void* m_o00;
    unsigned int m_o08;
    unsigned char m_o0c;
};

struct Struct_140bd1d90 {
    Elem_140bd1d90* m_o00;
    unsigned int m_o08;
    unsigned int m_o0c;
    char m_o10[1];
};

struct Functor_140bd1d90 {
    void* vftable;
    void* m_o08;
};

unsigned int BSTArray_Add_7(Struct_140bd1d90* pThis, Elem_140bd1d90* pSrc) {
    Functor_140bd1d90 functor;
    functor.vftable = &DAT_142c4a948;
    functor.m_o08 = pThis;
    unsigned int idx = BSTArrayBase_AddUninitialized(pThis->m_o10, &functor, pThis->m_o08, 0x10);
    functor.vftable = &DAT_142c496c8;
    Elem_140bd1d90* elem = pThis->m_o00 + idx;
    if (elem) {
        BSFixedStringCS_ctor(elem, pSrc);
        elem->m_o08 = pSrc->m_o08;
        elem->m_o0c = pSrc->m_o0c;
    }
    return idx;
}
}   // namespace f4m_140bd1d90

// @f4 0x140bd1e10
// BSTArray<BSFixedStringCS,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140bd1e20 {
extern "C" void* DAT_142c4a948;
extern "C" void* DAT_142c496c8;
extern "C" void BSFixedStringCS_ctor(void* dst, void* src);

struct Cls_140bd1e20 {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t size;
    uint32_t pad14;
};

extern "C" uint32_t BSTArray_Add_8(Cls_140bd1e20* self, void* item)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(reinterpret_cast<BSTArrayHeapAllocator*>(self));
    functor.allocator = reinterpret_cast<BSTArrayHeapAllocator*>(self);
    *reinterpret_cast<void**>(&functor) = &DAT_142c4a948;
    uint32_t index = reinterpret_cast<BSTArrayBase*>(&self->size)->AddUninitialized(functor, self->capacity, 8);
    *reinterpret_cast<void**>(&functor) = &DAT_142c496c8;
    if (index != 0xFFFFFFFFU) {
        void* slot = reinterpret_cast<uint8_t*>(self->data) + static_cast<uint64_t>(index) * 8;
        if (slot != nullptr) {
            BSFixedStringCS_ctor(slot, item);
        }
    }
    return index;
}
}   // namespace f4m_140bd1e20

// @f4 0x140bd1e90
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::Add   bstobjectarena.h:176
namespace f4m_140bd1ea0 {
uint64_t BSTObjectArena_Reserve();
uint64_t BSFixedStringCS_ctor(uint64_t, uint64_t);

uint32_t BSTObjectArena_Add(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult1 = BSTObjectArena_Reserve();
    if (callResult1 == 0) {
        const uint32_t value2 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
        return (value2 - 1);
    }
    BSFixedStringCS_ctor(callResult1, arg2);
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x38);
    return (value3 - 1);
}
}   // namespace f4m_140bd1ea0

// @f4 0x140bd1ed0
// BSTArray<BGSTerminal *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bd1ee0 {
struct BGSTerminal;  // BGSTerminal

// BSTArray<BGSTerminal*, BSTArrayHeapAllocator>
struct BGSTerminalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BGSTerminalPtrArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(BGSTerminal*));
}
}   // namespace f4m_140bd1ee0

// @f4 0x140bd1f10
// BSTArray<TerminalMenu::ListItem,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bd1f20 {
struct TerminalMenu_ListItem;  // TerminalMenu::ListItem

// BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>
struct TerminalMenu_ListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TerminalMenu_ListItemArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TerminalMenu::ListItem) */);
}
}   // namespace f4m_140bd1f20

// @f4 0x140bd1f50
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bd1f60 {
struct HackingGame_WordMapping;  // HackingGame::WordMapping

// BSTArray<HackingGame::WordMapping, BSTArrayHeapAllocator>
struct HackingGame_WordMappingArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HackingGame_WordMappingArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(HackingGame::WordMapping) */);
}
}   // namespace f4m_140bd1f60

// @f4 0x140bd1f90
// BSTArray<BSFixedStringCS,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bd1fa0 {
struct BSFixedStringCS;  // BSFixedStringCS

// BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>
struct BSFixedStringCSArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSFixedStringCSArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSFixedStringCS) */);
}
}   // namespace f4m_140bd1fa0

// @f4 0x140bd1fd0
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140bd1fe0 {
struct HackingGame_WordBucket;  // HackingGame::WordBucket

// BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>
struct HackingGame_WordBucketArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t HackingGame_WordBucketArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 32  /* sizeof(HackingGame::WordBucket) */);
}
}   // namespace f4m_140bd1fe0

// @f4 0x140bd2020
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsigned int,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140bd2030 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140bd2030

// @f4 0x140bd2080
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::Begin   bstobjectarena.h:554
namespace f4m_140bd2090 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140bd2090

// @f4 0x140bd20f0
// HolotapeMenuItemHandler::CheckActivateOptionText   terminalmenu.cpp:110
namespace f4m_140bd2100 {
extern void* DAT_143731b58;
extern void* DAT_143731b70;

void BGSLocalizedString_SetString(void*, void*);
uint8_t BGSLocalizedString_GetEquals(void*, void*);

bool HolotapeMenuItemHandler_CheckActivateOptionText(void* object)
{
    if (BGSLocalizedString_GetEquals(object, DAT_143731b70) != 0) {
        BGSLocalizedString_SetString(object, DAT_143731b58);
        return true;
    }
    return false;
}
}   // namespace f4m_140bd2100

// @f4 0x140bd2130
// BSTArray<BGSTerminal *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bd2140 {
struct BGSTerminal;  // BGSTerminal

// BSTArray<BGSTerminal*, BSTArrayHeapAllocator>
struct BGSTerminalPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BGSTerminalPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140bd2140

// @f4 0x140bd2160
// BSTArray<TerminalMenu::ListItem,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bd2170 {
struct TerminalMenu_ListItem;  // TerminalMenu::ListItem

// BSTArray<TerminalMenu::ListItem, BSTArrayHeapAllocator>
struct TerminalMenu_ListItemArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TerminalMenu_ListItemArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140bd2170

// @f4 0x140bd2190
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bd21a0 {
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
    uint64_t v1;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_2(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedStringCS_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140bd21a0

// @f4 0x140bd2200
// BSTArray<BSFixedStringCS,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bd2210 {
extern "C" void BSFixedStringCS_dtor(void*);
extern "C" void BSTArrayHeapAllocator_Deallocate(void*);
struct Elem {
    uint64_t v0;
};
struct Arr {
    Elem* data;
    uint32_t cap;
    uint32_t unk14;
    uint32_t size;
};
void BSTArray_Clear_3(Arr* arr, bool freeMem) {
    Elem* p = arr->data;
    if (p) {
        uint32_t n = arr->size;
        if (n) {
            uint64_t cnt = n;
            do {
                BSFixedStringCS_dtor(p);
                ++p;
                --cnt;
            } while (cnt);
        }
        if (freeMem) {
            BSTArrayHeapAllocator_Deallocate(arr);
        }
        arr->size = 0;
    }
}
}   // namespace f4m_140bd2210

// @f4 0x140bd2270
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140bd2280 {
void BSFixedStringCS_dtor(uint64_t);
void BSTArrayHeapAllocator_Deallocate(uint64_t);
void BSTArrayBase_dtor(uint64_t);
void BSTArrayHeapAllocator_dtor(uint64_t);

void BSTArray_Clear(int64_t *argument1,char argument2)

{
  int64_t value1;
  uint64_t value2;
  uint64_t value3;
  int64_t *value4;
  
  if (*argument1 != 0) {
    if (*(uint32_t *)(argument1 + 2) != 0) {
      value4 = (int64_t *)(*argument1 + 8);
      value2 = (uint64_t)*(uint32_t *)(argument1 + 2);
      do {
        value1 = *value4;
        if (value1 != 0) {
          if (*(uint32_t *)(value4 + 2) != 0) {
            value3 = (uint64_t)*(uint32_t *)(value4 + 2);
            do {
              BSFixedStringCS_dtor((uint64_t)(value1));
              value1 = value1 + 8;
              value3 = value3 - 1;
            } while (value3 != 0);
          }
          BSTArrayHeapAllocator_Deallocate((uint64_t)(value4));
          *(uint32_t *)(value4 + 2) = 0;
        }
        BSTArrayBase_dtor((uint64_t)(value4 + 2));
        BSTArrayHeapAllocator_dtor((uint64_t)(value4));
        value4 = value4 + 4;
        value2 = value2 - 1;
      } while (value2 != 0);
    }
    if (argument2 != '\0') {
      BSTArrayHeapAllocator_Deallocate((uint64_t)(argument1));
    }
    *(uint32_t *)(argument1 + 2) = 0;
  }
  return;
}
}   // namespace f4m_140bd2280

// @f4 0x140bd2330
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::Clear   bstobjectarena.h:367
namespace f4m_140bd2340 {
extern "C" void BSFixedStringCS_dtor(void* item);
extern "C" void BSTObjectArenaScrapAlloc_Deallocate(void* q, void* page);

struct Item_140bd2340 {
    uint64_t val;

    ~Item_140bd2340() {
        BSFixedStringCS_dtor(this);
    }
};

struct Page_140bd2340 {
    Item_140bd2340 items[32];
    Page_140bd2340* next;
};

struct ChunkQueue_140bd2340 {
    uint64_t unk00;
    Page_140bd2340* head;
    Page_140bd2340** tailNext;
    Page_140bd2340* tail;
    Page_140bd2340* freeList;
    Item_140bd2340* headPtr;
    Item_140bd2340* curItem;
    uint32_t count;

    void PopFrontPage(Page_140bd2340* cur, Page_140bd2340* next, bool freePages) {
        if (cur == tail) {
            headPtr = NULL;
            curItem = NULL;
            tailNext = &head;
            tail = NULL;
        } else {
            curItem = next->items;
        }
        if (freePages) {
            BSTObjectArenaScrapAlloc_Deallocate(this, cur);
        } else {
            cur->next = freeList;
            freeList = head;
        }
        head = next;
    }

    void Clear(bool freePages);
};

// Destroys remaining items and clears or frees backing queue pages.
// src: reasoned name
void ChunkQueue_140bd2340::Clear(bool freePages) {
    while (count != 0) {
        curItem->~Item_140bd2340();
        Page_140bd2340* cur = head;
        ++curItem;
        if (curItem >= &cur->items[32]) {
            PopFrontPage(cur, cur->next, freePages);
        }
        --count;
    }
    while (head != NULL) {
        PopFrontPage(head, head->next, freePages);
    }
    tail = NULL;
    headPtr = NULL;
    curItem = NULL;
    tailNext = &head;
    if (freePages) {
        while (freeList != NULL) {
            Page_140bd2340* next = freeList->next;
            BSTObjectArenaScrapAlloc_Deallocate(this, freeList);
            freeList = next;
        }
    }
}
}   // namespace f4m_140bd2340

// @f4 0x140bd2480
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::ClearFront   bstobjectarena.h:346
namespace f4m_140bd2490 {
extern "C" void BSFixedStringCS_dtor(void* self);
extern "C" void BSTObjectArena_RemoveHeadPage(void* self, uint8_t flag);

struct FUN_140bd2490_Struct
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
    uint32_t unk3c;
};

extern "C" void BSTObjectArena_ClearFront(FUN_140bd2490_Struct* self, uint8_t flag)
{
    BSFixedStringCS_dtor((void*)self->unk30);
    uint64_t limit = self->unk08 + 0x100;
    self->unk30 += 8;
    if (self->unk30 >= limit) {
        BSTObjectArena_RemoveHeadPage(self, flag);
    }
    --self->unk38;
}
}   // namespace f4m_140bd2490

// @f4 0x140bd2530
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::Create   tesobjectrefr_events.h:100
#pragma push_macro("TerminalRunResultsCallback_140bd2540")
namespace f4m_140bd2540 {
// addr: 0x140bd2540
// src: Fallout REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::Create (PC_PDB_2019 0x140bd2540)

#define TerminalRunResultsCallback_140bd2540 TerminalRunResultsCallback

extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSIntrusiveRefCounted_140bd2540 {
public:
    BSIntrusiveRefCounted_140bd2540() : m_uiRefCount(0) // starts unreferenced
    {
    }
    uint32_t m_uiRefCount;
};

class IEventCallback_140bd2540 : public BSIntrusiveRefCounted_140bd2540 {
public:
    virtual ~IEventCallback_140bd2540();
};

class BSTSmartPointer_140bd2540 {
public:
    BSTSmartPointer_140bd2540(IEventCallback_140bd2540* p) : pPtr(p) // takes a reference
    {
        if (pPtr)
            _InterlockedIncrement((long*)&pPtr->m_uiRefCount);
    }
    ~BSTSmartPointer_140bd2540()
    {
        if (pPtr && _InterlockedDecrement((long*)&pPtr->m_uiRefCount) == 0)
            delete pPtr;
    }
    BSTSmartPointer_140bd2540& operator=(IEventCallback_140bd2540* p)
    {
        BSTSmartPointer_140bd2540 temp(p);
        if (pPtr != temp.pPtr)
        {
            IEventCallback_140bd2540* old = pPtr;
            pPtr = temp.pPtr;
            temp.pPtr = old;
        }
        return *this;
    }
    IEventCallback_140bd2540* pPtr;
};

class TerminalRunResultsCallback_140bd2540 : public IEventCallback_140bd2540 {
public:
    TerminalRunResultsCallback_140bd2540() : field10(0xFFFFFFFF), field18(0) // no handle, no data
    {
    }
    virtual ~TerminalRunResultsCallback_140bd2540();

    static void* operator new(size_t size) // from the game heap
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }
    static void operator delete(void*) // never reached here
    {
    }

    uint32_t field10;
    void* field18;
};

void REFREventCallbacks_ConcreteEventCallbackFactory_Create(void* self, BSTSmartPointer_140bd2540& apNewObj)
{
    apNewObj = new TerminalRunResultsCallback_140bd2540();
}
}   // namespace f4m_140bd2540
#pragma pop_macro("TerminalRunResultsCallback_140bd2540")

// @f4 0x140bd26e0
// TerminalMenuUtils::CurrentlyAtTopLevel   terminalmenu.cpp:232
namespace f4m_140bd26f0 {
class TESBoundObject {};
class BGSTerminal : public TESBoundObject {};

struct OBJ_REFR
{
    char pad00[0x20];
    TESBoundObject* pObjectReference;
};

class TESObjectREFR
{
public:
    char pad00[0xc0];
    OBJ_REFR data;
};

template <class T>
class NiPointer
{
public:
    operator T*() const { return m_pObject; }
    T* operator->() const { return m_pObject; }
    T* m_pObject;
};

class BGSNote
{
public:
    BGSTerminal* GetNoteTerminal() const;
};

class PlayerCharacter
{
public:
    char pad00[0xa40];
    BGSNote* playingHolotape;
};

extern NiPointer<TESObjectREFR> TerminalMenuUtils_spTerminalRef;
extern BGSTerminal* TerminalMenuUtils_pDefaultTerminalObj;
extern PlayerCharacter* pPlayer;
extern BGSTerminal* TerminalMenuUtils_pTerminalObj;

namespace TerminalMenuUtils
{
    inline BGSTerminal* GetTopLevel()
    {
        BGSTerminal* top = nullptr;
        if (TerminalMenuUtils_spTerminalRef)
            top = static_cast<BGSTerminal*>(TerminalMenuUtils_spTerminalRef->data.pObjectReference);
        else if (TerminalMenuUtils_pDefaultTerminalObj)
            top = TerminalMenuUtils_pDefaultTerminalObj;
        else if (pPlayer->playingHolotape)
            top = pPlayer->playingHolotape->GetNoteTerminal();
        return top;
    }

    // src: PC_PDB_2019 0x140bd26f0
    bool CurrentlyAtTopLevel()
    {
        return TerminalMenuUtils_pTerminalObj == GetTopLevel();
    }
}
}   // namespace f4m_140bd26f0

// @f4 0x140bd2760
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsigned int,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140bd2770 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140bd2770

// @f4 0x140bd27e0
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140bd27f0 {
void BSFixedStringCS_dtor(void* entry);

struct Entry
{
    void* unk00;
    void* unk08;
};

struct Owner
{
    Entry* entries;
};

void BSTArray_DestructItems(Owner* owner, uint32_t index, uint32_t count)
{
    Entry* entry = &owner->entries[index];
    for (uint32_t i = 0; i < count; ++i)
    {
        BSFixedStringCS_dtor(entry);
        ++entry;
    }
}
}   // namespace f4m_140bd27f0

// @f4 0x140bd2820
// BSTArray<BSFixedStringCS,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140bd2830 {
class BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS* string);

class BSFixedStringCS {
    const char* text;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned int aiStartIndex, unsigned int aiCount);
};

template <>
// src: PC_PDB_2019 0x140bd2830
void BSTArray<BSFixedStringCS, BSTArrayHeapAllocator>::DestructItems(
    unsigned int aiStartIndex, unsigned int aiCount)
{
    BSFixedStringCS* first = static_cast<BSFixedStringCS*>(data) + aiStartIndex;
    for (unsigned int i = 0; i < aiCount; ++i)
        first[i].~BSFixedStringCS();
}
}   // namespace f4m_140bd2830

// @f4 0x140bd2860
// BSTArray<HackingGame::WordBucket,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140bd2870 {
class BSFixedStringCS;
extern void BSFixedStringCS_dtor(BSFixedStringCS*);
extern void BSTArrayBase_dtor(BSTArrayBase*);
extern void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator*);

class BSFixedStringCS {
    const char* data;
public:
    ~BSFixedStringCS() { BSFixedStringCS_dtor(this); }
};

template<class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
    void DestructItems(unsigned aiStartIndex, unsigned aiCount);
public:
    ~BSTArray() {
        if (this->data) {
            DestructItems(0, size);
            this->Deallocate();
            size = 0;
        }
        BSTArrayBase_dtor(this);
        BSTArrayHeapAllocator_dtor(this);
    }
};

class HackingGame {
public:
    class WordBucket {
        unsigned __int64 uiID;
        BSTArray<BSFixedStringCS, BSTArrayHeapAllocator> DataA;
    };
};

template<class T, class Allocator>
// src: PC_PDB_2019 0x140bd2870
void BSTArray<T, Allocator>::DestructItems(unsigned aiStartIndex, unsigned aiCount)
{
    T* item = static_cast<T*>(this->data) + aiStartIndex;
    for (unsigned i = 0; i < aiCount; ++i, ++item)
        item->~T();
}

template void BSTArray<HackingGame::WordBucket, BSTArrayHeapAllocator>::DestructItems(unsigned, unsigned);
}   // namespace f4m_140bd2870

// @f4 0x140bd2960
// BSTScatterTableKernel<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsign   bstscattertable.h:301
namespace f4m_140bd2970 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_2(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140bd2970

// @f4 0x140bd29c0
// BSTScatterTableBase<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsigned   bstscattertable.h:1133
namespace f4m_140bd29d0 {
extern "C" {
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTableBase_GetAtImpl(uint8_t* self, const uint64_t* keyPtr, uint32_t* outVal) {
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *keyPtr, 0);
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    uint8_t* found = nullptr;
    if (table != nullptr) {
        uint32_t cap = *reinterpret_cast<const uint32_t*>(self + 4);
        uint8_t* cur = table + static_cast<uint64_t>(hash & (cap - 1)) * 0x18;
        if (cur != nullptr && *reinterpret_cast<void* const*>(cur + 0x10) != nullptr) {
            uint64_t key = *keyPtr;
            do {
                if (*reinterpret_cast<const uint64_t*>(cur) == key) {
                    found = cur;
                    break;
                }
                cur = *reinterpret_cast<uint8_t* const*>(cur + 0x10);
            } while (cur != nullptr && cur != *reinterpret_cast<uint8_t* const*>(self + 0x10));
        }
    }
    bool ok = (found != nullptr);
    if (ok) {
        *outVal = *reinterpret_cast<const uint32_t*>(found + 8);
    }
    return ok;
}
}   // namespace f4m_140bd29d0

// @f4 0x140bd2a70
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::GetCallbackType   tesobjectrefr_events.h:104
namespace f4m_140bd2a80 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetCallbackType(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2a80

// @f4 0x140bd2a80
// Scaleform::GFx::Value::GetDisplayInfo   gfx_player.h:1163
namespace f4m_140bd2a90 {
void Value_ObjectInterface_GetDisplayInfo(void*, void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls Value_ObjectInterface_GetDisplayInfo).
void GFx_Value_GetDisplayInfo(void* p0, void* p1)
{
    Value_ObjectInterface_GetDisplayInfo(*static_cast<void**>(p0), *reinterpret_cast<void**>(static_cast<char*>(p0) + 0x10), p1);
}
}   // namespace f4m_140bd2a90

// @f4 0x140bd2a90
// BGSTerminal::MenuItem::GetDisplayText   bgsterminal.h:140
namespace f4m_140bd2aa0 {
struct Object140bd2aa0 {
    char pad00[0x10];
    void* child;       // 10
    char pad18[0x0a];
    uint8_t flags;     // 22
    uint64_t BGSTerminal_MenuItem_GetDisplayText();
};

uint64_t BGSLocalizedString_QString(void* child);

uint64_t Object140bd2aa0::BGSTerminal_MenuItem_GetDisplayText()
{
    if (flags & 8) {
        void* c = child;
        if (c)
            return BGSLocalizedString_QString(c);
    }
    return 0;
}
}   // namespace f4m_140bd2aa0

// @f4 0x140bd2ab0
// BSTArray<BGSTerminal *,BSTArrayHeapAllocator>::GetLast   bstarray.inl:546
namespace f4m_140bd2ac0 {
uint64_t BSTArray_GetLast(uint64_t arg1)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1);
    return value2 + (static_cast<uint64_t>((value1 - 1)) * 8);
}
}   // namespace f4m_140bd2ac0

// @f4 0x140bd2ac0
// HackingGame::GetLockedOut   terminalmenu.cpp:471
namespace f4m_140bd2ad0 {
extern uint8_t HackingGame_ucFlags;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HackingGame_GetLockedOut()
{
    uint8_t value1 = HackingGame_ucFlags;
    uint32_t value2 = value1 >> 2;
    uint32_t value3 = value2 & 1;
    return value3;
}
}   // namespace f4m_140bd2ad0

// @f4 0x140bd2ad0
// BSTScatterTableKernel<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsign   bstscattertable.h:236
namespace f4m_140bd2ae0 {
// BSTScatterTableEntry<void*, uint>: one slot of the hash table.
struct VoidUintEntry {
    void* key;
    uint32_t value;
    VoidUintEntry* next;
};

// BSTScatterTableKernel for keys void* and values uint: the counts of a hash table.
struct VoidUintEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    VoidUintEntry* GetNewEntry(VoidUintEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
VoidUintEntry* VoidUintEntryKernel::GetNewEntry(VoidUintEntry* entries)
{
    VoidUintEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140bd2ae0

// @f4 0x140bd2b30
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::GetNext   tesobjectrefr_events.h:108
namespace f4m_140bd2b40 {
struct UnkObject {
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
    void* unk58;
};

void* REFREventCallbacks_ConcreteEventCallbackFactory_GetNext(UnkObject* self) {
    return self->unk58;
}
}   // namespace f4m_140bd2b40

// @f4 0x140bd2b40
// HackingGame::GetNumCharsPerColumn   terminalmenu.cpp:476
namespace f4m_140bd2b50 {
// src: reasoned — constant 0xc0
int HackingGame_GetNumCharsPerColumn()
{
    return 0xc0;
}
}   // namespace f4m_140bd2b50

// @f4 0x140bd2b50
// HackingGame::GetNumSelectableChars   terminalmenu.cpp:477
namespace f4m_140bd2b60 {
// Returns the fixed size 0x180.
int HackingGame_GetNumSelectableChars()
{
    return 0x180;
}
}   // namespace f4m_140bd2b60

// @f4 0x140bd2b60
// HackingGame::GetPositionDirty   terminalmenu.cpp:470
namespace f4m_140bd2b70 {
extern uint8_t HackingGame_ucFlags;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HackingGame_GetPositionDirty()
{
    uint8_t value1 = HackingGame_ucFlags;
    uint32_t value2 = value1 >> 1;
    uint32_t value3 = value2 & 1;
    return value3;
}
}   // namespace f4m_140bd2b70

// @f4 0x140bd2b70
// BSTSmartPointer<REFREventCallbacks::IEventCallback,BSTSmartPointerIntrusiveRefCount>::GetPtr   bstsmartpointer.h:76
namespace f4m_140bd2b80 {
// Stand-in for the object whose first pointer field at 0x00 is read.
struct UnkObject_140bd2b80 {
    void* unk00;
};

void* BSTSmartPointer_GetPtr(UnkObject_140bd2b80* self)
{
    return self->unk00;
}
}   // namespace f4m_140bd2b80

// @f4 0x140bd2b80
// HackingGame::GetReplenishUsed   terminalmenu.cpp:472
namespace f4m_140bd2b90 {
extern uint8_t HackingGame_ucFlags;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t HackingGame_GetReplenishUsed()
{
    uint8_t value1 = HackingGame_ucFlags;
    uint32_t value2 = value1 >> 3;
    uint32_t value3 = value2 & 1;
    return value3;
}
}   // namespace f4m_140bd2b90

// @f4 0x140bd2b90
// HackingGame::GetStarted   terminalmenu.cpp:469
namespace f4m_140bd2ba0 {
struct Flags_140bd2ba0
{
    uint8_t enabled : 1; // bit 0
};

extern Flags_140bd2ba0 HackingGame_ucFlags;

// Returns the global enabled bit.
uint32_t HackingGame_GetStarted()
{
    return HackingGame_ucFlags.enabled;
}
}   // namespace f4m_140bd2ba0

// @f4 0x140bd2ba0
// TerminalRunResultsCallback::GetType   terminalmenu.cpp:161
namespace f4m_140bd2bb0 {
extern char TerminalRunResultsCallback_sCallbackTypeC;

class BGSProcedureRangeExecState
{
public:
    const void* TerminalRunResultsCallback_GetType() const;
};

const void* BGSProcedureRangeExecState::TerminalRunResultsCallback_GetType() const
{
    return &TerminalRunResultsCallback_sCallbackTypeC;
}
}   // namespace f4m_140bd2bb0

// @f4 0x140bd2bb0
// BSTScatterTableDefaultHashPolicy<void *>::Hash   bstscattertable.h:1634
namespace f4m_140bd2bc0 {
void BSCRC32_GenerateCRC(uint32_t* result, uint64_t value, uint32_t seed);

uint32_t BSTScatterTableDefaultHashPolicy_Hash(void* unused, const uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *value, 0);
    return hash;
}
}   // namespace f4m_140bd2bc0

// @f4 0x140bd2ce0
// TerminalRunResultsCallback::Load   terminalmenu.cpp:166
namespace f4m_140bd2cf0 {
void REFREventCallbacks_IEventCallback_Load(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void TerminalRunResultsCallback_Load(char* arg0)
{
    *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0xFFFFFFFF;
    *reinterpret_cast<char**>((arg0 + 0x18)) = 0;
    REFREventCallbacks_IEventCallback_Load(arg0);
}
}   // namespace f4m_140bd2cf0

// @f4 0x140bd2d00
// BSTScatterTableKernel<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsign   bstscattertable.h:148
namespace f4m_140bd2d10 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140bd2d10

// @f4 0x140bd2d10
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::PageEnd   bstobjectarena.h:66
namespace f4m_140bd2d20 {
struct FUN_140bd2d20_Object {
    uint8_t base[0x100];
    uint8_t member[1];
};

// Returns the address of the embedded member at offset 0x100.
void* BSTObjectArena_PageEnd(FUN_140bd2d20_Object* object)
{
    return object->member;
}
}   // namespace f4m_140bd2d20

// @f4 0x140bd2d20
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::PageEndT   bstobjectarena.h:68
namespace f4m_140bd2d30 {
void* BSTObjectArena_PageEndT(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x100);
}
}   // namespace f4m_140bd2d30

// @f4 0x140bd2d30
// TerminalRunResultsCallback::QActive   terminalmenu.cpp:136
namespace f4m_140bd2d40 {
// src: reasoned name
struct Slot {
    char unknown000[0x10];
    uint32_t count;
    uint32_t unknown014;
    void* data;

    bool TerminalRunResultsCallback_QActive();
};

// True when there is data and fewer than 8 entries.
bool Slot::TerminalRunResultsCallback_QActive()
{
    return data != 0 && count < 8;
}
}   // namespace f4m_140bd2d40

// @f4 0x140bd2d50
// BGSTerminal::BodyTextItem::QConditions   bgsterminal.h:88
namespace f4m_140bd2d60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BGSTerminal_BodyTextItem_QConditions(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2d60

// @f4 0x140bd2d60
// BGSTerminal::MenuItem::QConditions   bgsterminal.h:174
namespace f4m_140bd2d70 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint8_t unk18;
};

void* BGSTerminal_MenuItem_QConditions(UnkObject* self) {
    return &self->unk18;
}
}   // namespace f4m_140bd2d70

// @f4 0x140bd2d70
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::QEmpty   bstobjectarena.h:157
namespace f4m_140bd2d80 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_140bd2d80

// @f4 0x140bd2d80
// TerminalRunResultsCallback::QExpired   terminalmenu.cpp:137
namespace f4m_140bd2d90 {
extern uint64_t DAT_145b5b6d8; // the current stamp

// Reasoned: whether the stamp at 0x18 is set and not after the current one.
struct FUN_140bd2d90_Object
{
    bool TerminalRunResultsCallback_QExpired() const;

    uint8_t  unk00[0x18];
    uint64_t stamp; // 0x18
};

bool FUN_140bd2d90_Object::TerminalRunResultsCallback_QExpired() const
{
    if (stamp && DAT_145b5b6d8 >= stamp)
        return true;
    return false;
}
}   // namespace f4m_140bd2d90

// @f4 0x140bd2da0
// HackingGame::WordBucket::QGroupID   terminalmenu.cpp:418
namespace f4m_140bd2db0 {
// Returns the pointer the object keeps in its first field.
void *HackingGame_WordBucket_QGroupID(void **object)
{
    return *object;
}
}   // namespace f4m_140bd2db0

// @f4 0x140bd2db0
// BGSTerminal::QHeaderTextOverride   bgsterminal.h:301
namespace f4m_140bd2dc0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1d0];
    unsigned char m8; // +0x8
};

void BGSLocalizedString_QString(void*);

void BGSTerminal_QHeaderTextOverride(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m8);
}
}   // namespace f4m_140bd2dc0

// @f4 0x140bd2dc0
// BGSHackTerminal::QIndex   bgsmiscevents.h:661
namespace f4m_140bd2dd0 {
// mov eax, dword ptr [rip -> BGSHackTerminal_uiIndex]. // src: reasoned name

extern "C" { extern int BGSHackTerminal_uiIndex; }

int BGSHackTerminal_QIndex(void)
{
    return BGSHackTerminal_uiIndex;
}
}   // namespace f4m_140bd2dd0

// @f4 0x140bd2dd0
// BGSTerminal::BodyTextItem::QItemText   bgsterminal.h:87
namespace f4m_140bd2de0 {
// src: reasoned name: returns its pointer argument unchanged.
void *ReturnInputPointer(void *value) { return value; }
}   // namespace f4m_140bd2de0

// @f4 0x140bd2de0
// BGSTerminal::MenuItem::QItemText   bgsterminal.h:172
namespace f4m_140bd2df0 {
// src: reasoned name: passes a pointer through unchanged.
void *PassThroughPointer(void *value) { return value; }
}   // namespace f4m_140bd2df0

// @f4 0x140bd2df0
// BSTScatterTableDefaultKVStorage<void *,unsigned int>::QKey   bstscattertable.h:1615
namespace f4m_140bd2e00 {
// src: reasoned name: returns the supplied pointer value.
void *ReturnPointerValue(void *value) { return value; }
}   // namespace f4m_140bd2e00

// @f4 0x140bd2e00
// BSTScatterTableEntry<void *,unsigned int,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140bd2e10 {
// src: reasoned name: echoes the input pointer.
void *EchoPointer(void *value) { return value; }
}   // namespace f4m_140bd2e10

// @f4 0x140bd2e10
// BSStringT<char,21,FixedLengthMemoryManagementPol>::QLength   bsstring.h:514
namespace f4m_140bd2e20 {
struct NamedString {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const char* text;
    uint16_t length;
};

// BSStringT_QLength: the cached length of a string, measured when it is not cached (0xffff).  src: reasoned name (placeholder kept)
size_t BSStringT_QLength(NamedString* self)
{
    if (self->length == 0xffff)
        return (uint32_t)strlen(self->text);
    return self->length;
}
}   // namespace f4m_140bd2e20

// @f4 0x140bd2e40
// BSStringT<char,21,FixedLengthMemoryManagementPol>::QMaxLength   bsstring.h:516
namespace f4m_140bd2e50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
    uint16_t unk22;
};

unsigned int BSStringT_QMaxLength(UnkObject* self) {
    return self->unk22;
}
}   // namespace f4m_140bd2e50

// @f4 0x140bd2e50
// BGSTerminal::MenuItem::QPapyrusID   bgsterminal.h:175
namespace f4m_140bd2e60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint16_t unk20;
};

unsigned int BGSTerminal_MenuItem_QPapyrusID(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140bd2e60

// @f4 0x140bd2e60
// BGSTerminal::MenuItem::QResponseText   bgsterminal.h:173
namespace f4m_140bd2e70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BGSTerminal_MenuItem_QResponseText(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2e70

// @f4 0x140bd2e70
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::QSize   bstobjectarena.h:154
namespace f4m_140bd2e80 {
// Stand-in for the object whose 32-bit field at 0x38 is read.
struct UnkObject_140bd2e80 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint32_t unk38;
};

uint32_t BSTObjectArena_QSize(UnkObject_140bd2e80* self)
{
    return self->unk38;
}
}   // namespace f4m_140bd2e80

// @f4 0x140bd2e80
// BSStringT<char,21,FixedLengthMemoryManagementPol>::QString   bsstring.h:698
namespace f4m_140bd2e90 {
extern char DAT_142c4bb83[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* BSStringT_QString(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x18));
    char* value2 = value1 != 0 ? value1 : DAT_142c4bb83;
    return value2;
}
}   // namespace f4m_140bd2e90

// @f4 0x140bd2ea0
// BSTScatterTableKernel<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsign   bstscattertable.h:163
namespace f4m_140bd2eb0 {
extern char DAT_1437829e4;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_1437829e4;
}
}   // namespace f4m_140bd2eb0

// @f4 0x140bd2eb0
// BSTScatterTableDefaultKVStorage<void *,unsigned int>::QValue   bstscattertable.h:1616
namespace f4m_140bd2ec0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2ec0

// @f4 0x140bd2ec0
// BSTScatterTableEntry<void *,unsigned int,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140bd2ed0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140bd2ed0

// @f4 0x140bd2ed0
// BGSTerminal::QWelcomeText   bgsterminal.h:305
namespace f4m_140bd2ee0 {
struct Object;

struct Object
{
    uint8_t pad0[0x1d8];
    unsigned char m8; // +0x8
};

void BGSLocalizedString_QString(void*);

void BGSTerminal_QWelcomeText(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m8);
}
}   // namespace f4m_140bd2ee0

// @f4 0x140bd2ee0
// HackingGame::WordBucket::QWord   terminalmenu.cpp:420
namespace f4m_140bd2ef0 {
struct Object_140bd2ef0
{
    uint64_t* HackingGame_WordBucket_QWord(uint32_t index) const;

    uint8_t unk00[0x8];
    uint64_t* items; // 0x08
};

// The address of the item at the index.
uint64_t* Object_140bd2ef0::HackingGame_WordBucket_QWord(uint32_t index) const
{
    return &items[index];
}
}   // namespace f4m_140bd2ef0

// @f4 0x140bd2ef0
// HackingGame::WordBucket::QWordCount   terminalmenu.cpp:419
namespace f4m_140bd2f00 {
struct UnkObject_140bd2f00
{
    __int64 unk00;
    __int64 unk08;
    __int64 unk10;
    int unk18;
};

int HackingGame_WordBucket_QWordCount(UnkObject_140bd2f00* self)
{
    return self->unk18;
}
}   // namespace f4m_140bd2f00

// @f4 0x140bd2f00
// BSTScatterTableBase<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsigned   bstscattertable.h:916
namespace f4m_140bd2f10 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_2(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140bd2f10

// @f4 0x140bd3030
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::RemoveHeadPage   bstobjectarena.h:105
namespace f4m_140bd3040 {
struct QueueNode
{
	uint8_t unk00[0x100];
	QueueNode* next;
};

struct NodeQueue
{
	void* unk00;
	QueueNode* head;
	QueueNode** tailLink;
	QueueNode* tail;
	QueueNode* freeList;
	QueueNode* unk28;
	QueueNode* cursor;
};

void BSTObjectArenaScrapAlloc_Deallocate(NodeQueue* queue, QueueNode* node);

// Removes the head node; frees it, or keeps it on the free list for reuse.
void BSTObjectArena_RemoveHeadPage(NodeQueue* queue, bool release)
{
	QueueNode* node = queue->head;
	QueueNode* next = node->next;
	if (node == queue->tail)
	{
		queue->tailLink = &queue->head;
		queue->unk28 = NULL;
		queue->cursor = NULL;
		queue->tail = NULL;
	}
	else
	{
		queue->cursor = next;
	}
	if (release)
	{
		BSTObjectArenaScrapAlloc_Deallocate(queue, node);
		queue->head = next;
	}
	else
	{
		node->next = queue->freeList;
		QueueNode* reused = queue->head;
		queue->head = next;
		queue->freeList = reused;
	}
}
}   // namespace f4m_140bd3040

// @f4 0x140bd30c0
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::Reserve   bstobjectarena.h:72
namespace f4m_140bd30d0 {
struct PoolBlock_140bd30d0
{
    void* items[32];
    PoolBlock_140bd30d0* next;
};

struct BlockPool_140bd30d0
{
    uint64_t unk00;
    uint64_t unk08;
    PoolBlock_140bd30d0** tailLink;
    PoolBlock_140bd30d0* current;
    PoolBlock_140bd30d0* freeList;
    void** cursor;
    PoolBlock_140bd30d0* first;
    uint32_t count;
};

void* BSTObjectArenaScrapAlloc_Allocate(BlockPool_140bd30d0* pool, size_t size);

void** BSTObjectArena_Reserve(BlockPool_140bd30d0* pool)
{
    if (!pool->current || pool->cursor == pool->current->items + 32) {
        PoolBlock_140bd30d0* block = pool->freeList;
        if (block) {
            pool->freeList = block->next;
        } else {
            block = (PoolBlock_140bd30d0*)BSTObjectArenaScrapAlloc_Allocate(pool, sizeof(PoolBlock_140bd30d0));
        }
        if (block) {
            block->next = 0;
            *pool->tailLink = block;
            pool->tailLink = &block->next;
        }
        pool->current = block;
        pool->cursor = block->items;
        if (!pool->first) {
            pool->first = block;
        }
    }
    void** slot = pool->cursor;
    ++pool->count;
    pool->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140bd30d0

// @f4 0x140bd3160
// TerminalRunResultsCallback::Run   terminalmenu.cpp:145
namespace f4m_140bd3170 {
struct Object;

struct Object
{
	char pad00[0x10];
	unsigned int u10;
	char pad14[0x4];
	unsigned __int64 u18;
};

extern char TerminalRunResultsCallback_RunCallbackCS[];
extern char TerminalRunResultsCallback_sCallbackTypeC[];
extern "C" __declspec(dllimport) void __stdcall EnterCriticalSection(void*);
unsigned __int64 InterfaceStrings_QTerminalMenu();
void BSUIMessageData_SendUIStringUIntMessage(unsigned __int64, unsigned int, void*, unsigned int);
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(void*);

void TerminalRunResultsCallback_Run(Object* apThis)
{
	EnterCriticalSection(TerminalRunResultsCallback_RunCallbackCS);
	if (apThis->u18)
	{
	unsigned int v0 = apThis->u10;
	if (v0 < 8)
	{
	unsigned __int64 r1 = InterfaceStrings_QTerminalMenu();
	BSUIMessageData_SendUIStringUIntMessage(r1, 6, TerminalRunResultsCallback_sCallbackTypeC, v0);
	}
	}
	apThis->u10 = 0xffffffff;
	apThis->u18 = 0;
	LeaveCriticalSection(TerminalRunResultsCallback_RunCallbackCS);
}
}   // namespace f4m_140bd3170

// @f4 0x140bd31d0
// TerminalRunResultsCallback::Save   terminalmenu.cpp:142
namespace f4m_140bd31e0 {
void REFREventCallbacks_IEventCallback_Save();

void TerminalRunResultsCallback_Save(void)
{
    REFREventCallbacks_IEventCallback_Save();
    return;
}
}   // namespace f4m_140bd31e0

// @f4 0x140bd31e0
// BSStringT<char,21,FixedLengthMemoryManagementPol>::Set   bsstring.h:717
namespace f4m_140bd31f0 {
struct _140bd31f0_StaticString {
    char buf[0x15];
    char* data;
    uint16_t len;
    uint16_t cap;

    // Copies up to maxLen characters into fixed inline buffer storage.
    // src: reasoned name
    bool Set_140bd31f0(const char* src, size_t maxLen);
};


bool _140bd31f0_StaticString::Set_140bd31f0(const char* src, size_t maxLen) {
    size_t slen = src ? strlen(src) : 0;
    if (!maxLen) {
        maxLen = slen + 1;
    } else {
        ++maxLen;
    }
    if (maxLen > cap) {
        data = buf;
        cap = 0x15;
        if (maxLen > 0x15) {
            maxLen = 0x15;
        }
    }
    if (maxLen <= slen) {
        slen = maxLen - 1;
    }
    if (data) {
        if (src) {
            if (cap >= 1) {
                size_t copyCap = (cap < slen) ? cap : slen;
                if (src + slen > data && data + copyCap > src) {
                    memmove_s(data, copyCap, src, slen);
                } else {
                    memcpy_s(data, copyCap, src, slen);
                }
                data[slen] = '\0';
                len = (uint16_t)(slen <= 0xffff ? slen : 0xffff);
            } else {
                len = 0;
            }
        } else if (maxLen) {
            *data = '\0';
            len = 0;
        } else {
            data = 0;
            len = 0;
            cap = 0;
        }
    }
    return slen != 0;
}
}   // namespace f4m_140bd31f0

// @f4 0x140bd32e0
// HolotapeMenuItemHandler::SetActiveHolotape   terminalmenu.cpp:90
namespace f4m_140bd32f0 {
void BGSTerminal_MenuItem_SetDisplayResult();
void* BSFixedString_ctor(void*, const char*);
void BSFixedString_dtor(void*);
void BSUIMessageData_SendUIStringMessage(void*, int, void*);

void HolotapeMenuItemHandler_SetActiveHolotape()
{
    __declspec(align(16)) __int64 text;
    __int64 menu;
    BGSTerminal_MenuItem_SetDisplayResult();
    void* result2 = BSFixedString_ctor(&text, "SetHolotapeButtonText");
    void* result3 = BSFixedString_ctor(&menu, "TerminalMenuButtons");
    BSUIMessageData_SendUIStringMessage(result3, 6, result2);
    BSFixedString_dtor(&menu);
    BSFixedString_dtor(&text);
}
}   // namespace f4m_140bd32f0

// @f4 0x140bd3350
// BSTScatterTableKernel<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsign   bstscattertable.h:370
namespace f4m_140bd3360 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_2(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140bd3360

// @f4 0x140bd34a0
// BSTScatterTableBase<BSTScatterTableTraits<void *,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<void *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<void *,unsigned   bstscattertable.h:1077
namespace f4m_140bd34b0 {
struct HashMap_140bd34b0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140bd34b0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140bd34b0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140bd34b0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140bd34b0

// @f4 0x140bd35b0
// REFREventCallbacks::ConcreteEventCallbackFactory<TerminalRunResultsCallback>::SetNext   tesobjectrefr_events.h:115
namespace f4m_140bd35c0 {
// Replaces the item held at +0x58; when one was held, the new item is first told about it (virtual slot 4).
struct Item
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void TakeOver(Item* a_previous);
};

struct ItemSlot
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	Item* item;

	void REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Item* a_item);
};

void ItemSlot::REFREventCallbacks_ConcreteEventCallbackFactory_SetNext(Item* a_item)
{
	if (item)
		a_item->TakeOver(item);
	item = a_item;
}
}   // namespace f4m_140bd35c0

// @f4 0x140bd3680
// BSTArray<HackingGame::WordMapping,BSTArrayHeapAllocator>::Swap   bstarray.inl:1300
namespace f4m_140bd3690 {
struct Record16 {
    uint8_t unknown000[0x10];
};

struct RecordArray {
    Record16* elements;
};

void BSTArrayInternal_SwapElements(Record16* first, Record16* second, Record16* result, uint64_t size);

void BSTArray_Swap(RecordArray* object, uint32_t firstIndex, uint32_t secondIndex)
{
    Record16 result;
    BSTArrayInternal_SwapElements(object->elements + firstIndex, object->elements + secondIndex, &result, sizeof(Record16));
}
}   // namespace f4m_140bd3690

// @f4 0x140bd3700
// BSTArrayInternal::SwapItems<HackingGame::WordMapping,16>::Swap   bstarray.inl:1231
namespace f4m_140bd3710 {
struct Arg;

// The helper's scratch space.  src: reasoned name
struct Scratch {
    void* value;
    void* extra;
};

void BSTArrayInternal_SwapElements(Arg* a, Arg* b, Scratch* scratch, uint32_t count);

// Forwards both arguments with scratch space and a fixed count.
void BSTArrayInternal_SwapItems_Swap(Arg* a, Arg* b)
{
    Scratch scratch;
    BSTArrayInternal_SwapElements(a, b, &scratch, 16);
}
}   // namespace f4m_140bd3710

// @f4 0x140bd3750
// BSTObjectArena<BSFixedStringCS,BSTObjectArenaScrapAlloc,32>::begin   bstobjectarena.h:555
namespace f4m_140bd3760 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x100;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140bd3760

// @f4 0x142a8c190
// `dynamic initializer for 'TerminalRunResultsCallback::RunCallbackCS''   terminalmenu.cpp:180
namespace f4m_142a8c1a0 {
extern unsigned char TerminalRunResultsCallback_RunCallbackCS[];
extern unsigned char destroy_RunCallbackCS[];
extern "C" __declspec(dllimport) void __stdcall InitializeCriticalSection(void*);

void atexit_f(void (*)());

void init_RunCallbackCS()
{
    InitializeCriticalSection(&TerminalRunResultsCallback_RunCallbackCS);
    atexit_f((void (*)())&destroy_RunCallbackCS);
}
}   // namespace f4m_142a8c1a0

// @f4 0x142a8c1c0
// `dynamic initializer for 'TerminalRunResultsCallback::sCallbackTypeC''   terminalmenu.cpp:178
namespace f4m_142a8c1d0 {
class BSFixedString;

extern BSFixedString TerminalRunResultsCallback_sCallbackTypeC;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_sCallbackTypeC();

// src: The initializer's string literal supplies the name.
void InitializeTerminalRunResultsFixedString()
{
    BSFixedString_ctor(&TerminalRunResultsCallback_sCallbackTypeC, "TerminalRunResults");
    atexit_f(destroy_sCallbackTypeC);
}
}   // namespace f4m_142a8c1d0

// @f4 0x142a8c1f0
// HackingGame::`dynamic initializer for 'AllWordsMap''   terminalmenu.cpp:436
namespace f4m_142a8c200 {
extern unsigned char HackingGame_AllWordsMap[];
extern unsigned char DAT_145a68e90[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void HackingGame_destroy_AllWordsMap();

void HackingGame_init_AllWordsMap()
{
    BSTArrayHeapAllocator_ctor(HackingGame_AllWordsMap);
    BSTArrayBase_ctor(DAT_145a68e90);
    atexit_f(HackingGame_destroy_AllWordsMap);
}
}   // namespace f4m_142a8c200

// @f4 0x142a8c220
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a8c230 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a8c230

// @f4 0x142a8c240
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a8c250 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a8c250

// @f4 0x142a8c260
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a8c270 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a8c270

// @f4 0x142a8c270
// HackingGame::`dynamic initializer for 'GameWordMap''   terminalmenu.cpp:437
namespace f4m_142a8c280 {
extern unsigned char HackingGame_GameWordMap[];
extern unsigned char DAT_145a68ea8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void HackingGame_destroy_GameWordMap();

void HackingGame_init_GameWordMap()
{
    BSTArrayHeapAllocator_ctor(HackingGame_GameWordMap);
    BSTArrayBase_ctor(DAT_145a68ea8);
    atexit_f(HackingGame_destroy_GameWordMap);
}
}   // namespace f4m_142a8c280

// @f4 0x142a8c2a0
// HackingGame::`dynamic initializer for 'PastGuesses''   terminalmenu.cpp:438
namespace f4m_142a8c2b0 {
extern unsigned char HackingGame_PastGuesses[];
extern unsigned char DAT_145a68ec0[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void HackingGame_destroy_PastGuesses();

void HackingGame_init_PastGuesses()
{
    BSTArrayHeapAllocator_ctor(HackingGame_PastGuesses);
    BSTArrayBase_ctor(DAT_145a68ec0);
    atexit_f(HackingGame_destroy_PastGuesses);
}
}   // namespace f4m_142a8c2b0

// @f4 0x142a8c2d0
// HackingGame::`dynamic initializer for 'TerminalMenuObj''   terminalmenu.cpp:433
namespace f4m_142a8c2e0 {
void atexit_f(void (*)());
void HackingGame_destroy_TerminalMenuObj();

void HackingGame_init_TerminalMenuObj()
{
    atexit_f(HackingGame_destroy_TerminalMenuObj);
}
}   // namespace f4m_142a8c2e0

// @f4 0x142a8c2e0
// `dynamic initializer for 'TerminalRunResultsCallbackFactory''   terminalmenu.cpp:179
namespace f4m_142a8c2f0 {
const char* BSFixedString_QString(void* name);
void REFREventCallbacks_IEventCallbackFactory_RegisterFactory(void* factory);
int atexit_f(void (*handler)());
void destroy_TerminalRunResultsCallbackFactory();

extern char TerminalRunResultsCallback_sCallbackTypeC;
extern void* TerminalRunResultsCallbackFactory_f;
extern char DAT_145a68d98[0x50];
extern void* DAT_145a68de8;
extern void* DAT_142d26d30[];

// Static initializer: sets up the terminal-run-results callback factory with its event name and registers an exit handler.
void init_TerminalRunResultsCallbackFactory()
{
    const char* name = BSFixedString_QString(&TerminalRunResultsCallback_sCallbackTypeC);
    TerminalRunResultsCallbackFactory_f = DAT_142d26d30;
    DAT_145a68de8 = 0;
    strncpy_s(DAT_145a68d98, 0x50, name, 0x4f);
    REFREventCallbacks_IEventCallbackFactory_RegisterFactory(&TerminalRunResultsCallbackFactory_f);
    atexit_f(destroy_TerminalRunResultsCallbackFactory);
}
}   // namespace f4m_142a8c2f0

// @f4 0x142a8c340
// HackingGame::`dynamic initializer for 'UsedBonuses''   terminalmenu.cpp:439
namespace f4m_142a8c350 {
extern unsigned char HackingGame_UsedBonuses[];
extern unsigned char DAT_145a68ed8[];
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void HackingGame_destroy_UsedBonuses();

void HackingGame_init_UsedBonuses()
{
    BSTArrayHeapAllocator_ctor(HackingGame_UsedBonuses);
    BSTArrayBase_ctor(DAT_145a68ed8);
    atexit_f(HackingGame_destroy_UsedBonuses);
}
}   // namespace f4m_142a8c350

// @f4 0x142a8c370
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a8c380 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a8c380

// @f4 0x142a8c390
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a8c3a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a8c3a0

// @f4 0x142a8c3b0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a8c3c0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a8c3c0

// @f4 0x142a8c3d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a8c3e0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a8c3e0

// @f4 0x142a8c3f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a8c400 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a8c400

// @f4 0x142a8c410
// `dynamic initializer for 'g_TerminalMenuButtonsFactory''   terminalmenu.cpp:55
namespace f4m_142a8c420 {
extern void* DAT_1458d0898;
extern char DAT_145a66dd0;
void* UI_ctor(const char* registry);
uint64_t UI_RegisterMenu(void* manager, const char* name, void* callback, int flags);
void TMenuFactory_CreateMenu_2();

uint64_t init_g_TerminalMenuButtonsFactory()
{
    if (!DAT_1458d0898)
    {
        DAT_1458d0898 = UI_ctor(&DAT_145a66dd0);
    }

    return UI_RegisterMenu(DAT_1458d0898, "TerminalMenuButtons", (void*)&TMenuFactory_CreateMenu_2, 0);
}
}   // namespace f4m_142a8c420

// @f4 0x142a8c450
// `dynamic initializer for 'g_TerminalMenuFactory''   terminalmenu.cpp:54
namespace f4m_142a8c460 {
struct UI142a8c460;
// The UI singleton, its storage and creator.
extern UI142a8c460* DAT_1458d0898;
extern char DAT_145a66dd0[];
UI142a8c460* UI_ctor(void* storage);
// UI::RegisterMenu(name, create function, optional callback).
void UI_RegisterMenu(UI142a8c460* ui, const char* menuName, void* (*create)(void*), void* callback);
// TerminalMenu's create function.
void* TMenuFactory_CreateMenu(void* message);

// src: string "TerminalMenu" - static initializer: register the menu with the UI.
void init_g_TerminalMenuFactory()
{
    UI142a8c460* ui = DAT_1458d0898;
    if (ui == NULL)
    {
        ui = UI_ctor(DAT_145a66dd0);
        DAT_1458d0898 = ui;
    }
    UI_RegisterMenu(ui, "TerminalMenu", TMenuFactory_CreateMenu, NULL);
}
}   // namespace f4m_142a8c460

// @f4 0x142a8c490
// TerminalMenuUtils::`dynamic initializer for 'holotapeMenuItemHandler''   terminalmenu.cpp:186
namespace f4m_142a8c4a0 {
struct GlobalObject;
extern GlobalObject TerminalMenuUtils_holotapeMenuItemHandler;
void BGSTerminal_MenuItem_ctor(GlobalObject* object);
void TerminalMenuUtils_destroy_holotapeMenuItemHandler();
int atexit_f(void (*function)());

// Constructs a global object and schedules its destruction.
int TerminalMenuUtils_init_holotapeMenuItemHandler()
{
    BGSTerminal_MenuItem_ctor(&TerminalMenuUtils_holotapeMenuItemHandler);
    return atexit_f(TerminalMenuUtils_destroy_holotapeMenuItemHandler);
}
}   // namespace f4m_142a8c4a0

// @f4 0x142a8c4b0
// TerminalMenuUtils::`dynamic initializer for 'pHolotapeMovie''   terminalmenu.cpp:190
namespace f4m_142a8c4c0 {
void atexit_f(void (*)());
void TerminalMenuUtils_destroy_pHolotapeMovie();

void TerminalMenuUtils_init_pHolotapeMovie()
{
    atexit_f(TerminalMenuUtils_destroy_pHolotapeMovie);
}
}   // namespace f4m_142a8c4c0

// @f4 0x142a8c4c0
// TerminalMenuUtils::`dynamic initializer for 'spTerminalRef''   terminalmenu.cpp:187
namespace f4m_142a8c4d0 {
void atexit_f(void (*)());
void TerminalMenuUtils_destroy_spTerminalRef();

void TerminalMenuUtils_init_spTerminalRef()
{
    atexit_f(TerminalMenuUtils_destroy_spTerminalRef);
}
}   // namespace f4m_142a8c4d0

// @f4 0x142a8c4d0
// TerminalMenuUtils::`dynamic initializer for 'strBackLevel''   terminalmenu.cpp:197
namespace f4m_142a8c4e0 {
class BSFixedString;

extern BSFixedString TerminalMenuUtils_strBackLevel;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void TerminalMenuUtils_destroy_strBackLevel();

// src: The initializer's string literal supplies the name.
void InitializeBackLevelFixedString()
{
    BSFixedString_ctor(&TerminalMenuUtils_strBackLevel, "BackLevel");
    atexit_f(TerminalMenuUtils_destroy_strBackLevel);
}
}   // namespace f4m_142a8c4e0

// @f4 0x142a8c500
// HackingGame::`dynamic initializer for 'strGameBoard''   terminalmenu.cpp:440
namespace f4m_142a8c510 {
void atexit_f(void (*)());
void HackingGame_destroy_strGameBoard();

void HackingGame_init_strGameBoard()
{
    atexit_f(HackingGame_destroy_strGameBoard);
}
}   // namespace f4m_142a8c510

// @f4 0x142a8c510
// TerminalMenuUtils::`dynamic initializer for 'strHolotapeActivate''   terminalmenu.cpp:198
namespace f4m_142a8c520 {
class BSFixedString;

extern BSFixedString TerminalMenuUtils_strHolotapeActivate;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void TerminalMenuUtils_destroy_strHolotapeActivate();

// src: The initializer's string literal supplies the name.
void InitializeHolotapeActivateFixedString()
{
    BSFixedString_ctor(&TerminalMenuUtils_strHolotapeActivate, "HolotapeActivate");
    atexit_f(TerminalMenuUtils_destroy_strHolotapeActivate);
}
}   // namespace f4m_142a8c520

// @f4 0x142a8c540
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a8c550 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a68f04;
extern float DAT_145a68f08;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a68f04 = fBS2HkScaleSC_f;
    DAT_145a68f08 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a8c550

// @f4 0x142a8c570
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a8c580 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a68ef4;
extern float DAT_145a68ef8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a68ef4 = fHk2BSScaleSC;
    DAT_145a68ef8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a8c580

// @f4 0x142bd0d50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd0d60 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd0d60() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd0d60

// @f4 0x142bd0e10
// `dynamic atexit destructor for 'TerminalRunResultsCallback::RunCallbackCS''
namespace f4m_142bd0e20 {
struct _RTL_CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall DeleteCriticalSection(_RTL_CRITICAL_SECTION*);
extern _RTL_CRITICAL_SECTION TerminalRunResultsCallback_RunCallbackCS;

void destroy_RunCallbackCS_2()
{
    DeleteCriticalSection(&TerminalRunResultsCallback_RunCallbackCS);
}
}   // namespace f4m_142bd0e20

// @f4 0x142bd0e20
// `dynamic atexit destructor for 'TerminalRunResultsCallback::sCallbackTypeC''
namespace f4m_142bd0e30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalRunResultsCallback_sCallbackTypeC;
void BSFixedString_dtor(void *object);

void destroy_sCallbackTypeC() { BSFixedString_dtor(&TerminalRunResultsCallback_sCallbackTypeC); }
}   // namespace f4m_142bd0e30

// @f4 0x142bd0e30
// HackingGame::`dynamic atexit destructor for 'AllWordsMap''
namespace f4m_142bd0e40 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

extern Object* HackingGame_AllWordsMap;
extern int DAT_145a68e90;
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void BSFixedStringCS_dtor(void*);

void HackingGame_destroy_AllWordsMap()
{
    Object2* value11 = (Object2*)HackingGame_AllWordsMap;
    if (HackingGame_AllWordsMap != 0)
    {
        Object2* value10 = (Object2*)HackingGame_AllWordsMap;
        if (DAT_145a68e90 != 0)
        {
            int value = DAT_145a68e90;
            unsigned __int64 cur = (unsigned int)value;
            Object2* cur2 = (Object2*)&HackingGame_AllWordsMap->m8;
            void* value9;
            do
            {
                value9 = cur2->m0;
                if (cur2->m0 != 0)
                {
                    void* value8 = cur2->m0;
                    if (cur2->m10 != 0)
                    {
                        void* value4 = cur2->m0;
                        int value5 = cur2->m10;
                        void* cur3 = value4;
                        unsigned __int64 cur4 = (unsigned int)value5;
                        do
                        {
                            BSFixedStringCS_dtor(cur3);
                            cur3 = (uint8_t*)cur3 + 0x8;
                            cur4 = cur4 - 1;
                        } while ((cur4) != 0);
                        value8 = cur3;
                    }
                    BSTArrayHeapAllocator_Deallocate(cur2);
                    cur2->m10 = 0;
                    value9 = value8;
                }
                BSTArrayBase_dtor((uint8_t*)cur2 + 0x10);
                BSTArrayHeapAllocator_dtor(cur2);
                cur = cur - 1;
                cur2 = (Object2*)((uint8_t*)cur2 + 0x20);
            } while ((cur) != 0);
            value10 = cur2;
        }
        BSTArrayHeapAllocator_Deallocate(&HackingGame_AllWordsMap);
        DAT_145a68e90 = 0;
        value11 = value10;
    }
    BSTArrayBase_dtor(&DAT_145a68e90);
    BSTArrayHeapAllocator_dtor(&HackingGame_AllWordsMap);
}
}   // namespace f4m_142bd0e40

// @f4 0x142bd0f00
// HackingGame::`dynamic atexit destructor for 'GameWordMap''
namespace f4m_142bd0f10 {
extern BSTArrayHeapAllocator HackingGame_GameWordMap;
extern BSTArrayBase DAT_145a68ea8;
void BSFixedStringCS_dtor(void* item);
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the global array at 0x145a68e98: its items (BSFixedStringCS_dtor), its block, then the base and allocator.
void HackingGame_destroy_GameWordMap()
{
    char* item = static_cast<char*>(HackingGame_GameWordMap.data);
    if (item) {
        uint32_t count = DAT_145a68ea8.size;
        if (count) {
            size_t n = count;
            do {
                BSFixedStringCS_dtor(item);
                item += 0x10;
            } while (--n);
        }
        HackingGame_GameWordMap.Deallocate();
        DAT_145a68ea8.size = 0;
    }
    BSTArrayBase_dtor(&DAT_145a68ea8);
    BSTArrayHeapAllocator_dtor(&HackingGame_GameWordMap);
}
}   // namespace f4m_142bd0f10

// @f4 0x142bd0f70
// HackingGame::`dynamic atexit destructor for 'PastGuesses''
namespace f4m_142bd0f80 {
// A global array: the heap block, then the count.  src: modding community (BSTArray layout)
struct GlobalArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

extern GlobalArray HackingGame_PastGuesses;
void BSTArray_DestructItems_2(GlobalArray* array, uint32_t first, uint32_t count);
// The array halves' destructors.  src: BSTArray.h note
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Exit: destroys the elements, frees the block and tears the array down.
void HackingGame_destroy_PastGuesses()
{
    if (HackingGame_PastGuesses.heap.data) {
        BSTArray_DestructItems_2(&HackingGame_PastGuesses, 0, HackingGame_PastGuesses.base.size);
        HackingGame_PastGuesses.heap.Deallocate();
        HackingGame_PastGuesses.base.size = 0;
    }
    BSTArrayBase_dtor(&HackingGame_PastGuesses.base);
    BSTArrayHeapAllocator_dtor(&HackingGame_PastGuesses.heap);
}
}   // namespace f4m_142bd0f80

// @f4 0x142bd0fd0
// HackingGame::`dynamic atexit destructor for 'TerminalMenuObj''
namespace f4m_142bd0fe0 {
extern void* HackingGame_TerminalMenuObj;
extern uint32_t DAT_145a68e68;
extern void* DAT_145a68e70;

void Value_ObjectInterface_ObjectRelease(void*, void*, void*);

void HackingGame_destroy_TerminalMenuObj()
{
    const bool isSet = (DAT_145a68e68 >> 6 & 1) != 0;
    if (isSet) {
        Value_ObjectInterface_ObjectRelease(HackingGame_TerminalMenuObj, &HackingGame_TerminalMenuObj, DAT_145a68e70);
        HackingGame_TerminalMenuObj = 0;
    }
    DAT_145a68e68 = 0;
}
}   // namespace f4m_142bd0fe0

// @f4 0x142bd1020
// `dynamic atexit destructor for 'TerminalRunResultsCallbackFactory''
namespace f4m_142bd1030 {
extern unsigned char DAT_142d26d30[];
extern void* TerminalRunResultsCallbackFactory_f;

void REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(void* object);
void REFREventCallbacks_IEventCallbackFactory_dtor(void* object);

void destroy_TerminalRunResultsCallbackFactory()
{
    TerminalRunResultsCallbackFactory_f = DAT_142d26d30;
    REFREventCallbacks_IEventCallbackFactory_UnregisterFactory(&TerminalRunResultsCallbackFactory_f);
    REFREventCallbacks_IEventCallbackFactory_dtor(&TerminalRunResultsCallbackFactory_f);
}
}   // namespace f4m_142bd1030

// @f4 0x142bd1050
// HackingGame::`dynamic atexit destructor for 'UsedBonuses''
namespace f4m_142bd1060 {
struct BSTArray_DAT_145a68ec8 : BSTArrayHeapAllocator, BSTArrayBase {};

extern BSTArray_DAT_145a68ec8 HackingGame_UsedBonuses;
void BSTArray_DestructItems_2(void* array, uint32_t index, uint32_t count);
void BSTArrayBase_dtor(void* base);
void BSTArrayHeapAllocator_dtor(void* allocator);

// Exit-time destructor of a global BSTArray.
void HackingGame_destroy_UsedBonuses()
{
    if (HackingGame_UsedBonuses.data) {
        BSTArray_DestructItems_2(&HackingGame_UsedBonuses, 0, HackingGame_UsedBonuses.size);
        HackingGame_UsedBonuses.Deallocate();
        HackingGame_UsedBonuses.size = 0;
    }
    BSTArrayBase_dtor(static_cast<BSTArrayBase*>(&HackingGame_UsedBonuses));
    BSTArrayHeapAllocator_dtor(static_cast<BSTArrayHeapAllocator*>(&HackingGame_UsedBonuses));
}
}   // namespace f4m_142bd1060

// @f4 0x142bd10b0
// TerminalMenuUtils::`dynamic atexit destructor for 'holotapeMenuItemHandler''
namespace f4m_142bd10c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalMenuUtils_holotapeMenuItemHandler;
void BGSTerminal_MenuItem_dtor(void *object);

void TerminalMenuUtils_destroy_holotapeMenuItemHandler() { BGSTerminal_MenuItem_dtor(&TerminalMenuUtils_holotapeMenuItemHandler); }
}   // namespace f4m_142bd10c0

// @f4 0x142bd10c0
// TerminalMenuUtils::`dynamic atexit destructor for 'pHolotapeMovie''
namespace f4m_142bd10d0 {
// Same code as 0x1425b0830 (matched). Original name unknown.

extern void* TerminalMenuUtils_pHolotapeMovie;

void GFx_Movie_Release(void* instance);

void TerminalMenuUtils_destroy_pHolotapeMovie()
{
    if (TerminalMenuUtils_pHolotapeMovie) {
        GFx_Movie_Release(TerminalMenuUtils_pHolotapeMovie);
    }
}
}   // namespace f4m_142bd10d0

// @f4 0x142bd10e0
// TerminalMenuUtils::`dynamic atexit destructor for 'spTerminalRef''
namespace f4m_142bd10f0 {
// The form part of a game object, in front of its reference count.
class FormPart
{
public:
    virtual ~FormPart();

    uint64_t unk08, unk10, unk18;
};

class ReferenceObject : public FormPart, public BSHandleRefObject
{
};
extern NiPointer<ReferenceObject> TerminalMenuUtils_spTerminalRef;

// Exit-time destructor of the global counted pointer: gives back the reference it holds.
void TerminalMenuUtils_destroy_spTerminalRef()
{
    TerminalMenuUtils_spTerminalRef.~NiPointer<ReferenceObject>();
}
}   // namespace f4m_142bd10f0

// @f4 0x142bd1110
// TerminalMenuUtils::`dynamic atexit destructor for 'strBackLevel''
namespace f4m_142bd1120 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalMenuUtils_strBackLevel;
void BSFixedString_dtor(void *object);

void TerminalMenuUtils_destroy_strBackLevel() { BSFixedString_dtor(&TerminalMenuUtils_strBackLevel); }
}   // namespace f4m_142bd1120

// @f4 0x142bd1120
// HackingGame::`dynamic atexit destructor for 'strGameBoard''
namespace f4m_142bd1130 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
extern void* HackingGame_strGameBoard;
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void HackingGame_destroy_strGameBoard()
{
    void* rbx = HackingGame_strGameBoard;
    if (rbx != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, rbx, 0);
        HackingGame_strGameBoard = 0;
    }
}
}   // namespace f4m_142bd1130

// @f4 0x142bd1180
// TerminalMenuUtils::`dynamic atexit destructor for 'strHolotapeActivate''
namespace f4m_142bd1190 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char TerminalMenuUtils_strHolotapeActivate;
void BSFixedString_dtor(void *object);

void TerminalMenuUtils_destroy_strHolotapeActivate() { BSFixedString_dtor(&TerminalMenuUtils_strHolotapeActivate); }
}   // namespace f4m_142bd1190

// @f4 0x142bd1190
// `TerminalMenu::AdvanceMovie'::`56'::`dynamic atexit destructor for 'thButtonState''
namespace f4m_142bd11a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char thButtonState_f;
void BSFixedString_dtor(void *object);

void AdvanceMovie_56_destroy_thButtonState() { BSFixedString_dtor(&thButtonState_f); }
}   // namespace f4m_142bd11a0

// @f4 0x142bd11a0
// `TerminalMenu::AdvanceMovie'::`56'::`dynamic atexit destructor for 'tmButtons''
namespace f4m_142bd11b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char tmButtons_f;
void BSFixedString_dtor(void *object);

void AdvanceMovie_56_destroy_tmButtons() { BSFixedString_dtor(&tmButtons_f); }
}   // namespace f4m_142bd11b0
