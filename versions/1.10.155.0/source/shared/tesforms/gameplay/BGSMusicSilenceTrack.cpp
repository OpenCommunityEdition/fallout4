#include "f4_common.h"
#include "BSTArray.h"
#include "BSFixedString.h"
#include <intrin.h>
#include <new>
#include <stdlib.h>
#include <stdint.h>
#include <stddef.h>
#include <windows.h>
#include "MemoryManager.h"

// @f4 0x1404b88c0
// BGSMusicSilenceTrack::GetTrackTypeS   bgsmusicsilencetrack.cpp:39
namespace f4m_1404b88d0 {
extern int DAT_1459d9b70;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSMusicSilenceTrack_GetTrackTypeS()
{
    if (DAT_1459d9b70 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9b70, "BGSMusicSilenceTrack", 0, 0);
    }
    return DAT_1459d9b70;
}
}   // namespace f4m_1404b88d0

// @f4 0x1404b8900
// BGSMusicSilenceTrack::Load   bgsmusicsilencetrack.cpp:97
namespace f4m_1404b8910 {
// Loads a silence music track from its plugin record: each subrecord the base track knows is handed to it, and the
// FLTV subrecord gives the duration.
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.
class TESFile
{
public:
    uint32_t TESFile_GetTESChunk();            // TESFile::GetTESChunk (src: CommonLibF4 TESFile.h, id 641361)
    bool TESFile_NextChunk();                // moves to the next subrecord
    void TESFile_GetChunkData(void* data, uint32_t size);
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack
{
public:
    bool BGSMusicTrack_IsConditionChunk(uint32_t type);
    void BGSMusicTrack_LoadConditions(TESFile* file);

    unsigned char unknown000[0x18];
};

// src: RTTI (BGSMusicSilenceTrack); the field as the record format names it (xEdit: FLTV, Duration).
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void BGSMusicSilenceTrack_Load(TESFile* file);

    float duration;
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_Load(TESFile* file)
{
    uint32_t type = file->TESFile_GetTESChunk();
    while (type)
    {
        if (BGSMusicTrack_IsConditionChunk(type))
            BGSMusicTrack_LoadConditions(file);
        else if (type == 0x56544C46)     // 'FLTV'
            file->TESFile_GetChunkData(&duration, sizeof(duration));
        if (!file->TESFile_NextChunk())
            break;
        type = file->TESFile_GetTESChunk();
    }
}
}   // namespace f4m_1404b8910

// @f4 0x1404b8990
// BGSMusicSilenceTrack::DoUpdate   bgsmusicsilencetrack.cpp:49
namespace f4m_1404b89a0 {
extern unsigned long long (*imp_GetTickCount64)();


class BGSMusicSilenceTrack
{
public:
    virtual void Dummy0();
    virtual void Dummy1();
    virtual void Dummy2();
    virtual void Dummy3();
    virtual void Dummy4();
    virtual void Dummy5();
    virtual void Dummy6();
    virtual void Dummy7();
    virtual int GetState();

    void BGSMusicSilenceTrack_DoUpdate();

    int state;          // 0x08
    char pad0c[0x18 - 0x0c];
    float duration;     // 0x18
    char pad1c[4];
    unsigned long long startTime;   // 0x20
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_DoUpdate()
{
    uint64_t limit = (uint64_t)(int64_t)(duration * 1000.0f);
    if (GetState() == 1)
    {
        if (imp_GetTickCount64() - startTime > (uint32_t)limit)
            state = 4;
    }
}
}   // namespace f4m_1404b89a0

// @f4 0x1404b89f0
// BGSMusicSilenceTrack::DoPlay   bgsmusicsilencetrack.cpp:59
namespace f4m_1404b8a00 {
// Plays the silent track: resumed from a pause, its play time moves on by the paused time; otherwise it starts now. Its status becomes playing (1).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSIMusicTrack); slots 00-08 and trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();
    virtual void DoUpdate();
    virtual void DoPlay();
    virtual void DoPause();
    virtual void DoFinish(bool immediate, float fadeTime);
    virtual float GetDurationImpl() const;
    virtual uint32_t GetType() const;
    virtual bool TestCanPlay() const;
    virtual int32_t GetMusicStatus() const;   // MUSIC_STATUS

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSilenceTrack); the tick count fields are named in our own words
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void BGSMusicSilenceTrack_DoPlay();   // BGSMusicSilenceTrack's DoPlay (src: CommonLibF4 FormComponents.h, slot 02)

    unsigned char unknown010[0x10];
    ULONGLONG playTickCount;    // 020
    ULONGLONG pauseTickCount;   // 028
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_DoPlay()
{
    ULONGLONG now = GetTickCount64();
    if (GetMusicStatus() == 2)
    {
        playTickCount += now - pauseTickCount;
        trackStatus = 1;
        return;
    }
    playTickCount = now;
    trackStatus = 1;
}
}   // namespace f4m_1404b8a00

// @f4 0x1404b8a50
// BGSMusicSilenceTrack::DoPause   bgsmusicsilencetrack.cpp:77
namespace f4m_1404b8a60 {
// Pauses the silent track: remembers the tick count at the pause and sets the status to paused (2).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).


// Private stand-ins until include/ has the types.

// src: RTTI (BSIMusicTrack); trackStatus after CommonLibF4 FormComponents.h
class BSIMusicTrack
{
public:
    virtual ~BSIMusicTrack();

    int32_t trackStatus;   // 08
};

// src: RTTI (BGSMusicTrack)
class BGSMusicTrack : public BSIMusicTrack
{
};

// src: RTTI (BGSMusicSilenceTrack); the tick count field is named in our own words
class BGSMusicSilenceTrack : public BGSMusicTrack
{
public:
    void BGSMusicSilenceTrack_DoPause();   // BGSMusicSilenceTrack's DoPause (src: CommonLibF4 FormComponents.h, slot 03)

    unsigned char unknown010[0x18];
    ULONGLONG pauseTickCount;   // 028
};

void BGSMusicSilenceTrack::BGSMusicSilenceTrack_DoPause()
{
    pauseTickCount = GetTickCount64();
    trackStatus = 2;
}
}   // namespace f4m_1404b8a60

// @f4 0x1404b8a80
// BGSMusicSilenceTrack::DoFinish   bgsmusicsilencetrack.cpp:85
namespace f4m_1404b8a90 {
struct Object_1404b8a90
{
    void BGSMusicSilenceTrack_DoFinish();

    uint8_t unk00[0x8];
    uint32_t value; // 0x08
};

// Sets the field at 0x8 to 4.
void Object_1404b8a90::BGSMusicSilenceTrack_DoFinish()
{
    value = 4;
}
}   // namespace f4m_1404b8a90

// @f4 0x1404b8a90
// AutoRegisterCreator<BGSMusicSilenceTrack,BSTCreateFactoryManager<unsigned int,BSIMusicTrack,8> >::AutoRegisterCreator<BGSMusicSilenceTrack,BSTCreateFactoryManager<unsigned int,BSIMusicTrack,8> >   bstcreatefactory.h:124
namespace f4m_1404b8aa0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const DAT_142c90df8;
// vtable of AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const DAT_142c90e18;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): the AutoRegisterFactory base registers the creator under its key with the BSIMusicTrack
// factory manager, then the derived vtable is installed.
const void** AutoRegisterCreator_BGSMusicSilenceTrack(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c90df8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    *creator = &DAT_142c90e18;
    return creator;
}
}   // namespace f4m_1404b8aa0

// @f4 0x1404b8ae0
// AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack,BSIMusicTrack>,BSTCreateFactoryManager<unsigned int,BSIMusicTrack,8> >::AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack,BSIMusicTr   bstfactory.h:205
namespace f4m_1404b8af0 {
// vtable of AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
extern const void* const DAT_142c90df8;

void* BSTSingletonImplicit_QInstance();
void BSTScatterTableBase_SetAtImpl(void* creators, const unsigned int& key, const void* const* creator);

// src: RTTI AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// (constructor): registers the creator under its key with the BSIMusicTrack factory manager.
const void** AutoRegisterFactory_BGSMusicSilenceTrack(const void** creator, const unsigned int& key)
{
    *creator = &DAT_142c90df8;
    const void* self = creator;
    BSTScatterTableBase_SetAtImpl(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8, key, &self);
    return creator;
}
}   // namespace f4m_1404b8af0

// @f4 0x1404b8b40
// BGSMusicSilenceTrack::BGSMusicSilenceTrack   bgsmusicsilencetrack.h:37
namespace f4m_1404b8b50 {
struct Object
{
	void** pVtable;
	char pad08[0x10];
	unsigned int u18;
	char pad1c[0x4];
	unsigned __int64 u20;
	unsigned __int64 u28;
};
extern void* DAT_142c90d68[];
void BGSMusicTrack_ctor(Object* apThis);

Object* BGSMusicSilenceTrack_ctor(Object* apThis)
{
	BGSMusicTrack_ctor(apThis);
	apThis->pVtable = DAT_142c90d68;
	apThis->u18 = 0;
	apThis->u20 = 0;
	apThis->u28 = 0;
	return apThis;
}
}   // namespace f4m_1404b8b50

// @f4 0x1404b8bb0
// AutoRegisterCreator<BGSMusicSilenceTrack,BSTCreateFactoryManager<unsigned int,BSIMusicTrack,8> >::`scalar deleting destructor'
namespace f4m_1404b8bc0 {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterCreator<BGSMusicSilenceTrack, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterCreator_BGSMusicSilenceTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_1404b8bc0

// @f4 0x1404b8c00
// AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack,BSIMusicTrack>,BSTCreateFactoryManager<unsigned int,BSIMusicTrack,8> >::`scalar deleting destructor'
namespace f4m_1404b8c10 {
class BSIMusicTrack;

// Interface for factory creators producing objects of type T0.
template <class T0>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   AutoRegisterFactory<BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>, BSTCreateFactoryManager<unsigned int, BSIMusicTrack, 8>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSIMusicTrack>* AutoRegisterFactory_BSTDerivedCreator_BGSMusicSilenceTrack_BSIMusicTrack_ScalarDeletingDestructor(IBSTCreator<BSIMusicTrack>* object, uint32_t flags)
{
    object->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b8c10

// @f4 0x1404b8c50
// BSTDerivedCreator<BGSMusicSilenceTrack,BSIMusicTrack>::`scalar deleting destructor'
namespace f4m_1404b8c60 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    return &DAT_1438cc980;
}

class BSIMusicTrack;

// src: RTTI
template <class T>
struct IBSTCreator {
    virtual ~IBSTCreator() {}
    virtual T* Create() const = 0;
};

// Deleting destructor of the music-track creator: destroys it and frees it when asked to.
IBSTCreator<BSIMusicTrack>* BSTDerivedCreator_scalar_deleting_destructor(IBSTCreator<BSIMusicTrack>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSIMusicTrack>::~IBSTCreator();
    if (flags & 1)
        MemoryManager_Deallocate(GetMemoryManager(), creator, false);
    return creator;
}
}   // namespace f4m_1404b8c60

// @f4 0x1404b8ca0
// BGSMusicSilenceTrack::`scalar deleting destructor'
namespace f4m_1404b8cb0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void BGSMusicTrack_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* BGSMusicSilenceTrack_scalar_deleting_destructor(void* object, uint32_t flags)
{
    BGSMusicTrack_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1404b8cb0

// @f4 0x1404b8d00
// BSTDerivedCreator<BGSMusicSilenceTrack,BSIMusicTrack>::Create   bstcreatefactory.h:110
namespace f4m_1404b8d10 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)

void MemoryManager_UpdateInitState(void* manager, int* state);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);

class BSIMusicTrack;

class BSIMusicTrack_FUN_1404ba1d0
{
public:
    BSIMusicTrack_FUN_1404ba1d0() throw();
    virtual void Dummy0();

    char pad08[0x18 - 8];
};

class BGSMusicSilenceTrack : public BSIMusicTrack_FUN_1404ba1d0
{
public:
    BGSMusicSilenceTrack() throw() : field18(0), field20(0), field28(0) {}

    static void* operator new(size_t size) throw()
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return MemoryManager_Allocate(&DAT_1438cc980, size, 0, false);
    }

    virtual void Dummy0();

    uint32_t field18;
    void* field20;
    void* field28;
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
    virtual void Dummy0();
    Base* BSTDerivedCreator_Create();
};

template <>
BSIMusicTrack* BSTDerivedCreator<BGSMusicSilenceTrack, BSIMusicTrack>::BSTDerivedCreator_Create()
{
    return (BSIMusicTrack*)new BGSMusicSilenceTrack();
}
}   // namespace f4m_1404b8d10

// @f4 0x1404b8d70
// BSTDerivedCreator<BGSMusicSilenceTrack,BSIMusicTrack>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")
namespace f4m_1404b8d80 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSIMusicTrack_DESTRUCTOR_DECLARED
#define BSIMusicTrack_DESTRUCTOR_DECLARED
class BSIMusicTrack {
public:
    virtual ~BSIMusicTrack();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSIMusicTrack* product)
{
    delete product;
}
}   // namespace f4m_1404b8d80
#pragma pop_macro("BSIMusicTrack_DESTRUCTOR_DECLARED")

// @f4 0x1404b8d90
// BGSMusicSilenceTrack::GetDurationImpl   bgsmusicsilencetrack.h:69
namespace f4m_1404b8da0 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    float unk18;
};

float BGSMusicSilenceTrack_GetDurationImpl(C* self)
{
    return self->unk18;
}
}   // namespace f4m_1404b8da0

// @f4 0x1404b8da0
// BGSMusicSilenceTrack::GetType   bgsmusicsilencetrack.h:66
namespace f4m_1404b8db0 {
extern int DAT_1459d9b70;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int BGSMusicSilenceTrack_GetType()
{
    if (DAT_1459d9b70 == 0)
    {
        BSCRC32_GenerateCRC(&DAT_1459d9b70, "BGSMusicSilenceTrack", 0, 0);
    }
    return DAT_1459d9b70;
}
}   // namespace f4m_1404b8db0

// @f4 0x1429d00c0
// `dynamic initializer for 'registerBGSMusicSilenceTrack''   bgsmusicsilencetrack.cpp:28
namespace f4m_1429d00d0 {
extern uint32_t DAT_1459d9b70;
extern void* registerBGSMusicSilenceTrack_f;
extern char DAT_142c90df8;
extern char DAT_142c90e18;
extern char destroy_registerBGSMusicSilenceTrack;

struct Registry {
    uint8_t pad_00[0xd8];
    void* table;
};

void BSCRC32_GenerateCRC(uint32_t* id, const char* name, int flag_a, int flag_b);
void* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flag);
bool BSTScatterTableKernel_SetAt(Registry* registry, void* table, uint32_t key, uint32_t* id, void** factory, void* result);
void BSTScatterTableBase_Rehash(Registry* registry);
int atexit_f(void* function);

// Registers a creator with the factory manager during static initialisation.
int init_registerBGSMusicSilenceTrack() {
    if (DAT_1459d9b70 == 0) {
        BSCRC32_GenerateCRC(&DAT_1459d9b70, "BGSMusicSilenceTrack", 0, 0);
    }
    {
        uint8_t result;
        uint32_t id = DAT_1459d9b70;
        registerBGSMusicSilenceTrack_f = &DAT_142c90df8;
        void* factory = &registerBGSMusicSilenceTrack_f;
        Registry* registry = reinterpret_cast<Registry*>(static_cast<char*>(BSTSingletonImplicit_QInstance()) + 8);
        uint32_t key;
        BSCRC32_GenerateCRC_2(&key, id, 0);
        uint32_t hash = key;
        while (!BSTScatterTableKernel_SetAt(registry, registry->table, hash, &id, &factory, &result)) {
            BSTScatterTableBase_Rehash(registry);
        }
    }
    registerBGSMusicSilenceTrack_f = &DAT_142c90e18;
    return atexit_f(&destroy_registerBGSMusicSilenceTrack);
}
}   // namespace f4m_1429d00d0

// @f4 0x142b6bc60
// `dynamic atexit destructor for 'registerBGSMusicSilenceTrack''
namespace f4m_142b6bc70 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c90cc8;
extern void* registerBGSMusicSilenceTrack_f;

void destroy_registerBGSMusicSilenceTrack_2()
{
    registerBGSMusicSilenceTrack_f = &DAT_142c90cc8;
}
}   // namespace f4m_142b6bc70
