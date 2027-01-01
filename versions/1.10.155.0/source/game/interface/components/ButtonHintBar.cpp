#include "f4_common.h"
#include "BSTArray.h"
#include <intrin.h>
#include <new>
#include "BSFixedString.h"

// @f4 0x140a013d0
// ButtonHintBar::ButtonHintBar   buttonhintbar.cpp:39
namespace f4m_140a013e0 {
struct Object
{
	void** pVtable;
	char pad08[0x48];
	void** pVtable50;
	char pad58[0x58];
	unsigned __int64 ub0;
	unsigned int ub8;
	char padbc[0x14];
	unsigned short ud0;
};
extern void* DAT_142d13268[];
void BSGFxShaderFXTarget_ctor(Object* apThis);
extern void* DAT_142d13280[];

Object* ButtonHintBar_ctor(Object* apThis)
{
	BSGFxShaderFXTarget_ctor(apThis);
	apThis->pVtable = DAT_142d13268;
	apThis->pVtable50 = DAT_142d13280;
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->ud0 = 0;
	return apThis;
}
}   // namespace f4m_140a013e0

// @f4 0x140a01500
// ButtonHintBar::SetIsTopButtonBar   buttonhintbar.cpp:63
namespace f4m_140a01510 {
// src: reasoned name. An object with an active flag at +0xd0 and a requested state at +0xd1.
class SwitchedObject {
public:
    void nsButtonBarMenu_SetButtonHintData();  // switches on
    void nsButtonBarMenu_HideButtons();  // switches off
    void ButtonHintBar_SetIsTopButtonBar(bool on);

    char unk00[0xd0];
    bool active;     // d0
    bool requested;  // d1
};

// Records the requested state and, while active, switches on or off accordingly.
void SwitchedObject::ButtonHintBar_SetIsTopButtonBar(bool on)
{
    requested = on;
    if (active) {
        if (on) {
            nsButtonBarMenu_SetButtonHintData();
        } else {
            nsButtonBarMenu_HideButtons();
        }
    }
}
}   // namespace f4m_140a01510

// @f4 0x140a01530
// ButtonHintBar::Redirect_SetButtonHintData   buttonhintbar.cpp:48
namespace f4m_140a01540 {
// src: reasoned name. What arrives: a value at +0x20.
struct ArrivedEvent {
    char unk00[0x20];
    void* value;  // 20
};

// src: reasoned name. An object with a part at +0xb0 and a mode byte at +0xd1.
struct TwoWayUpdater {
    char unk00[0xb0];
    char part[0x21];  // B0
    bool alternate;   // D1
};

void GFx_Value_op_assign(void* part, void* value);  // updates the part
void nsButtonBarMenu_SetButtonHintData(TwoWayUpdater* updater);   // the alternate step
void nsButtonBarMenu_HideButtons(TwoWayUpdater* updater);   // the normal step

// src: reasoned name. Updates the part with the event's value, then runs the alternate or the normal step.
void ButtonHintBar_Redirect_SetButtonHintData(TwoWayUpdater* updater, const ArrivedEvent* event)
{
    GFx_Value_op_assign(updater->part, event->value);
    if (updater->alternate) {
        nsButtonBarMenu_SetButtonHintData(updater);
    } else {
        nsButtonBarMenu_HideButtons(updater);
    }
}
}   // namespace f4m_140a01540

// @f4 0x140a01580
// <lambda_bb21bc51c54e1b4be944b29c0265fdea>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a01590 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd0;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_bb21bc51_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd0->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a01590

// @f4 0x140a01600
// <lambda_ef3cb788ce462a44ada8aa9fbb513882>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140a01610 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry_2(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_ef3cb788_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_140a01610

// @f4 0x140a01690
// <lambda_288d2e189d64063af059aec1c7b9ee3e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a016a0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140a016a0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140a016a0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140a016a0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140a016a0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_288d2e18_op_call(void* context, Entry140a016a0** item)
{
    EntryManager140a016a0* manager = DAT_1438ccfd0;
    Entry140a016a0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140a016a0

// @f4 0x140a016e0
// <lambda_288d2e189d64063af059aec1c7b9ee3e>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a016f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_288d2e18(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140a016f0

// @f4 0x140a01760
// <lambda_14eecfb36e3a244466c7804b74cbc626>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140a01770 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_14eecfb3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140a01770

// @f4 0x140a01780
// <lambda_14eecfb36e3a244466c7804b74cbc626>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140a01790 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* manager, void* object);

// Hands the object to the global manager and reports success.
bool lambda_14eecfb3(void* object) {
    BSResource_EntryDB_Force(DAT_1438ccfd8, object);
    return true;
}
}   // namespace f4m_140a01790

// @f4 0x140a017b0
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::Add<BSTFunction<ButtonHintBar> *>   bstarray.inl:629
namespace f4m_140a017c0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140a017c0

// @f4 0x140a01940
// BSTFunction<ButtonHintBar>::BSTFunction<ButtonHintBar>   bsgfxfunctionhandler.h:88
namespace f4m_140a01950 {
class BSGFxShaderFXTarget
{
public:
    virtual ~BSGFxShaderFXTarget();

    void* objectInterface;
    uint32_t type;
    uint64_t value;
    uint64_t extra;
};

class UsesBSGFXFunctionHandler
{
public:
    void* handlers[5];
};

class ButtonHintBar : public BSGFxShaderFXTarget, public UsesBSGFXFunctionHandler
{
public:
};

typedef void (ButtonHintBar::*ButtonHintBarCallback)(const void* params);

extern const void* DAT_142d132b8[];

void* BSGFxFunctionBase_ctor(void* self, UsesBSGFXFunctionHandler* handler, const char* name, void* target);

struct ButtonHintBarFunction
{
    const void* const* vtable;
    void* handler;
    void* name;
    void* owner;
    ButtonHintBarCallback callback;
    ButtonHintBar* object;
};

// Constructor of BSTFunction<ButtonHintBar>: builds the BSGFxFunctionBase part, then stores the bound
// member function and its object.
ButtonHintBarFunction* BSTFunction_ButtonHintBar(ButtonHintBarFunction* self, ButtonHintBar* bar, const ButtonHintBarCallback& method, const char* functionName, void* target)  // src: RTTI
{
    BSGFxFunctionBase_ctor(self, bar, functionName, target);
    self->vtable = DAT_142d132b8;
    self->callback = method;
    self->object = bar;
    return self;
}
}   // namespace f4m_140a01950

// @f4 0x140a01a00
// ButtonHintBar::~ButtonHintBar
namespace f4m_140a01a10 {
struct GFxValue;
struct ObjectInterface { void Value_ObjectInterface_ObjectRelease(GFxValue*, void*); };
struct GFxValue {
    ObjectInterface* objectInterface; unsigned int type; char pad[4]; void* data;
    void Release() {
        if (static_cast<unsigned char>(type >> 6) & 1) {
            objectInterface->Value_ObjectInterface_ObjectRelease(this, data);
            objectInterface = 0;
        }
        type = 0;
    }
};
struct Menu {
    char pad[0xb0]; GFxValue value;
    void BSGFxShaderFXTarget_dtor();
    void ButtonHintBar_dtor();
};
void Menu::ButtonHintBar_dtor() {
    value.Release();
    BSGFxShaderFXTarget_dtor();
}
}   // namespace f4m_140a01a10

// @f4 0x140a01a50
// Scaleform::GFx::Value::~Value   gfx_player.h:851
namespace f4m_140a01a60 {
void Value_ObjectInterface_ObjectRelease(void* manager, void* value, void* data);  // releases a managed value

// src: reasoned name (a Scaleform GFx::Value-like holder: its manager, a type word and its data). The type's bit 6
// marks a managed value.
struct ManagedValue {
    void* manager;  // 00
    uint32_t type;  // 08
    char unk0C[4];
    void* data;     // 10

    bool IsManaged() const { return (type >> 6) & 1; }
};

// src: reasoned name. Releases the value if it is managed, then makes it undefined.
void GFx_Value_dtor(ManagedValue* value)
{
    if (value->IsManaged()) {
        Value_ObjectInterface_ObjectRelease(value->manager, value, value->data);
        value->manager = 0;
    }
    value->type = 0;
}
}   // namespace f4m_140a01a60

// @f4 0x140a01a90
// Scaleform::GFx::Value::operator=   gfx_player.h:857
namespace f4m_140a01aa0 {
namespace Scaleform {
namespace GFx {

// A value passed between the game and its Scaleform movies.  src: modding community (Buffout 4 PDB)
class Value {
public:
    enum ValueType {
        VT_Undefined = 0,
        VT_Null = 1,
        VT_Boolean = 2,
        VT_Int = 3,
        VT_UInt = 4,
        VT_Number = 5,
        VT_String = 6,
        VT_DisplayObject = 10,
        VTC_ManagedBit = 0x40,
        VTC_ConvertBit = 0x80,
        VTC_TypeMask = VTC_ConvertBit | 0x0F
    };

    // The movie side of a managed value.  src: modding community (Buffout 4 PDB)
    class ObjectInterface {
    public:
        // Scaleform::GFx::Value::ObjectInterface::SetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_SetMember(void* data, const char* name, const Value& value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::GetMember  // src: modding community (Buffout 4 PDB)
        bool Value_ObjectInterface_GetMember(void* data, const char* name, Value* value, bool isDisplayObject);
        // Scaleform::GFx::Value::ObjectInterface::ObjectAddRef  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectAddRef(Value* value, void* data);
        // Scaleform::GFx::Value::ObjectInterface::ObjectRelease  // src: modding community (Buffout 4 PDB)
        void Value_ObjectInterface_ObjectRelease(Value* value, void* data);
    };

    union ValueUnion {
        int32_t IValue;
        uint32_t UIValue;
        double NValue;
        bool BValue;
        const char* pString;
        const char** pStringManaged;
        void* pData;
    };

    Value() : pObjectInterface(0), Type(VT_Undefined) {}
    Value(bool v) : pObjectInterface(0), Type(VT_Boolean) { mValue.BValue = v; }
    Value(int32_t v) : pObjectInterface(0), Type(VT_Int) { mValue.IValue = v; }
    Value(uint32_t v) : pObjectInterface(0), Type(VT_UInt) { mValue.UIValue = v; }
    Value(double v) : pObjectInterface(0), Type(VT_Number) { mValue.NValue = v; }

    ~Value()
    {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = VT_Undefined;
    }

    bool IsManagedValue() const { return (Type & VTC_ManagedBit) != 0; }
    bool IsDisplayObject() const { return (Type & VTC_TypeMask) == VT_DisplayObject; }
    const char* GetString() const { return IsManagedValue() ? *mValue.pStringManaged : mValue.pString; }

    void AcquireManagedValue(const Value& src)
    {
        pObjectInterface = src.pObjectInterface;
        pObjectInterface->Value_ObjectInterface_ObjectAddRef(this, mValue.pData);
    }
    void ReleaseManagedValue()
    {
        pObjectInterface->Value_ObjectInterface_ObjectRelease(this, mValue.pData);
        pObjectInterface = 0;
    }

    bool SetMember(const char* name, const Value& value)
    {
        return pObjectInterface->Value_ObjectInterface_SetMember(mValue.pData, name, value, IsDisplayObject());
    }
    bool GetMember(const char* name, Value* value) const
    {
        return pObjectInterface->Value_ObjectInterface_GetMember(mValue.pData, name, value, IsDisplayObject());
    }

    // Scaleform::GFx::Value::operator=  // src: modding community (Buffout 4 PDB)
    Value& GFx_Value_op_assign(const Value& src);

    ObjectInterface* pObjectInterface;
    ValueType Type;
    ValueUnion mValue;
    uint64_t DataAux;  // src: reasoned (copied at +0x18)
};

}  // namespace GFx
}  // namespace Scaleform

// Copies a value; a managed value takes a reference.  src: modding community (Buffout 4 PDB)
Scaleform::GFx::Value& Scaleform::GFx::Value::GFx_Value_op_assign(const Value& src)
{
    if (this != &src) {
        if (IsManagedValue()) {
            ReleaseManagedValue();
        }
        Type = src.Type;
        mValue = src.mValue;
        DataAux = src.DataAux;
        if (src.IsManagedValue()) {
            AcquireManagedValue(src);
        }
    }
    return *this;
}
}   // namespace f4m_140a01aa0

// @f4 0x140a01b20
// BSTFunction<ButtonHintBar>::`scalar deleting destructor'
namespace f4m_140a01b30 {
extern const void* const DAT_142d132b8[];
void BSGFxFunctionBase_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI BSTFunctionOfButtonHintBar; REASONED destroys the object and conditionally releases its storage.
void* DeleteBSTFunctionOfButtonHintBar(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d132b8;
    BSGFxFunctionBase_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140a01b30

// @f4 0x140a01b80
// ButtonHintBar::`scalar deleting destructor'
namespace f4m_140a01b90 {
struct Object_140a04fa0;

extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct SubObject_140a01b90
{
    void* unk00;     
    uint32_t flags;  
    uint32_t unk0c;  
    void* unk10;     
};

struct Object_140a01b90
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
    uint64_t unk0A0; 
    uint64_t unk0A8; 
    SubObject_140a01b90 subobject; 
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, Object_140a01b90* object, int mode);
void Value_ObjectInterface_ObjectRelease(void* target, SubObject_140a01b90* sub, void* context);
void BSGFxShaderFXTarget_dtor(Object_140a04fa0*);

void* ButtonHintBar_scalar_deleting_destructor(Object_140a01b90* object, uint32_t flags)
{
    SubObject_140a01b90* sub = &object->subobject;
    uint32_t state = sub->flags;

    if (((uint8_t)(state >> 6) & 1) != 0)
    {
        Value_ObjectInterface_ObjectRelease(sub->unk00, sub, sub->unk10);
        sub->unk00 = 0;
    }

    sub->flags = 0;
    BSGFxShaderFXTarget_dtor((Object_140a04fa0*)object);

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140a01b90

// @f4 0x140a01c40
// BSTArray<std::unique_ptr<BSGFxFunctionBase,std::default_delete<BSGFxFunctionBase> >,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140a01c50 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140a01c50

// @f4 0x140a01c90
// BSTFunction<ButtonHintBar>::CallFlashFunction   bsgfxfunctionhandler.h:98
namespace f4m_140a01ca0 {
// src: reasoned name. A bound member call: the function at +0x20, the object at +0x30 and its adjustment at +0x28.
struct BoundMemberCall {
    char unk00[0x20];
    void (*function)(void* object);  // 20
    int32_t adjustment;              // 28
    char unk2C[4];                   // 2C
    char* object;                    // 30
};

// src: reasoned name (one instance of a delegate template). Calls the bound function on the adjusted object.
void BSTFunction_CallFlashFunction(BoundMemberCall* call)
{
    call->function(call->object + call->adjustment);
}
}   // namespace f4m_140a01ca0

// @f4 0x140a01ca0
// Scaleform::GFx::Value::IsManagedValue   gfx_player.h:1375
namespace f4m_140a01cb0 {
struct Object_140a01cb0
{
    uint32_t GFx_Value_IsManagedValue() const;

    uint8_t unk00[0x8];
    uint32_t unkBits : 6; // 0x08
    uint32_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_140a01cb0::GFx_Value_IsManagedValue() const
{
    return flag;
}
}   // namespace f4m_140a01cb0

// @f4 0x140a01cb0
// ButtonHintBar::QIsTopButtonBar   buttonhintbar.h:38
namespace f4m_140a01cc0 {
// src: reasoned name. An object with a uint8_t field at +0xd1.
struct FieldHolder_u8_d1 {
    char unk00[0xd1];
    uint8_t field;  // d1
};

// src: reasoned name (one instance of a field getter). Returns the field.
uint8_t ButtonHintBar_QIsTopButtonBar(const FieldHolder_u8_d1* holder)
{
    return holder->field;
}
}   // namespace f4m_140a01cc0

// @f4 0x140a01cc0
// Scaleform::GFx::Value::ReleaseManagedValue   gfx_player.h:1396
namespace f4m_140a01cd0 {
// src: reasoned name. The fields this function touches.
struct Record_140a01cd0 {
    void* handle;  // 0
    char unk8[0x8];
    void* context;  // 10
};

void Value_ObjectInterface_ObjectRelease(void* handle, Record_140a01cd0* record, void* context);  // closes the handle

// src: reasoned name. Closes the handle with the record and its context, then forgets it.
void GFx_Value_ReleaseManagedValue(Record_140a01cd0* record)
{
    Value_ObjectInterface_ObjectRelease(record->handle, record, record->context);
    record->handle = 0;
}
}   // namespace f4m_140a01cd0

// @f4 0x142a77780
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a77790 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a77790

// @f4 0x142a777b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a777c0 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a777c0

// @f4 0x142a777c0
// `dynamic initializer for 'Scaleform::Render::Matrix3x4<float>::Identity''   bsresourceentrydb.h:534
namespace f4m_142a777d0 {
extern float Render_Matrix3x4_Identity[3][4];

// src: reasoned name (static initializer: zero a global 3x4 float matrix, then set its diagonal to 1)
void InitIdentityMatrix_142a777d0()
{
    for (int row = 0; row < 3; ++row)
        for (int col = 0; col < 4; ++col)
            Render_Matrix3x4_Identity[row][col] = 0.0f;
    Render_Matrix3x4_Identity[0][0] = 1.0f;
    Render_Matrix3x4_Identity[1][1] = 1.0f;
    Render_Matrix3x4_Identity[2][2] = 1.0f;
}
}   // namespace f4m_142a777d0

// @f4 0x142a77810
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a77820 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue;

void init_MaxKeyValue()
{
    atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_142a77820

// @f4 0x142a77820
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a77830 {
void atexit_f(void* object);
extern char destroy_MaxKeyValue_2;

void init_MaxKeyValue_2()
{
    atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a77830

// @f4 0x142a77830
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a77840 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a77840

// @f4 0x142bc7ae0
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bc7af0 {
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
void DestroyNiPtrArray_142bc7af0() {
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
}   // namespace f4m_142bc7af0

// @f4 0x142bc7b40
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bc7b50 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bc7b50

// @f4 0x142bc7b50
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bc7b60 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bc7b60
