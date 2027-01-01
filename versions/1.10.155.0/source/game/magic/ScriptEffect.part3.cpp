#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

// @f4 0x140c7eae0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7eaf0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7eaf0

// @f4 0x140c7eb30
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7eb40 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c7eb40

// @f4 0x140c7eb80
// ScriptEffect::ScriptEffect   scripteffect.cpp:44
namespace f4m_140c7eb90 {
extern "C" void ActiveEffect_ctor(void* self);
extern "C" void* EffectItem_GetScript(void* self);
extern "C" void* DAT_142d31bd8;

extern "C" void* ScriptEffect_ctor(void* self, void* a2, void* a3, void* a4)
{
    ActiveEffect_ctor(self);
    *(void**)self = &DAT_142d31bd8;
    void* result = EffectItem_GetScript(a4);
    *(void**)((uint8_t*)self + 0x98) = result;
    *(void**)((uint8_t*)self + 0xA0) = nullptr;
    return self;
}
}   // namespace f4m_140c7eb90

// @f4 0x140c7ebd0
// ScriptEffect::~ScriptEffect   scripteffect.cpp:51
namespace f4m_140c7ebe0 {
extern void* DAT_142d31bd8[];
void ActiveEffect_ClearTarget(void* apThis);
void ActiveEffect_dtor(void* apThis);

void ScriptEffect_dtor(void** apThis)
{
	*apThis = DAT_142d31bd8;
	ActiveEffect_ClearTarget(apThis);
	ActiveEffect_dtor(apThis);
}
}   // namespace f4m_140c7ebe0

// @f4 0x140c7ec00
// ScriptEffect::ClearTargetImpl   scripteffect.cpp:57
namespace f4m_140c7ec10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void ScriptLocals_dtor(char*);
void ActiveEffect_ClearTargetImpl(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScriptEffect_ClearTargetImpl(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0xA0));
    if (value1 != 0) {
        ScriptLocals_dtor(value1);
        int value3 = DAT_1438cce00;
        if (value3 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value1, false);
    }
    ActiveEffect_ClearTargetImpl(arg0);
}
}   // namespace f4m_140c7ec10

// @f4 0x140c7ed50
// ScriptEffect::Start   scripteffect.cpp:79
namespace f4m_140c7ed60 {
extern "C" void* Script_CloneLocals(void* self);
extern "C" void Script_RunScriptEffectStart(void* a, void* b, void* c);

struct Cls_140c7ed60 {
    uint8_t unk00[0x58];
    void* ptr58;
    uint8_t unk60[0x38];
    void* ptr98;
    void* ptrA0;
};

extern "C" void ScriptEffect_Start(Cls_140c7ed60* self)
{
    void* p98 = self->ptr98;
    if (p98 == nullptr) {
        return;
    }
    if (self->ptr58 == nullptr) {
        return;
    }
    void* r = Script_CloneLocals(p98);
    void* p58 = self->ptr58;
    self->ptrA0 = r;
    void** vtbl = *reinterpret_cast<void***>(p58);
    typedef void* (*Fn)(void*);
    void* v = reinterpret_cast<Fn>(vtbl[2])(p58);
    Script_RunScriptEffectStart(self->ptr98, v, r);
}
}   // namespace f4m_140c7ed60

// @f4 0x140c7edb0
// ScriptEffect::Finish   scripteffect.cpp:89
namespace f4m_140c7edc0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

void Script_RunScriptEffectFinish(char*, char*, char*);
void ScriptLocals_dtor(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ScriptEffect_Finish(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x98));
    if (value1 != 0) {
        char* value2 = *reinterpret_cast<char**>((arg0 + 0x58));
        if (value2 != 0) {
            char* value3 = *reinterpret_cast<char**>(value2);
            char* value4 = *reinterpret_cast<char**>((arg0 + 0xA0));
            char* result5 = (*reinterpret_cast<char* (***)(char*)>(value2))[2](value2);
            char* value6 = *reinterpret_cast<char**>((arg0 + 0x98));
            Script_RunScriptEffectFinish(value6, result5, value4);
        }
    }
    char* value8 = *reinterpret_cast<char**>((arg0 + 0xA0));
    if (value8 != 0) {
        ScriptLocals_dtor(value8);
        int value10 = DAT_1438cce00;
        if (value10 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(value8, false);
        *reinterpret_cast<char**>((arg0 + 0xA0)) = 0;
    }
}
}   // namespace f4m_140c7edc0

// @f4 0x140c7ee50
// ScriptEffect::Update   scripteffect.cpp:106
namespace f4m_140c7ee60 {
struct Object;
class Type1_58;

struct Object
{
	char pad00[0x58];
	Type1_58* p58;
	char pad60[0x38];
	unsigned __int64 u98;
	unsigned __int64 ua0;
};

class Type1_58
{

public:
	virtual void V0();
	virtual void V1();
	virtual unsigned __int64 V2();
};

void Script_RunScriptEffectUpdate(unsigned __int64, unsigned __int64, unsigned __int64, float);

void ScriptEffect_Update(Object* apThis, float afArg1)
{
	if (apThis->u98)
	{
	Type1_58* v0 = apThis->p58;
	if (v0)
	{
	unsigned __int64 r0 = v0->V2();
	Script_RunScriptEffectUpdate(apThis->u98, r0, apThis->ua0, afArg1);
	}
	}
}
}   // namespace f4m_140c7ee60

// @f4 0x140c7eeb0
// ScriptEffect::SaveGame   scripteffect.cpp:116
namespace f4m_140c7eec0 {
// src: PC_PDB_2019 0x140c7eec0 (function name, parameter and local names)
// src: PDB 1.10.155 (class, member, method and parameter names, bases, slots, layouts, the save helpers' layering)

class BGSLoadFormBuffer;

// src: PDB 1.10.155 (member)
class BGSSaveLoadBuffer
{
public:
    char* pBuffer;
};

// src: PDB 1.10.155 (members, the virtual destructor, SaveDataEndian, ExpandBuffer, the SaveData overload used here
// and SaveSimpleData, with their parameters); SaveData writes a value of its own size directly and hands any other
// size to SaveDataEndian, and SaveSimpleData grows the buffer when needed, as the game's own copies of them do
// (SaveData for bool 0x140006c00, SaveSimpleData<bool> 0x140002410)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveDataEndian(const void* apData, unsigned int auiSize, unsigned int auiElementSize,
                        unsigned int aiUnusuedMetaDataArg);

    void SaveData(const bool* apData, unsigned int auiSize, unsigned int aiUnusuedMetaDataArg)
    {
        if (auiSize == sizeof(bool))
            SaveSimpleData(*apData);
        else
            SaveDataEndian(apData, auiSize, sizeof(bool), aiUnusuedMetaDataArg);
    }

    template <class T>
    void SaveSimpleData(T aData)
    {
        unsigned int newPosition = iBufferPosition + sizeof(T);
        if (newPosition > iBufferSize)
            ExpandBuffer(newPosition);
        *reinterpret_cast<T*>(Buffer.pBuffer + iBufferPosition) = aData;
        iBufferPosition = newPosition;
    }

protected:
    void ExpandBuffer(unsigned int);

    BGSSaveLoadBuffer Buffer;
    unsigned int iBufferSize;
    unsigned int iBufferPosition;
};

// src: PDB 1.10.155 (base)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
};

// src: PDB 1.10.155 (SaveGame)
class ScriptLocals
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);
};

class Script;

// src: PDB 1.10.155 (the virtual destructor, slots 1 to 10, SaveGame and LoadGame in slots 11 and 12; the size, 0x98)
class ActiveEffect
{
public:
    virtual ~ActiveEffect();
    virtual void unknownVirtual008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;
    virtual void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

private:
    uint8_t unknown008[0x90];
};

// src: PDB 1.10.155 (base, members, SaveGame; the size, 0xA8)
class ScriptEffect : public ActiveEffect
{
public:
    virtual void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const;

private:
    Script* pScript;
    ScriptLocals* pEffectLocals;
};

// Saves the active effect, then whether the effect has script locals, and the locals when it has them. The metadata
// argument is unused by this write and the game's code shows no value for it: written 0.
void ScriptEffect::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer) const
{
    ActiveEffect::SaveGame(apSaveGameBuffer);
    bool bhasLocals = pEffectLocals != 0;
    apSaveGameBuffer->SaveData(&bhasLocals, sizeof(bhasLocals), 0);
    if (bhasLocals)
        pEffectLocals->SaveGame(apSaveGameBuffer);
}
}   // namespace f4m_140c7eec0

// @f4 0x140c7ef40
// ScriptEffect::LoadGame   scripteffect.cpp:129
namespace f4m_140c7ef50 {
extern "C" void ActiveEffect_LoadGame(void* self);
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);
extern "C" void* Script_CloneLocals(void* self);
extern "C" void ScriptLocals_LoadGame(void* self, void* arg);
extern "C" void ScriptLocals_ctor(void* self);
extern "C" void ScriptLocals_dtor(void* self);

struct Cls_140c7ef50 {
    uint8_t unk00[0x98];
    void* unk98;
    void* unk_a0;
};

extern "C" void ScriptEffect_LoadGame(Cls_140c7ef50* self, void* arg)
{
    ActiveEffect_LoadGame(self);
    uint8_t flag = 0;
    BGSLoadGameBuffer_LoadDataEndian(arg, &flag, 1, 1);
    if (flag != 0) {
        if (self->unk_a0 == nullptr) {
            self->unk_a0 = Script_CloneLocals(self->unk98);
        }
        void* p = self->unk_a0;
        if (p != nullptr) {
            ScriptLocals_LoadGame(p, arg);
            return;
        }
        uint8_t buf[0x30];
        ScriptLocals_ctor(buf);
        ScriptLocals_LoadGame(buf, arg);
        ScriptLocals_dtor(buf);
    }
}
}   // namespace f4m_140c7ef50

// @f4 0x140c7f000
// <lambda_fcb2d004c4f664daae7bdc3d5af27aae>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7f010 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_fcb2d004_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7f010

// @f4 0x140c7f080
// <lambda_37e0beb8d4921224953703d2302ecf9d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7f090 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_37e0beb8_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7f090

// @f4 0x140c7f100
// <lambda_075645f586ddd87f3e218ab54db6fc6c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140c7f110 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_075645f5_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140c7f110

// @f4 0x140c7f190
// <lambda_36ed625925764693451ad4c33b3b2ed6>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7f1a0 {
struct ResourceEntry
{
    const void* operations;
    uint32_t references;
    volatile uint32_t flags;
};
struct ResourceRegistry { void* entries; };
struct ResourceSystem
{
    uint8_t managerState[0x100];
    ResourceRegistry registry;
};
struct ResourceVisitor;
extern ResourceSystem* DAT_1438ccfd0;
void BSResource_EntryDBBase_ForceLoadEntry_2(ResourceRegistry* registry, ResourceEntry* entry);

bool lambda_36ed6259_op_call(ResourceVisitor*, ResourceEntry* const* resource)
{
    ResourceEntry* entry = *resource;
    ResourceSystem* system = DAT_1438ccfd0;
    const uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(&system->registry, entry);
        static_cast<void>(entry->flags);
    }
    return true;
}
}   // namespace f4m_140c7f1a0

// @f4 0x140c7f1e0
// <lambda_36ed625925764693451ad4c33b3b2ed6>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7f1f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_36ed6259(ManagedObject* const& object)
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
}   // namespace f4m_140c7f1f0

// @f4 0x140c7f260
// <lambda_e6b961f6010a8b58270843ee11d8fb8f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7f270 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_e6b961f6_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140c7f270

// @f4 0x140c7f280
// <lambda_e6b961f6010a8b58270843ee11d8fb8f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7f290 {
struct EventSource;
struct EventSink;

extern EventSource* DAT_1438ccfd8;
void BSResource_EntryDB_Force(EventSource* source, EventSink* sink);

// Hands the sink to the global source; always succeeds.
bool lambda_e6b961f6(EventSink* sink)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, sink);
    return true;
}
}   // namespace f4m_140c7f290

// @f4 0x140c7f2b0
// <lambda_7279a5ced472cb6657f0f0927238690a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140c7f2c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7279a5ce_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140c7f2c0

// @f4 0x140c7f300
// <lambda_7279a5ced472cb6657f0f0927238690a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140c7f310 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_7279a5ce(ManagedObject* const& object)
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
}   // namespace f4m_140c7f310

// @f4 0x140c7f360
// BSTArray<BSPointerHandle<Explosion,BSUntypedPointerHandle<21,5> >,BSTArrayHeapAllocator>::ForEach<FindExplosionFunctor>   bstarray.h:676
namespace f4m_140c7f370 {
class Visitor
{
public:
    uint32_t FindExplosionFunctor_op_call(uint32_t* value);
};

class ValueArray
{
public:
    uint32_t BSTArray_ForEach(Visitor* visitor);

    uint32_t* data;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t ValueArray::BSTArray_ForEach(Visitor* visitor)
{
    uint32_t result = 1;
    uint32_t* begin = count == 0 ? 0 : data;
    uint32_t* end = count == 0 ? 0 : data + count;
    for (uint32_t* element = begin; element != end; ++element)
    {
        uint32_t value = *element;
        result = visitor->FindExplosionFunctor_op_call(&value);
        if (result != 1)
            break;
    }
    return result;
}
}   // namespace f4m_140c7f370

// @f4 0x140c7f3e0
// Explosion::Manager::ForEach<FindExplosionFunctor>   explosion.h:243
namespace f4m_140c7f3f0 {
// BSSpinLock::Lock  // src: PDB 1.10.155
extern void BSSpinLock_Lock(BSSpinLock* lock, const char* id);

// BSTArray<BSPointerHandle<Explosion>,BSTArrayHeapAllocator>::ForEach<FindExplosionFunctor>  // src: PDB 1.10.155
extern void BSTArray_ForEach(void* listData, void* functor);

// Explosion::Manager  // src: PDB 1.10.155
struct ExplosionManager {
    uint32_t field_0;
    BSSpinLock ManagerLock;   // src: PDB 1.10.155
    uint8_t pad[4];
    uint8_t listData[1];      // src: PDB 1.10.155
};

// Holds the manager's spin lock.
struct LockHolder {
    BSSpinLock* lock;
    LockHolder(ExplosionManager* manager) : lock(&manager->ManagerLock) {}
};

// Explosion::Manager::ForEach<FindExplosionFunctor>  // src: PDB 1.10.155
void Explosion_Manager_ForEach(ExplosionManager* manager, void* functor)
{
    LockHolder holder(manager);
    BSSpinLock_Lock(holder.lock, nullptr);
    BSTArray_ForEach(&manager->listData, functor);
    if (holder.lock != nullptr) {
        holder.lock->Unlock();
    }
}
}   // namespace f4m_140c7f3f0

// @f4 0x140c7f460
// BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Explosion,HandleManager> >::BSPointerHandleSmartPointer<BSPointerHandleManagerInterface<Explosion,HandleManager> >   bspointerhandlesmartpointer.h:69
namespace f4m_140c7f470 {
extern "C" {
    void BSPointerHandleManagerInterface_GetSmartPointer(void* param1, void* param2);
}

struct TargetObject {
    void* unk_field_0;
};

TargetObject* BSPointerHandleSmartPointer_ctor(TargetObject* self, void* unk_arg1) {
    self->unk_field_0 = nullptr;
    BSPointerHandleManagerInterface_GetSmartPointer(unk_arg1, self);
    return self;
}
}   // namespace f4m_140c7f470

// @f4 0x140c7f4e0
// ScriptedRefEffect::ScriptedRefEffect   scripteffect.cpp:194
namespace f4m_140c7f4f0 {
void ActiveEffect_ctor();
char* EffectItem_GetScript(char*);
extern char DAT_142d31bd8[];
extern char DAT_142d31cb8[];

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* ScriptedRefEffect_ctor(char* arg0, char* arg1, char* arg2, char* arg3)
{
    ActiveEffect_ctor();
    *reinterpret_cast<char**>(arg0) = DAT_142d31bd8;
    char* result2 = EffectItem_GetScript(arg3);
    *reinterpret_cast<char**>((arg0 + 0x98)) = result2;
    *reinterpret_cast<char**>((arg0 + 0xA0)) = 0;
    *reinterpret_cast<char**>(arg0) = DAT_142d31cb8;
    return arg0;
}
}   // namespace f4m_140c7f4f0

// @f4 0x140c7f5c0
// FindExplosionFunctor::~FindExplosionFunctor
namespace f4m_140c7f5d0 {
class Counted
{
public:
    virtual void unknown000();
    virtual void unknown008();

    long refCount;
};

struct CountedHolder
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct Object
{
    uint8_t unknown000[8];
    CountedHolder* second;
    CountedHolder* first;
};

static inline void DecRefCount(Counted* counted)
{
    if ((_InterlockedDecrement(&counted->refCount) & 0x3ff) == 0)
        counted->unknown008();
}

void FindExplosionFunctor_dtor(Object* object)
{
    CountedHolder* first = object->first;
    if (first != NULL)
        DecRefCount(&first->counted);
    CountedHolder* second = object->second;
    if (second != NULL)
        DecRefCount(&second->counted);
}
}   // namespace f4m_140c7f5d0

// @f4 0x140c7f620
// ScriptedRefEffect::~ScriptedRefEffect
namespace f4m_140c7f630 {
extern void* DAT_142d31bd8[];
void ActiveEffect_ClearTarget(void* apThis);
void ActiveEffect_dtor(void* apThis);

void ScriptedRefEffect_dtor(void** apThis)
{
	*apThis = DAT_142d31bd8;
	ActiveEffect_ClearTarget(apThis);
	ActiveEffect_dtor(apThis);
}
}   // namespace f4m_140c7f630

// @f4 0x140c7f650
// NiPointer<Explosion>::operator=   nismartpointer.h:143
namespace f4m_140c7f660 {
struct Counted
{
    virtual void unknown000();
    virtual void unknown008();
    long refCount;
};

struct RefObject
{
    uint8_t unknown000[0x20];
    Counted counted;
};

struct RefPtr
{
    RefObject* object;
};

RefPtr& NiPointer_op_assign(RefPtr* self, RefPtr* source)
{
    RefObject* next = source->object;
    RefObject* previous = self->object;
    if (previous != next)
    {
        if (next != NULL)
            _InterlockedIncrement(&next->counted.refCount);
        self->object = next;
        if (previous != NULL)
        {
            Counted* oldCounted = &previous->counted;
            long newCount = _InterlockedDecrement(&oldCounted->refCount);
            if ((newCount & 0x3ff) == 0)
                oldCounted->unknown008();
        }
    }
    return *self;
}
}   // namespace f4m_140c7f660

// @f4 0x140c7f6a0
// NiPointer<Explosion>::operator=   nismartpointer.h:155
namespace f4m_140c7f6b0 {
struct FirstBase {
    virtual void unk00();

    char unk08[0x18];
};

// Reference-counted base; the count keeps its own 10-bit field, so dropping to zero is a masked test.
struct CountedBase {
    virtual void unk00();
    virtual void release();

    long volatile refCount;    // 0x08

    void ReleaseReference()
    {
        if ((_InterlockedDecrement(&this->refCount) & 0x3ff) != 0)
            return;
        release();
    }
};

struct RefObject : FirstBase, CountedBase {
};

struct PtrHolder {
    RefObject* ptr;

    PtrHolder* NiPointer_op_assign_2(RefObject* rhs);
};

PtrHolder* PtrHolder::NiPointer_op_assign_2(RefObject* rhs)
{
    RefObject* prev = this->ptr;
    if (prev != rhs) {
        if (rhs != 0) {
            _InterlockedIncrement(&rhs->refCount);
        }
        this->ptr = rhs;
        if (prev != 0) {
            prev->ReleaseReference();
        }
    }
    return this;
}
}   // namespace f4m_140c7f6b0

// @f4 0x140c7f880
// ScriptEffect::`scalar deleting destructor'
namespace f4m_140c7f890 {
void ActiveEffect_ClearTarget(void* object);
extern const void* const DAT_142d31bd8[];
void ActiveEffect_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ScriptEffect; REASONED destroys the object and conditionally releases its storage.
void* DeleteScriptEffect(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d31bd8;
    ActiveEffect_ClearTarget(object);
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c7f890

// @f4 0x140c7f8f0
// ScriptedRefEffect::`scalar deleting destructor'
namespace f4m_140c7f900 {
void ActiveEffect_ClearTarget(void* object);
extern const void* const DAT_142d31bd8[];
void ActiveEffect_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ScriptedRefEffect; REASONED destroys the object and conditionally releases its storage.
void* DeleteScriptedRefEffect(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142d31bd8;
    ActiveEffect_ClearTarget(object);
    ActiveEffect_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140c7f900

// @f4 0x140c7fbb0
// BSPointerHandleManagerInterface<Explosion,HandleManager>::GetSmartPointer   bspointerhandlemanager.h:460
namespace f4m_140c7fbc0 {
// src: PC_PDB_2019 0x140c7fbc0
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

// Base of every object a pointer handle can hold: a vtable, then the reference count.  The low ten
// bits of the count hold the number of handle references, the owning handle's index sits above bit 11.
class BSHandleRefObject
{
public:
	virtual void Unk_00();
	virtual void DeleteThis() throw();

	void IncRef() { _InterlockedIncrement(&m_uiRefCount); }
	void DecRef() throw()
	{
		if ((_InterlockedDecrement(&m_uiRefCount) & 0x3ff) == 0)
			DeleteThis();
	}
	uint32_t GetHandleIndex() const { return static_cast<uint32_t>(m_uiRefCount) >> 11; }

	volatile long m_uiRefCount;	// 0x08
};

class TESForm
{
public:
	virtual void Unk_00();
	char pad08[0x18];	// 0x08
};

// A reference keeps its handle-counted part at 0x20.
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

template <class T>
class NiPointer
{
public:
	NiPointer() : m_pObject(0) {}
	~NiPointer()
	{
		if (m_pObject)
			m_pObject->DecRef();
	}

	NiPointer& operator=(T* apObject)
	{
		if (m_pObject != apObject)
		{
			if (apObject)
				apObject->IncRef();
			T* pOld = m_pObject;
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
		return *this;
	}

	// Takes apObject, reading the held object out first and releasing it last.
	void Set(T* apObject) throw()
	{
		T* pOld = m_pObject;
		if (pOld != apObject)
		{
			if (apObject)
				apObject->IncRef();
			m_pObject = apObject;
			if (pOld)
				pOld->DecRef();
		}
	}

	operator T*() const { return m_pObject; }

	T* m_pObject;	// 0x00
};

// A handle: 21 bits of slot index, 5 bits of age and a used flag.
template <int kBlockBits, int kHandleBits>
class BSUntypedPointerHandle
{
public:
	uint32_t uiHandle;	// 0x00
};

template <class T, class Untyped>
class BSPointerHandle : public Untyped
{
};

struct HandleEntry
{
	uint32_t uiHandle;		// 0x00
	uint32_t uiUnk04;		// 0x04
	BSHandleRefObject* pObject;	// 0x08, points 0x20 into the object
};

extern HandleEntry BSPointerHandleManager_HandleEntries[];

// Owns the slot table BSPointerHandleManager_HandleEntries; the lookup is done in the interface below.
class HandleManager
{
};

template <class T, class HandleManagerT>
class BSPointerHandleManagerInterface
{
public:
	typedef BSPointerHandle<T, BSUntypedPointerHandle<21, 5> > Handle;

	static bool GetSmartPointer_140c7fbc0(Handle& aHandle, NiPointer<T>& spSmartPointerOut);
};

// Resolves aHandle into spSmartPointerOut and clears the handle if the slot no longer belongs to it.
template <>
bool BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::GetSmartPointer_140c7fbc0(Handle& aHandle, NiPointer<TESObjectREFR>& spSmartPointerOut)
{
	uint32_t uiHandle = aHandle.uiHandle;
	if (uiHandle)
	{
		uint32_t uiIndex = uiHandle & 0x1fffff;
		uint32_t uiAge = uiHandle & 0x3e00000;
		HandleEntry* pEntry = &BSPointerHandleManager_HandleEntries[uiIndex];
		spSmartPointerOut.Set(pEntry->pObject ? static_cast<TESObjectREFR*>(pEntry->pObject) : 0);
		if ((pEntry->uiHandle & 0x4000000) == 0
			|| (pEntry->uiHandle & 0x3e00000) != uiAge
			|| static_cast<TESObjectREFR*>(spSmartPointerOut)->GetHandleIndex() != uiIndex)
		{
			aHandle.uiHandle = 0;
			spSmartPointerOut = 0;
		}
	}
	else
	{
		spSmartPointerOut = 0;
	}
	return spSmartPointerOut != 0;
}
}   // namespace f4m_140c7fbc0

// @f4 0x142a980b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a980c0 {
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
}   // namespace f4m_142a980c0

// @f4 0x142a980e0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a980f0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a980f0

// @f4 0x142a980f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a98100 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a98100

// @f4 0x142a98100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a98110 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a98110

// @f4 0x142a98110
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a98120 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a98120

// @f4 0x142a98120
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a98130 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a98130

// @f4 0x142a98140
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a98150 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a98150

// @f4 0x142a98160
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a98170 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a98170

// @f4 0x142a98170
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a98180 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a98180

// @f4 0x142a98190
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a981a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a981a0

// @f4 0x142a981b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a981c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a981c0

// @f4 0x142a981d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a981e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a981e0

// @f4 0x142a981f0
// `anonymous namespace'::`dynamic initializer for 'scriptRegistrar''   scripteffect.cpp:237
namespace f4m_142a98200 {
extern unsigned char DAT_145a6ad41[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, int64_t);
void ScriptEffect_Instantiate();

void init_scriptRegistrar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ad41, 1, ScriptEffect_Instantiate, 0, 0);
}
}   // namespace f4m_142a98200

// @f4 0x142a98220
// `anonymous namespace'::`dynamic initializer for 'spawnScriptedRegistar''   scripteffect.cpp:236
namespace f4m_142a98230 {
extern unsigned char DAT_145a6ad40[];

void ActiveEffectFactory_AutoAERegistrar_ctor(void*, uint32_t, void (*)(), int, void (*)());
void ScriptedRefEffect_CheckTarget();
void ScriptedRefEffect_Instantiate();

void init_spawnScriptedRegistar()
{
    ActiveEffectFactory_AutoAERegistrar_ctor(DAT_145a6ad40, 43, ScriptedRefEffect_Instantiate, 0, ScriptedRefEffect_CheckTarget);
}
}   // namespace f4m_142a98230

// @f4 0x142a98250
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a98260 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6ad64;
extern float DAT_145a6ad68;

// Copies one float constant into three float globals.
void bhkConvert_init_vBS2HkScaleSC() {
    float value = fBS2HkScaleSC_f;
    vBS2HkScaleSC_f = value;
    DAT_145a6ad64 = value;
    DAT_145a6ad68 = value;
}
}   // namespace f4m_142a98260

// @f4 0x142a98280
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a98290 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6ad54;
extern float DAT_145a6ad58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6ad54 = fHk2BSScaleSC;
	DAT_145a6ad58 = fHk2BSScaleSC;
}
}   // namespace f4m_142a98290

// @f4 0x142bd5e70
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd5e80 {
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
void DestroyNiPtrArray_142bd5e80() {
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
}   // namespace f4m_142bd5e80

// @f4 0x142bd5ed0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd5ee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd5ee0

// @f4 0x142bd5ee0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd5ef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd5ef0

// @f4 0x142bd5ef0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd5f00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd5f00
