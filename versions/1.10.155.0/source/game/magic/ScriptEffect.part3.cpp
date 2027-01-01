#include "f4_common.h"
#include <intrin.h>
#include "TESForm.h"
#include "MemoryManager.h"
#include "BSSpinLock.h"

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
