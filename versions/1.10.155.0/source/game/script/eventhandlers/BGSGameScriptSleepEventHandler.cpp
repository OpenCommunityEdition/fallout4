#include "f4_common.h"
#include <stdint.h>
#include <intrin.h>
#include <algorithm>
#include "BSTArray.h"
#include "BSSpinLock.h"

// @f4 0x141353b50
// GameScript::SleepEventHandler::SleepEventHandler   bgsgamescriptsleepeventhandler.cpp:35
namespace f4m_141353b60 {
void Internal_BroadcastEventManager_ctor(void* p);

extern void* DAT_145add090;
extern void* DAT_1458d3308;
extern char DAT_142d91108[];
extern char DAT_142d91120[];

struct IVirtualMachine
{
    virtual void Destroy(int) = 0;
    long refCount;
};

struct BSTSmartPointer
{
    IVirtualMachine* ptr;

    BSTSmartPointer& operator=(const BSTSmartPointer& rhs)
    {
        IVirtualMachine* old = ptr;
        IVirtualMachine* neu = rhs.ptr;
        if (neu != old)
        {
            if (neu)
            {
                _InterlockedIncrement(&neu->refCount);
            }
            ptr = neu;
            if (old)
            {
                if (_InterlockedDecrement(&old->refCount) == 0)
                {
                    old->Destroy(1);
                }
            }
        }
        return *this;
    }
};

struct SleepEventHandler
{
    void* vt0;
    void* vt8;
    void* pad;
    BSTSmartPointer spVM;
    uint8_t eventManager[0x20];
};

void* GameScript_SleepEventHandler_ctor(SleepEventHandler* self)
{
    void* p = (uint8_t*)self + 0x10;
    DAT_145add090 = p ? (void*)((uint8_t*)p - 0x10) : 0;

    self->vt0 = (void*)DAT_142d91108;
    (&self->vt8)[0] = (void*)DAT_142d91120;
    self->spVM.ptr = 0;
    Internal_BroadcastEventManager_ctor((uint8_t*)self + 0x20);
    self->spVM = *(BSTSmartPointer*)((uint8_t*)DAT_1458d3308 + 0xb0);
    return self;
}
}   // namespace f4m_141353b60

// @f4 0x141353bf0
// GameScript::SleepEventHandler::~SleepEventHandler   bgsgamescriptsleepeventhandler.cpp:41
namespace f4m_141353c00 {
extern "C" void BSTArray_Clear(void* self, uint8_t flag);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void* DAT_142d91108;
extern "C" void* DAT_142d91120;
extern "C" void* DAT_142d3d2f0;
extern "C" void* DAT_142d3d2d8;
extern "C" uint64_t DAT_145add090;

struct RefCounted_141353c00 {
    void** vtable;
    long refCount;
};

extern "C" void GameScript_SleepEventHandler_dtor(uint8_t* self)
{
    *reinterpret_cast<void**>(self) = &DAT_142d91108;
    *reinterpret_cast<void**>(self + 8) = &DAT_142d91120;
    BSTArray_Clear(self + 0x28, 1);
    BSTArrayBase_dtor(self + 0x38);
    BSTArrayHeapAllocator_dtor(self + 0x28);
    RefCounted_141353c00* ref = *reinterpret_cast<RefCounted_141353c00**>(self + 0x18);
    if (ref != nullptr) {
        if (_InterlockedDecrement(&ref->refCount) == 0) {
            void** vt = ref->vtable;
            reinterpret_cast<void(__fastcall*)(RefCounted_141353c00*, int)>(vt[0])(ref, 1);
        }
    }
    *reinterpret_cast<void**>(self + 8) = &DAT_142d3d2f0;
    *reinterpret_cast<void**>(self) = &DAT_142d3d2d8;
    DAT_145add090 = 0;
}
}   // namespace f4m_141353c00

// @f4 0x141353c80
// GameScript::SleepEventHandler::RegisterForAllGameEvents   bgsgamescriptsleepeventhandler.cpp:47
namespace f4m_141353c90 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void TESObjectREFR_Events_RegisterForSleepStartEvent(Object* object);
void TESObjectREFR_Events_RegisterForSleepStopEvent(uint8_t* field);

void GameScript_SleepEventHandler_RegisterForAllGameEvents(Object* object)
{
    TESObjectREFR_Events_RegisterForSleepStartEvent(object);
    TESObjectREFR_Events_RegisterForSleepStopEvent(object ? &object->unknown008 : nullptr);
}
}   // namespace f4m_141353c90

// @f4 0x141353cc0
// GameScript::SleepEventHandler::UnregisterForAllGameEvents   bgsgamescriptsleepeventhandler.cpp:54
namespace f4m_141353cd0 {
struct Object
{
    uint8_t unknown000[8];
    uint8_t unknown008;
};

void TESObjectREFR_Events_UnregisterForSleepStartEvent(Object* object);
void TESObjectREFR_Events_UnregisterForSleepStopEvent(uint8_t* field);

void GameScript_SleepEventHandler_UnregisterForAllGameEvents(Object* object)
{
    TESObjectREFR_Events_UnregisterForSleepStartEvent(object);
    TESObjectREFR_Events_UnregisterForSleepStopEvent(object ? &object->unknown008 : nullptr);
}
}   // namespace f4m_141353cd0

// @f4 0x141353d00
// GameScript::SleepEventHandler::DropAllRunningData   bgsgamescriptsleepeventhandler.cpp:61
namespace f4m_141353d10 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Internal_BroadcastEventManager_DropAllRunningData(void*);

void GameScript_SleepEventHandler_DropAllRunningData(Object* apArg1)
{
    Internal_BroadcastEventManager_DropAllRunningData(&apArg1->m20);
}
}   // namespace f4m_141353d10

// @f4 0x141353d10
// GameScript::SleepEventHandler::SaveGame   bgsgamescriptsleepeventhandler.cpp:70
namespace f4m_141353d20 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Internal_BroadcastEventManager_SaveGame(void*);

void GameScript_SleepEventHandler_SaveGame(Object* apArg1)
{
    Internal_BroadcastEventManager_SaveGame(&apArg1->m20);
}
}   // namespace f4m_141353d20

// @f4 0x141353d20
// GameScript::SleepEventHandler::LoadGame   bgsgamescriptsleepeventhandler.cpp:80
namespace f4m_141353d30 {
struct Object;

struct Member20_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x18];
	unsigned __int64 u18;
	Member20_Object k20;
};

extern char DAT_142ca18b8[];
void Internal_BroadcastEventManager_LoadGame(void*, unsigned __int64, unsigned __int64, unsigned __int64, void*, unsigned __int64);

void GameScript_SleepEventHandler_LoadGame(Object* apThis, unsigned __int64 auiArg1, unsigned __int64 auiArg2, unsigned __int64 auiArg3)
{
	Internal_BroadcastEventManager_LoadGame(&apThis->k20, auiArg1, auiArg2, auiArg3, DAT_142ca18b8, apThis->u18);
}
}   // namespace f4m_141353d30

// @f4 0x141353d50
// GameScript::SleepEventHandler::RegisterObjForEvents   bgsgamescriptsleepeventhandler.cpp:87
namespace f4m_141353d60 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Internal_BroadcastEventManager_Register(void*);

void GameScript_SleepEventHandler_RegisterObjForEvents(Object* apArg1)
{
    Internal_BroadcastEventManager_Register(&apArg1->m20);
}
}   // namespace f4m_141353d60

// @f4 0x141353d60
// GameScript::SleepEventHandler::UnregisterObjForEvents   bgsgamescriptsleepeventhandler.cpp:94
namespace f4m_141353d70 {
struct Object;

struct Object
{
    uint8_t pad0[0x20];
    unsigned char m20; // +0x20
};

void Internal_BroadcastEventManager_Unregister(void*);

void GameScript_SleepEventHandler_UnregisterObjForEvents(Object* apArg1)
{
    Internal_BroadcastEventManager_Unregister(&apArg1->m20);
}
}   // namespace f4m_141353d70

// @f4 0x141353f50
// GameScript::SleepEventHandler::DumpEventInformationToLog   bgsgamescriptsleepeventhandler.cpp:143
namespace f4m_141353f60 {
extern "C" const char DAT_142d8e0e0[];
extern "C" const char DAT_142c4bb83[];
extern "C" const char DAT_142ca18b8[];
extern "C" const void* const DAT_142d91178[];

struct BSFixedString
{
    void* data;                 
    ~BSFixedString();
};

struct Lambda_141353f60
{
    void** contextSlot;         
};

struct CachedError_141353f60
{
    const void* vtable;         
    Lambda_141353f60 lambda;    
    uint64_t strSlot;           
    uint64_t unk18;             
};

struct Local_141353f60
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    uint64_t unk20;             
    uint64_t unk28;             
    uint64_t unk30;             
    uint64_t unk38;             
    const char* message;        
    uint32_t unk48;             
};

struct TargetPart_141353f60
{
    uint64_t unk00;             
};

struct Target_141353f60
{
    uint64_t unk00;             
    uint64_t unk08;             
    uint64_t unk10;             
    uint64_t unk18;             
    TargetPart_141353f60 part;  
};

extern "C" void BSStringT_SPrintF(Local_141353f60* local, const char* source, void* context, uint64_t arg4);
extern "C" void BSScript_ICachedErrorMessage_ctor(CachedError_141353f60* cached);
extern "C" void BSFixedString_ctor(BSFixedString* str);
extern "C" void BSScript_ErrorLogger_PostCachedError(void* arg5, CachedError_141353f60* cached, uint32_t flags);
extern "C" void BSScript_ICachedErrorMessage_dtor(CachedError_141353f60* cached);
extern "C" void Internal_BroadcastEventManager_DumpEventInformationToLog(TargetPart_141353f60* part, const char* message, const char* name, uint64_t arg3, uint64_t arg4, void* arg5);

void GameScript_SleepEventHandler_DumpEventInformationToLog(Target_141353f60* object, void* context, uint64_t arg3, uint64_t arg4, void* arg5)
{
    Local_141353f60 local;
    local.message = 0;
    local.unk48 = 0;
    BSStringT_SPrintF(&local, DAT_142d8e0e0, context, arg4);

    CachedError_141353f60 cached;
    void* contextCopy = context;
    BSScript_ICachedErrorMessage_ctor(&cached);
    cached.vtable = DAT_142d91178;
    cached.lambda.contextSlot = &contextCopy;

    BSFixedString* str = reinterpret_cast<BSFixedString*>(&cached.strSlot);
    BSFixedString_ctor(str);

    BSScript_ErrorLogger_PostCachedError(arg5, &cached, 0);
    str->~BSFixedString();
    BSScript_ICachedErrorMessage_dtor(&cached);

    const char* message = local.message != 0 ? local.message : DAT_142c4bb83;
    Internal_BroadcastEventManager_DumpEventInformationToLog(&object->part, message, DAT_142ca18b8, arg3, arg4, arg5);
}
}   // namespace f4m_141353f60

// @f4 0x141354070
// <lambda_ea9bd93468855e8c3ccd3d77bfacfc33>::operator()   bgsgamescriptsleepeventhandler.cpp:105
namespace f4m_141354080 {
struct ArgsSource;
class BSScrapArrayAllocator;
template <class T, class Allocator> struct BSTArray;
namespace BSScript { struct TypeInfo; class Variable; }
bool lambda_ea9bd934_op_call(ArgsSource* arArgs, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* a2);

namespace BSScript {

struct TypeInfo {
    enum RawType { kFloat = 4 };
    RawType GetRawType() const;
    uint64_t uData;
};

class Variable {
public:
    TypeInfo type;
    uint64_t value;
    void Swap(Variable& other)
    {
        std::swap(type, other.type);
        std::swap(value, other.value);
    }
    friend bool f4m_141354080::lambda_ea9bd934_op_call(ArgsSource* arArgs, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* a2);
private:
    void Cleanup();
};

} // namespace BSScript

class BSScrapArrayAllocator {};

template <class T, class Allocator>
struct BSTArray {
    bool SetSize(uint32_t count);
    uint64_t reserved;
    T* pBuffer;
};

struct ArgsSource {
    struct ScrapHeap {
        float x;
        float y;
        void* object;
    }* heap;
    struct Buffer {
        uint64_t reserved[3];
        void* vm;
    }* buffer;
};

extern "C" void BSScript_Internal_CreateVarFromValue(BSScript::Variable* var, void* object, void* vm);

inline void MakeFloat(BSScript::Variable& var, float number, uint64_t zero)
{
    union {
        uint64_t all;
        uint32_t word;
        float number;
    } bits;
    bits.all = zero;
    bits.word = 4;
    uint64_t typeBits = bits.all;
    var.value = zero;
    var.type.uData = typeBits;
    bits.number = number;
    if (var.type.GetRawType() == BSScript::TypeInfo::kFloat)
        var.value = bits.word;
}

bool lambda_ea9bd934_op_call(ArgsSource* arArgs, BSTArray<BSScript::Variable, BSScrapArrayAllocator>* a2)
{
    a2->SetSize(3);
    BSScript::Variable var;
    uint64_t zero = 0;

    MakeFloat(var, arArgs->heap->x, zero);
    var.Swap(a2->pBuffer[0]);
    var.Cleanup();

    MakeFloat(var, arArgs->heap->y, zero);
    var.Swap(a2->pBuffer[1]);
    var.Cleanup();

    BSScript_Internal_CreateVarFromValue(&var, arArgs->heap->object, arArgs->buffer->vm);
    var.Swap(a2->pBuffer[2]);
    var.Cleanup();

    return true;
}
}   // namespace f4m_141354080

// @f4 0x141354300
// <lambda_4edbfa5e38e10c85855b60595af721ee>::operator()   bgsgamescriptsleepeventhandler.cpp:149
namespace f4m_141354310 {
class BSFixedString
{
public:
    BSFixedString& operator=(const char* a_string);
};

// Fixed 1 KB text buffer filled by a printf-style formatter.
struct FormatBuffer
{
    char        text[0x400];
    const char* result;
    int         length;

    FormatBuffer() : result(0), length(0) {}
};

void BSStringT_SPrintF_2(FormatBuffer* a_buffer, const char* a_format, ...);

// Builds the "Animation Events:" header line, prefixed by the owner's indent string.
void lambda_4edbfa5e_op_call(const char** a_prefix, BSFixedString* a_out)
{
    FormatBuffer buffer;
    BSStringT_SPrintF_2(&buffer, "%sSleep Events:", *a_prefix);
    *a_out = buffer.result ? buffer.result : "";
}
}   // namespace f4m_141354310

// @f4 0x141354370
// <lambda_5fa6222b3dc8d18aa893392e63d941c3>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141354380 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_5fa6222b_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry((char*)DAT_1438ccfd0 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_141354380

// @f4 0x1413543f0
// <lambda_8b9a51f2f913f72580c68e4173ad0ab6>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141354400 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_8b9a51f2_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141354400

// @f4 0x141354460
// BSScript::Internal::CreateVarFromValue<TESObjectREFR>   bsscripttypetraitsobject.inl:44
namespace f4m_141354470 {
// A pooled string handle.
struct BSFixedString
{
    const char* data;                // 0x00
};

// Returns the handle's text.
const char* BSFixedString_QString(const BSFixedString* string);

// A script class description, shared by reference count.
struct ObjectTypeInfo
{
    virtual ~ObjectTypeInfo();

    long refCount;                   // 0x08
    BSFixedString name;              // 0x10
};

// Holds a reference to a script class description.
struct ObjectTypeInfoPointer
{
    void Release()
    {
        ObjectTypeInfo* typeInfo = pointer;
        if (typeInfo && _InterlockedDecrement(&typeInfo->refCount) == 0)
            delete typeInfo;
    }

    ObjectTypeInfo* pointer;
};

// A script variable's type: a raw type code, or a class pointer tagged in bit 0
// when it is an array.
struct TypeInfo
{
    enum RawType
    {
        kNone = 0,
        kObject = 1
    };

    void Reset()
    {
        data = 0;
        rawType = kNone;
    }

    union
    {
        RawType rawType;
        uint64_t data;
    };
};

TypeInfo* BSScript_TypeInfo_ctor(TypeInfo* type, const ObjectTypeInfoPointer* typeInfo, bool isArray);
TypeInfo* BSScript_TypeInfo_ctor_2(TypeInfo* type, ObjectTypeInfo* typeInfo, bool isArray);
// Returns the class a type names, or null.
ObjectTypeInfo* BSScript_TypeInfo_GetObjectTypeInfo(const TypeInfo* type);

// A bound script object.
struct Object;

// Drops one reference and returns how many are left.
uint32_t BSScript_Object_DecRef(Object* object);
// Destroys the object's contents.
void BSScript_Object_dtor(Object* object);

// The pool script objects live in.
struct ObjectPool;
extern ObjectPool DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(ObjectPool* pool, int32_t* initState);
void MemoryManager_Deallocate(ObjectPool* pool, void* block, uint32_t flags);

// Holds a reference to a bound script object.
struct ObjectPointer
{
    void Release()
    {
        Object* object = pointer;
        if (object && BSScript_Object_DecRef(object) == 0)
        {
            BSScript_Object_dtor(object);
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
        }
    }

    Object* pointer;
};

// A script value: its type and its data.
struct Variable
{
    void Clear()
    {
        type.Reset();
        value = 0;
    }

    TypeInfo type;                   // 0x00
    uint64_t value;                  // 0x08
};

// Releases what a variable holds.
void BSScript_Variable_Cleanup(Variable* variable);
// Stores an object in the variable.
void BSScript_Variable_FromObject(Variable* variable, const ObjectPointer* object);

// Maps game objects to script handles.
struct IObjectHandlePolicy
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual uint64_t GetHandleForObject(uint32_t formType, const void* object);
};

// The script virtual machine.
struct IVirtualMachine
{
    virtual void Unk00();
    virtual void Unk08();
    virtual void Unk10();
    virtual void Unk18();
    virtual void Unk20();
    virtual void Unk28();
    virtual void Unk30();
    virtual void Unk38();
    virtual void Unk40();
    virtual bool GetScriptObjectType(uint32_t formType, ObjectTypeInfoPointer& typeInfo);
    virtual void Unk50();
    virtual void Unk58();
    virtual void Unk60();
    virtual void Unk68();
    virtual void Unk70();
    virtual void Unk78();
    virtual void Unk80();
    virtual void Unk88();
    virtual void Unk90();
    virtual void Unk98();
    virtual void UnkA0();
    virtual void UnkA8();
    virtual void UnkB0();
    virtual bool CreateObject(const BSFixedString& className, ObjectPointer& object);
    virtual void UnkC0();
    virtual void UnkC8();
    virtual void UnkD0();
    virtual void UnkD8();
    virtual void UnkE0();
    virtual void UnkE8();
    virtual void UnkF0();
    virtual bool FindBoundObject(uint64_t handle, const char* className, bool allowConstructed, ObjectPointer& object, bool exactMatch);
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual IObjectHandlePolicy* GetObjectHandlePolicy();
};

// Attaches a newly created script object to the game object.
void BSScript_Internal_BindCObject(ObjectPointer* object, const void* form, IObjectHandlePolicy* policy, IVirtualMachine* vm);

// Builds the script variable for a game object of form type 0x40: finds the
// script object bound to it, or creates and binds one, and returns it.
Variable BSScript_Internal_CreateVarFromValue(const void* form, IVirtualMachine* vm)
{
    Variable result;
    result.Clear();
    if (form)
    {
        TypeInfo type;
        {
            ObjectTypeInfoPointer typeInfo;
            typeInfo.pointer = NULL;
            TypeInfo found;
            TypeInfo fallback;
            const TypeInfo* source;
            if (vm->GetScriptObjectType(0x40, typeInfo))
                source = BSScript_TypeInfo_ctor(&found, &typeInfo, false);
            else
            {
                fallback.data = 0;
                fallback.rawType = TypeInfo::kObject;
                source = &fallback;
            }
            type = *source;
            typeInfo.Release();
        }

        ObjectTypeInfo* typeInfo = BSScript_TypeInfo_GetObjectTypeInfo(&type);
        ObjectPointer object;
        object.pointer = NULL;
        uint64_t handle = vm->GetObjectHandlePolicy()->GetHandleForObject(0x40, form);
        const char* className = BSFixedString_QString(&typeInfo->name);
        if (!vm->FindBoundObject(handle, className, false, object, false)
            && vm->CreateObject(typeInfo->name, object) && object.pointer)
        {
            BSScript_Internal_BindCObject(&object, form, vm->GetObjectHandlePolicy(), vm);
        }

        if (object.pointer)
        {
            TypeInfo objectType;
            const TypeInfo* newType = BSScript_TypeInfo_ctor_2(&objectType, typeInfo, false);
            Variable previous;
            TypeInfo oldType = result.type;
            result.type = *newType;
            previous.type = oldType;
            previous.value = result.value;
            result.value = 0;
            BSScript_Variable_Cleanup(&previous);
            BSScript_Variable_FromObject(&result, &object);
        }
        object.Release();
    }
    return result;
}
}   // namespace f4m_141354470

// @f4 0x1413546b0
// <lambda_c1c1eb9780bd62cc5226e629803672ea>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1413546c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c1c1eb97_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1413546c0

// @f4 0x141354700
// <lambda_c1c1eb9780bd62cc5226e629803672ea>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141354710 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_c1c1eb97(ManagedObject* const& object)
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
}   // namespace f4m_141354710

// @f4 0x141354780
// <lambda_6214797ab7702d574c20fa85cff6fd0a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141354790 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_6214797a_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_141354790

// @f4 0x1413547a0
// <lambda_6214797ab7702d574c20fa85cff6fd0a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1413547b0 {
// lambda_6214797a: hands a_item to the global manager and reports success.

struct GlobalManager
{
    void BSResource_EntryDB_Force(void* a_item);
};

extern GlobalManager* DAT_1438ccfd8;

bool lambda_6214797a(void* a_item)
{
    DAT_1438ccfd8->BSResource_EntryDB_Force(a_item);
    return true;
}
}   // namespace f4m_1413547b0

// @f4 0x1413547d0
// BSScript::Internal::BindCObject<TESObjectREFR>   bsscripttypetraitsobject.inl:21
namespace f4m_1413547e0 {
struct Shared
{
    virtual void* destroy(uint32_t flags);
    uint32_t refCount;
    uint32_t field_0c;
    uint8_t field_10;
};

struct Node
{
    void* field_00;
    Shared* shared;
};

struct Wrapper
{
    Node* node;
};

struct Allocator
{
    virtual void slot_00();
    virtual bool slot_08(uint32_t value, void* item);
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void* slot_30();
    virtual void* slot_38(uint32_t size, void* owner);
};

struct Registry;
extern void BSScript_ObjectBindPolicy_BindObject(Registry* registry, void* owner, void* item);

struct Query
{
    virtual void slot_00();
    virtual void slot_08();
    virtual void slot_10();
    virtual void slot_18();
    virtual void slot_20();
    virtual void slot_28();
    virtual void slot_30();
    virtual void slot_38();
    virtual void slot_40();
    virtual void slot_48();
    virtual void slot_50();
    virtual void slot_58();
    virtual bool slot_60(void* key, uint32_t* result);
    virtual void slot_68();
    virtual void slot_70();
    virtual void slot_78();
    virtual void slot_80();
    virtual void slot_88();
    virtual void slot_90();
    virtual void slot_98();
    virtual void slot_a0();
    virtual void slot_a8();
    virtual void slot_b0();
    virtual void slot_b8();
    virtual void slot_c0();
    virtual void slot_c8();
    virtual void slot_d0();
    virtual void slot_d8();
    virtual void slot_e0();
    virtual void slot_e8();
    virtual void slot_f0();
    virtual void slot_f8();
    virtual void slot_100();
    virtual void slot_108();
    virtual void slot_110();
    virtual void slot_118();
    virtual void slot_120();
    virtual void slot_128();
    virtual void slot_130();
    virtual void slot_138();
    virtual void slot_140();
    virtual void slot_148();
    virtual void slot_150();
    virtual void slot_158();
    virtual void slot_160();
    virtual void slot_168();
    virtual void slot_170();
    virtual void slot_178();
    virtual void slot_180();
    virtual void slot_188();
    virtual void slot_190();
    virtual void slot_198();
    virtual void slot_1a0();
    virtual Registry* slot_1a8();
};

// Looks up a value through a shared object and, if it is accepted, forwards it to a registry.
void BSScript_Internal_BindCObject(Wrapper* wrapper, void* owner, Allocator* allocator, Query* query)
{
    Shared* shared = 0;
    uint32_t value = 0;
    if (wrapper->node->shared) {
        shared = wrapper->node->shared;
        _InterlockedIncrement(reinterpret_cast<long*>(&shared->refCount));
    }
    if (query->slot_60(&shared->field_10, &value)) {
        void* item = allocator->slot_38(0x40, owner);
        if (allocator->slot_08(value, item) || item == allocator->slot_30()) {
            BSScript_ObjectBindPolicy_BindObject(query->slot_1a8(), wrapper, item);
        }
    }
    if (shared) {
        if (_InterlockedDecrement(reinterpret_cast<long*>(&shared->refCount)) == 0) {
            shared->destroy(1);
        }
    }
}
}   // namespace f4m_1413547e0

// @f4 0x141354dc0
// BSScript::ErrorLogger::PostError<<lambda_4edbfa5e38e10c85855b60595af721ee> >   bsscripterrorlogger.h:236
namespace f4m_141354dd0 {
extern char DAT_142d91178;

void BSScript_ICachedErrorMessage_ctor(void* object);
void BSScript_ICachedErrorMessage_dtor(void* object);
void BSFixedString_ctor(void* object);
void BSFixedString_dtor(void* object);
void BSScript_ErrorLogger_PostCachedError(void* logger, void* message, uint32_t severity);

struct CachedErrorMessageImpl {
    void* vtable;
    void* lambda;
    void* cachedMessage;
};

void BSScript_ErrorLogger_PostError(void* logger, void* lambda, uint32_t severity)
{
    CachedErrorMessageImpl message;
    BSScript_ICachedErrorMessage_ctor(&message);
    message.vtable = &DAT_142d91178;
    message.lambda = lambda;
    BSFixedString_ctor(&message.cachedMessage);
    BSScript_ErrorLogger_PostCachedError(logger, &message, severity);
    BSFixedString_dtor(&message.cachedMessage);
    BSScript_ICachedErrorMessage_dtor(&message);
}
}   // namespace f4m_141354dd0

// @f4 0x141355230
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4edbfa5e38e10c85855b60595af721ee> >::CachedErrorMessageImpl<<lambda_4edbfa5e38e10c85855b60595af721ee> >   bsscripterrorlogger.h:159
namespace f4m_141355240 {
extern char DAT_142d91178;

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
    object->vtable = &DAT_142d91178;
    BSFixedString_ctor(&object->cachedMessage);
    return object;
}
}   // namespace f4m_141355240

// @f4 0x141355340
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4edbfa5e38e10c85855b60595af721ee> >::~CachedErrorMessageImpl<<lambda_4edbfa5e38e10c85855b60595af721ee> >
namespace f4m_141355350 {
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
}   // namespace f4m_141355350

// @f4 0x141355380
// GameScript::Internal::BroadcastEventManager::~BroadcastEventManager
namespace f4m_141355390 {
struct BSTArray_141355390 {
    BSTArrayBase base;   
};

void BSTArray_Clear(BSTArray_141355390* array, uint8_t flag);
void BSTArrayBase_dtor(void* functor);
void BSTArrayHeapAllocator_dtor(BSTArray_141355390* array);

struct BSTArrayHolder_141355390 {
    uint64_t unk00;   
    BSTArray_141355390 array;  
};

void Internal_BroadcastEventManager_dtor(BSTArrayHolder_141355390* holder)
{
    BSTArray_141355390* array = &holder->array;
    BSTArray_Clear(array, 1);
    BSTArrayBase_dtor((uint8_t*)array + 0x10);
    BSTArrayHeapAllocator_dtor(array);
}
}   // namespace f4m_141355390

// @f4 0x1413553c0
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4edbfa5e38e10c85855b60595af721ee> >::`scalar deleting destructor'
namespace f4m_1413553d0 {
extern int DAT_1438cce00;       // memory manager init state
extern uint8_t DAT_1438cc980[]; // memory manager

void MemoryManager_UpdateInitState(void* manager, int* initState);
void MemoryManager_Deallocate(void* manager, void* memory, bool aligned);

// A lazily formatted script error message: the lambda capture and the cached text.  src: RTTI
struct CachedErrorMessageImpl_4edbfa5e {
    const void* const* vtable;
    void* capture;
    void* message;

    CachedErrorMessageImpl_4edbfa5e* ScalarDeletingDestructor(uint32_t flags);
};

void BSFixedString_dtor(void** str);                            // BSFixedString destructor
void BSScript_ICachedErrorMessage_dtor(CachedErrorMessageImpl_4edbfa5e* error); // ErrorMessage base destructor

// src: RTTI BSScript::Internal::CachedErrorMessageImpl<lambda>, virtual slot 0 (scalar deleting destructor)
CachedErrorMessageImpl_4edbfa5e* CachedErrorMessageImpl_4edbfa5e::ScalarDeletingDestructor(uint32_t flags)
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
}   // namespace f4m_1413553d0

// @f4 0x141355430
// std::_Func_impl<std::_Callable_obj<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141355440 {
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

void* std_Func_impl_scalar_deleting_destructor(void** self, uint32_t flags) {
    *self = DAT_142ca2068;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_141355440

// @f4 0x141355480
// std::_Func_impl<std::_Callable_obj<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N
namespace f4m_141355490 {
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
}   // namespace f4m_141355490

// @f4 0x1413554d0
// GameScript::SleepEventHandler::`scalar deleting destructor'
namespace f4m_1413554e0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_SleepEventHandler_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_SleepEventHandler_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_SleepEventHandler_dtor(apArg1, apArg2);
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
}   // namespace f4m_1413554e0

// @f4 0x141355530
// BSScript::TypeTraits<TESObjectREFR &>::CreateVarFromValue   bsscripttypetraitsobject.inl:519
namespace f4m_141355540 {
struct ScriptObject;

void BSScript_Internal_CreateVarFromValue(ScriptObject* object);

// Initializes the object and returns it.
ScriptObject* BSScript_TypeTraits_CreateVarFromValue(ScriptObject* object)
{
    BSScript_Internal_CreateVarFromValue(object);
    return object;
}
}   // namespace f4m_141355540

// @f4 0x141355550
// BSScript::Internal::CachedErrorMessageImpl<<lambda_4edbfa5e38e10c85855b60595af721ee> >::GetErrorMsg   bsscripterrorlogger.h:164
namespace f4m_141355560 {
struct BSFixedString_141355560 {
    const char* data;
    bool operator==(const BSFixedString_141355560& rhs) const { return data == rhs.data; }
};

extern "C" {
    extern uint32_t DAT_1458d4178;
    extern BSFixedString_141355560 DAT_1458d4170;
    extern const char DAT_142c4bb83[];
    extern const char DAT_142d91160[];
    void QEmptyString_2_destroy_empty();
    int atexit(void (*fn)());
    BSFixedString_141355560* BSFixedString_ctor_2(BSFixedString_141355560* self, const char* s);
    void BSStringT_SPrintF_2(void* buf, const char* fmt, const char* arg);
    BSFixedString_141355560* BSFixedString_op_shift_left(BSFixedString_141355560* self, const char* s);
    BSFixedString_141355560* BSFixedString_op_assign(BSFixedString_141355560* self, const BSFixedString_141355560& rhs);
}

struct BSStringT_141355560 {
    char buf[0x400];
    const char* pData;
    uint32_t size;
    BSStringT_141355560() : pData(0), size(0) {}
    const char* CStr() const { return pData ? pData : DAT_142c4bb83; }
};

struct CachedErrorMessageImpl_141355560 {
    void* vtbl;
    const char** pStr;
    BSFixedString_141355560 cachedMsg;

    // Formats and caches the error message string on first query.
    // src: PC_PDB_2019 0x141355560
    void GetErrorMsg(BSFixedString_141355560* arMessage) const;
};

void CachedErrorMessageImpl_141355560::GetErrorMsg(BSFixedString_141355560* arMessage) const {
    if ((DAT_1458d4178 & 1) == 0) {
        DAT_1458d4178 |= 1;
        BSFixedString_ctor_2(&DAT_1458d4170, DAT_142c4bb83);
        atexit(QEmptyString_2_destroy_empty);
    }
    if (cachedMsg == DAT_1458d4170) {
        const char* s = *pStr;
        {
            BSStringT_141355560 b;
            BSStringT_SPrintF_2(&b, DAT_142d91160, s);
            const char* c = b.CStr();
            BSFixedString_op_shift_left(const_cast<BSFixedString_141355560*>(&cachedMsg), c);
        }
    }
    BSFixedString_op_assign(arMessage, cachedMsg);
}
}   // namespace f4m_141355560

// @f4 0x141355630
// std::_Func_impl<std::_Callable_obj<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355640 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d911d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_54a6f70cd8572b5a19dc8d526b478c14>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_54a6f70c_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d911d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141355640

// @f4 0x1413556b0
// std::_Func_impl<std::_Callable_obj<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413556c0 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d91198;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Copy): copies the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ea9bd934_Copy(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d91198;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_1413556c0

// @f4 0x141355730
// std::_Func_impl<std::_Callable_obj<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355740 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_54a6f70c...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambda54a6f70cFuncImpl
{
    virtual Lambda54a6f70cFuncImpl* _Copy(void* where) = 0;
    virtual Lambda54a6f70cFuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambda54a6f70cFuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambda54a6f70cFuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_141355740

// @f4 0x141355790
// std::_Func_impl<std::_Callable_obj<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_1413557a0 {
// src: RTTI. std::_Func_impl<std::_Callable_obj<lambda_ea9bd934...>, BSTThreadScrapSTLAllocator<void>, ...>,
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

struct Lambdaea9bd934FuncImpl
{
    virtual Lambdaea9bd934FuncImpl* _Copy(void* where) = 0;
    virtual Lambdaea9bd934FuncImpl* _Move(void* where) = 0;
    virtual int _Do_call() = 0;
    virtual const void* _Target_type() const = 0;
    virtual void _Delete_this(bool deallocate);
    virtual ~Lambdaea9bd934FuncImpl() {}

    void* callee;
    BSTThreadScrapSTLAllocator allocator;
};

void Lambdaea9bd934FuncImpl::_Delete_this(bool deallocate)
{
    BSTThreadScrapSTLAllocator al = allocator;
    al.destroy(this);
    if (deallocate)
        al.deallocate(this, 1);
}
}   // namespace f4m_1413557a0

// @f4 0x1413557f0
// std::_Func_impl<std::_Callable_obj<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355800 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_54a6f70c_op_call(void*);

void std_Func_impl_Do_call(Object* apArg1)
{
    lambda_54a6f70c_op_call(&apArg1->m8);
}
}   // namespace f4m_141355800

// @f4 0x141355800
// std::_Func_impl<std::_Callable_obj<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355810 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void lambda_ea9bd934_op_call(void*);

void std_Func_impl_Do_call_2(Object* apArg1)
{
    lambda_ea9bd934_op_call(&apArg1->m8);
}
}   // namespace f4m_141355810

// @f4 0x141355810
// std::_Callable_base<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>::_Get   xrefwrap:326
namespace f4m_141355820 {
void* std_Callable_base_Get(void* value)
{
    return value;
}
}   // namespace f4m_141355820

// @f4 0x141355820
// std::_Callable_base<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>::_Get   xrefwrap:321
namespace f4m_141355830 {
void* std_Callable_base_Get_2(void* value)
{
    return value;
}
}   // namespace f4m_141355830

// @f4 0x141355830
// std::_Callable_base<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>::_Get   xrefwrap:326
namespace f4m_141355840 {
void* std_Callable_base_Get_3(void* value)
{
    return value;
}
}   // namespace f4m_141355840

// @f4 0x141355840
// std::_Callable_base<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>::_Get   xrefwrap:321
namespace f4m_141355850 {
void* std_Callable_base_Get_4(void* value)
{
    return value;
}
}   // namespace f4m_141355850

// @f4 0x141355850
// std::_Func_impl<std::_Callable_obj<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355860 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141355860

// @f4 0x141355860
// std::_Func_impl<std::_Callable_obj<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355870 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* std_Func_impl_Get_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_141355870

// @f4 0x141355870
// std::_Func_impl<std::_Callable_obj<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355880 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d911d8;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_54a6f70cd8572b5a19dc8d526b478c14>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_54a6f70c_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d911d8;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141355880

// @f4 0x1413558f0
// std::_Func_impl<std::_Callable_obj<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355900 {
// vtable of the _Func_impl for this lambda
extern const void* const DAT_142d91198;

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

// src: RTTI (std::_Func_impl<_Callable_obj<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>, BSTThreadScrapSTLAllocator<void>,
// bool, BSScrapArray<BSScript::Variable>&>::_Move): moves the stored lambda into the given storage, or into a block
// from the thread's scrap heap
ScriptArrayCallbackImpl2* ThreadScrapFunction_ea9bd934_Move(const ScriptArrayCallbackImpl2* impl, void* where)
{
    ThreadScrapSTLAllocator allocator;
    ScriptArrayCallbackImpl2* copy = static_cast<ScriptArrayCallbackImpl2*>(where);
    if (!copy) {
        copy = static_cast<ScriptArrayCallbackImpl2*>(allocator.allocate(sizeof(ScriptArrayCallbackImpl2)));
    }
    if (copy) {
        copy->vtable = &DAT_142d91198;
        copy->capture0 = impl->capture0;
        copy->capture1 = impl->capture1;
    }
    return copy;
}
}   // namespace f4m_141355900

// @f4 0x141355970
// std::_Func_impl<std::_Callable_obj<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355980 {
// src: reasoned name

extern unsigned char DAT_1438109c0[];

void* std_Func_impl_Target_type()
{
    return DAT_1438109c0;
}
}   // namespace f4m_141355980

// @f4 0x141355980
// std::_Func_impl<std::_Callable_obj<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,std::_Nil,std::_Nil,std::_N   functional:239
namespace f4m_141355990 {
// src: reasoned name

extern unsigned char DAT_143810980[];

void* std_Func_impl_Target_type_2()
{
    return DAT_143810980;
}
}   // namespace f4m_141355990

// @f4 0x141355990
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1413559a0 {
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
}   // namespace f4m_1413559a0

// @f4 0x1413559e0
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:105
namespace f4m_1413559f0 {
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
}   // namespace f4m_1413559f0

// @f4 0x141355a30
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_54a6f70cd8572b5a19dc8d526b478c14>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141355a40 {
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
}   // namespace f4m_141355a40

// @f4 0x141355a80
// BSTThreadScrapSTLAllocator<std::_Func_impl<std::_Callable_obj<<lambda_ea9bd93468855e8c3ccd3d77bfacfc33>,0>,BSTThreadScrapSTLAllocator<void>,bool,BSScrapArray<BSScript::Variable> &,std::_Nil,std::_Nil,   bstscrapstlallocator.h:114
namespace f4m_141355a90 {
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
}   // namespace f4m_141355a90

// @f4 0x142ad44d0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ad44e0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ad44e0

// @f4 0x142ad44e0
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ad44f0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ad44f0

// @f4 0x142ad4500
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad4510 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor_2(&sBaseObjectNameC_f, "ScriptObject");
    atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad4510

// @f4 0x142ad4530
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad4540 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor_2(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad4540

// @f4 0x142ad4560
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerSleepStartEventC''   bgsgamescriptsleepeventhandler.cpp:27
namespace f4m_142ad4570 {
class BSFixedString;
extern BSFixedString sOnPlayerSleepStartEventC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sOnPlayerSleepStartEventC();
int atexit_f(void (*cleanup)());

void init_sOnPlayerSleepStartEventC()
{
    BSFixedString_ctor_2(&sOnPlayerSleepStartEventC_f, "OnPlayerSleepStart");
    atexit_f(destroy_sOnPlayerSleepStartEventC);
}
}   // namespace f4m_142ad4570

// @f4 0x142ad4590
// `anonymous namespace'::`dynamic initializer for 'sOnPlayerSleepStopEventC''   bgsgamescriptsleepeventhandler.cpp:28
namespace f4m_142ad45a0 {
class BSFixedString;
extern BSFixedString sOnPlayerSleepStopEventC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void destroy_sOnPlayerSleepStopEventC();
int atexit_f(void (*cleanup)());

void init_sOnPlayerSleepStopEventC()
{
    BSFixedString_ctor_2(&sOnPlayerSleepStopEventC_f, "OnPlayerSleepStop");
    atexit_f(destroy_sOnPlayerSleepStopEventC);
}
}   // namespace f4m_142ad45a0

// @f4 0x142ad45c0
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad45d0 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor_2(&sSelfVarNameC_f, "self");
    atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad45d0

// @f4 0x142ad45f0
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad4600 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;

void BSFixedString_ctor_2(BSFixedString* string, const char* value);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*cleanup)());

void BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor_2(&sStateVarNameC_f, "::State");
    atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad4600

// @f4 0x142ad4620
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad4630 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor_2(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor_2(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad4630

// @f4 0x142ad4650
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ad4660 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145add084;
extern float DAT_145add088;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145add084 = fBS2HkScaleSC_f;
	DAT_145add088 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ad4660

// @f4 0x142ad4680
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ad4690 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145add074;
extern float DAT_145add078;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145add074 = fHk2BSScaleSC;
	DAT_145add078 = fHk2BSScaleSC;
}
}   // namespace f4m_142ad4690

// @f4 0x142bf79e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bf79f0 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bf79f0

// @f4 0x142bf79f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bf7a00 {
// Does nothing (an empty override or callback).
void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bf7a00

// @f4 0x142bf7a00
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf7a10 {
class BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "ScriptObject" is the initial value of the static released by BSScript_Constants_destroy_sBaseObjectNameC.
void BSScript_Constants_destroy_sBaseObjectNameC()
{
    BSFixedString_dtor(&sBaseObjectNameC_f);
}
}   // namespace f4m_142bf7a10

// @f4 0x142bf7a10
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf7a20 {
void BSFixedString_dtor(void* object);
extern char sEmptyStateNameC_f;

void BSScript_Constants_destroy_sEmptyStateNameC()
{
    BSFixedString_dtor(&sEmptyStateNameC_f);
}
}   // namespace f4m_142bf7a20

// @f4 0x142bf7a20
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerSleepStartEventC''
namespace f4m_142bf7a30 {
class BSFixedString;
extern BSFixedString sOnPlayerSleepStartEventC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING destroy_sOnPlayerSleepStartEventC destroys the static string. The paired initializer constructs the "OnPlayerSleepStart" fixed string.
void DestroyOnPlayerSleepStartString()
{
    BSFixedString_dtor(&sOnPlayerSleepStartEventC_f);
}
}   // namespace f4m_142bf7a30

// @f4 0x142bf7a30
// `anonymous namespace'::`dynamic atexit destructor for 'sOnPlayerSleepStopEventC''
namespace f4m_142bf7a40 {
class BSFixedString;
extern BSFixedString sOnPlayerSleepStopEventC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING destroy_sOnPlayerSleepStopEventC destroys the static string. The paired initializer constructs the "OnPlayerSleepStop" fixed string.
void DestroyOnPlayerSleepStopString()
{
    BSFixedString_dtor(&sOnPlayerSleepStopEventC_f);
}
}   // namespace f4m_142bf7a40

// @f4 0x142bf7a40
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf7a50 {
class BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "self" is the initial value of the static released by BSScript_Constants_destroy_sSelfVarNameC.
void BSScript_Constants_destroy_sSelfVarNameC()
{
    BSFixedString_dtor(&sSelfVarNameC_f);
}
}   // namespace f4m_142bf7a50

// @f4 0x142bf7a50
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf7a60 {
class BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_dtor(BSFixedString* string);

// src: STRING "::State" is the initial value of the static released by BSScript_Constants_destroy_sStateVarNameC.
void BSScript_Constants_destroy_sStateVarNameC()
{
    BSFixedString_dtor(&sStateVarNameC_f);
}
}   // namespace f4m_142bf7a60

// @f4 0x142bf7a60
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf7a70 {
void BSFixedString_dtor(void* object);
extern char sUngroupedPropertyGroupNameC_f;

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC()
{
    BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f);
}
}   // namespace f4m_142bf7a70
