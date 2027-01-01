#include "f4_common.h"
#include "BSFixedString.h"
#include "MemoryManager.h"
#include <intrin.h>
#include "BSScrapArray.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <new>
#include <utility>
#include "Setting.h"
#include <stdlib.h>

// @f4 0x1413d66b0
// GameScript::`anonymous namespace'::mem_ScriptObject_AddInventoryEventFilter   bgsscriptobjectbindings.cpp:54
namespace f4m_1413d66c0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d66c0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d66c0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d66c0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0800[];

struct CachedErrorMessageBase_1413d66c0
{
    CachedErrorMessageBase_1413d66c0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d66c0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d66c0 : CachedErrorMessageBase_1413d66c0
{
    CachedErrorMessageString_1413d66c0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d66c0Arg;

class VirtualMachine_1413d66c0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d66c0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d66c0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d66c0Object;
class Unknown1413d66c0Type;

void BSScript_Object_IncRef(Unknown1413d66c0Object* object);
int BSScript_Object_DecRef(Unknown1413d66c0Object* object);
void BSScript_Object_dtor(Unknown1413d66c0Object* object);
Unknown1413d66c0Type* BSScript_Object_GetHandle(Unknown1413d66c0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d66c0Object.
class Unknown1413d66c0Ref {
public:
    explicit Unknown1413d66c0Ref(Unknown1413d66c0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d66c0Ref()
    {
        Unknown1413d66c0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d66c0Object* object;
};

class Unknown1413d66c0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d66c0Type* GetType() = 0;
};

extern Unknown1413d66c0TypeSource* BSScript_Object_pHandlePolicy;

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145adcde0;
bool GameScript_InventoryEventHandler_ValidInventoryFilter(Unknown145adcde0* handler, Unknown1413d66c0Arg* argument);
void GameScript_InventoryEventHandler_AddInventoryEventFilter(Unknown145adcde0* handler, Unknown1413d66c0Ref* ref, Unknown1413d66c0Arg* argument);
void GameScript_LogFormError(Unknown1413d66c0Arg* argument, const char* text, VirtualMachine_1413d66c0* vm, uint32_t stackID, uint32_t severity);

void GameScript_mem_ScriptObject_AddInventoryEventFilter(VirtualMachine_1413d66c0* vm, uint32_t stackID, Unknown1413d66c0Object* object, Unknown1413d66c0Arg* argument)
{
    Unknown1413d66c0Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        Unknown145adcde0* handler = DAT_145adcde0;
        if (GameScript_InventoryEventHandler_ValidInventoryFilter(handler, argument)) {
            Unknown1413d66c0Ref ref(object);
            GameScript_InventoryEventHandler_AddInventoryEventFilter(handler, &ref, argument);
        } else {
            GameScript_LogFormError(argument, "is not a valid inventory item or form list", vm, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d66c0 message(DAT_142da0800);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d66c0

// @f4 0x1413d6de0
// GameScript::`anonymous namespace'::mem_ScriptObject_CastAs   bgsscriptobjectbindings.cpp:155
namespace f4m_1413d6df0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d6df0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d6df0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d6df0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];

struct CachedErrorMessageBase_1413d6df0
{
    CachedErrorMessageBase_1413d6df0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d6df0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d6df0 : CachedErrorMessageBase_1413d6df0
{
    CachedErrorMessageString_1413d6df0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};



// A reference-counted object; the class is not identified yet.
class Unknown1413d6df0Object;

void BSScript_Object_IncRef(Unknown1413d6df0Object* object);
int BSScript_Object_DecRef(Unknown1413d6df0Object* object);
void BSScript_Object_dtor(Unknown1413d6df0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d6df0Object.
class Unknown1413d6df0Ref {
public:
    explicit Unknown1413d6df0Ref(Unknown1413d6df0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d6df0Ref()
    {
        Unknown1413d6df0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d6df0Object* object;
};

// Script type information, reference counted.  src: modding community (BSScript::ObjectTypeInfo)
class ObjectTypeInfo_1413d6df0
{
public:
    virtual ~ObjectTypeInfo_1413d6df0();

    void DecRef()
    {
        if (_InterlockedDecrement(&refCount) == 0) {
            delete this;
        }
    }

    long refCount;
    uint32_t unk0C;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint32_t flags;
};

// Owning pointer to an ObjectTypeInfo.
struct ObjectTypeInfoPtr_1413d6df0
{
    ObjectTypeInfoPtr_1413d6df0() : info(0) {}
    ~ObjectTypeInfoPtr_1413d6df0()
    {
        ObjectTypeInfo_1413d6df0* held = info;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    ObjectTypeInfo_1413d6df0* info;
};

class ScriptObject_1413d6df0;

// Owning pointer to a script object.
struct ScriptObjectPtr_1413d6df0
{
    ScriptObjectPtr_1413d6df0() : object(0) {}

    ScriptObject_1413d6df0* object;
};

class VirtualMachine_1413d6df0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual bool GetScriptObjectType(const BSFixedString& name, ObjectTypeInfoPtr_1413d6df0* type) = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual bool CastObject(Unknown1413d6df0Ref* object, ObjectTypeInfoPtr_1413d6df0* type, ScriptObjectPtr_1413d6df0* result) = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d6df0* message, uint32_t stackID, uint32_t severity) = 0;
};

int BSFixedString_QLength(const BSFixedString& name);

ScriptObjectPtr_1413d6df0 GameScript_mem_ScriptObject_CastAs(VirtualMachine_1413d6df0* vm, uint32_t stackID, Unknown1413d6df0Object* object, const BSFixedString& name)
{
    ScriptObjectPtr_1413d6df0 result;
    if (BSFixedString_QLength(name)) {
        ObjectTypeInfoPtr_1413d6df0 type;
        if (vm->GetScriptObjectType(name, &type)) {
            if (type.info && (type.info->flags & 3) == 3) {
                Unknown1413d6df0Ref ref(object);
                vm->CastObject(&ref, &type, &result);
            }
        }
    } else {
        CachedErrorMessageString_1413d6df0 message("Cannot cast to a script with no name");
        vm->ReportError(&message, stackID, 2);
    }
    return result;
}
}   // namespace f4m_1413d6df0

// @f4 0x1413d7070
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForAnimationEvent   bgsscriptobjectbindings.cpp:214
namespace f4m_1413d7080 {
// Checks an object's type, then looks up an entry keyed by a form and a name with an object reference; reports a script error on failure.

class BSFixedString;
void BSFixedString_ctor(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d7080;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d7080* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d7080* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da08a0[];

struct CachedErrorMessageBase_1413d7080
{
    CachedErrorMessageBase_1413d7080(const void* const* table)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = table;
    }
    ~CachedErrorMessageBase_1413d7080() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d7080 : CachedErrorMessageBase_1413d7080
{
    CachedErrorMessageString_1413d7080(const char* text) : CachedErrorMessageBase_1413d7080(DAT_142d8dce0), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413d7080
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d7080* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d7080* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d7080Object;
class Unknown1413d7080Type;

void BSScript_Object_IncRef(Unknown1413d7080Object* object);
int BSScript_Object_DecRef(Unknown1413d7080Object* object);
void BSScript_Object_dtor(Unknown1413d7080Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d7080Object.
class Unknown1413d7080Ref {
public:
    explicit Unknown1413d7080Ref(Unknown1413d7080Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d7080Ref()
    {
        Unknown1413d7080Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d7080Object* object;
};

// A form; only its identifier is used here.
class Unknown1413d7080Form
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

// Lookup key: a form identifier and a name.
struct Unknown1413d7080Key
{
    Unknown1413d7080Key(uint32_t formID, const BSFixedString& name) : formID(formID), name(name) {}

    uint32_t formID;
    BSFixedString name;
};

class Unknown145adc8f8;
extern Unknown145adc8f8* DAT_145adc8f8;
bool GameScript_AnimCallbackMgr_AddEvent(Unknown145adc8f8* handler, const Unknown1413d7080Key& key, Unknown1413d7080Ref& ref);

class Unknown1413d7080TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d7080Type* GetType() = 0;
};

extern Unknown1413d7080TypeSource* BSScript_Object_pHandlePolicy;
Unknown1413d7080Type* BSScript_Object_GetHandle(Unknown1413d7080Object* object);
extern const char DAT_142da0860[];
void BSScript_IVirtualMachine_PostErrorToLogger(VirtualMachine_1413d7080* vm, const char* text, uint32_t stackID, uint32_t severity);

bool GameScript_mem_ScriptObject_RegisterForAnimationEvent(VirtualMachine_1413d7080* vm, uint32_t stackID, Unknown1413d7080Object* object, Unknown1413d7080Form* form, const BSFixedString& name)
{
    bool result = false;
    Unknown1413d7080Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        if (form) {
            Unknown1413d7080Ref ref(object);
            result = GameScript_AnimCallbackMgr_AddEvent(DAT_145adc8f8, Unknown1413d7080Key(form->formID, name), ref);
        } else {
            BSScript_IVirtualMachine_PostErrorToLogger(vm, DAT_142da0860, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d7080 message(DAT_142da08a0);
        vm->ReportError(&message, stackID, 2);
    }
    return result;
}
}   // namespace f4m_1413d7080

// @f4 0x1413d7200
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForCustomEvent   bgsscriptobjectbindings.cpp:241
namespace f4m_1413d7210 {
// Checks an object's type, then hands it and a second object to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d7210;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d7210* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d7210* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<char*> vtables)
extern const void* DAT_142d8dce0[];
extern const void* DAT_142d8dfc8[];
extern const char DAT_142da0958[];
extern const char DAT_142da0920[];
extern const char DAT_142da08e0[];

struct CachedErrorMessageBase_1413d7210
{
    CachedErrorMessageBase_1413d7210() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d7210() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d7210 : CachedErrorMessageBase_1413d7210
{
    CachedErrorMessageString_1413d7210(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

struct CachedErrorMessageBuffer_1413d7210 : CachedErrorMessageBase_1413d7210
{
    CachedErrorMessageBuffer_1413d7210(char* text)
    {
        vtable = DAT_142d8dfc8;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    char* message;
    BSFixedString cachedText;
};

class Unknown1413d7210Arg;

class VirtualMachine_1413d7210
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d7210* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d7210* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d7210Object;
class Unknown1413d7210Type;

void BSScript_Object_IncRef(Unknown1413d7210Object* object);
int BSScript_Object_DecRef(Unknown1413d7210Object* object);
void BSScript_Object_dtor(Unknown1413d7210Object* object);
Unknown1413d7210Type* BSScript_Object_GetHandle(Unknown1413d7210Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d7210Object.
class Unknown1413d7210Ref {
public:
    explicit Unknown1413d7210Ref(Unknown1413d7210Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d7210Ref()
    {
        Unknown1413d7210Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d7210Object* object;
};

class Unknown1413d7210TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d7210Type* GetType() = 0;
};

extern Unknown1413d7210TypeSource* BSScript_Object_pHandlePolicy;

class Unknown145adccc0;
extern Unknown145adccc0* DAT_145adccc0;
bool GameScript_CustomEventHandler_CanReceiveCustomEvent(Unknown145adccc0* handler, Unknown1413d7210Ref* ref, Unknown1413d7210Arg* argument);
void GameScript_CustomEventHandler_RegisterForCustomEvent(Unknown145adccc0* handler, Unknown1413d7210Ref* other, Unknown1413d7210Arg* argument, Unknown1413d7210Ref* ref);
void BSScript_Object_CastToString(Unknown1413d7210Object* object, char* buffer, uint32_t size, uint32_t flags);
const char* BSFixedString_QString(Unknown1413d7210Arg* argument);
void BSScript_IVirtualMachine_PostErrorToLogger_2(VirtualMachine_1413d7210* vm, const char* text, uint32_t stackID, uint32_t severity);
int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

void GameScript_mem_ScriptObject_RegisterForCustomEvent(VirtualMachine_1413d7210* vm, uint32_t stackID, Unknown1413d7210Object* object, Unknown1413d7210Object* other, Unknown1413d7210Arg* argument)
{
    Unknown1413d7210Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        if (other) {
            Unknown1413d7210Ref ref(object);
            if (GameScript_CustomEventHandler_CanReceiveCustomEvent(DAT_145adccc0, &ref, argument)) {
                Unknown1413d7210Ref otherRef(other);
                GameScript_CustomEventHandler_RegisterForCustomEvent(DAT_145adccc0, &otherRef, argument, &ref);
            } else {
                char name[0x100];
                BSScript_Object_CastToString(ref.object, name, sizeof(name), 0);
                char text[0x400];
                FormatTextBuffer(text, sizeof(text), DAT_142da08e0, name, BSFixedString_QString(argument));
                CachedErrorMessageBuffer_1413d7210 message(text);
                vm->ReportError(&message, stackID, 2);
            }
        } else {
            BSScript_IVirtualMachine_PostErrorToLogger_2(vm, DAT_142da0920, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d7210 message(DAT_142da0958);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d7210

// @f4 0x1413d7490
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForDetectionLOSGain   bgsscriptobjectbindings.cpp:280
namespace f4m_1413d74a0 {
struct FormObject {
    char pad_00[0x1a];
    uint8_t formType;
};

struct HandlePolicy {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual uint64_t GetHandle(uint32_t type, const FormObject* object);
};

struct HandleSource {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual uint64_t GetCurrentHandle();
};

struct ErrorMessage {
    void* vtable;
    const char* text;
    char name[8];
};

struct VirtualMachine {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual void slot_1f();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual HandlePolicy* GetHandlePolicy();
    virtual void later_00();
    virtual void later_01();
    virtual void later_02();
    virtual void later_03();
    virtual void later_04();
    virtual void later_05();
    virtual void later_06();
    virtual void later_07();
    virtual void ReportError(ErrorMessage* message, uint32_t stackId, int severity);
};

struct ScriptObject {
    char pad_00[8];
    int refCount;
};

extern HandleSource* BSScript_Object_pHandlePolicy;
extern void* DAT_1459da228;
extern char DAT_142d8dce0;
extern char DAT_142da0990;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

uint64_t BSScript_Object_GetHandle(ScriptObject* object);
bool GameScript_CheckDetectionLOSValid(FormObject* viewer, FormObject* target, VirtualMachine* vm, uint32_t stackId);
void GameScript_LOSEventHandler_RegisterForDetectGainLOSEvent(void* singleton, ScriptObject** object, uint64_t viewerHandle, uint64_t targetHandle);
void BSScript_Object_IncRef(ScriptObject* object);
int BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void MemoryManager_UpdateInitState(void* manager, void* flags);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(char* name);
void BSFixedString_dtor(char* name);

struct ScriptObjectRef {
    ScriptObject* object;
    explicit ScriptObjectRef(ScriptObject* source) : object(source)
    {
        if (object)
            BSScript_Object_IncRef(object);
    }
    ~ScriptObjectRef()
    {
        ScriptObject* held = object;
        if (held) {
            if (BSScript_Object_DecRef(held) == 0) {
                BSScript_Object_dtor(held);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, held, false);
            }
        }
    }
};

void GameScript_mem_ScriptObject_RegisterForDetectionLOSGain(VirtualMachine* vm, uint32_t stackId, ScriptObject* self, FormObject* viewer, FormObject* target)
{
    if (BSScript_Object_GetHandle(self) != BSScript_Object_pHandlePolicy->GetCurrentHandle()) {
        if (GameScript_CheckDetectionLOSValid(viewer, target, vm, stackId)) {
            HandlePolicy* policy = vm->GetHandlePolicy();
            uint64_t viewerHandle = policy->GetHandle(viewer->formType, viewer);
            uint64_t targetHandle = policy->GetHandle(target->formType, target);
            ScriptObjectRef reference(self);
            GameScript_LOSEventHandler_RegisterForDetectGainLOSEvent(DAT_1459da228, &reference.object, viewerHandle, targetHandle);
        }
    } else {
        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142da0990;
        BSFixedString_ctor(message.name);
        vm->ReportError(&message, stackId, 2);
        BSFixedString_dtor(message.name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413d74a0

// @f4 0x1413d7630
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForDetectionLOSLost   bgsscriptobjectbindings.cpp:304
namespace f4m_1413d7640 {
struct FormObject {
    char pad_00[0x1a];
    uint8_t formType;
};

struct HandlePolicy {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual uint64_t GetHandle(uint32_t type, const FormObject* object);
};

struct HandleSource {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual uint64_t GetCurrentHandle();
};

struct ErrorMessage {
    void* vtable;
    const char* text;
    char name[8];
};

struct VirtualMachine {
    virtual void slot_00();
    virtual void slot_01();
    virtual void slot_02();
    virtual void slot_03();
    virtual void slot_04();
    virtual void slot_05();
    virtual void slot_06();
    virtual void slot_07();
    virtual void slot_08();
    virtual void slot_09();
    virtual void slot_0a();
    virtual void slot_0b();
    virtual void slot_0c();
    virtual void slot_0d();
    virtual void slot_0e();
    virtual void slot_0f();
    virtual void slot_10();
    virtual void slot_11();
    virtual void slot_12();
    virtual void slot_13();
    virtual void slot_14();
    virtual void slot_15();
    virtual void slot_16();
    virtual void slot_17();
    virtual void slot_18();
    virtual void slot_19();
    virtual void slot_1a();
    virtual void slot_1b();
    virtual void slot_1c();
    virtual void slot_1d();
    virtual void slot_1e();
    virtual void slot_1f();
    virtual void slot_20();
    virtual void slot_21();
    virtual void slot_22();
    virtual void slot_23();
    virtual void slot_24();
    virtual void slot_25();
    virtual void slot_26();
    virtual void slot_27();
    virtual void slot_28();
    virtual void slot_29();
    virtual void slot_2a();
    virtual void slot_2b();
    virtual void slot_2c();
    virtual void slot_2d();
    virtual void slot_2e();
    virtual void slot_2f();
    virtual void slot_30();
    virtual void slot_31();
    virtual void slot_32();
    virtual HandlePolicy* GetHandlePolicy();
    virtual void later_00();
    virtual void later_01();
    virtual void later_02();
    virtual void later_03();
    virtual void later_04();
    virtual void later_05();
    virtual void later_06();
    virtual void later_07();
    virtual void ReportError(ErrorMessage* message, uint32_t stackId, int severity);
};

struct ScriptObject {
    char pad_00[8];
    int refCount;
};

extern HandleSource* BSScript_Object_pHandlePolicy;
extern void* DAT_1459da228;
extern char DAT_142d8dce0;
extern char DAT_142da0990;
extern int DAT_1438cce00;
extern char DAT_1438cc980;

uint64_t BSScript_Object_GetHandle(ScriptObject* object);
bool GameScript_CheckDetectionLOSValid(FormObject* viewer, FormObject* target, VirtualMachine* vm, uint32_t stackId);
void GameScript_LOSEventHandler_RegisterForDetectLostLOSEvent(void* singleton, ScriptObject** object, uint64_t viewerHandle, uint64_t targetHandle);
void BSScript_Object_IncRef(ScriptObject* object);
int BSScript_Object_DecRef(ScriptObject* object);
void BSScript_Object_dtor(ScriptObject* object);
void MemoryManager_UpdateInitState(void* manager, void* flags);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);
void BSScript_ICachedErrorMessage_ctor(ErrorMessage* message);
void BSScript_ICachedErrorMessage_dtor(ErrorMessage* message);
void BSFixedString_ctor(char* name);
void BSFixedString_dtor(char* name);

struct ScriptObjectRef {
    ScriptObject* object;
    explicit ScriptObjectRef(ScriptObject* source) : object(source)
    {
        if (object)
            BSScript_Object_IncRef(object);
    }
    ~ScriptObjectRef()
    {
        ScriptObject* held = object;
        if (held) {
            if (BSScript_Object_DecRef(held) == 0) {
                BSScript_Object_dtor(held);
                if (DAT_1438cce00 != 2)
                    MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                MemoryManager_Deallocate(&DAT_1438cc980, held, false);
            }
        }
    }
};

void GameScript_mem_ScriptObject_RegisterForDetectionLOSLost(VirtualMachine* vm, uint32_t stackId, ScriptObject* self, FormObject* viewer, FormObject* target)
{
    if (BSScript_Object_GetHandle(self) != BSScript_Object_pHandlePolicy->GetCurrentHandle()) {
        if (GameScript_CheckDetectionLOSValid(viewer, target, vm, stackId)) {
            HandlePolicy* policy = vm->GetHandlePolicy();
            uint64_t viewerHandle = policy->GetHandle(viewer->formType, viewer);
            uint64_t targetHandle = policy->GetHandle(target->formType, target);
            ScriptObjectRef reference(self);
            GameScript_LOSEventHandler_RegisterForDetectLostLOSEvent(DAT_1459da228, &reference.object, viewerHandle, targetHandle);
        }
    } else {
        ErrorMessage message;
        BSScript_ICachedErrorMessage_ctor(&message);
        message.vtable = &DAT_142d8dce0;
        message.text = &DAT_142da0990;
        BSFixedString_ctor(message.name);
        vm->ReportError(&message, stackId, 2);
        BSFixedString_dtor(message.name);
        BSScript_ICachedErrorMessage_dtor(&message);
    }
}
}   // namespace f4m_1413d7640

// @f4 0x1413d77d0
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForDirectLOSGain   bgsscriptobjectbindings.cpp:330
namespace f4m_1413d77e0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d77e0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d77e0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d77e0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];

struct CachedErrorMessageBase_1413d77e0
{
    CachedErrorMessageBase_1413d77e0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d77e0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d77e0 : CachedErrorMessageBase_1413d77e0
{
    CachedErrorMessageString_1413d77e0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

// A form; only its type code is used here.
class Unknown1413d77e0Form
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint16_t unk18;
    uint8_t formType;
};

class Unknown1413d77e0Handle;
class Unknown1413d77e0Param;

class Unknown1413d77e0TypeTable
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual Unknown1413d77e0Handle* GetHandle(uint32_t formType, const Unknown1413d77e0Form* form) = 0;
};

class VirtualMachine_1413d77e0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual Unknown1413d77e0TypeTable* GetTypeTable() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d77e0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d77e0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d77e0Object;
class Unknown1413d77e0Type;

void BSScript_Object_IncRef(Unknown1413d77e0Object* object);
int BSScript_Object_DecRef(Unknown1413d77e0Object* object);
void BSScript_Object_dtor(Unknown1413d77e0Object* object);
Unknown1413d77e0Type* BSScript_Object_GetHandle(Unknown1413d77e0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d77e0Object.
class Unknown1413d77e0Ref {
public:
    explicit Unknown1413d77e0Ref(Unknown1413d77e0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d77e0Ref()
    {
        Unknown1413d77e0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d77e0Object* object;
};

class Unknown1413d77e0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d77e0Type* GetType() = 0;
};

extern Unknown1413d77e0TypeSource* BSScript_Object_pHandlePolicy;

extern const char DAT_142da0990[];
extern const char DAT_142da09c8[];
extern const char DAT_142da0a00[];

class Unknown1459da228;
extern Unknown1459da228* DAT_1459da228;
void GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(Unknown1459da228* handler, Unknown1413d77e0Ref* ref, Unknown1413d77e0Handle* first, Unknown1413d77e0Param* firstParam, Unknown1413d77e0Handle* second, Unknown1413d77e0Param* secondParam);
void BSScript_IVirtualMachine_PostErrorToLogger_3(VirtualMachine_1413d77e0* vm, const char* text, uint32_t stackID, uint32_t severity);

void GameScript_mem_ScriptObject_RegisterForDirectLOSGain(VirtualMachine_1413d77e0* vm, uint32_t stackID, Unknown1413d77e0Object* object, Unknown1413d77e0Form* first, Unknown1413d77e0Form* second, Unknown1413d77e0Param* firstParam, Unknown1413d77e0Param* secondParam)
{
    Unknown1413d77e0Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        if (first) {
            if (second) {
                Unknown1413d77e0TypeTable* table = vm->GetTypeTable();
                Unknown1413d77e0Handle* firstHandle = table->GetHandle(first->formType, first);
                Unknown1413d77e0Handle* secondHandle = table->GetHandle(second->formType, second);
                Unknown1413d77e0Ref ref(object);
                GameScript_LOSEventHandler_RegisterForDirectGainLOSEvent(DAT_1459da228, &ref, firstHandle, firstParam, secondHandle, secondParam);
            } else {
                BSScript_IVirtualMachine_PostErrorToLogger_3(vm, DAT_142da09c8, stackID, 2);
            }
        } else {
            BSScript_IVirtualMachine_PostErrorToLogger_3(vm, DAT_142da0a00, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d77e0 message(DAT_142da0990);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d77e0

// @f4 0x1413d79b0
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForDirectLOSLost   bgsscriptobjectbindings.cpp:367
namespace f4m_1413d79c0 {
// Checks an object's type and hands it, with two forms, to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d79c0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d79c0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d79c0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0990[];

struct CachedErrorMessageBase_1413d79c0
{
    CachedErrorMessageBase_1413d79c0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d79c0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d79c0 : CachedErrorMessageBase_1413d79c0
{
    CachedErrorMessageString_1413d79c0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d79c0Info;
class Unknown1413d79c0Extra;

// A game form; only the type byte is used here.
struct Unknown1413d79c0Form
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

class Unknown1413d79c0Registry
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual Unknown1413d79c0Info* GetInfo(uint32_t formType, Unknown1413d79c0Form* form) = 0;
};

class VirtualMachine_1413d79c0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual Unknown1413d79c0Registry* GetObjectRegistry() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d79c0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d79c0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d79c0Object;
class Unknown1413d79c0Type;

void BSScript_Object_IncRef(Unknown1413d79c0Object* object);
int BSScript_Object_DecRef(Unknown1413d79c0Object* object);
void BSScript_Object_dtor(Unknown1413d79c0Object* object);
Unknown1413d79c0Type* BSScript_Object_GetHandle(Unknown1413d79c0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d79c0Object.
class Unknown1413d79c0Ref {
public:
    explicit Unknown1413d79c0Ref(Unknown1413d79c0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d79c0Ref()
    {
        Unknown1413d79c0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d79c0Object* object;
};

class Unknown1413d79c0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d79c0Type* GetType() = 0;
};

extern Unknown1413d79c0TypeSource* BSScript_Object_pHandlePolicy;

class Unknown1413d79c0Handler;
extern Unknown1413d79c0Handler* DAT_1459da228;
extern const char DAT_142da0a38[];
extern const char DAT_142da0a70[];
void BSScript_IVirtualMachine_PostErrorToLogger_3(VirtualMachine_1413d79c0* vm, const char* text, uint32_t stackID, uint32_t severity);
void GameScript_LOSEventHandler_RegisterForDirectLostLOSEvent(Unknown1413d79c0Handler* handler, Unknown1413d79c0Ref* ref, Unknown1413d79c0Info* first, Unknown1413d79c0Extra* firstExtra, Unknown1413d79c0Info* second, Unknown1413d79c0Extra* secondExtra);

void GameScript_mem_ScriptObject_RegisterForDirectLOSLost(VirtualMachine_1413d79c0* vm, uint32_t stackID, Unknown1413d79c0Object* object, Unknown1413d79c0Form* first, Unknown1413d79c0Form* second, Unknown1413d79c0Extra* firstExtra, Unknown1413d79c0Extra* secondExtra)
{
    Unknown1413d79c0Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        if (first) {
            if (second) {
                Unknown1413d79c0Registry* registry = vm->GetObjectRegistry();
                Unknown1413d79c0Info* firstInfo = registry->GetInfo(first->formType, first);
                Unknown1413d79c0Info* secondInfo = registry->GetInfo(second->formType, second);
                Unknown1413d79c0Ref ref(object);
                GameScript_LOSEventHandler_RegisterForDirectLostLOSEvent(DAT_1459da228, &ref, firstInfo, firstExtra, secondInfo, secondExtra);
            } else {
                BSScript_IVirtualMachine_PostErrorToLogger_3(vm, DAT_142da0a38, stackID, 2);
            }
        } else {
            BSScript_IVirtualMachine_PostErrorToLogger_3(vm, DAT_142da0a70, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d79c0 message(DAT_142da0990);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d79c0

// @f4 0x1413d7b90
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForDistanceLessThanEvent   bgsscriptobjectbindings.cpp:403
namespace f4m_1413d7ba0 {
// Checks two objects and a distance, then hands them to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d7ba0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d7ba0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d7ba0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0b28[];

struct CachedErrorMessageBase_1413d7ba0
{
    CachedErrorMessageBase_1413d7ba0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d7ba0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d7ba0 : CachedErrorMessageBase_1413d7ba0
{
    CachedErrorMessageString_1413d7ba0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d7ba0TypeSource;

class VirtualMachine_1413d7ba0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual Unknown1413d7ba0TypeSource* Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d7ba0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d7ba0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d7ba0Object;
class Unknown1413d7ba0Type;

void BSScript_Object_IncRef(Unknown1413d7ba0Object* object);
int BSScript_Object_DecRef(Unknown1413d7ba0Object* object);
void BSScript_Object_dtor(Unknown1413d7ba0Object* object);
Unknown1413d7ba0Type* BSScript_Object_GetHandle(Unknown1413d7ba0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d7ba0Object.
class Unknown1413d7ba0Ref {
public:
    explicit Unknown1413d7ba0Ref(Unknown1413d7ba0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d7ba0Ref()
    {
        Unknown1413d7ba0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d7ba0Object* object;
};

class Unknown1413d7ba0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d7ba0Type* GetType() = 0;
};

extern Unknown1413d7ba0TypeSource* BSScript_Object_pHandlePolicy;

class Unknown1459da220;
extern Unknown1459da220* DAT_1459da220;
extern const char DAT_142da0ab0[];
bool GameScript_DistanceEventHandler_ValidDistanceObject(Unknown1459da220* handler, Unknown1413d7ba0Type* type);
void GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent(Unknown1459da220* handler, Unknown1413d7ba0Ref* ref, Unknown1413d7ba0Type* first, Unknown1413d7ba0Type* second, float distance);
void GameScript_LogHandleError(Unknown1413d7ba0Type* type, const char* text, VirtualMachine_1413d7ba0* vm, uint32_t stackID, uint32_t severity);
void BSScript_IVirtualMachine_PostErrorToLogger_4(VirtualMachine_1413d7ba0* vm, const char* text, uint32_t stackID, uint32_t severity);

void GameScript_mem_ScriptObject_RegisterForDistanceLessThanEvent(VirtualMachine_1413d7ba0* vm, uint32_t stackID, Unknown1413d7ba0Object* object, Unknown1413d7ba0Object* first, Unknown1413d7ba0Object* second, float distance)
{
    Unknown1413d7ba0Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        Unknown1413d7ba0Type* fallback = vm->Unk33()->GetType();
        Unknown1413d7ba0Type* firstType = first ? BSScript_Object_GetHandle(first) : fallback;
        Unknown1413d7ba0Type* secondType = second ? BSScript_Object_GetHandle(second) : fallback;
        Unknown1459da220* handler = DAT_1459da220;
        if (GameScript_DistanceEventHandler_ValidDistanceObject(handler, firstType)) {
            if (GameScript_DistanceEventHandler_ValidDistanceObject(handler, secondType)) {
                if (distance >= 0.0f) {
                    Unknown1413d7ba0Ref ref(object);
                    GameScript_DistanceEventHandler_RegisterForDistanceLessThanEvent(DAT_1459da220, &ref, firstType, secondType, distance);
                } else {
                    BSScript_IVirtualMachine_PostErrorToLogger_4(vm, DAT_142da0ab0, stackID, 2);
                }
            } else {
                GameScript_LogHandleError(secondType, "is not a valid object to check distance with", vm, stackID, 2);
            }
        } else {
            GameScript_LogHandleError(firstType, "is not a valid object to check distance with", vm, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d7ba0 message(DAT_142da0b28);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d7ba0

// @f4 0x1413d7dc0
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForDistanceGreaterThanEvent   bgsscriptobjectbindings.cpp:447
namespace f4m_1413d7dd0 {
// Checks two objects against a global handler and passes them with a distance, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d7dd0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d7dd0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d7dd0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da08a0[];
extern const char DAT_142da0b70[];

struct CachedErrorMessageBase_1413d7dd0
{
    CachedErrorMessageBase_1413d7dd0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d7dd0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d7dd0 : CachedErrorMessageBase_1413d7dd0
{
    CachedErrorMessageString_1413d7dd0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class Unknown1413d7dd0TypeSource;
class VirtualMachine_1413d7dd0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual Unknown1413d7dd0TypeSource* Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d7dd0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d7dd0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d7dd0Object;
class Unknown1413d7dd0Type;

void BSScript_Object_IncRef(Unknown1413d7dd0Object* object);
int BSScript_Object_DecRef(Unknown1413d7dd0Object* object);
void BSScript_Object_dtor(Unknown1413d7dd0Object* object);
Unknown1413d7dd0Type* BSScript_Object_GetHandle(Unknown1413d7dd0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d7dd0Object.
class Unknown1413d7dd0Ref {
public:
    explicit Unknown1413d7dd0Ref(Unknown1413d7dd0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d7dd0Ref()
    {
        Unknown1413d7dd0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d7dd0Object* object;
};

class Unknown1413d7dd0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d7dd0Type* GetType() = 0;
};

extern Unknown1413d7dd0TypeSource* BSScript_Object_pHandlePolicy;


class Unknown1459da220;
extern Unknown1459da220* DAT_1459da220;
bool GameScript_DistanceEventHandler_ValidDistanceObject(Unknown1459da220* handler, Unknown1413d7dd0Type* type);
void GameScript_DistanceEventHandler_RegisterForDistanceGreaterThanEvent(Unknown1459da220* handler, Unknown1413d7dd0Ref* ref, Unknown1413d7dd0Type* first, Unknown1413d7dd0Type* second, float distance);
void GameScript_LogHandleError(Unknown1413d7dd0Type* type, const char* text, VirtualMachine_1413d7dd0* vm, uint32_t stackID, uint32_t severity);
void BSScript_IVirtualMachine_PostErrorToLogger_5(VirtualMachine_1413d7dd0* vm, const char* text, uint32_t stackID, uint32_t severity);

void GameScript_mem_ScriptObject_RegisterForDistanceGreaterThanEvent(VirtualMachine_1413d7dd0* vm, uint32_t stackID, Unknown1413d7dd0Object* object, Unknown1413d7dd0Object* firstObject, Unknown1413d7dd0Object* secondObject, float distance)
{
    Unknown1413d7dd0Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        Unknown1413d7dd0Type* fallback = vm->Unk33()->GetType();
        Unknown1413d7dd0Type* first = firstObject ? BSScript_Object_GetHandle(firstObject) : fallback;
        Unknown1413d7dd0Type* second = secondObject ? BSScript_Object_GetHandle(secondObject) : fallback;
        Unknown1459da220* handler = DAT_1459da220;
        if (GameScript_DistanceEventHandler_ValidDistanceObject(handler, first)) {
            if (GameScript_DistanceEventHandler_ValidDistanceObject(handler, second)) {
                if (distance >= 0.0f) {
                    Unknown1413d7dd0Ref ref(object);
                    GameScript_DistanceEventHandler_RegisterForDistanceGreaterThanEvent(DAT_1459da220, &ref, first, second, distance);
                } else {
                    BSScript_IVirtualMachine_PostErrorToLogger_5(vm, DAT_142da0b70, stackID, 2);
                }
            } else {
                GameScript_LogHandleError(second, "is not a valid object to check distance with", vm, stackID, 2);
            }
        } else {
            GameScript_LogHandleError(first, "is not a valid object to check distance with", vm, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d7dd0 message(DAT_142da08a0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d7dd0

// @f4 0x1413d7ff0
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForHitEvent   bgsscriptobjectbindings.cpp:497
namespace f4m_1413d8000 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointerIntrusiveRefCount)
struct BSTSmartPointerIntrusiveRefCount
{
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T, class RefCountPolicy = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object)
class Object
{
public:
    ~Object();
    static void operator delete(void* apBlock) { MemoryManager::GetSingleton().Deallocate(apBlock, false); }

    unsigned __int64 GetHandle() const;
    void IncRef();
    unsigned int DecRef();
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abIncludeHandle) const;
};

// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual unsigned __int64 EmptyHandle() const;
};
} // namespace BSScript

namespace BSScript
{
class Object;
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void Slot8();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual void Slot138();
    virtual void Slot140();
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual const IObjectHandlePolicy& GetObjectHandlePolicy() const;
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);
};
} // namespace BSScript

class TESForm;

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;

namespace GameScript
{
void LogFormError(const TESForm* apForm, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);
void LogHandleError(unsigned __int64 auiHandle, const char* apMessage, BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::ErrorLogger::Severity aeSeverity);

// src: PC_PDB_2019 (GameScript::CombatEventHandler)
class CombatEventHandler
{
public:
    enum BoolFilter
    {
        kIgnore = 0,
        kTrue = 1,
        kFalse = 2
    };

    static BoolFilter ToBoolFilter(int aiValue)
    {
        if (aiValue < 0)
            return kIgnore;
        return aiValue != 0 ? kTrue : kFalse;
    }

    bool ValidHitTarget(unsigned __int64 auiTarget);
    bool ValidHitCauseFilter(unsigned __int64 auiCause);
    bool ValidHitSourceFilter(const TESForm* apSource);
    bool ValidHitProjectileFilter(const TESForm* apProjectile);
    void RegisterForHitEvent(const BSTSmartPointer<BSScript::Object>& arspScript, unsigned __int64 auiTarget, unsigned __int64 auiCause, const TESForm* apSource,
                             const TESForm* apProjectile, BoolFilter aePowerAttack, BoolFilter aeSneakAttack, BoolFilter aeBashAttack, BoolFilter aeHitBlocked,
                             bool abMatch);
};
} // namespace GameScript

// GameScript::CombatEventHandler::pinstanceS.  src: PC_PDB_2019 (static member)
extern GameScript::CombatEventHandler* DAT_145adcbb0;

namespace GameScript
{
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForHitEvent
// src: PC_PDB_2019 0x1413d8000
void GameScript_mem_ScriptObject_RegisterForHitEvent(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::Object* apSelf, BSScript::Object* arg1, BSScript::Object* arg2, TESForm* arg3,
                   TESForm* arg4, int arg5, int arg6, int arg7, int arg8, bool arg9)
{
    if (apSelf->GetHandle() != BSScript_Object_pHandlePolicy->EmptyHandle())
    {
        unsigned __int64 uiEmpty = apVM->GetObjectHandlePolicy().EmptyHandle();
        unsigned __int64 uiTarget = arg1 ? arg1->GetHandle() : uiEmpty;
        unsigned __int64 uiCause = arg2 ? arg2->GetHandle() : uiEmpty;
        CombatEventHandler* pHandler = DAT_145adcbb0;
        if (pHandler->ValidHitTarget(uiTarget))
        {
            if (pHandler->ValidHitCauseFilter(uiCause))
            {
                if (pHandler->ValidHitSourceFilter(arg3))
                {
                    if (pHandler->ValidHitProjectileFilter(arg4))
                    {
                        pHandler->RegisterForHitEvent(BSTSmartPointer<BSScript::Object>(apSelf), uiTarget, uiCause, arg3, arg4, CombatEventHandler::ToBoolFilter(arg5),
                                                      CombatEventHandler::ToBoolFilter(arg6), CombatEventHandler::ToBoolFilter(arg7),
                                                      CombatEventHandler::ToBoolFilter(arg8), arg9);
                    }
                    else
                    {
                        LogFormError(arg4, "is not a valid OnHit projectile filter", apVM, auiStackID, BSScript::ErrorLogger::kError);
                    }
                }
                else
                {
                    LogFormError(arg3, "is not a valid OnHit source filter", apVM, auiStackID, BSScript::ErrorLogger::kError);
                }
            }
            else
            {
                LogHandleError(uiCause, "is not a valid OnHit cause filter", apVM, auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            LogHandleError(uiTarget, "is not a valid OnHit target", apVM, auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>("Cannot register unbound script to receive hit events"), auiStackID,
                        BSScript::ErrorLogger::kError);
    }
}
} // namespace GameScript
}   // namespace f4m_1413d8000

// @f4 0x1413d8300
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForLooksMenuEvent   bgsscriptobjectbindings.cpp:546
namespace f4m_1413d8310 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8310;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d8310* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d8310* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0c90[];

struct CachedErrorMessageBase_1413d8310
{
    CachedErrorMessageBase_1413d8310() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d8310() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8310 : CachedErrorMessageBase_1413d8310
{
    CachedErrorMessageString_1413d8310(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class VirtualMachine_1413d8310
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8310* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8310* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8310Object;
class Unknown1413d8310Type;

void BSScript_Object_IncRef(Unknown1413d8310Object* object);
int BSScript_Object_DecRef(Unknown1413d8310Object* object);
void BSScript_Object_dtor(Unknown1413d8310Object* object);
Unknown1413d8310Type* BSScript_Object_GetHandle(Unknown1413d8310Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8310Object.
class Unknown1413d8310Ref {
public:
    explicit Unknown1413d8310Ref(Unknown1413d8310Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d8310Ref()
    {
        Unknown1413d8310Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8310Object* object;
};

class Unknown1413d8310TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8310Type* GetType() = 0;
};

extern Unknown1413d8310TypeSource* BSScript_Object_pHandlePolicy;

class Unknown145adcf00;
extern Unknown145adcf00* DAT_145adcf00;
void GameScript_MenuEventHandler_RegisterForLooksMenuEvent(Unknown145adcf00* handler, Unknown1413d8310Ref* ref);

void GameScript_mem_ScriptObject_RegisterForLooksMenuEvent(VirtualMachine_1413d8310* vm, uint32_t stackID, Unknown1413d8310Object* object)
{
    Unknown1413d8310Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        Unknown1413d8310Ref ref(object);
        GameScript_MenuEventHandler_RegisterForLooksMenuEvent(DAT_145adcf00, &ref);
    } else {
        CachedErrorMessageString_1413d8310 message(DAT_142da0c90);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8310

// @f4 0x1413d8670
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForMenuOpenCloseEvent   bgsscriptobjectbindings.cpp:608
namespace f4m_1413d8680 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8680;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d8680* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d8680* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<char*> vtables)
extern const void* DAT_142d8dce0[];
extern const void* DAT_142d8dfc8[];
extern const char DAT_142da0c90[];

struct CachedErrorMessageBase_1413d8680
{
    CachedErrorMessageBase_1413d8680() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d8680() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8680 : CachedErrorMessageBase_1413d8680
{
    CachedErrorMessageString_1413d8680(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

struct CachedErrorMessageText_1413d8680 : CachedErrorMessageBase_1413d8680
{
    CachedErrorMessageText_1413d8680(char* text)
    {
        vtable = DAT_142d8dfc8;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    char* message;
    BSFixedString cachedText;
};

class Unknown1413d8680Arg;

class VirtualMachine_1413d8680
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8680* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8680* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8680Object;
class Unknown1413d8680Type;

void BSScript_Object_IncRef(Unknown1413d8680Object* object);
int BSScript_Object_DecRef(Unknown1413d8680Object* object);
void BSScript_Object_dtor(Unknown1413d8680Object* object);
Unknown1413d8680Type* BSScript_Object_GetHandle(Unknown1413d8680Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8680Object.
class Unknown1413d8680Ref {
public:
    explicit Unknown1413d8680Ref(Unknown1413d8680Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d8680Ref()
    {
        Unknown1413d8680Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8680Object* object;
};

class Unknown1413d8680TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8680Type* GetType() = 0;
};

extern Unknown1413d8680TypeSource* BSScript_Object_pHandlePolicy;

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class Unknown145adcf00;
extern Unknown145adcf00* DAT_145adcf00;
bool GameScript_MenuEventHandler_ValidMenuName(Unknown145adcf00* handler, Unknown1413d8680Arg* menuName);
void GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(Unknown145adcf00* handler, Unknown1413d8680Ref* ref, Unknown1413d8680Arg* menuName);
const char* BSFixedString_QString(Unknown1413d8680Arg* menuName);

void GameScript_mem_ScriptObject_RegisterForMenuOpenCloseEvent(VirtualMachine_1413d8680* vm, uint32_t stackID, Unknown1413d8680Object* object, Unknown1413d8680Arg* menuName)
{
    Unknown1413d8680Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        Unknown145adcf00* handler = DAT_145adcf00;
        if (GameScript_MenuEventHandler_ValidMenuName(handler, menuName)) {
            Unknown1413d8680Ref ref(object);
            GameScript_MenuEventHandler_RegisterForMenuOpenCloseEvent(handler, &ref, menuName);
        } else {
            char text[1024];
            FormatTextBuffer(text, sizeof(text), "\"%s\" is not a valid menu name.", BSFixedString_QString(menuName));
            CachedErrorMessageText_1413d8680 message(text);
            vm->ReportError(&message, stackID, 2);
        }
    } else {
        CachedErrorMessageString_1413d8680 message(DAT_142da0c90);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8680

// @f4 0x1413d8810
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForPlayerSleep   bgsscriptobjectbindings.cpp:634
namespace f4m_1413d8820 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8820;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d8820* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d8820* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0dc8[];

struct CachedErrorMessageBase_1413d8820
{
    CachedErrorMessageBase_1413d8820() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d8820() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8820 : CachedErrorMessageBase_1413d8820
{
    CachedErrorMessageString_1413d8820(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413d8820
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8820* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8820* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8820Object;
class Unknown1413d8820Type;

void BSScript_Object_IncRef(Unknown1413d8820Object* object);
int BSScript_Object_DecRef(Unknown1413d8820Object* object);
void BSScript_Object_dtor(Unknown1413d8820Object* object);
Unknown1413d8820Type* BSScript_Object_GetHandle(Unknown1413d8820Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8820Object.
class Unknown1413d8820Ref {
public:
    explicit Unknown1413d8820Ref(Unknown1413d8820Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d8820Ref()
    {
        Unknown1413d8820Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8820Object* object;
};

class Unknown1413d8820TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8820Type* GetType() = 0;
};

extern Unknown1413d8820TypeSource* BSScript_Object_pHandlePolicy;

class Unknown145add090;
extern Unknown145add090* DAT_145add090;
void GameScript_SleepEventHandler_RegisterObjForEvents(Unknown145add090* handler, Unknown1413d8820Ref* ref);

void GameScript_mem_ScriptObject_RegisterForPlayerSleep(VirtualMachine_1413d8820* vm, uint32_t stackID, Unknown1413d8820Object* object)
{
    Unknown1413d8820Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        Unknown1413d8820Ref ref(object);
        GameScript_SleepEventHandler_RegisterObjForEvents(DAT_145add090, &ref);
    } else {
        CachedErrorMessageString_1413d8820 message(DAT_142da0dc8);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8820

// @f4 0x1413d8940
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForPlayerTeleport   bgsscriptobjectbindings.cpp:650
namespace f4m_1413d8950 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8950;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d8950* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d8950* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0e10[];

struct CachedErrorMessageBase_1413d8950
{
    CachedErrorMessageBase_1413d8950() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d8950() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8950 : CachedErrorMessageBase_1413d8950
{
    CachedErrorMessageString_1413d8950(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d8950Arg;

class VirtualMachine_1413d8950
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8950* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8950* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8950Object;
class Unknown1413d8950Type;

void BSScript_Object_IncRef(Unknown1413d8950Object* object);
int BSScript_Object_DecRef(Unknown1413d8950Object* object);
void BSScript_Object_dtor(Unknown1413d8950Object* object);
Unknown1413d8950Type* BSScript_Object_GetHandle(Unknown1413d8950Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8950Object.
class Unknown1413d8950Ref {
public:
    explicit Unknown1413d8950Ref(Unknown1413d8950Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d8950Ref()
    {
        Unknown1413d8950Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8950Object* object;
};

class Unknown1413d8950TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8950Type* GetType() = 0;
};

extern Unknown1413d8950TypeSource* BSScript_Object_pHandlePolicy;

class Unknown145add3c0;
extern Unknown145add3c0* DAT_145add3c0;
void GameScript_TeleportEventHandler_RegisterObjForEvents(Unknown145add3c0* handler, Unknown1413d8950Ref* ref);

void GameScript_mem_ScriptObject_RegisterForPlayerTeleport(VirtualMachine_1413d8950* vm, uint32_t stackID, Unknown1413d8950Object* object)
{
    Unknown1413d8950Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        Unknown1413d8950Ref ref(object);
        GameScript_TeleportEventHandler_RegisterObjForEvents(DAT_145add3c0, &ref);
    } else {
        CachedErrorMessageString_1413d8950 message(DAT_142da0e10);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8950

// @f4 0x1413d8a70
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForPlayerWait   bgsscriptobjectbindings.cpp:666
namespace f4m_1413d8a80 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8a80;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d8a80* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d8a80* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da0e58[];

struct CachedErrorMessageBase_1413d8a80
{
    CachedErrorMessageBase_1413d8a80() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d8a80() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8a80 : CachedErrorMessageBase_1413d8a80
{
    CachedErrorMessageString_1413d8a80(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413d8a80
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8a80* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8a80* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8a80Object;
class Unknown1413d8a80Type;

void BSScript_Object_IncRef(Unknown1413d8a80Object* object);
int BSScript_Object_DecRef(Unknown1413d8a80Object* object);
void BSScript_Object_dtor(Unknown1413d8a80Object* object);
Unknown1413d8a80Type* BSScript_Object_GetHandle(Unknown1413d8a80Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8a80Object.
class Unknown1413d8a80Ref {
public:
    explicit Unknown1413d8a80Ref(Unknown1413d8a80Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d8a80Ref()
    {
        Unknown1413d8a80Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8a80Object* object;
};

class Unknown1413d8a80TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8a80Type* GetType() = 0;
};

extern Unknown1413d8a80TypeSource* BSScript_Object_pHandlePolicy;

class Unknown145add3d0;
extern Unknown145add3d0* DAT_145add3d0;
void GameScript_WaitEventHandler_RegisterObjForEvents(Unknown145add3d0* handler, Unknown1413d8a80Ref* ref);

void GameScript_mem_ScriptObject_RegisterForPlayerWait(VirtualMachine_1413d8a80* vm, uint32_t stackID, Unknown1413d8a80Object* object)
{
    Unknown1413d8a80Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        Unknown1413d8a80Ref ref(object);
        GameScript_WaitEventHandler_RegisterObjForEvents(DAT_145add3d0, &ref);
    } else {
        CachedErrorMessageString_1413d8a80 message(DAT_142da0e58);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8a80

// @f4 0x1413d8d40
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForRemoteEvent   bgsscriptobjectbindings.cpp:712
namespace f4m_1413d8d50 {
extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

// src: PC_PDB_2019 (MemoryManager)
class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* apBlock, bool abAligned);

protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
};

class BSFixedString
{
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    void* pData;
};

// src: PC_PDB_2019 (BSTSmartPointer)
template <class T> class BSTSmartPointer
{
public:
    BSTSmartPointer(T* apObject) : pObject(apObject)
    {
        if (pObject)
            pObject->IncRef();
    }
    ~BSTSmartPointer()
    {
        T* pOld = pObject;
        if (pOld && pOld->DecRef() == 0)
            delete pOld;
    }

    T* pObject;
};

namespace BSScript
{
// src: PC_PDB_2019 (BSScript::Object)
class Object
{
public:
    ~Object();
    static void operator delete(void* apBlock) { MemoryManager::GetSingleton().Deallocate(apBlock, false); }

    unsigned __int64 GetHandle() const;
    void IncRef();
    unsigned int DecRef();
    void CastToString(char* apBuffer, unsigned int auiBufferSize, bool abIncludeHandle) const;
};

// src: PC_PDB_2019 (BSScript::IObjectHandlePolicy)
class IObjectHandlePolicy
{
public:
    virtual ~IObjectHandlePolicy();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual unsigned __int64 EmptyHandle() const;
};
} // namespace BSScript

namespace BSScript
{
class Object;
class ICachedErrorMessage
{
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMsg(BSFixedString& aMessage) const = 0;
};

namespace Internal
{
template <class F> class CachedErrorMessageImpl : public ICachedErrorMessage
{
public:
    CachedErrorMessageImpl(const F& aErrorFunctor) : errorFunctor(aErrorFunctor) {}
    virtual void GetErrorMsg(BSFixedString& aMessage) const;

    F errorFunctor;
    BSFixedString cachedMessage;
};
} // namespace Internal

class ErrorLogger
{
public:
    enum Severity
    {
        kInfo,
        kWarning,
        kError,
        kFatal
    };
};

class IVirtualMachine
{
public:
    virtual void Slot00();
    virtual void Slot08();
    virtual void Slot10();
    virtual void Slot18();
    virtual void Slot20();
    virtual void Slot28();
    virtual void Slot30();
    virtual void Slot38();
    virtual void Slot40();
    virtual void Slot48();
    virtual void Slot50();
    virtual void Slot58();
    virtual void Slot60();
    virtual void Slot68();
    virtual void Slot70();
    virtual void Slot78();
    virtual void Slot80();
    virtual void Slot88();
    virtual void Slot90();
    virtual void Slot98();
    virtual void SlotA0();
    virtual void SlotA8();
    virtual void SlotB0();
    virtual void SlotB8();
    virtual void SlotC0();
    virtual void SlotC8();
    virtual void SlotD0();
    virtual void SlotD8();
    virtual void SlotE0();
    virtual void SlotE8();
    virtual void SlotF0();
    virtual void SlotF8();
    virtual void Slot100();
    virtual void Slot108();
    virtual void Slot110();
    virtual void Slot118();
    virtual void Slot120();
    virtual void Slot128();
    virtual void Slot130();
    virtual bool CanRegisterForRemoteEvent(unsigned __int64 auiSourceHandle, const BSFixedString& arEventName);
    virtual bool RegisterForRemoteEvent(unsigned __int64 auiSourceHandle, const BSFixedString& arEventName, const BSTSmartPointer<Object>& arspTarget);
    virtual void Slot148();
    virtual void Slot150();
    virtual void Slot158();
    virtual void Slot160();
    virtual void Slot168();
    virtual void Slot170();
    virtual void Slot178();
    virtual void Slot180();
    virtual void Slot188();
    virtual void Slot190();
    virtual void Slot198();
    virtual void Slot1A0();
    virtual void Slot1A8();
    virtual void Slot1B0();
    virtual void Slot1B8();
    virtual void Slot1C0();
    virtual void Slot1C8();
    virtual void Slot1D0();
    virtual void Slot1D8();
    virtual void PostError(const ICachedErrorMessage& arErrorFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);

    template <class T> void PostErrorToLogger(const T& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) const;
};
} // namespace BSScript

int FormatTextBuffer(char* apBuffer, unsigned __int64 auiBufferSize, const char* apFormat, ...);

extern BSScript::IObjectHandlePolicy* BSScript_Object_pHandlePolicy;
extern const char DAT_142da0f08[];
extern const char DAT_142da0f78[];

namespace GameScript
{
// src: PC_PDB_2019 0x1413d8d50
bool mem_ScriptObject_RegisterForRemoteEvent(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::Object* apSelf, BSScript::Object* arg1, const BSFixedString& arg2)
{
    bool bResult = false;
    if (apSelf->GetHandle() != BSScript_Object_pHandlePolicy->EmptyHandle())
    {
        if (arg1)
        {
            unsigned __int64 uiSourceHandle = arg1->GetHandle();
            if (apVM->CanRegisterForRemoteEvent(uiSourceHandle, arg2))
            {
                bResult = apVM->RegisterForRemoteEvent(uiSourceHandle, arg2, BSTSmartPointer<BSScript::Object>(apSelf));
            }
            else
            {
                char objBuffer[1024];
                arg1->CastToString(objBuffer, 1024, false);
                char errorBuffer[1024];
                FormatTextBuffer(errorBuffer, 1024, DAT_142da0f08, objBuffer, arg2.QString());
                apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<char*>(errorBuffer), auiStackID, BSScript::ErrorLogger::kError);
            }
        }
        else
        {
            apVM->PostErrorToLogger("Cannot register for an event from a None object", auiStackID, BSScript::ErrorLogger::kError);
        }
    }
    else
    {
        apVM->PostError(BSScript::Internal::CachedErrorMessageImpl<const char*>(DAT_142da0f78), auiStackID, BSScript::ErrorLogger::kError);
    }
    return bResult;
}
} // namespace GameScript
}   // namespace f4m_1413d8d50

// @f4 0x1413d8f90
// GameScript::`anonymous namespace'::mem_ScriptObject_RegisterForTrackedStatsEvent   bgsscriptobjectbindings.cpp:750
namespace f4m_1413d8fa0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d8fa0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d8fa0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d8fa0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> and CachedErrorMessageImpl<lambda> vtables)
extern const void* DAT_142d8dce0[];
extern const void* DAT_142da2f30[];
extern const char DAT_142da0fb0[];

struct CachedErrorMessageBase_1413d8fa0
{
    CachedErrorMessageBase_1413d8fa0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d8fa0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d8fa0 : CachedErrorMessageBase_1413d8fa0
{
    CachedErrorMessageString_1413d8fa0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d8fa0Arg;

// Error message built lazily from a captured argument.
struct CachedErrorMessageLambda_1413d8fa0 : CachedErrorMessageBase_1413d8fa0
{
    CachedErrorMessageLambda_1413d8fa0(Unknown1413d8fa0Arg** captured)
    {
        vtable = DAT_142da2f30;
        argument = captured;
        BSFixedString_ctor(&cachedText);
    }

    Unknown1413d8fa0Arg** argument;
    BSFixedString cachedText;
};

class VirtualMachine_1413d8fa0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d8fa0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d8fa0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d8fa0Object;
class Unknown1413d8fa0Type;

void BSScript_Object_IncRef(Unknown1413d8fa0Object* object);
int BSScript_Object_DecRef(Unknown1413d8fa0Object* object);
void BSScript_Object_dtor(Unknown1413d8fa0Object* object);
Unknown1413d8fa0Type* BSScript_Object_GetHandle(Unknown1413d8fa0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d8fa0Object.
class Unknown1413d8fa0Ref {
public:
    explicit Unknown1413d8fa0Ref(Unknown1413d8fa0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d8fa0Ref()
    {
        Unknown1413d8fa0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d8fa0Object* object;
};

class Unknown1413d8fa0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d8fa0Type* GetType() = 0;
};

extern Unknown1413d8fa0TypeSource* BSScript_Object_pHandlePolicy;

class Unknown145add3c8;
extern Unknown145add3c8* DAT_145add3c8;
bool GameScript_TrackedStatsEventHandler_RegisterObjForEvent(Unknown145add3c8* handler, Unknown1413d8fa0Ref* ref, Unknown1413d8fa0Arg* argument, uint32_t flags);

void GameScript_mem_ScriptObject_RegisterForTrackedStatsEvent(VirtualMachine_1413d8fa0* vm, uint32_t stackID, Unknown1413d8fa0Object* object, Unknown1413d8fa0Arg* argument, uint32_t flags)
{
    Unknown1413d8fa0Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        bool failed;
        {
            Unknown1413d8fa0Ref ref(object);
            failed = !GameScript_TrackedStatsEventHandler_RegisterObjForEvent(DAT_145add3c8, &ref, argument, flags);
        }
        if (failed) {
            Unknown1413d8fa0Arg* captured = argument;
            CachedErrorMessageLambda_1413d8fa0 message(&captured);
            vm->ReportErrorNoStack(&message, 2);
        }
    } else {
        CachedErrorMessageString_1413d8fa0 message(DAT_142da0fb0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d8fa0

// @f4 0x1413d9330
// GameScript::`anonymous namespace'::mem_ScriptObject_RemoveAllInventoryEventFilters   bgsscriptobjectbindings.cpp:796
namespace f4m_1413d9340 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void BSScript_Object_IncRef(Unknown1413d9340Object* object);
int BSScript_Object_DecRef(Unknown1413d9340Object* object);
void BSScript_Object_dtor(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref {
public:
    explicit Unknown1413d9340Ref(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d9340Ref()
    {
        Unknown1413d9340Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145adcde0;
void GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters(Unknown145adcde0* owner, Unknown1413d9340Ref* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_RemoveAllInventoryEventFilters(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref ref(object);
    GameScript_InventoryEventHandler_RemoveAllInventoryEventFilters(DAT_145adcde0, &ref);
}
}   // namespace f4m_1413d9340

// @f4 0x1413d9450
// GameScript::`anonymous namespace'::mem_ScriptObject_SendCustomEvent   bgsscriptobjectbindings.cpp:821
namespace f4m_1413d9460 {
// Collects the values held by a script variable and hands them, with an object, to a global handler.

// A 16-byte script value; the class is not identified yet.
struct Unknown1413d9460Value;
void BSScript_Variable_Cleanup(Unknown1413d9460Value* value);

struct Unknown1413d9460Value
{
    ~Unknown1413d9460Value() { BSScript_Variable_Cleanup(this); }

    uint64_t type;
    uint64_t data;
};

void BSTArrayBase_ctor(BSTArrayBase* base);
void BSTArrayBase_dtor(BSTArrayBase* base);

// A scratch-heap array of values.
struct Unknown1413d9460ValueArray
{
    Unknown1413d9460ValueArray()
    {
        allocator.heap = 0;
        allocator.data = 0;
        allocator.capacity = 0;
        BSTArrayBase_ctor(&base);
    }
    ~Unknown1413d9460ValueArray()
    {
        Unknown1413d9460Value* items = static_cast<Unknown1413d9460Value*>(allocator.data);
        if (items) {
            uint32_t count = base.size;
            for (uint32_t i = 0; i < count; ++i) {
                items[i].~Unknown1413d9460Value();
            }
            allocator.Deallocate();
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

class VirtualMachine_1413d9460;

// A reference-counted object; the class is not identified yet.
class Unknown1413d9460Object;

void BSScript_Object_IncRef(Unknown1413d9460Object* object);
int BSScript_Object_DecRef(Unknown1413d9460Object* object);
void BSScript_Object_dtor(Unknown1413d9460Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9460Object.
class Unknown1413d9460Ref {
public:
    explicit Unknown1413d9460Ref(Unknown1413d9460Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d9460Ref()
    {
        Unknown1413d9460Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9460Object* object;
};

class Unknown1413d9460Arg;
class Unknown145adccc0;
extern Unknown145adccc0* DAT_145adccc0;

void BSScript_ArrayWrapper_GetArrayCopy(const Unknown1413d9460Value& value, Unknown1413d9460ValueArray* values, VirtualMachine_1413d9460* vm);
void GameScript_CustomEventHandler_SendCustomEvent(Unknown145adccc0* handler, Unknown1413d9460Ref* ref, Unknown1413d9460Arg* argument, Unknown1413d9460ValueArray* values);

void GameScript_mem_ScriptObject_SendCustomEvent(VirtualMachine_1413d9460* vm, uint32_t stackID, Unknown1413d9460Object* object, Unknown1413d9460Arg* argument, Unknown1413d9460Value value)
{
    Unknown1413d9460ValueArray values;
    BSScript_ArrayWrapper_GetArrayCopy(value, &values, vm);
    Unknown1413d9460Ref ref(object);
    GameScript_CustomEventHandler_SendCustomEvent(DAT_145adccc0, &ref, argument, &values);
}
}   // namespace f4m_1413d9460

// @f4 0x1413d9650
// GameScript::`anonymous namespace'::mem_ScriptObject_SetPropertyValueNoWait   bgsscriptobjectbindings.cpp:855
#pragma push_macro("VSLOT")
namespace f4m_1413d9660 {
// GameScript::(anonymous namespace)::mem_ScriptObject_SetPropertyValueNoWait: asks the VM to set the named property
// on the script object without waiting (no callback); on failure posts an error through the VM's stack trace
// (severity kError).
// No exception frame in the game: builds without /EHsc.
// Q14: CachedErrorMessageImpl<lambda_ef55d7a0aba434f7f25bdb3b01ce777b>'s vtable cannot bind by name (VC2012 lambda
// hashes depend on the source path), so a novtable stand-in installs extern DAT_142da2f48 as the vptr (user OK 2026-12-03).

#define VSLOT(n) virtual void VirtualSlot##n();

namespace BSStringPool {
class Entry;
}

class BSFixedString {
public:
    BSFixedString();
    ~BSFixedString();
    const char* QString() const;
    operator const char*() const { return QString(); }

    BSStringPool::Entry* pData;
};

struct BSTSmartPointerIntrusiveRefCount;

namespace BSScript {
class ErrorLogger {
public:
    enum Severity { kInfo = 0, kWarning, kError, kFatal };
};

class ICachedErrorMessage {
public:
    ICachedErrorMessage();
    virtual ~ICachedErrorMessage();
    virtual void GetErrorMessage(BSFixedString& arMessage) const = 0;
};

namespace Internal {
template <class T>
class __declspec(novtable) CachedErrorMessageVtable : public ICachedErrorMessage {
protected:
    // Q14: stand-in vptr store for the lambda-named vtable (see file header)
    CachedErrorMessageVtable() { *reinterpret_cast<const void* const**>(this) = T::Vtable(); }
};

template <class T>
class __declspec(novtable) CachedErrorMessageImpl : public CachedErrorMessageVtable<T> {
public:
    CachedErrorMessageImpl(const T& arFunctor) : rFunctor(arFunctor) {}
    virtual void GetErrorMessage(BSFixedString& arMessage) const;

    const T& rFunctor;                     // 08
    mutable BSFixedString sCachedMessage;  // 10
};
}

class Object {
public:
    ~Object();
    void IncRef();
    unsigned int DecRef();
    static void operator delete(void* apMemory) { MemoryManager::Instance().Deallocate(apMemory, false); }

    unsigned int uiFlags;           // 00
    void* pType;                    // 08
    BSFixedString sCurrentState;    // 10
    void* pLockStructure;           // 18
    unsigned __int64 hHandle;       // 20
    unsigned int uiRefCountAndHandleLock;   // 28
};

class IStackCallbackFunctor {
public:
    virtual ~IStackCallbackFunctor();
    volatile long uiRefCount;   // 08
};

class TypeInfo {
public:
    unsigned __int64 uiData;
};

class Variable {
public:
    ~Variable() { Cleanup(); }
private:
    void Cleanup();
    TypeInfo VarType;           // 00
    unsigned __int64 uiValue;   // 08
};
}

template <class T, class Policy = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer;

template <>
class BSTSmartPointer<BSScript::Object, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer(BSScript::Object* apObject) : ptr(apObject) {
        if (ptr)
            ptr->IncRef();
    }
    ~BSTSmartPointer() {
        BSScript::Object* p = ptr;
        if (p && p->DecRef() == 0)
            delete p;
    }
private:
    BSScript::Object* ptr;
};

template <>
class BSTSmartPointer<BSScript::IStackCallbackFunctor, BSTSmartPointerIntrusiveRefCount> {
public:
    BSTSmartPointer() : ptr(0) {}
    ~BSTSmartPointer() {
        BSScript::IStackCallbackFunctor* p = ptr;
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0)
            delete p;
    }
private:
    BSScript::IStackCallbackFunctor* ptr;
};

namespace BSScript {
class IVirtualMachine {
public:
    VSLOT(0) VSLOT(1) VSLOT(2) VSLOT(3) VSLOT(4) VSLOT(5) VSLOT(6) VSLOT(7) VSLOT(8) VSLOT(9)
    VSLOT(10) VSLOT(11) VSLOT(12) VSLOT(13) VSLOT(14) VSLOT(15) VSLOT(16) VSLOT(17) VSLOT(18) VSLOT(19)
    VSLOT(20) VSLOT(21) VSLOT(22) VSLOT(23) VSLOT(24) VSLOT(25) VSLOT(26) VSLOT(27) VSLOT(28) VSLOT(29)
    VSLOT(30) VSLOT(31) VSLOT(32) VSLOT(33) VSLOT(34)
    virtual bool SetPropertyValue(const BSTSmartPointer<Object>& arObject, const char* apPropertyName, const Variable& arNewValue,
                                  const BSTSmartPointer<IStackCallbackFunctor>& arCallback);   // +0x118
    VSLOT(36) VSLOT(37) VSLOT(38) VSLOT(39)
    VSLOT(40) VSLOT(41) VSLOT(42) VSLOT(43) VSLOT(44) VSLOT(45) VSLOT(46) VSLOT(47) VSLOT(48) VSLOT(49)
    VSLOT(50) VSLOT(51) VSLOT(52) VSLOT(53) VSLOT(54) VSLOT(55) VSLOT(56) VSLOT(57) VSLOT(58) VSLOT(59)
    virtual void TraceStack(const ICachedErrorMessage& arMessage, unsigned int auiStackID, ErrorLogger::Severity aeSeverity);   // +0x1e0

    template <class T>
    void PostErrorToLogger(const T& arFunctor, unsigned int auiStackID, ErrorLogger::Severity aeSeverity) {
        TraceStack(Internal::CachedErrorMessageImpl<T>(arFunctor), auiStackID, aeSeverity);
    }
};
}

extern const void* const DAT_142da2f48[];   // vtable of CachedErrorMessageImpl<lambda_ef55d7a0aba434f7f25bdb3b01ce777b>

namespace GameScript {
namespace {
// the error lambda's closure: [apSelf, &arg1]
struct SetPropertyErrorClosure_1413d9660 {
    SetPropertyErrorClosure_1413d9660(BSScript::Object* apObject, const BSFixedString& arName) : apSelf(apObject), arg1(arName) {}
    static const void* const* Vtable() { return DAT_142da2f48; }

    BSScript::Object* apSelf;
    const BSFixedString& arg1;
};

// src: PC_PDB_2019 0x1413d9660
void mem_ScriptObject_SetPropertyValueNoWait(BSScript::IVirtualMachine* apVM, unsigned int auiStackID, BSScript::Object* apSelf,
                                             const BSFixedString& arg1, BSScript::Variable arg2) {
    if (!apVM->SetPropertyValue(BSTSmartPointer<BSScript::Object>(apSelf), arg1, arg2, BSTSmartPointer<BSScript::IStackCallbackFunctor>()))
        apVM->PostErrorToLogger(SetPropertyErrorClosure_1413d9660(apSelf, arg1), auiStackID, BSScript::ErrorLogger::kError);
}
}
}
}   // namespace f4m_1413d9660
#pragma pop_macro("VSLOT")

// @f4 0x1413d9890
// GameScript::`anonymous namespace'::mem_ScriptObject_StartTimer   bgsscriptobjectbindings.cpp:877
namespace f4m_1413d98a0 {
// Starts a script timer for a bound object, reporting a script error for unbound scripts.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413d98a0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413d98a0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413d98a0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];

struct CachedErrorMessageBase_1413d98a0
{
    CachedErrorMessageBase_1413d98a0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413d98a0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413d98a0 : CachedErrorMessageBase_1413d98a0
{
    CachedErrorMessageString_1413d98a0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413d98a0Arg;

class VirtualMachine_1413d98a0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413d98a0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413d98a0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413d98a0Object;
class Unknown1413d98a0Type;

void BSScript_Object_IncRef(Unknown1413d98a0Object* object);
int BSScript_Object_DecRef(Unknown1413d98a0Object* object);
void BSScript_Object_dtor(Unknown1413d98a0Object* object);
Unknown1413d98a0Type* BSScript_Object_GetHandle(Unknown1413d98a0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d98a0Object.
class Unknown1413d98a0Ref {
public:
    explicit Unknown1413d98a0Ref(Unknown1413d98a0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d98a0Ref()
    {
        Unknown1413d98a0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d98a0Object* object;
};

class Unknown1413d98a0TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413d98a0Type* GetType() = 0;
};

extern Unknown1413d98a0TypeSource* BSScript_Object_pHandlePolicy;

class Unknown1459da230;
extern Unknown1459da230* DAT_1459da230;
void GameScript_TimerEventHandler_StartTimer(Unknown1459da230* timers, float interval, uint32_t timerID, Unknown1413d98a0Ref* ref);

void GameScript_mem_ScriptObject_StartTimer(VirtualMachine_1413d98a0* vm, uint32_t stackID, Unknown1413d98a0Object* object, float interval, uint32_t timerID)
{
    Unknown1413d98a0Type* expected = BSScript_Object_pHandlePolicy->GetType();
    if (BSScript_Object_GetHandle(object) != expected) {
        Unknown1413d98a0Ref ref(object);
        GameScript_TimerEventHandler_StartTimer(DAT_1459da230, interval, timerID, &ref);
    } else {
        CachedErrorMessageString_1413d98a0 message("Unbound scripts cannot start timers");
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413d98a0

// @f4 0x1413d9bc0
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllCustomEvents   bgsscriptobjectbindings.cpp:922
namespace f4m_1413d9bd0 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void BSScript_Object_IncRef(Unknown1413d9340Object* object);
int BSScript_Object_DecRef(Unknown1413d9340Object* object);
void BSScript_Object_dtor(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413d9bd0 {
public:
    explicit Unknown1413d9340Ref_1413d9bd0(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d9340Ref_1413d9bd0()
    {
        Unknown1413d9340Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145adccc0;
void GameScript_CustomEventHandler_UnregisterForAllCustomEvents(Unknown145adcde0* owner, Unknown1413d9340Ref_1413d9bd0* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForAllCustomEvents(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413d9bd0 ref(object);
    GameScript_CustomEventHandler_UnregisterForAllCustomEvents(DAT_145adccc0, &ref);
}
}   // namespace f4m_1413d9bd0

// @f4 0x1413d9dd0
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents   bgsscriptobjectbindings.cpp:957
namespace f4m_1413d9de0 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void BSScript_Object_IncRef(Unknown1413d9340Object* object);
int BSScript_Object_DecRef(Unknown1413d9340Object* object);
void BSScript_Object_dtor(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413d9de0 {
public:
    explicit Unknown1413d9340Ref_1413d9de0(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d9340Ref_1413d9de0()
    {
        Unknown1413d9340Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145adcf00;
void GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(Unknown145adcde0* owner, Unknown1413d9340Ref_1413d9de0* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForAllMenuOpenCloseEvents(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413d9de0 ref(object);
    GameScript_MenuEventHandler_UnregisterForAllMenuOpenCloseEvents(DAT_145adcf00, &ref);
}
}   // namespace f4m_1413d9de0

// @f4 0x1413d9e60
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllRadiationDamageEvents   bgsscriptobjectbindings.cpp:968
namespace f4m_1413d9e70 {
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

struct CountedObject;
void BSScript_Object_IncRef(CountedObject* object);
uint32_t BSScript_Object_DecRef(CountedObject* object);
void BSScript_Object_dtor(CountedObject* object);

// A counted pointer that destroys and frees its object on the last release.
class CountedPointer {
public:
    CountedPointer(CountedObject* object) : object(object) {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~CountedPointer() {
        CountedObject* held = object;
        if (held && BSScript_Object_DecRef(held) == 0) {
            BSScript_Object_dtor(held);
            GetMemoryManager().Deallocate(held, false);
        }
    }

    CountedObject* object;
};

struct ObjectQueue;
extern ObjectQueue* DAT_145adcbb0;
void GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(ObjectQueue* queue, CountedPointer& object);

// Hands object to the global queue, holding a reference for the duration.
void GameScript_mem_ScriptObject_UnregisterForAllRadiationDamageEvents(void* unused1, void* unused2, CountedObject* object) {
    CountedPointer pointer(object);
    GameScript_CombatEventHandler_UnregisterForAllRadiationDamageEvents(DAT_145adcbb0, pointer);
}
}   // namespace f4m_1413d9e70

// @f4 0x1413d9f80
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAllTrackedStatsEvents   bgsscriptobjectbindings.cpp:989
namespace f4m_1413d9f90 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void BSScript_Object_IncRef(Unknown1413d9340Object* object);
int BSScript_Object_DecRef(Unknown1413d9340Object* object);
void BSScript_Object_dtor(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413d9f90 {
public:
    explicit Unknown1413d9340Ref_1413d9f90(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d9340Ref_1413d9f90()
    {
        Unknown1413d9340Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145add3c8;
void GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(Unknown145adcde0* owner, Unknown1413d9340Ref_1413d9f90* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForAllTrackedStatsEvents(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413d9f90 ref(object);
    GameScript_TrackedStatsEventHandler_UnregisterForAllStatEvents(DAT_145add3c8, &ref);
}
}   // namespace f4m_1413d9f90

// @f4 0x1413da010
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForAnimationEvent   bgsscriptobjectbindings.cpp:1002
namespace f4m_1413da020 {
// Looks up an entry keyed by a form and a name, passing it an object reference; reports a script error when the form is missing.

class BSFixedString;
void BSFixedString_ctor(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da020;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413da020* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413da020* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da10d0[];

struct CachedErrorMessageBase_1413da020
{
    CachedErrorMessageBase_1413da020(const void* const* table)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = table;
    }
    ~CachedErrorMessageBase_1413da020() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da020 : CachedErrorMessageBase_1413da020
{
    CachedErrorMessageString_1413da020(const char* text) : CachedErrorMessageBase_1413da020(DAT_142d8dce0), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413da020
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413da020* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da020* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da020Object;

void BSScript_Object_IncRef(Unknown1413da020Object* object);
int BSScript_Object_DecRef(Unknown1413da020Object* object);
void BSScript_Object_dtor(Unknown1413da020Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da020Object.
class Unknown1413da020Ref {
public:
    explicit Unknown1413da020Ref(Unknown1413da020Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413da020Ref()
    {
        Unknown1413da020Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da020Object* object;
};

// A form; only its identifier is used here.
class Unknown1413da020Form
{
public:
    uint64_t unk00;
    uint64_t unk08;
    uint32_t unk10;
    uint32_t formID;
};

// Lookup key: a form identifier and a name.
struct Unknown1413da020Key
{
    Unknown1413da020Key(uint32_t formID, const BSFixedString& name) : formID(formID), name(name) {}

    uint32_t formID;
    BSFixedString name;
};

class Unknown145adc8f8;
extern Unknown145adc8f8* DAT_145adc8f8;
void GameScript_AnimCallbackMgr_RemoveEvent(Unknown145adc8f8* handler, const Unknown1413da020Key& key, Unknown1413da020Ref& ref);

void GameScript_mem_ScriptObject_UnregisterForAnimationEvent(VirtualMachine_1413da020* vm, uint32_t stackID, Unknown1413da020Object* object, Unknown1413da020Form* form, const BSFixedString& name)
{
    if (form) {
        Unknown1413da020Ref ref(object);
        GameScript_AnimCallbackMgr_RemoveEvent(DAT_145adc8f8, Unknown1413da020Key(form->formID, name), ref);
    } else {
        CachedErrorMessageString_1413da020 message(DAT_142da10d0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da020

// @f4 0x1413da150
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForCustomEvent   bgsscriptobjectbindings.cpp:1016
namespace f4m_1413da160 {
// Passes two object references and an argument to a global handler; reports a script error when the second object is missing.

class BSFixedString;
void BSFixedString_ctor(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da160;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413da160* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413da160* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da1110[];

struct CachedErrorMessageBase_1413da160
{
    CachedErrorMessageBase_1413da160(const void* const* table)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = table;
    }
    ~CachedErrorMessageBase_1413da160() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da160 : CachedErrorMessageBase_1413da160
{
    CachedErrorMessageString_1413da160(const char* text) : CachedErrorMessageBase_1413da160(DAT_142d8dce0), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413da160
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413da160* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da160* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da160Object;

void BSScript_Object_IncRef(Unknown1413da160Object* object);
int BSScript_Object_DecRef(Unknown1413da160Object* object);
void BSScript_Object_dtor(Unknown1413da160Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da160Object.
class Unknown1413da160Ref {
public:
    explicit Unknown1413da160Ref(Unknown1413da160Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413da160Ref()
    {
        Unknown1413da160Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da160Object* object;
};

class Unknown1413da160Arg;
class Unknown145adccc0;
extern Unknown145adccc0* DAT_145adccc0;
void GameScript_CustomEventHandler_UnregisterForCustomEvent(Unknown145adccc0* handler, Unknown1413da160Ref* target, Unknown1413da160Arg* argument, Unknown1413da160Ref* source);

void GameScript_mem_ScriptObject_UnregisterForCustomEvent(VirtualMachine_1413da160* vm, uint32_t stackID, Unknown1413da160Object* source, Unknown1413da160Object* target, Unknown1413da160Arg* argument)
{
    if (target) {
        Unknown1413da160Ref sourceRef(source);
        Unknown1413da160Ref targetRef(target);
        GameScript_CustomEventHandler_UnregisterForCustomEvent(DAT_145adccc0, &targetRef, argument, &sourceRef);
    } else {
        CachedErrorMessageString_1413da160 message(DAT_142da1110);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da160

// @f4 0x1413da430
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForHitEvent   bgsscriptobjectbindings.cpp:1055
namespace f4m_1413da440 {
// Passes an object reference, two forms and several tri-state values to a global handler; reports a script error when the first form is missing.

class BSFixedString;
void BSFixedString_ctor(BSFixedString* text);

class BSFixedString
{
public:
    BSFixedString() { BSFixedString_ctor(this); }
    BSFixedString(const BSFixedString& other);
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da440;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413da440* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413da440* message);
// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da11c0[];

struct CachedErrorMessageBase_1413da440
{
    CachedErrorMessageBase_1413da440(const void* const* table)
    {
        BSScript_ICachedErrorMessage_ctor(this);
        vtable = table;
    }
    ~CachedErrorMessageBase_1413da440() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da440 : CachedErrorMessageBase_1413da440
{
    CachedErrorMessageString_1413da440(const char* text) : CachedErrorMessageBase_1413da440(DAT_142d8dce0), message(text) {}

    const char* message;
    BSFixedString cachedText;
};


class Unknown1413da440Type;
class Unknown1413da440TypeSource;

class VirtualMachine_1413da440
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual Unknown1413da440TypeSource* GetTypeSource() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413da440* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da440* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da440Object;

void BSScript_Object_IncRef(Unknown1413da440Object* object);
int BSScript_Object_DecRef(Unknown1413da440Object* object);
void BSScript_Object_dtor(Unknown1413da440Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da440Object.
class Unknown1413da440Ref {
public:
    explicit Unknown1413da440Ref(Unknown1413da440Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413da440Ref()
    {
        Unknown1413da440Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da440Object* object;
};

class Unknown1413da440TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413da440Type* GetType() = 0;
};

class Unknown1413da440Form;
class Unknown1413da440Arg;
Unknown1413da440Type* BSScript_Object_GetHandle(Unknown1413da440Form* form);

class Unknown145adcbb0;
extern Unknown145adcbb0* DAT_145adcbb0;
void GameScript_CombatEventHandler_UnregisterForHitEvent(Unknown145adcbb0* handler, Unknown1413da440Ref* ref, Unknown1413da440Type* type, Unknown1413da440Type* otherType,
                   Unknown1413da440Arg* first, Unknown1413da440Arg* second, uint32_t state1, uint32_t state2, uint32_t state3, uint32_t state4, bool flag);

// Maps a script integer to a state: negative -> 0, zero -> 2, positive -> 1.
static uint32_t ToState_1413da440(int32_t value)
{
    if (value < 0) {
        return 0;
    }
    return value == 0 ? 2 : 1;
}

void GameScript_mem_ScriptObject_UnregisterForHitEvent(VirtualMachine_1413da440* vm, uint32_t stackID, Unknown1413da440Object* object, Unknown1413da440Form* form,
                   Unknown1413da440Form* otherForm, Unknown1413da440Arg* first, Unknown1413da440Arg* second,
                   int32_t value1, int32_t value2, int32_t value3, int32_t value4, bool flag)
{
    if (form) {
        Unknown1413da440Type* otherType = otherForm ? BSScript_Object_GetHandle(otherForm) : vm->GetTypeSource()->GetType();
        uint32_t state4 = ToState_1413da440(value4);
        uint32_t state3 = ToState_1413da440(value3);
        uint32_t state2 = ToState_1413da440(value2);
        uint32_t state1 = ToState_1413da440(value1);
        Unknown1413da440Ref ref(object);
        Unknown145adcbb0* handler = DAT_145adcbb0;
        GameScript_CombatEventHandler_UnregisterForHitEvent(handler, &ref, BSScript_Object_GetHandle(form), otherType, first, second, state1, state2, state3, state4, flag);
    } else {
        CachedErrorMessageString_1413da440 message(DAT_142da11c0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da440

// @f4 0x1413da860
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForMagicEffectApplyEvent   bgsscriptobjectbindings.cpp:1110
namespace f4m_1413da870 {
// Hands an object and two types to a global handler; reports a script error when the first type source is missing.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da870;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413da870* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413da870* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da1270[];

struct CachedErrorMessageBase_1413da870
{
    CachedErrorMessageBase_1413da870() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413da870() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da870 : CachedErrorMessageBase_1413da870
{
    CachedErrorMessageString_1413da870(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413da870Arg;
class Unknown1413da870TypeSource;

class VirtualMachine_1413da870
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual Unknown1413da870TypeSource* Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413da870* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da870* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da870Object;
class Unknown1413da870Type;

void BSScript_Object_IncRef(Unknown1413da870Object* object);
int BSScript_Object_DecRef(Unknown1413da870Object* object);
void BSScript_Object_dtor(Unknown1413da870Object* object);
Unknown1413da870Type* BSScript_Object_GetHandle(Unknown1413da870Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da870Object.
class Unknown1413da870Ref {
public:
    explicit Unknown1413da870Ref(Unknown1413da870Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413da870Ref()
    {
        Unknown1413da870Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da870Object* object;
};

class Unknown1413da870TypeSource
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual Unknown1413da870Type* GetType() = 0;
};


class Unknown145adcbb0;
extern Unknown145adcbb0* DAT_145adcbb0;
void GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent(Unknown145adcbb0* handler, Unknown1413da870Ref* ref, Unknown1413da870Type* type, Unknown1413da870Type* baseType, Unknown1413da870Arg* argument, bool flag);

void GameScript_mem_ScriptObject_UnregisterForMagicEffectApplyEvent(VirtualMachine_1413da870* vm, uint32_t stackID, Unknown1413da870Object* object, Unknown1413da870Object* typeObject, Unknown1413da870Object* baseObject, Unknown1413da870Arg* argument, bool flag)
{
    if (typeObject) {
        Unknown1413da870Type* baseType;
        if (baseObject) {
            baseType = BSScript_Object_GetHandle(baseObject);
        } else {
            baseType = vm->Unk33()->GetType();
        }
        Unknown1413da870Ref ref(object);
        Unknown145adcbb0* handler = DAT_145adcbb0;
        GameScript_CombatEventHandler_UnregisterForMagicEffectApplyEvent(handler, &ref, BSScript_Object_GetHandle(typeObject), baseType, argument, flag);
    } else {
        CachedErrorMessageString_1413da870 message(DAT_142da1270);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da870

// @f4 0x1413da9d0
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForMenuOpenCloseEvent   bgsscriptobjectbindings.cpp:1126
namespace f4m_1413da9e0 {
// Hands an object to the menu handler, reporting a script error when the menu name is unknown.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413da9e0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413da9e0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413da9e0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<char*> vtable)
extern const void* DAT_142d8dfc8[];

struct CachedErrorMessageBase_1413da9e0
{
    CachedErrorMessageBase_1413da9e0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413da9e0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413da9e0 : CachedErrorMessageBase_1413da9e0
{
    CachedErrorMessageString_1413da9e0(char* text)
    {
        vtable = DAT_142d8dfc8;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    char* message;
    BSFixedString cachedText;
};

class Unknown1413da9e0Arg;

class VirtualMachine_1413da9e0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413da9e0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413da9e0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413da9e0Object;

void BSScript_Object_IncRef(Unknown1413da9e0Object* object);
int BSScript_Object_DecRef(Unknown1413da9e0Object* object);
void BSScript_Object_dtor(Unknown1413da9e0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413da9e0Object.
class Unknown1413da9e0Ref {
public:
    explicit Unknown1413da9e0Ref(Unknown1413da9e0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413da9e0Ref()
    {
        Unknown1413da9e0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413da9e0Object* object;
};

int FormatTextBuffer(char* buffer, size_t size, const char* format, ...);

class Unknown145adcf00;
extern Unknown145adcf00* DAT_145adcf00;
bool GameScript_MenuEventHandler_ValidMenuName(Unknown145adcf00* handler, Unknown1413da9e0Arg* menuName);
void GameScript_MenuEventHandler_UnregisterForMenuOpenCloseEvent(Unknown145adcf00* handler, Unknown1413da9e0Ref* ref, Unknown1413da9e0Arg* menuName);
const char* BSFixedString_QString(Unknown1413da9e0Arg* menuName);

void GameScript_mem_ScriptObject_UnregisterForMenuOpenCloseEvent(VirtualMachine_1413da9e0* vm, uint32_t stackID, Unknown1413da9e0Object* object, Unknown1413da9e0Arg* menuName)
{
    Unknown145adcf00* handler = DAT_145adcf00;
    if (GameScript_MenuEventHandler_ValidMenuName(handler, menuName)) {
        Unknown1413da9e0Ref ref(object);
        GameScript_MenuEventHandler_UnregisterForMenuOpenCloseEvent(handler, &ref, menuName);
    } else {
        char text[1024];
        FormatTextBuffer(text, sizeof(text), "\"%s\" is not a valid menu name.", BSFixedString_QString(menuName));
        CachedErrorMessageString_1413da9e0 message(text);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413da9e0

// @f4 0x1413dab30
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForPlayerSleep   bgsscriptobjectbindings.cpp:1143
namespace f4m_1413dab40 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void BSScript_Object_IncRef(Unknown1413d9340Object* object);
int BSScript_Object_DecRef(Unknown1413d9340Object* object);
void BSScript_Object_dtor(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413dab40 {
public:
    explicit Unknown1413d9340Ref_1413dab40(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d9340Ref_1413dab40()
    {
        Unknown1413d9340Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145add090;
void GameScript_SleepEventHandler_UnregisterObjForEvents(Unknown145adcde0* owner, Unknown1413d9340Ref_1413dab40* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForPlayerSleep(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413dab40 ref(object);
    GameScript_SleepEventHandler_UnregisterObjForEvents(DAT_145add090, &ref);
}
}   // namespace f4m_1413dab40

// @f4 0x1413dabc0
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForPlayerTeleport   bgsscriptobjectbindings.cpp:1154
namespace f4m_1413dabd0 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void BSScript_Object_IncRef(Unknown1413d9340Object* object);
int BSScript_Object_DecRef(Unknown1413d9340Object* object);
void BSScript_Object_dtor(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413dabd0 {
public:
    explicit Unknown1413d9340Ref_1413dabd0(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d9340Ref_1413dabd0()
    {
        Unknown1413d9340Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145add3c0;
void GameScript_TeleportEventHandler_UnregisterObjForEvents(Unknown145adcde0* owner, Unknown1413d9340Ref_1413dabd0* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForPlayerTeleport(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413dabd0 ref(object);
    GameScript_TeleportEventHandler_UnregisterObjForEvents(DAT_145add3c0, &ref);
}
}   // namespace f4m_1413dabd0

// @f4 0x1413dac50
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForPlayerWait   bgsscriptobjectbindings.cpp:1165
namespace f4m_1413dac60 {
// A reference-counted object handed to the global owner; the class is not identified yet.
class Unknown1413d9340Object;

void BSScript_Object_IncRef(Unknown1413d9340Object* object);
int BSScript_Object_DecRef(Unknown1413d9340Object* object);
void BSScript_Object_dtor(Unknown1413d9340Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413d9340Object.
class Unknown1413d9340Ref_1413dac60 {
public:
    explicit Unknown1413d9340Ref_1413dac60(Unknown1413d9340Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413d9340Ref_1413dac60()
    {
        Unknown1413d9340Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413d9340Object* object;
};

class Unknown145adcde0;
extern Unknown145adcde0* DAT_145add3d0;
void GameScript_WaitEventHandler_UnregisterObjForEvents(Unknown145adcde0* owner, Unknown1413d9340Ref_1413dac60* ref);

// Passes a new reference to the object on to the global owner.
void GameScript_mem_ScriptObject_UnregisterForPlayerWait(void* unused1, void* unused2, Unknown1413d9340Object* object)
{
    Unknown1413d9340Ref_1413dac60 ref(object);
    GameScript_WaitEventHandler_UnregisterObjForEvents(DAT_145add3d0, &ref);
}
}   // namespace f4m_1413dac60

// @f4 0x1413dace0
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForRadiationDamageEvent   bgsscriptobjectbindings.cpp:1177
namespace f4m_1413dacf0 {
// Checks an object's type and hands it to a global handler, reporting a script error on failure.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413dacf0;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413dacf0* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413dacf0* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];

struct CachedErrorMessageBase_1413dacf0
{
    CachedErrorMessageBase_1413dacf0() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413dacf0() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413dacf0 : CachedErrorMessageBase_1413dacf0
{
    CachedErrorMessageString_1413dacf0(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};


class VirtualMachine_1413dacf0
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29() = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413dacf0* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413dacf0* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413dacf0Object;
class Unknown1413dacf0Type;

void BSScript_Object_IncRef(Unknown1413dacf0Object* object);
int BSScript_Object_DecRef(Unknown1413dacf0Object* object);
void BSScript_Object_dtor(Unknown1413dacf0Object* object);
Unknown1413dacf0Type* BSScript_Object_GetHandle(Unknown1413dacf0Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413dacf0Object.
class Unknown1413dacf0Ref {
public:
    explicit Unknown1413dacf0Ref(Unknown1413dacf0Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413dacf0Ref()
    {
        Unknown1413dacf0Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413dacf0Object* object;
};

class Unknown145adcbb0;
extern Unknown145adcbb0* DAT_145adcbb0;
extern const char DAT_142da12c0[];
void GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent(Unknown145adcbb0* handler, Unknown1413dacf0Ref* ref, Unknown1413dacf0Type* type);

void GameScript_mem_ScriptObject_UnregisterForRadiationDamageEvent(VirtualMachine_1413dacf0* vm, uint32_t stackID, Unknown1413dacf0Object* object, Unknown1413dacf0Object* source)
{
    if (source) {
        Unknown1413dacf0Ref ref(object);
        Unknown145adcbb0* handler = DAT_145adcbb0;
        GameScript_CombatEventHandler_UnregisterForRadiationDamageEvent(handler, &ref, BSScript_Object_GetHandle(source));
    } else {
        CachedErrorMessageString_1413dacf0 message(DAT_142da12c0);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413dacf0

// @f4 0x1413dae10
// GameScript::`anonymous namespace'::mem_ScriptObject_UnregisterForRemoteEvent   bgsscriptobjectbindings.cpp:1191
namespace f4m_1413dae20 {
// Passes an object, typed by a second object, to the virtual machine; reports a script error if the second object is missing.

class BSFixedString
{
public:
    ~BSFixedString();

    const char* data;
};

struct CachedErrorMessageBase_1413dae20;

void BSScript_ICachedErrorMessage_ctor(CachedErrorMessageBase_1413dae20* message);
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageBase_1413dae20* message);
void BSFixedString_ctor(BSFixedString* text);

// src: RTTI (CachedErrorMessageImpl<const char*> vtable)
extern const void* DAT_142d8dce0[];
extern const char DAT_142da1308[];

struct CachedErrorMessageBase_1413dae20
{
    CachedErrorMessageBase_1413dae20() { BSScript_ICachedErrorMessage_ctor(this); }
    ~CachedErrorMessageBase_1413dae20() { BSScript_ICachedErrorMessage_dtor(this); }

    const void* const* vtable;
};

struct CachedErrorMessageString_1413dae20 : CachedErrorMessageBase_1413dae20
{
    CachedErrorMessageString_1413dae20(const char* text)
    {
        vtable = DAT_142d8dce0;
        message = text;
        BSFixedString_ctor(&cachedText);
    }

    const char* message;
    BSFixedString cachedText;
};

class Unknown1413dae20Arg;
class Unknown1413dae20Type;
class Unknown1413dae20Ref;

class VirtualMachine_1413dae20
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual void Unk08() = 0;
    virtual void Unk09() = 0;
    virtual void Unk0A() = 0;
    virtual void Unk0B() = 0;
    virtual void Unk0C() = 0;
    virtual void Unk0D() = 0;
    virtual void Unk0E() = 0;
    virtual void Unk0F() = 0;
    virtual void Unk10() = 0;
    virtual void Unk11() = 0;
    virtual void Unk12() = 0;
    virtual void Unk13() = 0;
    virtual void Unk14() = 0;
    virtual void Unk15() = 0;
    virtual void Unk16() = 0;
    virtual void Unk17() = 0;
    virtual void Unk18() = 0;
    virtual void Unk19() = 0;
    virtual void Unk1A() = 0;
    virtual void Unk1B() = 0;
    virtual void Unk1C() = 0;
    virtual void Unk1D() = 0;
    virtual void Unk1E() = 0;
    virtual void Unk1F() = 0;
    virtual void Unk20() = 0;
    virtual void Unk21() = 0;
    virtual void Unk22() = 0;
    virtual void Unk23() = 0;
    virtual void Unk24() = 0;
    virtual void Unk25() = 0;
    virtual void Unk26() = 0;
    virtual void Unk27() = 0;
    virtual void Unk28() = 0;
    virtual void Unk29(Unknown1413dae20Type* type, Unknown1413dae20Arg* argument, Unknown1413dae20Ref* ref) = 0;
    virtual void Unk2A() = 0;
    virtual void Unk2B() = 0;
    virtual void Unk2C() = 0;
    virtual void Unk2D() = 0;
    virtual void Unk2E() = 0;
    virtual void Unk2F() = 0;
    virtual void Unk30() = 0;
    virtual void Unk31() = 0;
    virtual void Unk32() = 0;
    virtual void Unk33() = 0;
    virtual void Unk34() = 0;
    virtual void Unk35() = 0;
    virtual void Unk36() = 0;
    virtual void Unk37() = 0;
    virtual void Unk38() = 0;
    virtual void Unk39() = 0;
    virtual void Unk3A() = 0;
    virtual void Unk3B() = 0;
    virtual void ReportError(CachedErrorMessageBase_1413dae20* message, uint32_t stackID, uint32_t severity) = 0;
    virtual void ReportErrorNoStack(CachedErrorMessageBase_1413dae20* message, uint32_t severity) = 0;
};

// A reference-counted object; the class is not identified yet.
class Unknown1413dae20Object;
class Unknown1413dae20Type;

void BSScript_Object_IncRef(Unknown1413dae20Object* object);
int BSScript_Object_DecRef(Unknown1413dae20Object* object);
void BSScript_Object_dtor(Unknown1413dae20Object* object);
Unknown1413dae20Type* BSScript_Object_GetHandle(Unknown1413dae20Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413dae20Object.
class Unknown1413dae20Ref {
public:
    explicit Unknown1413dae20Ref(Unknown1413dae20Object* object) : object(object)
    {
        if (object) {
            BSScript_Object_IncRef(object);
        }
    }
    ~Unknown1413dae20Ref()
    {
        Unknown1413dae20Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413dae20Object* object;
};


void GameScript_mem_ScriptObject_UnregisterForRemoteEvent(VirtualMachine_1413dae20* vm, uint32_t stackID, Unknown1413dae20Object* object, Unknown1413dae20Object* typeSource, Unknown1413dae20Arg* argument)
{
    if (typeSource) {
        Unknown1413dae20Type* type = BSScript_Object_GetHandle(typeSource);
        Unknown1413dae20Ref ref(object);
        vm->Unk29(type, argument, &ref);
    } else {
        CachedErrorMessageString_1413dae20 message(DAT_142da1308);
        vm->ReportError(&message, stackID, 2);
    }
}
}   // namespace f4m_1413dae20

// @f4 0x1413dde30
// BSScript::ArrayWrapper<BSScript::Variable>::GetArrayCopy<BSScrapArrayAllocator>   bsscriptarraywrapper.h:73
namespace f4m_1413dde40 {
#define BSTARRAYHEAP_SPECIAL_MEMBERS
#define BSTARRAY_SPECIAL_MEMBERS

// src: PC_PDB_2019 0x1400030d0: the engine's global allocation over its memory manager.
inline void* operator new(size_t aSize)
{
    return MemoryManager::Instance().Allocate(aSize, 0, false);
}

// src: PC_PDB_2019 0x140003110: the engine's global release over its memory manager.
inline void operator delete(void* apPtr)
{
    MemoryManager::Instance().Deallocate(apPtr, false);
}

// src: PDB 1.10.155 (member, IncRef and DecRef)
struct BSIntrusiveRefCounted
{
    unsigned int IncRef() { return _InterlockedIncrement(reinterpret_cast<long*>(&uiRefCount)); }
    unsigned int DecRef() { return _InterlockedDecrement(reinterpret_cast<long*>(&uiRefCount)); }

    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (Acquire and Release with their parameter)
template <class T>
struct BSTSmartPointerIntrusiveRefCount
{
    static T* Acquire(T* apPtr)
    {
        if (apPtr) apPtr->IncRef();
        return apPtr;
    }

    static void Release(T* apPtr)
    {
        if (apPtr && apPtr->DecRef() == 0)
            delete apPtr;
    }
};

// src: PDB 1.10.155 (member, the constructors, the destructor and the assignments)
template <class T, template <class> class RefCountPolicy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pPtr(0) {}
    BSTSmartPointer(T* apPtr) : pPtr(apPtr) { RefCountPolicy<T>::Acquire(apPtr); }
    BSTSmartPointer(const BSTSmartPointer& arOther) : pPtr(arOther.pPtr) { RefCountPolicy<T>::Acquire(arOther.pPtr); }
    ~BSTSmartPointer() { RefCountPolicy<T>::Release(pPtr); }

    const BSTSmartPointer& operator=(T* apPtr)
    {
        T* pOldPtr = pPtr;
        if (apPtr != pOldPtr)
        {
            RefCountPolicy<T>::Acquire(apPtr);
            pPtr = apPtr;
            RefCountPolicy<T>::Release(pOldPtr);
        }
        return *this;
    }

    const BSTSmartPointer& operator=(const BSTSmartPointer& aRhs)
    {
        T* pOldPtr = pPtr;
        RefCountPolicy<T>::Acquire(aRhs.pPtr);
        pPtr = aRhs.pPtr;
        RefCountPolicy<T>::Release(pOldPtr);
        return *this;
    }

    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* GetPtr() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

    T* pPtr;
};

// src: PDB 1.10.155 (class BSTArray over the kit's allocator and base: the constructor, the destructor, SetSize
// with its parameter, operator[] and Clear with its parameter)
template <class T, class TAllocator>
class BSTArray : protected TAllocator, public BSTArrayBase
{
public:
    BSTArray() {}
    ~BSTArray() { Clear(true); }

    bool SetSize(unsigned int aiNewSize);

    T& operator[](unsigned int auiIndex) { return static_cast<T*>(this->QBuffer())[auiIndex]; }

    void Clear(bool abFreeMemory)
    {
        T* pElement = static_cast<T*>(this->QBuffer());
        if (pElement)
        {
            const unsigned int uiCount = size;
            for (unsigned int uiElement = 0; uiElement < uiCount; ++uiElement)
            {
                pElement->~T();
                ++pElement;
            }
            if (abFreeMemory) this->Deallocate();
            size = 0;
        }
    }
};

namespace BSScript
{
    class Array;
    class IComplexType;
    class IVirtualMachine;

    // src: PDB 1.10.155 (enumeration RawType: the values; member uData; the static flag)
    class TypeInfo
    {
    public:
        enum RawType
        {
            NONE = 0,
            OBJECT = 1,
            STRING = 2,
            INT = 3,
            FLOAT = 4,
            BOOL = 5,
            VAR = 6,
            STRUCT = 7,
            TYPE_MAX = 8,
            ARRAY_TYPE_START = 10,
            ARRAY_OBJECT = 11,
            ARRAY_STRING = 12,
            ARRAY_INT = 13,
            ARRAY_FLOAT = 14,
            ARRAY_BOOL = 15,
            ARRAY_VAR = 0x10,
            ARRAY_STRUCT = 0x11,
            ARRAY_TYPE_MAX = 0x12
        };

        TypeInfo();

        RawType GetRawType() const;
        bool QIsArrayType() const;
        static bool IsArrayType(RawType aeType);

        static const unsigned __int64 uiComplexTypeIsArrayFlagC = 1;

        union
        {
            RawType eRawType;
            IComplexType* pComplexTypeInfo;
        } uData;
    };

    // src: PDB 1.10.155 (TypeInfo's inline members)
    inline TypeInfo::TypeInfo() { uData.pComplexTypeInfo = 0; }
    // src: PDB 1.10.155 (QIsArrayType)
    inline bool TypeInfo::QIsArrayType() const
    {
        return IsArrayType(uData.eRawType) ||
               (static_cast<unsigned int>(uData.eRawType) >= ARRAY_TYPE_MAX &&
                (static_cast<unsigned int>(uData.eRawType) & uiComplexTypeIsArrayFlagC) != 0);
    }

    // src: PDB 1.10.155 (IsArrayType)
    inline bool TypeInfo::IsArrayType(RawType aeType) { return aeType >= ARRAY_OBJECT && aeType <= ARRAY_STRUCT; }

    // src: PDB 1.10.155 (members VarType and uiValue, the destructor, the move assignment with its parameter,
    // AsVar, AsArrayReference, Swap and Cleanup; the size, 0x10)
    class Variable
    {
    public:
        ~Variable() { Cleanup(); }

        Variable& operator=(Variable&& arOther)
        {
            Swap(arOther);
            return *this;
        }

        Variable AsVar() const;
        const BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount>& AsArrayReference() const;

        TypeInfo VarType;
        unsigned __int64 uiValue;

    private:
        void Swap(Variable& arOther)
        {
            TypeInfo kOtherType = arOther.VarType;
            arOther.VarType = VarType;
            VarType = kOtherType;

            unsigned __int64 uiOtherValue = arOther.uiValue;
            arOther.uiValue = uiValue;
            uiValue = uiOtherValue;
        }

        void Cleanup();
    };

    // src: PDB 1.10.155 (base BSIntrusiveRefCounted, the destructor, members; the size, 0x30)
    class Array : public BSIntrusiveRefCounted
    {
    public:
        ~Array();

        TypeInfo ElementType;
        BSSpinLock ElementsLock;
        BSTArray<Variable, BSTArrayHeapAllocator> ElementsA;
    };

    // src: PDB 1.10.155 (member kWrappedVar; the member template GetArrayCopy with its parameters)
    template <class T>
    class ArrayWrapper
    {
    public:
        template <class TAllocator>
        void GetArrayCopy(BSTArray<Variable, TAllocator>& arsArrayOut, IVirtualMachine& arVM) const;

        Variable kWrappedVar;
    };

    // src: PC_PDB_2019 0x1413dde40
    template <>
    template <>
    void ArrayWrapper<Variable>::GetArrayCopy<BSScrapArrayAllocator>(BSTArray<Variable, BSScrapArrayAllocator>& arsArrayOut, IVirtualMachine& arVM) const
    {
        TypeInfo::RawType eRawType = kWrappedVar.VarType.GetRawType();
        if (eRawType == TypeInfo::NONE ||
            ((kWrappedVar.VarType.QIsArrayType() || eRawType == TypeInfo::OBJECT || eRawType == TypeInfo::VAR ||
              eRawType == TypeInfo::STRUCT) &&
             kWrappedVar.uiValue == 0))
        {
            arsArrayOut.Clear(true);
        }
        else
        {
            BSTSmartPointer<Array, BSTSmartPointerIntrusiveRefCount> spArray(kWrappedVar.AsArrayReference());
            if (spArray)
            {
                spArray->ElementsLock.Lock();
                arsArrayOut.SetSize(spArray->ElementsA.size);
                for (unsigned int uiIndex = 0; uiIndex < spArray->ElementsA.size; ++uiIndex)
                {
                    Variable kArrayElement = spArray->ElementsA[uiIndex].AsVar();  // Q14: the element copy and its std::move, kept for the bytes (the PDB lists no such local; assigned straight from AsVar(), or from the local without std::move, the target DIFFERS)
                    arsArrayOut[uiIndex] = std::move(kArrayElement);
                }
                spArray->ElementsLock.Unlock();
            }
        }
    }
}
}   // namespace f4m_1413dde40

// @f4 0x1413ddfe0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [55]>   bsscriptivirtualmachine.h:548
namespace f4m_1413ddff0 {

class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_3(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413ddff0

// @f4 0x1413de100
// BSScript::IVirtualMachine::PostErrorToLogger<char const [58]>   bsscriptivirtualmachine.h:548
namespace f4m_1413de110 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_6(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413de110

// @f4 0x1413de190
// BSScript::IVirtualMachine::PostErrorToLogger<char const [62]>   bsscriptivirtualmachine.h:548
namespace f4m_1413de1a0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_7(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413de1a0

// @f4 0x1413de220
// BSScript::IVirtualMachine::PostErrorToLogger<char const [63]>   bsscriptivirtualmachine.h:548
namespace f4m_1413de230 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_8(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413de230

// @f4 0x1413de2b0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [65]>   bsscriptivirtualmachine.h:548
namespace f4m_1413de2c0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_9(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413de2c0

// @f4 0x1413de3d0
// BSScript::IVirtualMachine::PostErrorToLogger<char const [75]>   bsscriptivirtualmachine.h:548
namespace f4m_1413de3e0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142d8dce0;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142d8dce0;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_5(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413de3e0

// @f4 0x1413de460
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_47e702b0c5ebec40c409f83a239e76ea> >   bsscriptivirtualmachine.h:548
namespace f4m_1413de4f0 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142da2f18;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142da2f18;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_10(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413de4f0

// @f4 0x1413de570
// BSScript::IVirtualMachine::PostErrorToLogger<<lambda_643b44eebb608544b466906c36c22d04> >   bsscriptivirtualmachine.h:548
namespace f4m_1413de580 {
class BSFixedString {
public:
    const char* data;
    ~BSFixedString();
};

struct MessageBase;
void BSScript_ICachedErrorMessage_ctor(MessageBase* message);
void BSScript_ICachedErrorMessage_dtor(MessageBase* message);
void BSFixedString_ctor(BSFixedString* string);

struct MessageBase {
    void* vtable;
    MessageBase() { BSScript_ICachedErrorMessage_ctor(this); }
    ~MessageBase() { BSScript_ICachedErrorMessage_dtor(this); }
};

extern char DAT_142da2f48;

struct ErrorMessage : MessageBase {
    const char* text;
    BSFixedString name;
    ErrorMessage(const char* messageText)
    {
        vtable = &DAT_142da2f48;
        text = messageText;
        BSFixedString_ctor(&name);
    }
};

struct MessageBase;

class Handler {
public:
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
    virtual void Slot0A();
    virtual void Slot0B();
    virtual void Slot0C();
    virtual void Slot0D();
    virtual void Slot0E();
    virtual void Slot0F();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot1A();
    virtual void Slot1B();
    virtual void Slot1C();
    virtual void Slot1D();
    virtual void Slot1E();
    virtual void Slot1F();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    virtual void Slot24();
    virtual void Slot25();
    virtual void Slot26();
    virtual void Slot27();
    virtual void Slot28();
    virtual void Slot29();
    virtual void Slot2A();
    virtual void Slot2B();
    virtual void Slot2C();
    virtual void Slot2D();
    virtual void Slot2E();
    virtual void Slot2F();
    virtual void Slot30();
    virtual void Slot31();
    virtual void Slot32();
    virtual void Slot33();
    virtual void Slot34();
    virtual void Slot35();
    virtual void Slot36();
    virtual void Slot37();
    virtual void Slot38();
    virtual void Slot39();
    virtual void Slot3A();
    virtual void Slot3B();
    virtual void Report(MessageBase* message, uint32_t severity, uint32_t flags);
};

// Builds a cached error message from a text pointer, reports it through the handler, then destroys it.
void BSScript_IVirtualMachine_PostErrorToLogger_11(Handler* handler, const char* text, uint32_t severity, uint32_t flags)
{
    ErrorMessage message(text);
    handler->Report(&message, severity, flags);
}
}   // namespace f4m_1413de580

// @f4 0x1413ded00
// BSScript::NativeFunction1<BSScript::Object,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSFixedString const &>::NativeFunction1<BSScript::Object,BSTSmartPointer<BSScript::Object,   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413ded10 {
// src: PC_PDB_2019 0x1413ded10

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<BSTSmartPointer<Object> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC, apVM.get());
    }
};
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Object, BSTSmartPointer<Object>, const BSFixedString&>::NativeFunction1(
    const char*,
    const char*,
    BSTSmartPointer<Object> (*)(IVirtualMachine*, uint32_t, Object*, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413ded10

// @f4 0x1413def50
// BSScript::NativeFunction1<BSScript::Object,void,BSScript::Object *>::NativeFunction1<BSScript::Object,void,BSScript::Object *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413def60 {
// src: PC_PDB_2019 0x1413def60

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Object, void, Object*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413def60

// @f4 0x1413df050
// BSScript::NativeFunction1<BSScript::Object,void,TESForm *>::NativeFunction1<BSScript::Object,void,TESForm *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df060 {
// src: PC_PDB_2019 0x1413df060

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0>
class NativeFunction1 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0);

    NativeFunction1(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 1)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
    }

    virtual ~NativeFunction1();

protected:
    StubType pStub;
};

template NativeFunction1<Object, void, TESForm*>::NativeFunction1(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, TESForm*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413df060

// @f4 0x1413df4c0
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSFixedString const &>::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df4d0 {
// src: PC_PDB_2019 0x1413df4d0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC, apVM.get());
    }
};
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, void, Object*, const BSFixedString&>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413df4d0

// @f4 0x1413df5e0
// BSScript::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSScript::Object *>::NativeFunction2<BSScript::Object,void,BSScript::Object *,BSScript::Object *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df5f0 {
// src: PC_PDB_2019 0x1413df5f0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, void, Object*, Object*>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*, Object*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413df5f0

// @f4 0x1413df780
// BSScript::NativeFunction2<BSScript::Object,void,Actor *,TESObjectREFR *>::NativeFunction2<BSScript::Object,void,Actor *,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df790 {
// src: PC_PDB_2019 0x1413df790

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class Actor { public: enum { kTypeID = 0x41 }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, void, Actor*, TESObjectREFR*>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Actor*, TESObjectREFR*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413df790

// @f4 0x1413df910
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,BSFixedString const &>::NativeFunction2<BSScript::Object,void,TESObjectREFR *,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413df920 {
// Thread-local state word saved, set to 0x12 while the parameter types are filled in, and restored.
extern __declspec(thread) int etMemContextS;

struct ScriptStateScope_1413df920
{
	int m_savedState;

	ScriptStateScope_1413df920()
	{
		m_savedState = etMemContextS;
		etMemContextS = 0x12;
	}
	void Restore() { etMemContextS = m_savedState; }
};

// A script value type: the raw type code in the low dword of one pointer-sized word.
struct ScriptTypeInfo_1413df920
{
	union
	{
		int m_rawType;
		unsigned long long m_data;
	};

	ScriptTypeInfo_1413df920() {}
	explicit ScriptTypeInfo_1413df920(int a_rawType)
	{
		m_data = 0;
		m_rawType = a_rawType;
	}


};

ScriptTypeInfo_1413df920 BSScript_TypeInfo_ctor(void* a_objectType, bool a_isArray);

// Reference-counted script object type information.
struct ScriptObjectTypeInfo_1413df920
{
	virtual ~ScriptObjectTypeInfo_1413df920();
	volatile long m_refCount;
};

// Smart pointer to an object type, released by hand.
struct ScriptObjectTypePtr_1413df920
{
	ScriptObjectTypeInfo_1413df920* m_object;

	ScriptObjectTypePtr_1413df920() : m_object(0) {}
	~ScriptObjectTypePtr_1413df920()
	{
		ScriptObjectTypeInfo_1413df920* object = m_object;
		if (object && _InterlockedDecrement(&object->m_refCount) == 0) {
			delete object;
		}
	}
};

// The script virtual machine: looks up the object type bound to a form type.
struct ScriptVirtualMachine_1413df920
{
	virtual void FUN_Unknown00();
	virtual void FUN_Unknown08();
	virtual void FUN_Unknown10();
	virtual void FUN_Unknown18();
	virtual void FUN_Unknown20();
	virtual void FUN_Unknown28();
	virtual void FUN_Unknown30();
	virtual void FUN_Unknown38();
	virtual void FUN_Unknown40();
	virtual bool GetScriptObjectType(unsigned int a_formType, ScriptObjectTypePtr_1413df920& a_type);
};

// One parameter of a native function: its name and its type.
struct ScriptParameter_1413df920
{
	void* m_name;
	ScriptTypeInfo_1413df920 m_type;
};

// The common part of a native script function.
struct ScriptNativeFunctionBase_1413df920
{
	void* m_vtable;
	int m_refCount;
	void* m_name;
	void* m_objectName;
	void* m_stateName;
	ScriptTypeInfo_1413df920 m_returnType;
	ScriptParameter_1413df920* m_parameters;
	void* m_parameterCount;
	bool m_isStatic;
	void* m_docString;

	ScriptNativeFunctionBase_1413df920* NF_util_NativeFunctionBase_ctor(const char* a_name, const char* a_objectName, bool a_isStatic, unsigned int a_parameterCount);
};

extern const void* DAT_142da2af8;

static ScriptTypeInfo_1413df920 RawParameterType(int a_rawType, bool a_isArray)
{
	return a_isArray ? ScriptTypeInfo_1413df920(a_rawType + 10) : ScriptTypeInfo_1413df920(a_rawType);
}

static ScriptTypeInfo_1413df920 ObjectParameterType(ScriptVirtualMachine_1413df920* a_vm, unsigned int a_formType)
{
	ScriptObjectTypePtr_1413df920 objectType;
	return a_vm->GetScriptObjectType(a_formType, objectType) ? BSScript_TypeInfo_ctor(&objectType, false) : ScriptTypeInfo_1413df920(1);
}

// A native function of two parameters on an actor returning nothing (Actor*, int).
struct ScriptNativeFunction2_1413df920 : ScriptNativeFunctionBase_1413df920
{
	void* m_callback;

	ScriptNativeFunction2_1413df920* BSScript_NativeFunction2_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413df920** a_vm);
};

ScriptNativeFunction2_1413df920* ScriptNativeFunction2_1413df920::BSScript_NativeFunction2_ctor(const char* a_name, const char* a_objectName, void* a_callback, ScriptVirtualMachine_1413df920** a_vm)
{
	NF_util_NativeFunctionBase_ctor(a_name, a_objectName, false, 2);
	m_callback = a_callback;
	m_vtable = &DAT_142da2af8;
	ScriptStateScope_1413df920 stateScope;
	m_returnType = RawParameterType(0, false);
	m_parameters[0].m_type = ObjectParameterType(*a_vm, 0x40);
	m_parameters[1].m_type = RawParameterType(2, false);
	stateScope.Restore();
	return this;
}
}   // namespace f4m_1413df920

// @f4 0x1413dfa30
// BSScript::NativeFunction2<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *>::NativeFunction2<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413dfa40 {
// src: PC_PDB_2019 0x1413dfa40

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESObjectREFR { public: enum { kTypeID = 0x40 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, void, TESObjectREFR*, TESObjectREFR*>::NativeFunction2(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, TESObjectREFR*, TESObjectREFR*),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413dfa40

// @f4 0x1413dfd50
// BSScript::NativeFunction2<BSScript::Object,bool,BSScript::Object *,BSFixedString const &>::NativeFunction2<BSScript::Object,bool,BSScript::Object *,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413dfd60 {
// src: PC_PDB_2019 0x1413dfd60

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC, apVM.get());
    }
};
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, bool, Object*, const BSFixedString&>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Object*, Object*, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413dfd60

// @f4 0x1413dfe80
// BSScript::NativeFunction2<BSScript::Object,bool,TESObjectREFR *,BSFixedString const &>::NativeFunction2<BSScript::Object,bool,TESObjectREFR *,BSFixedString const &>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413dfe90 {
// src: PC_PDB_2019 0x1413dfe90

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESObjectREFR { public: enum { kTypeID = 0x40 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1>
class NativeFunction2 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1);

    NativeFunction2(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 2)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
    }

    virtual ~NativeFunction2();

protected:
    StubType pStub;
};

template NativeFunction2<Object, bool, TESObjectREFR*, const BSFixedString&>::NativeFunction2(
    const char*,
    const char*,
    bool (*)(IVirtualMachine*, uint32_t, Object*, TESObjectREFR*, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413dfe90

// @f4 0x1413dffa0
// BSScript::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>::NativeFunction3<BSScript::Object,void,BSScript::Object *,BSScript::Object *,float>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413dffb0 {
// src: PC_PDB_2019 0x1413dffb0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};


namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

extern BSFixedString sBaseObjectNameC;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC, apVM.get());
    }
};
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2>
class NativeFunction3 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2);

    NativeFunction3(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 3)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        pTable->pEntries[2].second = GetRawType<Arg2>::Get(apVM);
    }

    virtual ~NativeFunction3();

protected:
    StubType pStub;
};

template NativeFunction3<Object, void, Object*, Object*, float>::NativeFunction3(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*, Object*, float),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413dffb0

// @f4 0x1413e0150
// BSScript::NativeFunction4<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,bool>::NativeFunction4<BSScript::Object,void,BSScript::Object *,BSScript::Object *,TESForm *,bool>   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413e0160 {
// src: PC_PDB_2019 0x1413e0160

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual bool GetScriptObjectTypeByName(const BSFixedString& asName, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

extern BSFixedString sBaseObjectNameC;   // the script type name of BSScript::Object

inline TypeInfo GetTypeIDFromName(const BSFixedString& asName, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectTypeByName(asName, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<Object*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromName(sBaseObjectNameC, apVM.get());
    }
};
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2, class Arg3>
class NativeFunction4 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2, Arg3);

    NativeFunction4(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 4)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        Internal::VDescTable* pTable = &kDescTable;
        kRetType = GetRawType<RetT>::Get(apVM);
        pTable->pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        pTable->pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        pTable->pEntries[2].second = GetRawType<Arg2>::Get(apVM);
        pTable->pEntries[3].second = GetRawType<Arg3>::Get(apVM);
    }

    virtual ~NativeFunction4();

protected:
    StubType pStub;
};

template NativeFunction4<Object, void, Object*, Object*, TESForm*, bool>::NativeFunction4(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, Object*, Object*, TESForm*, bool),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413e0160

// @f4 0x1413e0320
// BSScript::NativeFunction4<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *,BSFixedString const &,BSFixedString const &>::NativeFunction4<BSScript::Object,void,TESObjectREFR *,TESObjectREFR *,BSFi   bsscriptnativefunctionimpl.inl:56
namespace f4m_1413e0330 {
// src: PC_PDB_2019 0x1413e0330

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p)
    {
        if (p) {
            _InterlockedIncrement(&p->uiRefCount);
        }
    }
    static void Release(T* p)
    {
        if (p && _InterlockedDecrement(&p->uiRefCount) == 0) {
            delete p;
        }
    }
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    BSTSmartPointer() : p(0) {}
    ~BSTSmartPointer() { RefManager<T>::Release(p); }

    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

template <class T1, class T2>
struct BSTTuple {
    T1 first;
    T2 second;
};

struct BSAutoMemContext {
    uint32_t prev;
    explicit BSAutoMemContext(uint32_t ctx)
    {
        prev = etMemContextS;
        etMemContextS = ctx;
    }
    ~BSAutoMemContext()
    {
        etMemContextS = prev;
    }
};

class TESForm { public: enum { kTypeID = 0x00 }; };
class BGSKeyword { public: enum { kTypeID = 0x04 }; };
class BGSLocationRefType { public: enum { kTypeID = 0x05 }; };
class BGSComponent { public: enum { kTypeID = 0x08 }; };
class TESFaction { public: enum { kTypeID = 0x0E }; };
class SpellItem { public: enum { kTypeID = 0x19 }; };
class TESAmmo { public: enum { kTypeID = 0x2C }; };
class TESNPC { public: enum { kTypeID = 0x2D }; };
class TESLevCharacter { public: enum { kTypeID = 0x2E }; };
class TESFurniture { public: enum { kTypeID = 0x2A }; };
class TESObjectWEAP { public: enum { kTypeID = 0x2B }; };
class TESLevItem { public: enum { kTypeID = 0x38 }; };
class TESWeather { public: enum { kTypeID = 0x39 }; };
class TESObjectCELL { public: enum { kTypeID = 0x3F }; };
class TESObjectREFR { public: enum { kTypeID = 0x40 }; };
class Actor { public: enum { kTypeID = 0x41 }; };
class TESQuest { public: enum { kTypeID = 0x4D }; };
class TESTopic { public: enum { kTypeID = 0x4E }; };
class TESEffectShader { public: enum { kTypeID = 0x57 }; };
class TESLevSpell { public: enum { kTypeID = 0x55 }; };
class BGSListForm { public: enum { kTypeID = 0x5E }; };
class ActorValueInfo { public: enum { kTypeID = 0x62 }; };
class BGSCameraShot { public: enum { kTypeID = 0x63 }; };
class BGSImpactDataSet { public: enum { kTypeID = 0x68 }; };
class BGSEncounterZone { public: enum { kTypeID = 0x6A }; };
class BGSLocation { public: enum { kTypeID = 0x6B }; };
class BGSMessage { public: enum { kTypeID = 0x6C }; };
class BGSOutfit { public: enum { kTypeID = 0x80 }; };
class BGSSoundDescriptorForm { public: enum { kTypeID = 0x84 }; };
class BGSInstanceNamingRules { public: enum { kTypeID = 0x93 }; };
class BGSBaseAlias { public: enum { kTypeID = 0xA0 }; };

namespace BGSMod {
namespace Attachment {
class Mod { public: enum { kTypeID = 0x90 }; };
}
}

namespace GameScript {
class RefrOrInventoryObj {};
class FormOrInventoryObj {
public:
    const TESForm* form;
    uint64_t pad;
};
}

namespace BSScript {

class Object;

class ObjectTypeInfo : public BSIntrusiveRefCounted {
public:
    virtual ~ObjectTypeInfo();
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType t)
    {
        uData.pComplexType = 0;
        uData.eRawType = t;
    }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo>& spType, bool bIsArray);
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
    virtual void VSlot01();
    virtual void VSlot02();
    virtual void VSlot03();
    virtual void VSlot04();
    virtual void VSlot05();
    virtual void VSlot06();
    virtual void VSlot07();
    virtual void VSlot08();
    virtual bool GetScriptObjectType(uint32_t formType, BSTSmartPointer<ObjectTypeInfo>& outType) = 0;
};

template <class T>
class ArrayWrapper {
public:
    uint64_t data[2];
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

namespace Internal {
struct VDescTable {
    BSTTuple<BSFixedString, TypeInfo>* pEntries;
    uint16_t usParamCount;
    uint16_t usTotalEntries;
};
}

class IFunction : public BSIntrusiveRefCounted {
public:
    virtual ~IFunction();
};

namespace NF_util {
class NativeFunctionBase : public IFunction {
protected:
    NativeFunctionBase(const char* asName, const char* asObjName, bool abIsStatic, uint32_t auiNumParams);
public:
    virtual ~NativeFunctionBase();

    BSFixedString sName;
    BSFixedString sObjName;
    BSFixedString sStateName;
    TypeInfo kRetType;
    Internal::VDescTable kDescTable;
    bool bStatic;
    bool bCallableFromTasklet;
    bool bLatent;
    uint32_t uiUserFlags;
    BSFixedString sDocString;
};
}

inline TypeInfo GetTypeIDFromFormTypeID(uint32_t auiFormType, IVirtualMachine* pVM)
{
    BSTSmartPointer<ObjectTypeInfo> spTypeInfo;
    return pVM->GetScriptObjectType(auiFormType, spTypeInfo) ? TypeInfo(spTypeInfo, false) : TypeInfo(TypeInfo::kObject);
}

template <class T>
struct GetRawType;

template <> struct GetRawType<void> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kNone); } };
template <> struct GetRawType<BSFixedString> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<const BSFixedString&> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kString); } };
template <> struct GetRawType<int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<unsigned int> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kInt); } };
template <> struct GetRawType<float> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kFloat); } };
template <> struct GetRawType<bool> { static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>&) { return TypeInfo(TypeInfo::kBool); } };
template <> struct GetRawType<GameScript::FormOrInventoryObj> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(TESForm::kTypeID, apVM.get());
    }
};

template <class ElemT>
struct GetRawType<ArrayWrapper<ElemT> > {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return ArrayWrapper<ElemT>::QTypeInfo(*apVM.get());
    }
};

template <class FormT>
struct GetRawType<FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

template <class FormT>
struct GetRawType<const FormT*> {
    static TypeInfo Get(const BSTSmartPointer<IVirtualMachine>& apVM)
    {
        return GetTypeIDFromFormTypeID(FormT::kTypeID, apVM.get());
    }
};

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = false };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = true };
    typedef void* PtrType;
};

template <class BaseT, class RetT, class Arg0, class Arg1, class Arg2, class Arg3>
class NativeFunction4 : public NF_util::NativeFunctionBase {
public:
    typedef RetT (*StubType)(IVirtualMachine*, uint32_t, typename StubBaseTrait<BaseT>::PtrType, Arg0, Arg1, Arg2, Arg3);

    NativeFunction4(
        const char* asName,
        const char* asObjName,
        StubType apStub,
        const BSTSmartPointer<IVirtualMachine>& apVM)
        : NF_util::NativeFunctionBase(asName, asObjName, StubBaseTrait<BaseT>::isStatic, 4)
        , pStub(apStub)
    {
        BSAutoMemContext kMemCtx(0x12);
        kRetType = GetRawType<RetT>::Get(apVM);
        kDescTable.pEntries[0].second = GetRawType<Arg0>::Get(apVM);
        kDescTable.pEntries[1].second = GetRawType<Arg1>::Get(apVM);
        kDescTable.pEntries[2].second = GetRawType<Arg2>::Get(apVM);
        kDescTable.pEntries[3].second = GetRawType<Arg3>::Get(apVM);
    }

    virtual ~NativeFunction4();

protected:
    StubType pStub;
};

template NativeFunction4<Object, void, TESObjectREFR*, TESObjectREFR*, const BSFixedString&, const BSFixedString&>::NativeFunction4(
    const char*,
    const char*,
    void (*)(IVirtualMachine*, uint32_t, Object*, TESObjectREFR*, TESObjectREFR*, const BSFixedString&, const BSFixedString&),
    const BSTSmartPointer<IVirtualMachine>&);

} // namespace BSScript
}   // namespace f4m_1413e0330

// @f4 0x1413e1810
// BSScript::NativeFunction1<BSScript::Object,BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount>,BSFixedString const &>::StubHandler<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrus   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e1820 {
// Calls a native function that returns an object, and packs the object into the script result.

class ObjectTypeInfoPtr;

namespace BSScript
{
    // Reference-counted type information for a script object class.
    class ObjectTypeInfo
    {
    public:
        virtual ~ObjectTypeInfo();

        long refCount;
    };

    struct TypeInfo
    {
        enum RawType
        {
            kNone = 0,
            kObject = 1
        };

        union
        {
            uint32_t rawType;
            uint64_t data;
        };

        explicit TypeInfo(uint32_t type)
        {
            data = 0;
            rawType = type;
        }
    };
}

// Holds a reference to a BSScript::ObjectTypeInfo.
class ObjectTypeInfoPtr
{
public:
    ObjectTypeInfoPtr() : object(0) {}
    ~ObjectTypeInfoPtr()
    {
        BSScript::ObjectTypeInfo* held = object;
        if (held && _InterlockedDecrement(&held->refCount) == 0) {
            delete held;
        }
    }

    BSScript::ObjectTypeInfo* object;
};

// The type of a script object of the given class (or an array of them).
BSScript::TypeInfo BSScript_TypeInfo_ctor(const ObjectTypeInfoPtr& objectType, bool isArray);



namespace BSScript
{
    class Variable;
}

void BSScript_Variable_Cleanup(BSScript::Variable* var);

// A reference-counted object; the class is not identified yet.
class Unknown1413e1820Object;

void BSScript_Object_IncRef(Unknown1413e1820Object* object);
int BSScript_Object_DecRef(Unknown1413e1820Object* object);
void BSScript_Object_dtor(Unknown1413e1820Object* object);

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Holds a reference to an Unknown1413e1820Object.
class Unknown1413e1820Ref {
public:
    ~Unknown1413e1820Ref()
    {
        Unknown1413e1820Object* held = object;
        if (held && !BSScript_Object_DecRef(held)) {
            BSScript_Object_dtor(held);
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            DAT_1438cc980.Deallocate(held, false);
        }
    }

    Unknown1413e1820Object* object;
};

void BSScript_Variable_FromObject(BSScript::Variable* var, const Unknown1413e1820Ref& value);

namespace BSScript
{
    class Variable
    {
    public:
        explicit Variable(const TypeInfo& valueType) : type(valueType), value(0) {}
        ~Variable() { BSScript_Variable_Cleanup(this); }

        void Swap(Variable& other)
        {
            TypeInfo oldType = type;
            type = other.type;
            other.type = oldType;
            uint64_t oldValue = value;
            value = other.value;
            other.value = oldValue;
        }

        TypeInfo type;
        uint64_t value;
    };
}

class VirtualMachine_1413e1820
{
public:
    virtual void Unk00() = 0;
    virtual void Unk01() = 0;
    virtual void Unk02() = 0;
    virtual void Unk03() = 0;
    virtual void Unk04() = 0;
    virtual void Unk05() = 0;
    virtual void Unk06() = 0;
    virtual void Unk07() = 0;
    virtual bool GetScriptObjectType(const BSFixedString& name, ObjectTypeInfoPtr& objectType) = 0;
};

extern BSFixedString sBaseObjectNameC;

class Unknown1413e1820Self;
class Unknown1413e1820Arg;
Unknown1413e1820Object** BSScript_Variable_AsObjectReference(Unknown1413e1820Self* self);

typedef Unknown1413e1820Ref (*Unknown1413e1820Function)(VirtualMachine_1413e1820* vm, uint32_t stackID, Unknown1413e1820Object* object, Unknown1413e1820Arg* argument);

// The script type of the objects this function returns.
inline BSScript::TypeInfo GetReturnType(VirtualMachine_1413e1820* vm)
{
    ObjectTypeInfoPtr objectType;
    return vm->GetScriptObjectType(sBaseObjectNameC, objectType) ? BSScript_TypeInfo_ctor(objectType, false) : BSScript::TypeInfo(BSScript::TypeInfo::kObject);
}

// A script variable holding an object, typed with the object's script class.
inline BSScript::Variable MakeObjectVariable(const Unknown1413e1820Ref& value, VirtualMachine_1413e1820* vm)
{
    BSScript::Variable packed(GetReturnType(vm));
    BSScript_Variable_FromObject(&packed, value);
    return packed;
}

bool NativeFunction1_StubHandler_CallStub(Unknown1413e1820Self* self, Unknown1413e1820Function function, Unknown1413e1820Arg* argument, VirtualMachine_1413e1820* vm, uint32_t stackID, BSScript::Variable* result)
{
    Unknown1413e1820Object* object = *BSScript_Variable_AsObjectReference(self);
    if (object) {
        MakeObjectVariable(function(vm, stackID, object, argument), vm).Swap(*result);
        return true;
    }
    return false;
}
}   // namespace f4m_1413e1820

// @f4 0x1413e2b30
// BSScript::NativeFunction0<BSScript::Object,bool>::StubHandler<bool,0,BSScript::NativeFunction0<BSScript::Object,bool>::DummyStruct>::CallStub   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e2b40 {
// src: PC_PDB_2019 0x1413e2b40

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT>
class NativeFunction0 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType);

    template <class R, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class D>
    struct StubHandler<R, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self)), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class D>
    struct StubHandler<R, true, D> {
        static bool CallStub(Variable&, StubType apStub, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0), *apVM);
            return true;
        }
    };
};

template bool NativeFunction0<BSScript::Object, bool>::StubHandler<bool, false, NativeFunction0<BSScript::Object, bool>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*), Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413e2b40

// @f4 0x1413e2bf0
// BSScript::NativeFunction1<BSScript::Object,bool,BSFixedString const &>::StubHandler<bool,BSFixedString const &,0,BSScript::NativeFunction1<BSScript::Object,bool,BSFixedString const &>::DummyStruct>::C   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e2c00 {
// src: PC_PDB_2019 0x1413e2c00

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1>
class NativeFunction1 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1);

    template <class R, class A1, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class D>
    struct StubHandler<R, A1, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class D>
    struct StubHandler<R, A1, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1), *apVM);
            return true;
        }
    };
};

template bool NativeFunction1<BSScript::Object, bool, BSFixedString const &>::StubHandler<bool, BSFixedString const &, false, NativeFunction1<BSScript::Object, bool, BSFixedString const &>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, BSFixedString const &), BSFixedString const &, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413e2c00

// @f4 0x1413e2cc0
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable> >::StubHandler<bool,BSFixedString const &,BSScript::ArrayWrapper<BSScript::Variable>,0,   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e2cd0 {
// src: PC_PDB_2019 0x1413e2cd0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable> >::StubHandler<bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, false, NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable> >::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>), BSFixedString const &, BSScript::ArrayWrapper<BSScript::Variable>, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413e2cd0

// @f4 0x1413e2de0
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::Variable>::StubHandler<bool,BSFixedString const &,BSScript::Variable,0,BSScript::NativeFunction2<BSScript::Object,bool,B   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e2df0 {
// src: PC_PDB_2019 0x1413e2df0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::StubHandler<bool, BSFixedString const &, BSScript::Variable, false, NativeFunction2<BSScript::Object, bool, BSFixedString const &, BSScript::Variable>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, BSFixedString const &, BSScript::Variable), BSFixedString const &, BSScript::Variable, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413e2df0

// @f4 0x1413e2ef0
// BSScript::NativeFunction2<BSScript::Object,bool,BSScript::Object *,BSFixedString const &>::StubHandler<bool,BSScript::Object *,BSFixedString const &,0,BSScript::NativeFunction2<BSScript::Object,bool,B   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e2f00 {
// src: PC_PDB_2019 0x1413e2f00

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::StubHandler<bool, BSScript::Object *, BSFixedString const &, false, NativeFunction2<BSScript::Object, bool, BSScript::Object *, BSFixedString const &>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, BSScript::Object *, BSFixedString const &), BSScript::Object *, BSFixedString const &, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413e2f00

// @f4 0x1413e2fd0
// BSScript::NativeFunction2<BSScript::Object,bool,TESObjectREFR *,BSFixedString const &>::StubHandler<bool,TESObjectREFR *,BSFixedString const &,0,BSScript::NativeFunction2<BSScript::Object,bool,TESObje   bsscriptnativefunctionimpl.inl:83
namespace f4m_1413e2fe0 {
// src: PC_PDB_2019 0x1413e2fe0

struct BSIntrusiveRefCounted {
    volatile long uiRefCount;
};

template <class T>
struct BSTSmartPointerIntrusiveRefCount {
    static void Acquire(T* p);
    static void Release(T* p);
};

template <class T, template <class> class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* get() const { return p; }
    T* operator->() const { return p; }
    T* p;
};

class Actor;
class ActorValueInfo;
class BGSComponent;
class BGSEncounterZone;
class BGSImpactDataSet;
class BGSKeyword;
class BGSListForm;
class BGSLocation;
class BGSLocationRefType;
class BGSMessage;
class BGSSoundDescriptorForm;
class IngredientItem;
class SpellItem;
class TESFaction;
class TESForm;
class TESGlobal;
class TESNPC;
class TESObjectMISC;
class TESObjectREFR;
class TESQuest;
class TESWeather;

namespace BGSMod {
namespace Attachment {
class Mod;
}
}

struct VMRefHandle {
    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

VMRefHandle* GetRefFromHandle(VMRefHandle* apOut, uint64_t auiHandle);

namespace BSScript {

class ObjectTypeInfo;

class Object : public BSIntrusiveRefCounted {
public:
    uint64_t GetHandle() const;
};

class TypeInfo {
public:
    enum RawType {
        kNone = 0,
        kObject = 1,
        kString = 2,
        kInt = 3,
        kFloat = 4,
        kBool = 5
    };

    union Data {
        ObjectTypeInfo* pComplexType;
        RawType eRawType;
    } uData;

    TypeInfo() { uData.pComplexType = 0; }
    explicit TypeInfo(RawType aType)
    {
        uData.pComplexType = 0;
        uData.eRawType = aType;
    }

    RawType GetRawType() const;
};

class Variable {
public:
    TypeInfo varType;
    union ValueUnion {
        int32_t i;
        uint32_t u;
        float f;
        bool b;
        uint64_t raw;
        void* p;
    } value;

    Variable()
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
    }

    explicit Variable(TypeInfo aType) : varType(aType)
    {
        value.raw = 0;
    }

    Variable(const Variable& arRhs)
    {
        varType.uData.pComplexType = 0;
        varType.uData.eRawType = TypeInfo::kNone;
        value.raw = 0;
        Assign(arRhs);
    }

    ~Variable()
    {
        Cleanup();
    }

    Variable& operator=(Variable&& arRhs)
    {
        TypeInfo rhsType = arRhs.varType;
        arRhs.varType = varType;
        varType = rhsType;
        uint64_t oldVal = value.raw;
        uint64_t rhsVal = arRhs.value.raw;
        arRhs.value.raw = oldVal;
        value.raw = rhsVal;
        return *this;
    }

    void SetSInt(int32_t aiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = static_cast<uint32_t>(aiVal);
        }
    }

    void SetUInt(uint32_t auiVal)
    {
        if (varType.GetRawType() == TypeInfo::kInt) {
            value.raw = auiVal;
        }
    }

    void SetFloat(float afVal)
    {
        union { float f; uint32_t u; } conv;
        conv.f = afVal;
        if (varType.GetRawType() == TypeInfo::kFloat) {
            value.raw = conv.u;
        }
    }

    void SetBool(bool abVal)
    {
        if (varType.GetRawType() == TypeInfo::kBool) {
            value.raw = abVal ? 1ULL : 0ULL;
        }
    }

    void FromString(const BSFixedString& arStr);
    const BSTSmartPointer<Object>& AsObjectReference() const;

private:
    void Assign(const Variable& arRhs);
    void Cleanup();
};

class IVirtualMachine : public BSIntrusiveRefCounted {
public:
    virtual ~IVirtualMachine();
};

} // namespace BSScript

extern "C" {
void* BSScript_TypeTraits_ExtractFromVariable(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_2(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_3(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_4(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_5(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_6(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_7(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_8(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_9(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_10(const BSScript::Variable&, BSScript::IVirtualMachine&);
void* BSScript_TypeTraits_ExtractFromVariable_11(const BSScript::Variable&, BSScript::IVirtualMachine&);

}

BSScript::Variable BSScript_Internal_CreateVarFromValue(TESObjectREFR*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_2(Actor*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_3(TESForm*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_4(TESNPC*, BSScript::IVirtualMachine&);
BSScript::Variable BSScript_Internal_CreateVarFromValue_5(TESFaction*, BSScript::IVirtualMachine&);

namespace GameScript {

struct IHandleReader {
    virtual ~IHandleReader();
    virtual bool IsType(uint32_t auiTypeID, uint64_t auiHandle) = 0;
};

class FormOrInventoryObj {
public:
    TESForm* pFormOrContainer;
    uint16_t usUniqueID;
};

class RefrOrInventoryObj {
public:
    RefrOrInventoryObj();

    TESObjectREFR* pRef;
    TESObjectREFR* pContainer;
    uint16_t usUniqueID;
};

bool IsInContainer(const RefrOrInventoryObj& arObj);

} // namespace GameScript

extern "C" GameScript::IHandleReader* BSScript_Object_pHandlePolicy;

namespace BSScript {

namespace Internal {
class VirtualMachine : public IVirtualMachine {
public:
    virtual ~VirtualMachine();
};
}

template <class T>
class ArrayWrapper {
public:
    Variable kArrayVar;

    Variable GetVariable() const
    {
        return kArrayVar;
    }
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<int> {
    static __forceinline Variable PackToVariable(int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetSInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<unsigned int> {
    static __forceinline Variable PackToVariable(unsigned int aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kInt);
        Variable v(ti);
        v.SetUInt(aVal);
        return v;
    }
};

template <>
struct TypeTraits<float> {
    static __forceinline Variable PackToVariable(float aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kFloat);
        Variable v(ti);
        v.SetFloat(aVal);
        return v;
    }
};

template <>
struct TypeTraits<bool> {
    static __forceinline Variable PackToVariable(bool aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kBool);
        Variable v(ti);
        v.SetBool(aVal);
        return v;
    }
};

template <>
struct TypeTraits<BSFixedString> {
    static __forceinline Variable PackToVariable(const BSFixedString& aVal, IVirtualMachine&)
    {
        TypeInfo ti(TypeInfo::kString);
        Variable v(ti);
        v.FromString(aVal);
        return v;
    }
};

template <class ElemT>
struct TypeTraits<ArrayWrapper<ElemT> > {
    static __forceinline Variable PackToVariable(ArrayWrapper<ElemT> aVal, IVirtualMachine&)
    {
        return aVal.GetVariable();
    }
};

template <>
struct TypeTraits<Object*> {
    static __forceinline Object* ExtractFromVariable(const Variable& arVar, IVirtualMachine&)
    {
        return arVar.AsObjectReference().get();
    }
};

template <>
struct TypeTraits<TESForm*> {
    static TESForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESForm* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_3(apVal, arVM); }
};

template <>
struct TypeTraits<TESObjectREFR*> {
    static TESObjectREFR* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
    static __forceinline Variable PackToVariable(TESObjectREFR* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue(apVal, arVM); }
};

template <>
struct TypeTraits<TESQuest*> {
    static TESQuest* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM);
};

template <>
struct TypeTraits<Actor*> {
    static __forceinline Variable PackToVariable(Actor* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_2(apVal, arVM); }
};

template <>
struct TypeTraits<TESNPC*> {
    static __forceinline TESNPC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESNPC*>(BSScript_TypeTraits_ExtractFromVariable_9(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESNPC* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_4(apVal, arVM); }
};

template <>
struct TypeTraits<TESFaction*> {
    static __forceinline TESFaction* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESFaction*>(BSScript_TypeTraits_ExtractFromVariable_3(arVar, arVM)); }
    static __forceinline Variable PackToVariable(TESFaction* apVal, IVirtualMachine& arVM) { return BSScript_Internal_CreateVarFromValue_5(apVal, arVM); }
};

template <> struct TypeTraits<BGSKeyword*> { static __forceinline BGSKeyword* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSKeyword*>(BSScript_TypeTraits_ExtractFromVariable(arVar, arVM)); } };
template <> struct TypeTraits<SpellItem*> { static __forceinline SpellItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<SpellItem*>(BSScript_TypeTraits_ExtractFromVariable_2(arVar, arVM)); } };
template <> struct TypeTraits<BGSEncounterZone*> { static __forceinline BGSEncounterZone* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSEncounterZone*>(BSScript_TypeTraits_ExtractFromVariable_4(arVar, arVM)); } };
template <> struct TypeTraits<BGSLocation*> { static __forceinline BGSLocation* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSLocation*>(BSScript_TypeTraits_ExtractFromVariable_5(arVar, arVM)); } };
template <> struct TypeTraits<BGSSoundDescriptorForm*> { static __forceinline BGSSoundDescriptorForm* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<BGSSoundDescriptorForm*>(BSScript_TypeTraits_ExtractFromVariable_6(arVar, arVM)); } };
template <> struct TypeTraits<IngredientItem*> { static __forceinline IngredientItem* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<IngredientItem*>(BSScript_TypeTraits_ExtractFromVariable_7(arVar, arVM)); } };
template <> struct TypeTraits<TESGlobal*> { static __forceinline TESGlobal* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESGlobal*>(BSScript_TypeTraits_ExtractFromVariable_8(arVar, arVM)); } };
template <> struct TypeTraits<TESObjectMISC*> { static __forceinline TESObjectMISC* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESObjectMISC*>(BSScript_TypeTraits_ExtractFromVariable_10(arVar, arVM)); } };
template <> struct TypeTraits<TESWeather*> { static __forceinline TESWeather* ExtractFromVariable(const Variable& arVar, IVirtualMachine& arVM) { return static_cast<TESWeather*>(BSScript_TypeTraits_ExtractFromVariable_11(arVar, arVM)); } };

struct StaticFunctionTag {};

template <class BaseT>
struct StubBaseTrait {
    enum { isStatic = 0 };
    typedef BaseT* PtrType;
};

template <>
struct StubBaseTrait<StaticFunctionTag> {
    enum { isStatic = 1 };
    typedef void* PtrType;
};

template <class BaseT>
struct SelfUnpacker {
    typedef BaseT* StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine& arVM, StorageType& arOut)
    {
        arOut = TypeTraits<BaseT*>::ExtractFromVariable(arSelf, arVM);
        return arOut != 0;
    }
    static __forceinline BaseT* Ptr(StorageType& arVal) { return arVal; }
};

template <>
struct SelfUnpacker<GameScript::RefrOrInventoryObj> {
    typedef GameScript::RefrOrInventoryObj StorageType;
    static __forceinline bool Unpack(const Variable& arSelf, IVirtualMachine&, StorageType& arOut)
    {
        if (arSelf.varType.GetRawType() == TypeInfo::kObject) {
            Object* pObj = arSelf.AsObjectReference().get();
            if (pObj && BSScript_Object_pHandlePolicy->IsType(0x40, pObj->GetHandle())) {
                Object* pObj2 = arSelf.AsObjectReference().get();
                if (pObj2) {
                    VMRefHandle h;
                    VMRefHandle* p = GetRefFromHandle(&h, pObj2->GetHandle());
                    arOut = *reinterpret_cast<const GameScript::RefrOrInventoryObj*>(p);
                }
            }
        }
        return arOut.pRef != 0 || GameScript::IsInContainer(arOut);
    }
    static __forceinline GameScript::RefrOrInventoryObj* Ptr(StorageType& arVal) { return &arVal; }
};


template <class BaseT, class RetT, class P1, class P2>
class NativeFunction2 {
public:
    struct DummyStruct {};
    typedef RetT (*StubType)(IVirtualMachine*, unsigned int, typename StubBaseTrait<BaseT>::PtrType, P1, P2);

    template <class R, class A1, class A2, bool IsStatic, class D>
    struct StubHandler;

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, false, D> {
        static bool CallStub(Variable& arSelf, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            bool bResult = true;
            typename SelfUnpacker<BaseT>::StorageType self;
            if (SelfUnpacker<BaseT>::Unpack(arSelf, *apVM, self)) {
                arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, SelfUnpacker<BaseT>::Ptr(self), p1, p2), *apVM);
            } else {
                bResult = false;
            }
            return bResult;
        }
    };

    template <class R, class A1, class A2, class D>
    struct StubHandler<R, A1, A2, true, D> {
        static bool CallStub(Variable&, StubType apStub, A1 p1, A2 p2, Internal::VirtualMachine* apVM, unsigned int auiStackID, Variable& arRetValue)
        {
            arRetValue = TypeTraits<R>::PackToVariable(apStub(apVM, auiStackID, 0, p1, p2), *apVM);
            return true;
        }
    };
};

template bool NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::StubHandler<bool, TESObjectREFR *, BSFixedString const &, false, NativeFunction2<BSScript::Object, bool, TESObjectREFR *, BSFixedString const &>::DummyStruct>::CallStub(Variable&, bool (*)(IVirtualMachine*, unsigned int, BSScript::Object*, TESObjectREFR *, BSFixedString const &), TESObjectREFR *, BSFixedString const &, Internal::VirtualMachine*, unsigned int, Variable&);


} // namespace BSScript
}   // namespace f4m_1413e2fe0

// @f4 0x1413e33a0
// BSScript::TypeTraits<BSScript::ArrayWrapper<BSScript::Variable> >::GetFromStackFrame   bsscripttypetraitsarray.inl:47
namespace f4m_1413e33b0 {
namespace BSScript
{
    struct TypeInfo
    {
        enum RawType
        {
            kNone = 0,
            kVar = 6,
            kArrayOffset = 10
        };

        union
        {
            uint32_t rawType;
            uint64_t data;
        };

        TypeInfo() { data = 0; }
        explicit TypeInfo(uint32_t type)
        {
            data = 0;
            rawType = type;
        }
        TypeInfo(const TypeInfo& other) { data = other.data; }

        TypeInfo ArrayType() const
        {
            TypeInfo result(*this);
            result.rawType += kArrayOffset;
            return result;
        }

        bool operator==(const TypeInfo& other) const { return data == other.data; }
    };

    class Variable;
}

void BSScript_Variable_Cleanup(BSScript::Variable* var);
void BSScript_Variable_Assign(BSScript::Variable* dst, const BSScript::Variable* src);

namespace BSScript
{
    class Variable
    {
    public:
        TypeInfo type;
        uint64_t value;

        Variable() : type(TypeInfo::kNone), value(0) {}
        static TypeInfo VarArrayType() { return TypeInfo(TypeInfo::kVar).ArrayType(); }

        Variable(const Variable& other) : type(TypeInfo::kNone), value(0) { BSScript_Variable_Assign(this, &other); }
        // An empty (none) array of the given element type.
        explicit Variable(const TypeInfo& elementType) : type(TypeInfo::kNone), value(0) { SetNoneArray(elementType.ArrayType()); }
        // A copy of src when it holds a Var[] array, otherwise an empty Var[] array.
        explicit Variable(const Variable* src) : type(TypeInfo::kNone), value(0)
        {
            if (VarArrayType() == src->type)
                *this = *src;
            else
                SetNoneArray(VarArrayType());
        }
        ~Variable() { BSScript_Variable_Cleanup(this); }

        Variable& operator=(const Variable& other)
        {
            BSScript_Variable_Assign(this, &other);
            return *this;
        }

        void SetNoneArray(const TypeInfo& arrayType)
        {
            Variable old;
            old.type = type;
            old.value = value;
            value = 0;
            type = arrayType;
        }
    };

    struct Stack;

    struct StackFrame
    {
        Stack* parent;
        uint64_t unk08;
        uint64_t unk10;
        uint64_t unk18;
        uint64_t unk20;
        uint64_t unk28;
        uint64_t unk30;
        uint32_t size;
    };
}

BSScript::Variable* BSScript_Stack_GetStackFrameVariable(BSScript::Stack* stack, const BSScript::StackFrame* frame, uint32_t index, uint32_t pageHint);

// Reads argument index of a native call frame as a Var[] array; empty when the argument is missing.
BSScript::Variable BSScript_TypeTraits_GetFromStackFrame(const BSScript::StackFrame* frame, uint32_t index, uint32_t pageHint)
{
    return index < frame->size ? BSScript::Variable(BSScript_Stack_GetStackFrameVariable(frame->parent, frame, index, pageHint))
                               : BSScript::Variable(BSScript::TypeInfo(BSScript::TypeInfo::kVar));
}
}   // namespace f4m_1413e33b0

// @f4 0x1413e34e0
// BSScript::TypeTraits<BSScript::Variable>::GetFromStackFrame   bsscripttypetraits.h:173
namespace f4m_1413e34f0 {
namespace BSScript {

class Stack;
class StackFrame;
class IVirtualMachine;

class TypeInfo {
public:
    union {
        uint64_t uiRawType;
        uint32_t eType;
    };

    TypeInfo() : uiRawType(0) {
        eType = 0;
    }
};

class Variable {
public:
    TypeInfo VarType;
    uint64_t uiValue;

    Variable() : VarType(), uiValue(0) {}

    Variable(Variable&& arOther) : VarType(), uiValue(0) {
        std::swap(arOther.VarType, VarType);
        std::swap(arOther.uiValue, uiValue);
    }

    ~Variable() {
        Cleanup();
    }

    Variable AsVar() const;

private:
    void Cleanup();
};

class Stack {
public:
    Variable& GetStackFrameVariable(const StackFrame* apFrame, unsigned int auiIndex, unsigned int auiPageHint);
};

class StackFrame {
public:
    Stack& rkParent;
    StackFrame* pPreviousFrame;
    void* pOwningFunction;
    void* pOwningObjectType;
    unsigned int uiIP;
    Variable kSelf;
    unsigned int uiSize;
    bool bInstructionsValid;
};

class IVirtualMachine {
public:
    virtual ~IVirtualMachine();
    uint32_t uiRefCount;
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<Variable> {
    static Variable GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM);
};

inline Variable UnpackVariable(const Variable& arVar, IVirtualMachine&) {
    return arVar.AsVar();
}

// src: PC_PDB_2019 0x1413e34f0
Variable TypeTraits<Variable>::GetFromStackFrame(const StackFrame& aFrame, unsigned int auiIndex, unsigned int auiPageHint, IVirtualMachine& arVM) {
    return (auiIndex < aFrame.uiSize)
        ? UnpackVariable(aFrame.rkParent.GetStackFrameVariable(&aFrame, auiIndex, auiPageHint), arVM)
        : Variable();
}

}
}   // namespace f4m_1413e34f0

// @f4 0x1413e3f00
// BSScript::NativeFunction2<BSScript::Object,void,BSFixedString const &,BSScript::Variable>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e3f10 {
class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern void QEmptyString_2_destroy_empty();

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    static const BSFixedString& QEmptyString()
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    void* pData;
};

namespace BSScript
{
    class Object;
    class Stack;
    class IVirtualMachine;
    class StackFrame;

    namespace Internal
    {
        class VirtualMachine;
    }

    union TypeData
    {
        void* pComplexTypeInfo;
        uint32_t eRawType;
    };

    struct TypeInfo
    {
        TypeData uData;

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = 0;
        }
    };

    class Variable
    {
    public:
        TypeInfo VarType;
        uint64_t uiValue;

        Variable() : uiValue(0) {}

        Variable(const Variable& arOther) : uiValue(0)
        {
            Assign(arOther);
        }

        Variable(Variable&& arOther)
        {
            std::swap(arOther.VarType, VarType);
            uint64_t uiOtherVal = arOther.uiValue;
            arOther.uiValue = 0;
            uiValue = uiOtherVal;
        }

        ~Variable()
        {
            Cleanup();
        }

        const BSFixedString& AsStringReference() const;
        Variable AsVar() const;

    private:
        void Cleanup();
        void Assign(const Variable& arOther);
    };

    class Stack
    {
    public:
        uint32_t GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;
        StackFrame* pPreviousFrame;
        void* pOwningFunction;
        void* pOwningObjectType;
        uint32_t uiIP;
        Variable kSelf;
        uint32_t uiSize;
        bool bInstructionsValid;
    };

    template <typename TBase, typename TRet, typename TArg1, typename TArg2>
    class NativeFunction2
    {
    public:
        struct DummyStruct {};

        typedef TRet(__cdecl* StubFunc)(IVirtualMachine*, uint32_t, TBase*, TArg1, TArg2);

        template <typename R, typename A1, typename A2, int N, typename TDummy>
        struct StubHandler
        {
            static bool CallStub(Variable& arSelf, StubFunc apStub, A1 aArg1, A2 aArg2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arRetVal);
        };

        uint8_t pad08[0x48];
        StubFunc pStub;

        virtual bool MarshallAndDispatch_1413e3f10(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;
    };

    template <typename T>
    T UnpackValue(const Variable& arVar);

    template <>
    inline const BSFixedString& UnpackValue<const BSFixedString&>(const Variable& arVar)
    {
        return arVar.AsStringReference();
    }

    template <>
    inline Variable UnpackValue<Variable>(const Variable& arVar)
    {
        return arVar.AsVar();
    }

    // src: PC_PDB_2019 0x1413e3f10
    template <>
    bool NativeFunction2<Object, void, const BSFixedString&, Variable>::MarshallAndDispatch_1413e3f10(
        Variable& arSelf,
        Internal::VirtualMachine& arVM,
        uint32_t auiStackID,
        Variable& arRetVal,
        const StackFrame& arStackFrame) const
    {
        uint32_t uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
        const BSFixedString& rArg1 = (arStackFrame.uiSize > 0)
            ? UnpackValue<const BSFixedString&>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage))
            : BSFixedString::QEmptyString();
        Variable kArg2 = (arStackFrame.uiSize > 1)
            ? UnpackValue<Variable>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage))
            : Variable();
        return StubHandler<void, const BSFixedString&, Variable, 0, DummyStruct>::CallStub(
            arSelf, pStub, rArg1, kArg2, &arVM, auiStackID, arRetVal);
    }
}
}   // namespace f4m_1413e3f10

// @f4 0x1413e47b0
// BSScript::NativeFunction2<BSScript::Object,bool,BSFixedString const &,BSScript::Variable>::MarshallAndDispatch   bsscriptnativefunctionimpl.inl:149
namespace f4m_1413e47c0 {
class BSFixedString;
extern BSFixedString DAT_1458d4170;
extern uint32_t DAT_1458d4178;
extern void QEmptyString_2_destroy_empty();

class BSFixedString
{
public:
    BSFixedString(const char* apString);
    ~BSFixedString();

    static const BSFixedString& QEmptyString()
    {
        if ((DAT_1458d4178 & 1) == 0)
        {
            DAT_1458d4178 |= 1;
            new (&DAT_1458d4170) BSFixedString("");
            atexit(QEmptyString_2_destroy_empty);
        }
        return DAT_1458d4170;
    }

    void* pData;
};

namespace BSScript
{
    class Object;
    class Stack;
    class IVirtualMachine;
    class StackFrame;

    namespace Internal
    {
        class VirtualMachine;
    }

    union TypeData
    {
        void* pComplexTypeInfo;
        uint32_t eRawType;
    };

    struct TypeInfo
    {
        TypeData uData;

        TypeInfo()
        {
            uData.pComplexTypeInfo = 0;
            uData.eRawType = 0;
        }
    };

    class Variable
    {
    public:
        TypeInfo VarType;
        uint64_t uiValue;

        Variable() : uiValue(0) {}

        Variable(const Variable& arOther) : uiValue(0)
        {
            Assign(arOther);
        }

        Variable(Variable&& arOther)
        {
            std::swap(arOther.VarType, VarType);
            uint64_t uiOtherVal = arOther.uiValue;
            arOther.uiValue = 0;
            uiValue = uiOtherVal;
        }

        ~Variable()
        {
            Cleanup();
        }

        const BSFixedString& AsStringReference() const;
        Variable AsVar() const;

    private:
        void Cleanup();
        void Assign(const Variable& arOther);
    };

    class Stack
    {
    public:
        uint32_t GetPageForFrame(const StackFrame* apFrame) const;
        Variable& GetStackFrameVariable(const StackFrame* apFrame, uint32_t auiIndex, uint32_t auiPageHint);
    };

    class StackFrame
    {
    public:
        Stack& rkParent;
        StackFrame* pPreviousFrame;
        void* pOwningFunction;
        void* pOwningObjectType;
        uint32_t uiIP;
        Variable kSelf;
        uint32_t uiSize;
        bool bInstructionsValid;
    };

    template <typename TBase, typename TRet, typename TArg1, typename TArg2>
    class NativeFunction2
    {
    public:
        struct DummyStruct {};

        typedef TRet(__cdecl* StubFunc)(IVirtualMachine*, uint32_t, TBase*, TArg1, TArg2);

        template <typename R, typename A1, typename A2, int N, typename TDummy>
        struct StubHandler
        {
            static bool CallStub(Variable& arSelf, StubFunc apStub, A1 aArg1, A2 aArg2, Internal::VirtualMachine* apVM, uint32_t auiStackID, Variable& arRetVal);
        };

        uint8_t pad08[0x48];
        StubFunc pStub;

        virtual bool MarshallAndDispatch(Variable& arSelf, Internal::VirtualMachine& arVM, uint32_t auiStackID, Variable& arRetVal, const StackFrame& arStackFrame) const;
    };

    template <typename T>
    T UnpackValue(const Variable& arVar);

    template <>
    inline const BSFixedString& UnpackValue<const BSFixedString&>(const Variable& arVar)
    {
        return arVar.AsStringReference();
    }

    template <>
    inline Variable UnpackValue<Variable>(const Variable& arVar)
    {
        return arVar.AsVar();
    }

    // src: PC_PDB_2019 0x1413e47c0
    template <>
    bool NativeFunction2<Object, bool, const BSFixedString&, Variable>::MarshallAndDispatch(
        Variable& arSelf,
        Internal::VirtualMachine& arVM,
        uint32_t auiStackID,
        Variable& arRetVal,
        const StackFrame& arStackFrame) const
    {
        uint32_t uiPage = arStackFrame.rkParent.GetPageForFrame(&arStackFrame);
        const BSFixedString& rArg1 = (arStackFrame.uiSize > 0)
            ? UnpackValue<const BSFixedString&>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 0, uiPage))
            : BSFixedString::QEmptyString();
        Variable kArg2 = (arStackFrame.uiSize > 1)
            ? UnpackValue<Variable>(arStackFrame.rkParent.GetStackFrameVariable(&arStackFrame, 1, uiPage))
            : Variable();
        return StubHandler<bool, const BSFixedString&, Variable, 0, DummyStruct>::CallStub(
            arSelf, pStub, rArg1, kArg2, &arVM, auiStackID, arRetVal);
    }
}
}   // namespace f4m_1413e47c0

// @f4 0x1413e5270
// BSScript::TypeTraits<BSTSmartPointer<BSScript::Object,BSTSmartPointerIntrusiveRefCount> >::QTypeInfo   bsscripttypetraitsobject.inl:180
namespace f4m_1413e5280 {
struct BSTSmartPointerIntrusiveRefCount {};
struct BSFixedString { const char* data; };
extern BSFixedString sBaseObjectNameC;

namespace BSScript {

class ObjectTypeInfo
{
public:
    virtual ~ObjectTypeInfo();
    volatile long refCount;     // 0x08
};

}

template <class T, class Policy>
class BSTSmartPointer
{
public:
    BSTSmartPointer() : pObject(0) {}
    ~BSTSmartPointer() throw()
    {
        T* p = pObject;
        if (p)
        {
            if ((_InterlockedDecrement(&p->refCount)) == 0)
                delete p;
        }
    }
    T* pObject;
};

namespace BSScript {

class TypeInfo
{
public:
    TypeInfo() { uData.raw = 0; }
    explicit TypeInfo(uint32_t t) { uData.raw = 0; uData.type = t; }
    TypeInfo(const BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspObject, bool abIsArray) throw();

    union
    {
        uint64_t raw;
        uint32_t type;
    } uData;
};

class IVirtualMachine
{
public:
    virtual ~IVirtualMachine();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual bool GetScriptObjectType(const BSFixedString& asObjectName, BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount>& aspObjectType);
};

template <class T>
struct TypeTraits;

template <>
struct TypeTraits<BSTSmartPointer<class Object, BSTSmartPointerIntrusiveRefCount> >
{
    static TypeInfo QTypeInfo(IVirtualMachine& arVM);
};

// src: PC_PDB_2019 0x1413e5280
TypeInfo TypeTraits<BSTSmartPointer<Object, BSTSmartPointerIntrusiveRefCount> >::QTypeInfo(IVirtualMachine& arVM)
{
    BSTSmartPointer<ObjectTypeInfo, BSTSmartPointerIntrusiveRefCount> pobjType;
    return arVM.GetScriptObjectType(sBaseObjectNameC, pobjType) ? TypeInfo(pobjType, false) : TypeInfo(1);
}

}
}   // namespace f4m_1413e5280
