#include "f4_common.h"
#include "BSFixedString.h"
#include <stdint.h>
#include <new>
#include <utility>
#include <intrin.h>
#include <cstdint>
#include "hkPlanarPrelude.h"

// @f4 0x141451a50
// <lambda_5d7b32c5f85b9d76ee20dc7068890870>::operator()   bgsutilitybindings.cpp:59
namespace f4m_141451a60 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool lambda_5d7b32c5_op_call(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_141451a60

// @f4 0x141451c30
// <lambda_2ca81803f17dea363db0b14ea65302ba>::operator()   bgsutilitybindings.cpp:76
namespace f4m_141451c40 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool lambda_2ca81803_op_call(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_141451c40

// @f4 0x141451c70
// <lambda_cb78eb5e371e8ecc11357abd48cd8afc>::operator()   bgsutilitybindings.cpp:84
namespace f4m_141451c80 {
// Stand-in for the owner: two object pointers, each resolved through the same lookup.
struct Owner
{
    void* first;
    void* second;
};

// Text buffer the formatting helper writes into; its result pointer follows the text.
struct FormatBuffer
{
    char text[0x400];
    const char* result;
    uint32_t length;
    FormatBuffer() : result(0), length(0) {}
};

extern char DAT_142d93000;
extern char DAT_142c4bb83;

void* BSFixedString_QString(void* object);

void BSFixedString_op_shift_left(BSFixedString* target, const char* text);
void BSStringT_SPrintF(FormatBuffer* buffer, const char* format, void* second, void* first);

// Generic: format a name from two looked-up objects, falling back to a fixed text when the result is empty.
void lambda_cb78eb5e_op_call(Owner* owner, BSFixedString* target, void* unusedContext)
{
    FormatBuffer buffer;
    void* first = BSFixedString_QString(owner->second);
    void* second = BSFixedString_QString(owner->first);
    BSStringT_SPrintF(&buffer, &DAT_142d93000, second, first);
    const char* text = buffer.result ? buffer.result : &DAT_142c4bb83;
    BSFixedString_op_shift_left(target, text);
}
}   // namespace f4m_141451c80

// @f4 0x141451e70
// GameScript::`anonymous namespace'::st_Utility_GetCurrentRealTime   bgsutilitybindings.cpp:123
namespace f4m_141451e80 {
namespace BSScript { class IVirtualMachine; }
extern uint64_t DAT_145b5b6d8;   // milliseconds since the game started

namespace GameScript {

// src: STRING "GetCurrentRealTime" (native function of the script class Utility)
float st_Utility_GetCurrentRealTime(BSScript::IVirtualMachine*, unsigned int, void*)
{
    return DAT_145b5b6d8 * 0.001f;
}

}
}   // namespace f4m_141451e80

// @f4 0x141451ef0
// GameScript::`anonymous namespace'::GetSetting   bgsutilitybindings.cpp:178
namespace f4m_141451f00 {
extern void* SettingT_pCollection;
extern void* SettingT_pCollection_2;

void SettingT_InitCollection();
void SettingT_InitCollection_2();
void* SettingCollectionList_GetPtr(void*, void*);
void* BSFixedString_QString(void*);

void GameScript_GetSetting(void* object)
{
    void* result = BSFixedString_QString(object);
    SettingT_InitCollection();
    if (SettingCollectionList_GetPtr(SettingT_pCollection_2, result) == 0) {
        void* result2 = BSFixedString_QString(object);
        SettingT_InitCollection_2();
        SettingCollectionList_GetPtr(SettingT_pCollection, result2);
    }
}
}   // namespace f4m_141451f00

// @f4 0x141452090
// GameScript::`anonymous namespace'::st_Utility_SetINIFloat   bgsutilitybindings.cpp:218
namespace f4m_1414520a0 {
typedef uint64_t vfunc_t(...);

int BSsprintf(char *, unsigned __int64, char const *, ...);
void GameScript_st_Utility_SetINIFloat(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, float a5);

extern uint8_t DAT_142d8dfc8;
extern uint8_t * SettingT_pCollection;
extern uint8_t * SettingT_pCollection_2;
void SettingT_InitCollection();

void SettingT_InitCollection_2();
uint8_t * SettingCollectionList_GetPtr(uint8_t *, char *);
uint8_t BSFixedString_ctor(uint8_t *);
void BSFixedString_dtor(uint8_t *);

void SettingHandlerMap_SettingUpdated(uint8_t *);
uint32_t Setting_DataType(char *);
uint8_t BSScript_ICachedErrorMessage_ctor(uint8_t *);
void BSScript_ICachedErrorMessage_dtor(uint8_t *);

void GameScript_st_Utility_SetINIFloat(int64_t *a1,uint32_t a2,uint64_t a3,uint8_t *a4, float a5)
{
    uint32_t SVar1;
    char *v2;
    uint8_t *v3;
    char *v4;
    struct { uint8_t **f0; char *f1; } m_s428;
    uint8_t s418[16];
    char s408 [1024];

    v2 = ((char *)(((BSFixedString *)(a4))->QString()));
    SettingT_InitCollection();
    v3 = SettingCollectionList_GetPtr((uint8_t *)SettingT_pCollection_2,v2);
    if (v3 == (uint8_t *)0x0) {
        v2 = ((char *)(((BSFixedString *)(a4))->QString()));
        SettingT_InitCollection_2();
        v3 = SettingCollectionList_GetPtr((uint8_t *)SettingT_pCollection,v2);
        if (v3 == (uint8_t *)0x0) {
            v2 = ((char *)(((BSFixedString *)(a4))->QString()));
            v4 = "INI setting \"%s\" does not exist";
            goto LAB_141452153;
        }
    }
    SVar1 = Setting_DataType(*(char **)(v3 + 0x10));
    if (SVar1 == 5) {
        *(float *)(v3 + 8) = a5;
        SettingHandlerMap_SettingUpdated(v3);
        return;
    }
    v2 = ((char *)(((BSFixedString *)(a4))->QString()));
    v4 = "INI setting \"%s\" is not a float";
LAB_141452153:
    BSsprintf(s408, 0x400, (char const *)(v4), v2);
    BSScript_ICachedErrorMessage_ctor((uint8_t *)&m_s428.f0);
    m_s428.f0 = (uint8_t **)(&DAT_142d8dfc8);
    m_s428.f1 = s408;
    BSFixedString_ctor(s418);
    (*(vfunc_t *)(*(vfunc_t **)(*a1 + 0x1e0)))(a1,&m_s428.f0,a2,2);
    BSFixedString_dtor(s418);
    BSScript_ICachedErrorMessage_dtor((uint8_t *)&m_s428.f0);
    return;
}
}   // namespace f4m_1414520a0

// @f4 0x1414521d0
// GameScript::`anonymous namespace'::st_Utility_SetINIInt   bgsutilitybindings.cpp:245
namespace f4m_1414521e0 {
// GameScript::`anonymous namespace'::st_Utility_SetINIInt  // src: PDB 1.10.155
// Sets an int-valued INI setting, or posts a cached error to the VM's logger.

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl<char *>  // src: PDB 1.10.155
//   +0x00 vftable
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

// Setting holds its union value at +8 and its name key at +0x10.  // src: PDB 1.10.155
struct Setting
{
    char reserved[8];
    int value;
    int reserved2;
    const char* pKey;
};

extern const unsigned char DAT_142d8dfc8[];  // CachedErrorMessageImpl<char *> vftable
extern const char DAT_142db2e58[];            // "INI setting \"%s\" does not exist"
extern const char DAT_142db2e98[];            // "INI setting \"%s\" is not an int"
extern void* SettingT_pCollection;                   // INIPrefSettingCollection::pCollection
extern void* SettingT_pCollection_2;                   // INISettingCollection::pCollection

extern "C" {
const char* BSFixedString_QString(BSFixedString* self);                       // BSFixedString::QString
void SettingT_InitCollection();                                                 // SettingT<INISettingCollection>::InitCollection
void SettingT_InitCollection_2();                                                 // SettingT<INIPrefSettingCollection>::InitCollection
Setting* SettingCollectionList_GetPtr(void* collection, const char* name);            // SettingCollectionList<Setting>::GetPtr
int Setting_DataType(const char* key);                                   // Setting::DataType
void SettingHandlerMap_SettingUpdated(Setting* setting);                                 // SettingHandlerMap::SettingUpdated
int BSsprintf_f(char* buffer, unsigned int size, const char* format, const char* value); // BSsprintf
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);                         // ICachedErrorMessage ctor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);                         // ICachedErrorMessage dtor
void BSFixedString_ctor(BSFixedString* self);                              // BSFixedString ctor
void BSFixedString_dtor(BSFixedString* self);                              // BSFixedString dtor
}

void GameScript_st_Utility_SetINIInt(IVirtualMachine* apVM, unsigned int auiStackID, void*, BSFixedString* arg1, int arg2)
{
    CachedErrorMessage msg;
    char sbuffer[1024];

    const char* name = BSFixedString_QString(arg1);
    SettingT_InitCollection();
    Setting* setting = SettingCollectionList_GetPtr(SettingT_pCollection_2, name);
    if (setting == nullptr)
    {
        name = BSFixedString_QString(arg1);
        SettingT_InitCollection_2();
        setting = SettingCollectionList_GetPtr(SettingT_pCollection, name);
        if (setting == nullptr)
        {
            name = BSFixedString_QString(arg1);
            BSsprintf_f(sbuffer, 0x400, DAT_142db2e58, name);
            goto post_error;
        }
    }

    if (Setting_DataType(setting->pKey) == 3)
    {
        setting->value = arg2;
        SettingHandlerMap_SettingUpdated(setting);
        return;
    }

    name = BSFixedString_QString(arg1);
    BSsprintf_f(sbuffer, 0x400, DAT_142db2e98, name);

post_error:
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = DAT_142d8dfc8;
    msg.Message = sbuffer;
    BSFixedString_ctor(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
        apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(&msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace f4m_1414521e0

// @f4 0x1414524e0
// GameScript::`anonymous namespace'::latentST_Utility_CaptureFrameRate   bgsutilitybindings.cpp:489
namespace f4m_1414524f0 {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" const char DAT_142db2ee0[];

struct Cls_1414524f0 {
    uint8_t unk00[0x1e0];
};

struct CachedErrorMessage_1414524f0 {
    void* vftable;
    const char* message;
};

extern "C" bool GameScript_latentST_Utility_CaptureFrameRate(Cls_1414524f0* self, uint32_t a)
{
    CachedErrorMessage_1414524f0 msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = &DAT_142d8dce0;
    msg.message = DAT_142db2ee0;
    uint8_t buf[0x10];
    BSFixedString_ctor(buf);
    void** vtbl = *reinterpret_cast<void***>(self);
    reinterpret_cast<void(*)(void*, CachedErrorMessage_1414524f0*, uint32_t, int)>(vtbl[0x3c])(self, &msg, a, 2);
    BSFixedString_dtor(buf);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return true;
}
}   // namespace f4m_1414524f0

// @f4 0x141452560
// GameScript::`anonymous namespace'::st_Utility_StartFrameRateCapture   bgsutilitybindings.cpp:506
namespace f4m_141452570 {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db2f20;

struct CachedErrorMessage_141452570 {
    void* vtable;
    void* unk08;
};

extern "C" void GameScript_st_Utility_StartFrameRateCapture(void* self, uint32_t code)
{
    CachedErrorMessage_141452570 msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db2f20;

    uint8_t buffer[0x10];
    BSFixedString_ctor(buffer);

    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(self, &msg, code, 2);

    BSFixedString_dtor(buffer);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace f4m_141452570

// @f4 0x1414525e0
// GameScript::`anonymous namespace'::st_Utility_EndFrameRateCapture   bgsutilitybindings.cpp:520
namespace f4m_1414525f0 {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db2f60;

struct CachedErrorMessage_141452570 {
    void* vtable;
    void* unk08;
};

extern "C" void GameScript_st_Utility_EndFrameRateCapture(void* self, uint32_t code)
{
    CachedErrorMessage_141452570 msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db2f60;

    uint8_t buffer[0x10];
    BSFixedString_ctor(buffer);

    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(self, &msg, code, 2);

    BSFixedString_dtor(buffer);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace f4m_1414525f0

// @f4 0x141452660
// GameScript::`anonymous namespace'::st_Utility_GetAverageFrameRate   bgsutilitybindings.cpp:535
namespace f4m_141452670 {
// GameScript::`anonymous namespace'::st_Utility_GetAverageFrameRate  // src: PDB 1.10.155
// Frame-rate capture is not available in this build, so the function posts a cached
// error to the VM's logger and returns zero.

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
//   +0x00 vftable
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

extern const unsigned char DAT_142d8dce0[];  // CachedErrorMessageImpl<const char *> vftable
extern const char DAT_142db2fa0[];           // "GetAverageFrameRate not supported on non-betaversion builds."

extern "C" {
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);  // ICachedErrorMessage ctor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);  // ICachedErrorMessage dtor
void BSFixedString_ctor(BSFixedString* self);       // BSFixedString ctor
void BSFixedString_dtor(BSFixedString* self);       // BSFixedString dtor
}

// GameScript_st_Utility_GetAverageFrameRate  // src: PDB 1.10.155
float GameScript_st_Utility_GetAverageFrameRate(IVirtualMachine* apVM, unsigned int auiStackID, void*)
{
    CachedErrorMessage msg;

    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = DAT_142d8dce0;
    msg.Message = DAT_142db2fa0;
    BSFixedString_ctor(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
        apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(&msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return 0.0f;
}
}   // namespace f4m_141452670

// @f4 0x1414526e0
// GameScript::`anonymous namespace'::st_Utility_GetMinFrameRate   bgsutilitybindings.cpp:552
namespace f4m_1414526f0 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dce0;
extern char DAT_142db2fe0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: returns zero after reporting the error message.
float GameScript_st_Utility_GetMinFrameRate(VirtualMachine* virtualMachine, unsigned int stackId)
{
    CachedErrorMessageImpl errorMessage;
    BSScript_ICachedErrorMessage_ctor(&errorMessage);
    errorMessage.vtable = &DAT_142d8dce0;
    errorMessage.message = &DAT_142db2fe0;
    BSFixedString_ctor(&errorMessage.name);
    virtualMachine->LogError(&errorMessage, stackId, 2);
    BSFixedString_dtor(&errorMessage.name);
    BSScript_ICachedErrorMessage_dtor(&errorMessage);
    return 0.0f;
}
}   // namespace f4m_1414526f0

// @f4 0x141452760
// GameScript::`anonymous namespace'::st_Utility_GetMaxFrameRate   bgsutilitybindings.cpp:569
namespace f4m_141452770 {
// Stand-in for the script VM. Virtual slots 0-59 are not used by this function.
struct VirtualMachine {
    virtual void Slot00() {}
    virtual void Slot01() {}
    virtual void Slot02() {}
    virtual void Slot03() {}
    virtual void Slot04() {}
    virtual void Slot05() {}
    virtual void Slot06() {}
    virtual void Slot07() {}
    virtual void Slot08() {}
    virtual void Slot09() {}
    virtual void Slot10() {}
    virtual void Slot11() {}
    virtual void Slot12() {}
    virtual void Slot13() {}
    virtual void Slot14() {}
    virtual void Slot15() {}
    virtual void Slot16() {}
    virtual void Slot17() {}
    virtual void Slot18() {}
    virtual void Slot19() {}
    virtual void Slot20() {}
    virtual void Slot21() {}
    virtual void Slot22() {}
    virtual void Slot23() {}
    virtual void Slot24() {}
    virtual void Slot25() {}
    virtual void Slot26() {}
    virtual void Slot27() {}
    virtual void Slot28() {}
    virtual void Slot29() {}
    virtual void Slot30() {}
    virtual void Slot31() {}
    virtual void Slot32() {}
    virtual void Slot33() {}
    virtual void Slot34() {}
    virtual void Slot35() {}
    virtual void Slot36() {}
    virtual void Slot37() {}
    virtual void Slot38() {}
    virtual void Slot39() {}
    virtual void Slot40() {}
    virtual void Slot41() {}
    virtual void Slot42() {}
    virtual void Slot43() {}
    virtual void Slot44() {}
    virtual void Slot45() {}
    virtual void Slot46() {}
    virtual void Slot47() {}
    virtual void Slot48() {}
    virtual void Slot49() {}
    virtual void Slot50() {}
    virtual void Slot51() {}
    virtual void Slot52() {}
    virtual void Slot53() {}
    virtual void Slot54() {}
    virtual void Slot55() {}
    virtual void Slot56() {}
    virtual void Slot57() {}
    virtual void Slot58() {}
    virtual void Slot59() {}
    virtual void LogError(void* errorMessage, unsigned int stackId, int severity) {}
};

struct CachedErrorMessageBase {
    void* vtable;
};

struct CachedErrorMessageImpl : CachedErrorMessageBase {
    const char* message;
    BSFixedString name;
};

extern char DAT_142d8dce0;
extern char DAT_142db3020;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase* object);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase* object);
void BSFixedString_ctor(BSFixedString* name);
void BSFixedString_dtor(BSFixedString* name);

// Papyrus native: returns zero after reporting the error message.
float GameScript_st_Utility_GetMaxFrameRate(VirtualMachine* virtualMachine, unsigned int stackId)
{
    CachedErrorMessageImpl errorMessage;
    BSScript_ICachedErrorMessage_ctor(&errorMessage);
    errorMessage.vtable = &DAT_142d8dce0;
    errorMessage.message = &DAT_142db3020;
    BSFixedString_ctor(&errorMessage.name);
    virtualMachine->LogError(&errorMessage, stackId, 2);
    BSFixedString_dtor(&errorMessage.name);
    BSScript_ICachedErrorMessage_dtor(&errorMessage);
    return 0.0f;
}
}   // namespace f4m_141452770

// @f4 0x1414527e0
// GameScript::`anonymous namespace'::st_Utility_EnterTestData   bgsutilitybindings.cpp:590
namespace f4m_1414527f0 {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db3060;

struct CachedErrorMessage_141452570 {
    void* vtable;
    void* unk08;
};

extern "C" void GameScript_st_Utility_EnterTestData(void* self, uint32_t code)
{
    CachedErrorMessage_141452570 msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db3060;

    uint8_t buffer[0x10];
    BSFixedString_ctor(buffer);

    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(self, &msg, code, 2);

    BSFixedString_dtor(buffer);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace f4m_1414527f0

// @f4 0x141452860
// GameScript::`anonymous namespace'::st_Utility_PostStartUpTimes   bgsutilitybindings.cpp:645
namespace f4m_141452870 {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db30b0;

struct CachedErrorMessage_141452570 {
    void* vtable;
    void* unk08;
};

extern "C" void GameScript_st_Utility_PostStartUpTimes(void* self, uint32_t code)
{
    CachedErrorMessage_141452570 msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db30b0;

    uint8_t buffer[0x10];
    BSFixedString_ctor(buffer);

    void** vtable = *reinterpret_cast<void***>(self);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(self, &msg, code, 2);

    BSFixedString_dtor(buffer);
    BSScript_ICachedErrorMessage_dtor(&msg);
}
}   // namespace f4m_141452870

// @f4 0x1414528e0
// GameScript::`anonymous namespace'::st_Utility_GetCurrentMemory   bgsutilitybindings.cpp:720
namespace f4m_1414528f0 {
// GameScript::`anonymous namespace'::st_Utility_GetCurrentMemory  // src: PDB 1.10.155
// Leaves the result empty and posts a cached error to the VM's logger.

// BSScript::ICachedErrorMessage / CachedErrorMessageImpl<const char *>  // src: PDB 1.10.155
//   +0x00 vftable
//   +0x08 Message
//   +0x10 sCachedValue
struct CachedErrorMessage
{
    const void* vftable;
    const char* Message;
    BSFixedString sCachedValue;
};

// BSScript::IVirtualMachine has its vftable at offset zero.  // src: PDB 1.10.155
struct IVirtualMachine
{
    void** __vftable;
};

extern const unsigned char DAT_142d8dce0[];  // CachedErrorMessageImpl<const char *> vftable
extern const char DAT_142db30f0[];           // "GetCurrentMemory not supported when memory tracking is disabled."

extern "C" {
void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* self);  // ICachedErrorMessage ctor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* self);  // ICachedErrorMessage dtor
void BSFixedString_ctor(BSFixedString* self);       // BSFixedString ctor
void BSFixedString_dtor(BSFixedString* self);       // BSFixedString dtor
}

// GameScript_st_Utility_GetCurrentMemory  // src: PDB 1.10.155
BSFixedString* GameScript_st_Utility_GetCurrentMemory(BSFixedString* result, IVirtualMachine* apVM, unsigned int auiStackID, void*)
{
    CachedErrorMessage msg;

    BSFixedString_ctor(result);
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vftable = DAT_142d8dce0;
    msg.Message = DAT_142db30f0;
    BSFixedString_ctor(&msg.sCachedValue);

    // PostCachedErrorToLogger is virtual, at slot 0x1e0 / 8 = 60.  // src: PDB 1.10.155
    ((void(__fastcall*)(IVirtualMachine*, const CachedErrorMessage*, unsigned int, int))apVM->__vftable[60])(
        apVM, &msg, auiStackID, 2);

    BSFixedString_dtor(&msg.sCachedValue);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return result;
}
}   // namespace f4m_1414528f0

// @f4 0x141452970
// GameScript::`anonymous namespace'::st_Utility_GetBudgetCount   bgsutilitybindings.cpp:737
namespace f4m_141452980 {
extern "C" void BSScript_ICachedErrorMessage_ctor(void* self);
extern "C" void BSScript_ICachedErrorMessage_dtor(void* self);
extern "C" void BSFixedString_ctor(void* self);
extern "C" void BSFixedString_dtor(void* self);
extern "C" void* DAT_142d8dce0;
extern "C" void* DAT_142db3138;

struct CachedErrorMessageImpl_141452980 {
    void* vtable;
    void* unk08;
};

extern "C" int GameScript_st_Utility_GetBudgetCount(void* self, uint32_t id)
{
    uint8_t* p = reinterpret_cast<uint8_t*>(self);
    CachedErrorMessageImpl_141452980 msg;
    BSScript_ICachedErrorMessage_ctor(&msg);
    msg.vtable = &DAT_142d8dce0;
    msg.unk08 = &DAT_142db3138;
    uint8_t buf[0x10];
    BSFixedString_ctor(buf);
    void** vtable = *reinterpret_cast<void***>(p);
    typedef void (*Func)(void*, void*, uint32_t, uint32_t);
    Func func = reinterpret_cast<Func>(vtable[0x1e0 / 8]);
    func(p, &msg, id, 2);
    BSFixedString_dtor(buf);
    BSScript_ICachedErrorMessage_dtor(&msg);
    return 0;
}
}   // namespace f4m_141452980

// @f4 0x141452a80
// GameScript::`anonymous namespace'::st_Utility_GetBudgetLimit   bgsutilitybindings.cpp:784
namespace f4m_141452a90 {
extern char DAT_142d8dce0;
extern char DAT_142db31c8;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    const char* lambda;
    void* cachedMessage;
};

void* GameScript_st_Utility_GetBudgetLimit(void* result, void* vm, uint32_t budgetNumber)
{
    BSFixedString_ctor(result);

    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d8dce0;
    message.lambda = &DAT_142db31c8;
    BSFixedString_ctor(&message.cachedMessage);

    void** vmVtable = *(void***)vm;
    typedef void (*ReportFn)(void*, void*, uint32_t, uint32_t);
    ReportFn report = (ReportFn)vmVtable[0x1e0 / 8];
    report(vm, &message, budgetNumber, 2);

    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
    return result;
}
}   // namespace f4m_141452a90

// @f4 0x141452b10
// GameScript::`anonymous namespace'::st_Utility_OverBudget   bgsutilitybindings.cpp:813
namespace f4m_141452b20 {
// src: reasoned name (from its error string). Script native stub used when memory tracking is disabled: reports
// "OverBudget not supported when memory tracking is disabled." as an error on the calling stack and returns false.

extern const char DAT_142db3208[];   // "OverBudget not supported when memory tracking is disabled."

void BSFixedString_ctor(void* string) throw();   // BSFixedString default constructor

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    ~BSFixedString() throw();

    const char* data;
};

namespace BSScript
{
    namespace Internal
    {
        class CachedErrorMessage;
        void BSScript_ICachedErrorMessage_ctor(CachedErrorMessage* message) throw();   // CachedErrorMessage()
        void BSScript_ICachedErrorMessage_dtor(CachedErrorMessage* message) throw();   // ~CachedErrorMessage

        // src: RTTI (BSScript::Internal::CachedErrorMessage)
        class __declspec(novtable) CachedErrorMessage
        {
        public:
            CachedErrorMessage() { BSScript_ICachedErrorMessage_ctor(this); }
            virtual ~CachedErrorMessage() throw() { BSScript_ICachedErrorMessage_dtor(this); }
        };

        // src: RTTI (BSScript::Internal::CachedErrorMessageImpl<const char*>)
        template <class T>
        class CachedErrorMessageImpl : public CachedErrorMessage
        {
        public:
            CachedErrorMessageImpl(T value) : value(value) {}

            T value;                  // 08
            BSFixedString message;    // 10
        };
    }

    enum ErrorSeverity
    {
        kInfo = 0,
        kWarning = 1,
        kError = 2
    };

    // src: RTTI (BSScript::IVirtualMachine)
    class IVirtualMachine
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
        virtual void Unk10();
        virtual void Unk11();
        virtual void Unk12();
        virtual void Unk13();
        virtual void Unk14();
        virtual void Unk15();
        virtual void Unk16();
        virtual void Unk17();
        virtual void Unk18();
        virtual void Unk19();
        virtual void Unk20();
        virtual void Unk21();
        virtual void Unk22();
        virtual void Unk23();
        virtual void Unk24();
        virtual void Unk25();
        virtual void Unk26();
        virtual void Unk27();
        virtual void Unk28();
        virtual void Unk29();
        virtual void Unk30();
        virtual void Unk31();
        virtual void Unk32();
        virtual void Unk33();
        virtual void Unk34();
        virtual void Unk35();
        virtual void Unk36();
        virtual void Unk37();
        virtual void Unk38();
        virtual void Unk39();
        virtual void Unk40();
        virtual void Unk41();
        virtual void Unk42();
        virtual void Unk43();
        virtual void Unk44();
        virtual void Unk45();
        virtual void Unk46();
        virtual void Unk47();
        virtual void Unk48();
        virtual void Unk49();
        virtual void Unk50();
        virtual void Unk51();
        virtual void Unk52();
        virtual void Unk53();
        virtual void Unk54();
        virtual void Unk55();
        virtual void Unk56();
        virtual void Unk57();
        virtual void Unk58();
        virtual void Unk59();
        virtual void TraceStack(const Internal::CachedErrorMessage& message, uint32_t stackID, ErrorSeverity severity);
        void Trace(const Internal::CachedErrorMessage& message, uint32_t stackID, ErrorSeverity severity) throw()
        {
            TraceStack(message, stackID, severity);
        }
    };
}

bool OverBudgetNotSupported(BSScript::IVirtualMachine* vm, uint32_t stackID)
{
    vm->Trace(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142db3208), stackID, BSScript::kError);
    return false;
}
}   // namespace f4m_141452b20

// @f4 0x141452c20
// GameScript::BindUtilityToScript   bgsutilitybindings.cpp:869
namespace f4m_141452c30 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00; // 2 once the memory manager is initialised
extern __declspec(thread) int32_t etMemContextS; // allocation context of the current thread

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);

inline void* AllocateScriptMemory(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
}

// Saves the thread's allocation context on entry and puts it back on exit.
struct AllocationContext
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

// Type descriptor of a script value: a primitive kind, or a pointer to a complex type.
struct ScriptType
{
    enum Kind
    {
        kNone = 0,
        kString = 2,
        kInteger = 3,
        kFloat = 4,
        kBoolean = 5,
        kVariable = 6
    };

    struct Primitive
    {
        uint32_t kind;
        uint32_t detail;
    };

    union
    {
        uint64_t encoding;
        Primitive primitive;
    };

    explicit ScriptType(Kind kind) : encoding(0) { primitive.kind = kind; }
    ScriptType& operator=(const ScriptType& other)
    {
        encoding = other.encoding;
        return *this;
    }
};

struct ScriptParameter
{
    const char* name;
    ScriptType type;
};

typedef void (*NativeCallback)();

// Layout of BSScript::NF_util::NativeFunctionBase followed by the callback of the NativeFunction classes.
struct NativeFunction
{
    const void* dispatch;
    uint32_t references;
    const char* name;
    const char* scriptClass;
    const char* stateName;
    ScriptType returnType;
    ScriptParameter* parameters;
    uint16_t parameterCount;
    uint16_t parameterCapacity;
    uint32_t parameterFlags;
    bool isStatic;
    bool isCallableFromTasklets;
    bool isLatent;
    uint32_t userFlags;
    const char* documentation;
    NativeCallback callback;
};

struct VirtualMachine
{
    virtual void Method00();
    virtual void Method01();
    virtual void Method02();
    virtual void Method03();
    virtual void Method04();
    virtual void Method05();
    virtual void Method06();
    virtual void Method07();
    virtual void Method08();
    virtual void Method09();
    virtual void Method10();
    virtual void Method11();
    virtual void Method12();
    virtual void Method13();
    virtual void Method14();
    virtual void Method15();
    virtual void Method16();
    virtual void Method17();
    virtual void Method18();
    virtual void Method19();
    virtual void Method20();
    virtual void Method21();
    virtual void Method22();
    virtual void Method23();
    virtual void Method24();
    virtual void Method25();
    virtual void Method26();
    virtual void BindNativeMethod(NativeFunction* function);
    virtual void Method28();
    virtual void SetCallableFromTasklets(const char* scriptClass, const char* name, bool callable);
};

NativeFunction* NF_util_NativeFunctionBase_ctor(NativeFunction* function, const char* name, const char* scriptClass, bool isStatic,
                              uint32_t parameterCount);

void GameScript_latentST_Utility_CallGlobalFunction();
NativeFunction* BSScript_NativeFunction3_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
extern const void* const DAT_142db3358[];
void GameScript_st_Utility_CallGlobalFunctionNoWait();
NativeFunction* BSScript_NativeFunction3_ctor_2(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_st_Utility_GameTimeToString();
extern const void* const DAT_142db3508[];
void f_2_st_Utility_GetCurrentGameTime_Utility_GetCurrentGameTime();
extern const void* const DAT_142d9df48[];
void GameScript_st_Utility_GetCurrentRealTime();
void GameScript_st_Utility_GetCurrentStackID_2();
extern const void* const DAT_142db2c68[];
void f_3_st_Utility_IsInMenuMode_Utility_IsInMenuMode();
extern const void* const DAT_142d9e2b8[];
void f_4_st_Utility_RandomInt_Utility_RandomInt();
extern const void* const DAT_142db3638[];
void f_5_st_Utility_RandomFloat_Utility_RandomFloat();
extern const void* const DAT_142da05b8[];
void GameScript_st_Utility_SetINIBool();
extern const void* const DAT_142db3718[];
void GameScript_st_Utility_SetINIFloat();
extern const void* const DAT_142d9d1b8[];
void GameScript_st_Utility_SetINIInt();
extern const void* const DAT_142d9e1c8[];
void GameScript_st_Utility_SetINIString();
extern const void* const DAT_142db3808[];
void GameScript_latentST_Utility_Wait();
extern const void* const DAT_142d9e4c8[];
extern const void* const DAT_142db38d8[];
void GameScript_latentST_Utility_WaitGameTime();
void GameScript_latentST_Utility_WaitMenuMode();
void GameScript_latentST_Utility_CaptureFrameRate();
extern const void* const DAT_142db39b8[];
extern const void* const DAT_142db3a78[];
void GameScript_st_Utility_StartFrameRateCapture();
extern const void* const DAT_142d9a5f8[];
void GameScript_st_Utility_EndFrameRateCapture();
void GameScript_st_Utility_GetAverageFrameRate();
void GameScript_st_Utility_GetMinFrameRate();
void GameScript_st_Utility_GetMaxFrameRate();
void GameScript_st_Utility_EnterTestData();
NativeFunction* BSScript_NativeFunction5_ctor(NativeFunction*, const char*, const char*, NativeCallback, VirtualMachine*&);
void GameScript_st_Utility_PostStartUpTimes();
void GameScript_st_Utility_GetCurrentMemory();
extern const void* const DAT_142d9c548[];
void GameScript_st_Utility_GetBudgetCount();
void GameScript_st_Utility_GetCurrentBudget();
extern const void* const DAT_142db3cc8[];
void GameScript_st_Utility_GetBudgetLimit();
void GameScript_st_Utility_OverBudget();
void GameScript_st_Utility_GetBudgetName();

inline NativeFunction* ConstructFunction0(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 0);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 1);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    context.Leave();
    return function;
}

inline NativeFunction* ConstructLatentFunction1(NativeFunction* function, const char* name, const char* scriptClass,
                                                NativeCallback callback, const void* baseDispatch,
                                                const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    ConstructFunction1(function, name, scriptClass, callback, baseDispatch, ScriptType::kBoolean, first);
    function->dispatch = dispatch;
    function->returnType = ScriptType(result);
    function->isLatent = true;
    return function;
}

inline NativeFunction* ConstructFunction2(NativeFunction* function, const char* name, const char* scriptClass,
                                          NativeCallback callback, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first, ScriptType::Kind second)
{
    NF_util_NativeFunctionBase_ctor(function, name, scriptClass, true, 2);
    function->dispatch = dispatch;
    function->callback = callback;
    AllocationContext context;
    context.Enter(0x12);
    function->returnType = ScriptType(result);
    function->parameters[0].type = ScriptType(first);
    function->parameters[1].type = ScriptType(second);
    context.Leave();
    return function;
}

inline NativeFunction* NewFunction0(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction0(function, name, scriptClass, callback, dispatch, result) : 0;
}

inline NativeFunction* NewFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction1(function, name, scriptClass, callback, dispatch, result, first) : 0;
}

inline NativeFunction* NewLatentFunction1(const char* name, const char* scriptClass, NativeCallback callback,
                                          const void* baseDispatch, const void* dispatch, ScriptType::Kind result,
                                          ScriptType::Kind first)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function
        ? ConstructLatentFunction1(function, name, scriptClass, callback, baseDispatch, dispatch, result, first)
        : 0;
}

inline NativeFunction* NewFunction2(const char* name, const char* scriptClass, NativeCallback callback,
                                    const void* dispatch, ScriptType::Kind result, ScriptType::Kind first,
                                    ScriptType::Kind second)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructFunction2(function, name, scriptClass, callback, dispatch, result, first, second) : 0;
}

typedef NativeFunction* (*ObjectFunctionConstructor)(NativeFunction* function, const char* name,
                                                     const char* scriptClass, NativeCallback callback,
                                                     VirtualMachine*& machine);

inline NativeFunction* NewObjectFunction(ObjectFunctionConstructor construct, const char* name,
                                         const char* scriptClass, NativeCallback callback, VirtualMachine*& machine)
{
    NativeFunction* function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? construct(function, name, scriptClass, callback, machine) : 0;
}


inline NativeFunction* ConstructLatentObjectFunction(NativeFunction *function, ObjectFunctionConstructor construct, const char* name,
    const char* scriptClass, NativeCallback callback, VirtualMachine*& machine, const void *dispatch, ScriptType::Kind result)
{
    construct(function, name, scriptClass, callback, machine);
        function->dispatch = dispatch;
        function->returnType = ScriptType(result);
        function->isLatent = true;
    return function;
}

inline NativeFunction* NewLatentObjectFunction(ObjectFunctionConstructor construct, const char *name, const char *scriptClass,
    NativeCallback callback, VirtualMachine*& machine, const void *dispatch, ScriptType::Kind result)
{
    NativeFunction *function = static_cast<NativeFunction*>(AllocateScriptMemory(sizeof(NativeFunction)));
    return function ? ConstructLatentObjectFunction(function, construct, name, scriptClass, callback, machine, dispatch, result) : 0;
}

void GameScript_BindUtilityToScript(VirtualMachine*& machine)
{
    AllocationContext context;
    context.Enter(0x17);
    machine->BindNativeMethod(NewLatentObjectFunction(BSScript_NativeFunction3_ctor, "CallGlobalFunction", "Utility", GameScript_latentST_Utility_CallGlobalFunction, machine, DAT_142db3358, ScriptType::kVariable));
    machine->SetCallableFromTasklets("Utility", "CallGlobalFunction", true);
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction3_ctor_2, "CallGlobalFunctionNoWait", "Utility", GameScript_st_Utility_CallGlobalFunctionNoWait, machine));
    machine->SetCallableFromTasklets("Utility", "CallGlobalFunctionNoWait", true);
    machine->BindNativeMethod(NewFunction1("GameTimeToString", "Utility", GameScript_st_Utility_GameTimeToString, DAT_142db3508, ScriptType::kString, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetCurrentGameTime", "Utility", f_2_st_Utility_GetCurrentGameTime_Utility_GetCurrentGameTime, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetCurrentRealTime", "Utility", GameScript_st_Utility_GetCurrentRealTime, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetCurrentStackID", "Utility", GameScript_st_Utility_GetCurrentStackID_2, DAT_142db2c68, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("IsInMenuMode", "Utility", f_3_st_Utility_IsInMenuMode_Utility_IsInMenuMode, DAT_142d9e2b8, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("RandomInt", "Utility", f_4_st_Utility_RandomInt_Utility_RandomInt, DAT_142db3638, ScriptType::kInteger, ScriptType::kInteger, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction2("RandomFloat", "Utility", f_5_st_Utility_RandomFloat_Utility_RandomFloat, DAT_142da05b8, ScriptType::kFloat, ScriptType::kFloat, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction2("SetINIBool", "Utility", GameScript_st_Utility_SetINIBool, DAT_142db3718, ScriptType::kNone, ScriptType::kString, ScriptType::kBoolean));
    machine->BindNativeMethod(NewFunction2("SetINIFloat", "Utility", GameScript_st_Utility_SetINIFloat, DAT_142d9d1b8, ScriptType::kNone, ScriptType::kString, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction2("SetINIInt", "Utility", GameScript_st_Utility_SetINIInt, DAT_142d9e1c8, ScriptType::kNone, ScriptType::kString, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction2("SetINIString", "Utility", GameScript_st_Utility_SetINIString, DAT_142db3808, ScriptType::kNone, ScriptType::kString, ScriptType::kString));
    machine->BindNativeMethod(NewLatentFunction1("Wait", "Utility", GameScript_latentST_Utility_Wait, DAT_142d9e4c8, DAT_142db38d8, ScriptType::kNone, ScriptType::kFloat));
    machine->BindNativeMethod(NewLatentFunction1("WaitGameTime", "Utility", GameScript_latentST_Utility_WaitGameTime, DAT_142d9e4c8, DAT_142db38d8, ScriptType::kNone, ScriptType::kFloat));
    machine->BindNativeMethod(NewLatentFunction1("WaitMenuMode", "Utility", GameScript_latentST_Utility_WaitMenuMode, DAT_142d9e4c8, DAT_142db38d8, ScriptType::kNone, ScriptType::kFloat));
    machine->BindNativeMethod(NewLatentFunction1("CaptureFrameRate", "Utility", GameScript_latentST_Utility_CaptureFrameRate, DAT_142db39b8, DAT_142db3a78, ScriptType::kString, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction0("StartFrameRateCapture", "Utility", GameScript_st_Utility_StartFrameRateCapture, DAT_142d9a5f8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("EndFrameRateCapture", "Utility", GameScript_st_Utility_EndFrameRateCapture, DAT_142d9a5f8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("GetAverageFrameRate", "Utility", GameScript_st_Utility_GetAverageFrameRate, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetMinFrameRate", "Utility", GameScript_st_Utility_GetMinFrameRate, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewFunction0("GetMaxFrameRate", "Utility", GameScript_st_Utility_GetMaxFrameRate, DAT_142d9df48, ScriptType::kFloat));
    machine->BindNativeMethod(NewObjectFunction(BSScript_NativeFunction5_ctor, "EnterTestData", "Utility", GameScript_st_Utility_EnterTestData, machine));
    machine->BindNativeMethod(NewFunction0("PostStartUpTimes", "Utility", GameScript_st_Utility_PostStartUpTimes, DAT_142d9a5f8, ScriptType::kNone));
    machine->BindNativeMethod(NewFunction0("GetCurrentMemory", "Utility", GameScript_st_Utility_GetCurrentMemory, DAT_142d9c548, ScriptType::kString));
    machine->BindNativeMethod(NewFunction0("GetBudgetCount", "Utility", GameScript_st_Utility_GetBudgetCount, DAT_142db2c68, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("GetCurrentBudget", "Utility", GameScript_st_Utility_GetCurrentBudget, DAT_142db3cc8, ScriptType::kString, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("GetBudgetLimit", "Utility", GameScript_st_Utility_GetBudgetLimit, DAT_142db3cc8, ScriptType::kString, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("OverBudget", "Utility", GameScript_st_Utility_OverBudget, DAT_142db39b8, ScriptType::kBoolean, ScriptType::kInteger));
    machine->BindNativeMethod(NewFunction1("GetBudgetName", "Utility", GameScript_st_Utility_GetBudgetName, DAT_142db3cc8, ScriptType::kString, ScriptType::kInteger));
    context.Leave();
}
}   // namespace f4m_141452c30

// @f4 0x1414540c0
// `GameScript::BindUtilityToScript'::`2'::st_Utility_GetCurrentGameTime::Utility_GetCurrentGameTime   bgsutilitybindings.cpp:875
namespace f4m_1414540d0 {
// Same code as 0x140181c00 (matched). Original name unknown.

extern void* DAT_1458d0ac0;
void Calendar_GetDaysPassedExact(void*);

void f_2_st_Utility_GetCurrentGameTime_Utility_GetCurrentGameTime_2()
{
    Calendar_GetDaysPassedExact(DAT_1458d0ac0);
}
}   // namespace f4m_1414540d0

// @f4 0x1414540e0
// `GameScript::BindUtilityToScript'::`3'::st_Utility_IsInMenuMode::Utility_IsInMenuMode   bgsutilitybindings.cpp:878
namespace f4m_1414540f0 {
namespace BSScript { class IVirtualMachine; }
class Main
{
public:
    uint64_t unk00, unk08, unk10, unk18, unk20, unk28, unk30, unk38;
    uint64_t unk40, unk48, unk50, unk58, unk60, unk68, unk70, unk78;
    uint64_t unk80, unk88, unk90, unk98, unka0, unka8, unkb0, unkb8;
    uint64_t unkc0, unkc8, unkd0, unkd8, unke0, unke8, unkf0, unkf8;
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138;
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178;
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8;
    uint64_t unk1c0, unk1c8;
    bool bInMenuMode;   // 0x1d0
};
extern Main* appMain;   // the running game

namespace GameScript {

// src: STRING "IsInMenuMode" (native function of the script class Utility)
bool st_Utility_IsInMenuMode(BSScript::IVirtualMachine*, unsigned int, void*)
{
    return appMain->bInMenuMode;
}

}
}   // namespace f4m_1414540f0

// @f4 0x141454100
// `GameScript::BindUtilityToScript'::`4'::st_Utility_RandomInt::Utility_RandomInt   bgsutilitybindings.cpp:879
namespace f4m_141454110 {
namespace BSScript { class IVirtualMachine; }
namespace BSRandom { int Int(int aiMin, int aiMax); }

namespace GameScript {

// src: STRING "RandomInt" (native function of the script class Utility)
int st_Utility_RandomInt(BSScript::IVirtualMachine*, unsigned int, void*, int aiMin, int aiMax)
{
    int low = aiMin;
    int high = aiMax;
    if (aiMin > aiMax)
    {
        low = aiMax;
        high = aiMin;
    }
    return BSRandom::Int(low, high + 1);
}

}
}   // namespace f4m_141454110

// @f4 0x141454120
// `GameScript::BindUtilityToScript'::`5'::st_Utility_RandomFloat::Utility_RandomFloat   bgsutilitybindings.cpp:880
namespace f4m_141454130 {
// generated by the f4d team's rule-based decompiler (v53), checked and named by kylechoidev

void BSRandom_Float(float, float);

void f_5_st_Utility_RandomFloat_Utility_RandomFloat_2(void* apArg1, void* apArg2, void* apArg3, float apArg4, float apArg5)
{
    float value = apArg4;
    float value2 = apArg5;
    if (apArg4 > apArg5)
    {
        value = apArg5;
        value2 = apArg4;
    }
    BSRandom_Float(value, value2);
}
}   // namespace f4m_141454130

// @f4 0x141454780
// std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>::_ApplyX<bool,BSScrapArray<BSScript::Variable> &>   xrefwrap:431
namespace f4m_141454790 {
// std_Callable_obj_ApplyX: visitor body. Forwards each visited item to the captured target together with
// the captured context, and keeps visiting.

struct VisitTarget
{
    void BSScript_ArrayWrapper_GetArrayCopy(void* a_item, void* a_context);
};

struct ForwardVisitor
{
    bool std_Callable_obj_ApplyX(void* a_item);

    VisitTarget* target;
    void* context;
};

bool ForwardVisitor::std_Callable_obj_ApplyX(void* a_item)
{
    target->BSScript_ArrayWrapper_GetArrayCopy(a_item, context);
    return true;
}
}   // namespace f4m_141454790

// @f4 0x1414547a0
// std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>::_ApplyX<bool,BSScrapArray<BSScript::Variable> &>   xrefwrap:431
namespace f4m_1414547b0 {
struct Holder
{
    void* unknown000;
    void* unknown008;
};

void BSScript_ArrayWrapper_GetArrayCopy(void* first, void* second, void* third);

bool std_Callable_obj_ApplyX_2(Holder* holder, void* value)
{
    BSScript_ArrayWrapper_GetArrayCopy(holder->unknown000, value, holder->unknown008);
    return true;
}
}   // namespace f4m_1414547b0

// @f4 0x1414549a0
// std::_Func_class<bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_Nil>::_Reset_alloc<<lambda_5d7b32c5f85b9d76ee20dc7068890870> &,BSTThreadScrapSTLAllocat   functional:515
namespace f4m_1414549b0 {
// The callable a function wrapper keeps at offset 0x18: a vtable and the
// captured pair copied out of the source callable.
// src: RTTI (the _Func_impl vtable names the lambda type)
struct Captured
{
    void* first;   // 0x00
    void* second;  // 0x08
};

struct Callable
{
    void* vtable;     // 0x00
    Captured value;   // 0x08
    void* pad18;      // 0x18
};

// src: RTTI (std::_Func_class: three-pointer storage, then _Impl at 0x18)
struct Handler
{
    unsigned char space[0x18];
    Callable* callable;   // 0x18
};

class ScrapHeap;

// The engine heap, whose per-thread scrap heap serves these small blocks.
struct MemoryManager
{
    ScrapHeap* GetThreadScrapHeap();
};

// Per-call state word of the thread-scrap allocator.
struct ScrapState
{
    volatile uint32_t state;
    ScrapState() : state(0) {}
};

extern "C" void* DAT_142db3de8[];  // src: RTTI - the callable's vtable
extern "C" MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern "C" void* ScrapHeap_Allocate(ScrapHeap* heap, size_t size, size_t alignment);

// Builds the callable for the wrapper: allocates a block from the thread scrap
// heap and installs the callable's vtable and captured pair.  The wrapper is
// left empty when the block cannot be allocated.
extern "C" void std_Func_class_Reset_alloc(Handler* self, const Captured* captured)
{
    ScrapState state;
    void* block = 0;
    Callable* callable = 0;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    ScrapHeap* heap = DAT_1438cc980.GetThreadScrapHeap();
    block = ScrapHeap_Allocate(heap, sizeof(Callable), 8);
    callable = (Callable*)block;

    Callable* installed;
    if (callable)
    {
        callable->vtable = DAT_142db3de8;
        callable->value = *captured;
        installed = callable;
    }
    else
    {
        installed = 0;
    }
    self->callable = installed;
}
}   // namespace f4m_1414549b0

// @f4 0x141454b20
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cb78eb5e371e8ecc11357abd48cd8afc> >::CachedErrorMessageImpl<<lambda_cb78eb5e371e8ecc11357abd48cd8afc> >   bsscripterrorlogger.h:159
namespace f4m_141454b30 {
extern char DAT_142db3dd0;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSFixedString_ctor(void* object);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void* Internal_CachedErrorMessageImpl_ctor(CachedErrorMessageImpl* object, void* lambda)
{
    BSScript_ICachedErrorMessage_ctor(object);
    object->lambda = lambda;
    object->vtable = &DAT_142db3dd0;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141454b30

// @f4 0x1414553b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cb78eb5e371e8ecc11357abd48cd8afc> >::~CachedErrorMessageImpl<<lambda_cb78eb5e371e8ecc11357abd48cd8afc> >
namespace f4m_1414553c0 {
// An object with a member at +0x10.  src: reasoned name
struct Member {
    char unknown000[1];
};

struct Holder {
    char unknown000[0x10];
    Member member;

    void Internal_CachedErrorMessageImpl_dtor();
};

void BSFixedString_dtor(Member* member);
void BSScript_ICachedErrorMessage_dtor(Holder* holder);

// Tears down the member, then the object itself.
void Holder::Internal_CachedErrorMessageImpl_dtor()
{
    BSFixedString_dtor(&member);
    BSScript_ICachedErrorMessage_dtor(this);
}
}   // namespace f4m_1414553c0

// @f4 0x1414554b0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cb78eb5e371e8ecc11357abd48cd8afc> >::`scalar deleting destructor'
namespace f4m_1414554c0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_2c634954 {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_2c634954* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_2c634954* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_2c634954* CachedErrorMessageImpl_2c634954::ScalarDeletingDestructor(uint32_t flags)
{
    BSFixedString_dtor(&message);
    BSScript_ICachedErrorMessage_dtor(this);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1414554c0

// @f4 0x1414559a0
// std::_Func_impl<std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_1414559b0 {
// vftable of std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.  src: RTTI
extern const void* const DAT_142ca2068[];

// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
// Initialise the heap singleton.
void MemoryManager_UpdateInitState(void* heap, int* state);
// Free a block: heap, block, aligned.
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

// Stand-in for std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>.
struct EventSink1414559b0 {
    const void* const* vftable;

    EventSink1414559b0* std_Func_impl_scalar_deleting_destructor(uint32_t flags);
};

// src: RTTI - std::_Func_base<bool, const BSFixedString&, BSScript::TypeInfo&>, virtual function slot 0: scalar deleting destructor.
EventSink1414559b0* EventSink1414559b0::std_Func_impl_scalar_deleting_destructor(uint32_t flags)
{
    vftable = DAT_142ca2068;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_1414559b0

// @f4 0x1414559f0
// std::_Func_impl<std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141455a00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142ca2068[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* std_Func_impl_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141455a00

// @f4 0x1414560f0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_cb78eb5e371e8ecc11357abd48cd8afc> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141456100 {
struct StringHandle {
    uint64_t field_0;
};

struct MessageObject {
    void* vtable;
    void* owner;
    StringHandle name;
};

extern uint32_t DAT_1458d4178;
extern StringHandle DAT_1458d4170;
extern char DAT_142c4bb83;
extern void QEmptyString_2_destroy_empty();

void BSFixedString_ctor_2(StringHandle* handle, const char* text);
void atexit_f(void (*function)());
void lambda_cb78eb5e_op_call(void* owner, StringHandle* name);
void* BSFixedString_op_assign(void* destination, StringHandle* name);

// Copies the object's name into the destination, first resetting it if it still equals a shared default.
void* Internal_CachedErrorMessageImpl_GetErrorMsg(MessageObject* object, void* destination)
{
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, &DAT_142c4bb83);
        atexit_f(QEmptyString_2_destroy_empty);
    }
    if (object->name.field_0 == DAT_1458d4170.field_0) {
        lambda_cb78eb5e_op_call(object->owner, &object->name);
    }
    return BSFixedString_op_assign(destination, &object->name);
}
}   // namespace f4m_141456100

// @f4 0x141456400
// BSScript::NativeFunction2<BSScript::StaticFunctionTag,int,int,int>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_141456410 {
namespace BSScript
{
class IVirtualMachine;
class StackFrame;

class Variable;

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
};

struct StaticFunctionTag;

namespace Internal
{
class VirtualMachine : public IVirtualMachine
{
};

} // namespace Internal

// src: PC_PDB_2019 (BSScript::TypeInfo)
class TypeInfo
{
public:
    enum RawType
    {
        kNoType = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    RawType GetRawType() const;

    unsigned __int64 uiData;
};

// src: PC_PDB_2019 (BSScript::Variable)
class Variable
{
public:
    ~Variable() { Cleanup(); }

    void Swap(Variable& arOther)
    {
        TypeInfo kType = varType;
        varType = arOther.varType;
        arOther.varType = kType;
        unsigned __int64 uiValue = value.u;
        value.u = arOther.value.u;
        arOther.value.u = uiValue;
    }

    TypeInfo varType;
    union
    {
        int i;
        float f;
        unsigned __int64 u;
    } value;

private:
    void Cleanup();
};

// src: PC_PDB_2019 (BSScript::Stack)
class Stack
{
public:
    unsigned int GetPageForFrame(const StackFrame* apFrame) const;
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

// src: PC_PDB_2019 (BSScript::StackFrame)
class StackFrame
{
public:
    Stack* pParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

template <class T> struct TypeTraits;

template <> struct TypeTraits<int>
{
    static int ExtractFromVariable(const Variable& arVar)
    {
        if (arVar.varType.GetRawType() == TypeInfo::kInt)
            return arVar.value.i;
        return 0;
    }
    static int GetFromStackFrame(const StackFrame& akFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine&)
    {
        if (auiIndex < akFrame.uiSize)
            return ExtractFromVariable(akFrame.pParent->GetStackFrameVariable(&akFrame, auiIndex, auiPageHint));
        return 0;
    }
};

// src: PC_PDB_2019 (NativeFunction2)
template <class Self, class R, class A1, class A2> class NativeFunction2
{
public:
    struct DummyStruct
    {
    };

    template <class SR, class SA1, class SA2, int N, class D> class StubHandler
    {
    public:
        static bool CallStub(Variable& arSelf, SR (*apStub)(IVirtualMachine*, unsigned int, void*, SA1, SA2), SA1 aArg1, SA2 aArg2, Internal::VirtualMachine* apVM, unsigned int auiStackID,
                             Variable& arRetVal);
    };

    typedef StubHandler<R, A1, A2, 1, DummyStruct> Handler;

protected:
    virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;

    void* pUnknown08;
    void* pUnknown10;
    void* pUnknown18;
    void* pUnknown20;
    void* pUnknown28;
    void* pUnknown30;
    void* pUnknown38;
    void* pUnknown40;
    void* pUnknown48;
    R (*pStub)(IVirtualMachine*, unsigned int, void*, A1, A2);
};

// src: PC_PDB_2019 0x141456410
template <>
bool NativeFunction2<StaticFunctionTag, int, int, int>::MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, unsigned int auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const
{
    unsigned int uiPage = arStackFrame.pParent->GetPageForFrame(&arStackFrame);
    int p1 = TypeTraits<int>::GetFromStackFrame(arStackFrame, 0, uiPage, arVM);
    int p2 = TypeTraits<int>::GetFromStackFrame(arStackFrame, 1, uiPage, arVM);
    return Handler::CallStub(arSelf, pStub, p1, p2, &arVM, auiStackID, arRetVal);
}
} // namespace BSScript
}   // namespace f4m_141456410

// @f4 0x141456d10
// std::_Func_impl<std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141456d20 {
// A single word of lock-free state in the thread scrap allocator; the qualifier
// reflects that the word is shared with other threads.
typedef volatile int ScrapStateWord;

extern "C" {
extern int DAT_1438cce00;        // scrap-heap state flag
extern char DAT_1438cc980;       // thread scrap allocator anchor
extern char DAT_142db3e28;       // vtable of the impl class
void MemoryManager_UpdateInitState(void*, void*);
void* MemoryManager_GetThreadScrapHeap(void*);
void* ScrapHeap_Allocate(void*, unsigned int, unsigned int);
}

struct CallableImpl {
    void* vtable;
    void* first;
    void* second;
};

// std_Func_impl_Copy: clone the callable into fresh (or caller-provided) storage.  src: RTTI.
CallableImpl* std_Func_impl_Copy(CallableImpl* self, void* storage)
{
    ScrapStateWord state = 0;
    if (!storage) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        void* allocator = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
        storage = ScrapHeap_Allocate(allocator, 0x20, 8);
    }
    if (storage) {
        *(void**)storage = &DAT_142db3e28;
        CallableImpl* copy = (CallableImpl*)storage;
        copy->first = self->first;
        copy->second = self->second;
    }
    return (CallableImpl*)storage;
}
}   // namespace f4m_141456d20

// @f4 0x141456d90
// std::_Func_impl<std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141456da0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db3de8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ac92e720bdcfda16adb3c5b4c31a2c2a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ac92e720_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db3de8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141456da0

// @f4 0x141456e10
// std::_Func_impl<std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141456e20 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_322960b9...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambda322960b9FuncImpl
{
    virtual Lambda322960b9FuncImpl* _Copy(void* where) = 0;
    virtual Lambda322960b9FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda322960b9FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda322960b9FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141456e20

// @f4 0x141456e70
// std::_Func_impl<std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141456e80 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ac92e720...>, BSTThreadScrapSTLAllocator<void>, ...>,
// virtual slot 4: _Delete_this (VS2012 <functional>: destroy through the virtual destructor, then hand
// the block back to the thread scrap heap).

extern int DAT_1438cce00;           // MemoryManager singleton init state
extern char DAT_1438cc980;          // MemoryManager singleton

void MemoryManager_UpdateInitState(void* singleton, int* state);
void* MemoryManager_GetThreadScrapHeap(void* manager);
void ScrapHeap_Deallocate(void* heap, void* block);

struct BSTThreadScrapSTLAllocator
{
    BSTThreadScrapSTLAllocator() : state(0) {}
    BSTThreadScrapSTLAllocator(const BSTThreadScrapSTLAllocator&) {}
    ~BSTThreadScrapSTLAllocator() {}
    template <class T> void destroy(T* object) { object->~T(); }
    void deallocate(void* block, size_t)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        ScrapHeap_Deallocate(MemoryManager_GetThreadScrapHeap(&DAT_1438cc980), block);
    }
    int state;   // set by the default constructor; copies leave it unset
};

struct Lambdaac92e720FuncImpl
{
    virtual Lambdaac92e720FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaac92e720FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaac92e720FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaac92e720FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141456e80

// @f4 0x141456ed0
// std::_Func_impl<std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141456ee0 {
// src: RTTI (std::_Func_impl of a lambda returning bool and taking BSScrapArray<BSScript::Variable>&); the captures
struct LambdaImpl_141456ee0 {
    void* vtable;     // 00
    void* capture0;   // 08
    void* capture1;   // 10
};

void BSScript_ArrayWrapper_GetArrayCopy(void* a, void* arguments, void* b);

// src: RTTI (slot 2, _Do_call, of std::_Func_impl<lambda, ..., bool, BSScrapArray<BSScript::Variable>&>); runs the body, returns true.
bool std_Func_impl_Do_call(LambdaImpl_141456ee0* impl, void* arguments)
{
    BSScript_ArrayWrapper_GetArrayCopy(impl->capture0, arguments, impl->capture1);
    return true;
}
}   // namespace f4m_141456ee0

// @f4 0x141456ef0
// std::_Func_impl<std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141456f00 {
// src: RTTI (std::_Func_impl of a lambda returning bool and taking BSScrapArray<BSScript::Variable>&); the captures
struct LambdaImpl_141456f00 {
    void* vtable;     // 00
    void* capture0;   // 08
    void* capture1;   // 10
};

void BSScript_ArrayWrapper_GetArrayCopy(void* a, void* arguments, void* b);

// src: RTTI (slot 2, _Do_call, of a second such std::_Func_impl); runs the body, returns true.
bool std_Func_impl_Do_call_2(LambdaImpl_141456f00* impl, void* arguments)
{
    BSScript_ArrayWrapper_GetArrayCopy(impl->capture0, arguments, impl->capture1);
    return true;
}
}   // namespace f4m_141456f00

// @f4 0x141456f50
// std::_Func_impl<std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141456f60 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141456f60

// @f4 0x141456f60
// std::_Func_impl<std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141456f70 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141456f70

// @f4 0x141456f70
// std::_Func_impl<std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141456f80 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db3e28;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_322960b94ee4fd4c4057c4420b7e75cf>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_322960b9_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db3e28;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141456f80

// @f4 0x141456ff0
// std::_Func_impl<std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141457000 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142db3de8;

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* pool, int* initState);
void* MemoryManager_GetThreadScrapHeap(void* pool);
void* ScrapHeap_Allocate(void* scrapHeap, size_t size, size_t alignment);

// The thread scrap-heap STL allocator the function object was built with.
struct ThreadScrapSTLAllocator {
    ThreadScrapSTLAllocator() : unused(0) {}
    void* allocate(size_t size)
    {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return ScrapHeap_Allocate(MemoryManager_GetThreadScrapHeap(DAT_1438cc980), size, 8);
    }
    volatile uint32_t unused;
};

// The stored function object: the vtable followed by the lambda's two captures.
struct ScriptArrayCallbackImpl2 {
    const void* vtable;
    void* capture0;
    void* capture1;
    ThreadScrapSTLAllocator allocator;
};

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ac92e720bdcfda16adb3c5b4c31a2c2a>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ac92e720_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142db3de8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141457000

// @f4 0x141457070
// std::_Func_impl<std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141457080 {
// src: reasoned name

extern unsigned char DAT_143822f20[];

void* std_Func_impl_Target_type()
{
    return DAT_143822f20;
}
}   // namespace f4m_141457080

// @f4 0x141457080
// std::_Func_impl<std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141457090 {
// src: reasoned name

extern unsigned char DAT_143822ee0[];

void* std_Func_impl_Target_type_2()
{
    return DAT_143822ee0;
}
}   // namespace f4m_141457090

// @f4 0x141457090
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1414570a0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1414570a0

// @f4 0x1414570e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1414570f0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void* ScrapHeap_Allocate(ScrapHeap* heap, size_t bytes, uint32_t alignment);

void* BSTThreadScrapSTLAllocator_allocate_2(ScrapAllocator*, size_t count)
{
    const size_t bytes = count * 32;
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    return ScrapHeap_Allocate(heap, bytes, 8);
}
}   // namespace f4m_1414570f0

// @f4 0x141457130
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_2ca81803f17dea363db0b14ea65302ba>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141457140 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141457140

// @f4 0x141457180
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_5d7b32c5f85b9d76ee20dc7068890870>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141457190 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
class ScrapHeap;
class ScrapAllocator;

extern ScrapHeap* MemoryManager_GetThreadScrapHeap(MemoryManager* manager);
extern void ScrapHeap_Deallocate(ScrapHeap* heap, void* block);

void BSTThreadScrapSTLAllocator_deallocate_2(ScrapAllocator*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    ScrapHeap* heap = MemoryManager_GetThreadScrapHeap(&DAT_1438cc980);
    ScrapHeap_Deallocate(heap, block);
}
}   // namespace f4m_141457190
