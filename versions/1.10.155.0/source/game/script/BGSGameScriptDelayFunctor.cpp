#include "f4_common.h"
#include <new>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSSpinLock.h"
#include "BSFixedString.h"

// @f4 0x1412d45d0
// GameScript::DelayFunctor::~DelayFunctor   bgsgamescriptdelayfunctor.cpp:34
namespace f4m_1412d45e0 {
// The destructor of GameScript::DelayFunctor: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace GameScript {
// src: RTTI
class DelayFunctor {
public:
    virtual ~DelayFunctor();
};
}

GameScript::DelayFunctor::~DelayFunctor()
{
}
}   // namespace f4m_1412d45e0

// @f4 0x1412d45f0
// GameScript::DelayFunctor::WantsRequeue   bgsgamescriptdelayfunctor.cpp:40
namespace f4m_1412d4600 {
// Always false (a trivial override).
bool GameScript_DelayFunctor_WantsRequeue()
{
    return false;
}
}   // namespace f4m_1412d4600

// @f4 0x1412d4600
// GameScript::DelayFunctor::Save   bgsgamescriptdelayfunctor.cpp:48
namespace f4m_1412d4610 {
struct Cursor_1412d4610
{
    uint8_t  unk00[0x10];
    uint8_t* position; // 0x10
};

// A save buffer: writes go straight into memory when it has a cursor, otherwise through the virtual writer.
struct Buffer_1412d4610
{
    virtual void     unk00();
    virtual void     unk01();
    virtual void     unk02();
    virtual void     unk03();
    virtual void     unk04();
    virtual uint32_t WriteBytes(uint32_t size, const void* data); // slot 5

    uint32_t BSStorage_PrepareStreamBuffer(uint32_t size); // reserves room; nonzero on failure

    template <class T>
    __forceinline uint32_t Write(T value)
    {
        if (direct && cursor)
        {
            uint32_t error = BSStorage_PrepareStreamBuffer(sizeof(T));
            if (error)
            {
                return error;
            }
            Cursor_1412d4610* target = cursor;
            *reinterpret_cast<T*>(target->position) = value;
            target->position += sizeof(T);
            return 0;
        }
        return WriteBytes(sizeof(T), &value);
    }

    uint64_t          unk08;
    Cursor_1412d4610* cursor; // 0x10
    bool              direct; // 0x18
};

struct Object_1412d4610
{
    virtual void    unk00();
    virtual void    unk01();
    virtual void    unk02();
    virtual void    unk03();
    virtual uint8_t GetType();                        // slot 4
    virtual bool    SaveData(Buffer_1412d4610* buffer); // slot 5

    bool GameScript_DelayFunctor_Save(Buffer_1412d4610* buffer);

    uint32_t unk08;
    uint32_t id; // 0x0C
};

// Writes the object's type byte and id, then its own data.
bool Object_1412d4610::GameScript_DelayFunctor_Save(Buffer_1412d4610* buffer)
{
    uint8_t type = GetType();
    if (type < 0x1F && !buffer->Write(type) && !buffer->Write(id) && SaveData(buffer))
    {
        return true;
    }
    return false;
}
}   // namespace f4m_1412d4610

// @f4 0x1412d4700
// GameScript::DelayFunctor::LoadAndCreate   bgsgamescriptdelayfunctor.cpp:70
namespace f4m_1412d4710 {
namespace BSStorageDefs
{
    enum ErrorCode { kSuccess };
}

class BSStorage
{
public:
    virtual ~BSStorage();
    virtual uint64_t GetSize() const;
    virtual uint64_t GetPosition() const;
    virtual BSStorageDefs::ErrorCode Seek(uint64_t position);
    virtual BSStorageDefs::ErrorCode Read(uint64_t size, unsigned char* destination) const;
};

class BSIntrusiveRefCounted
{
public:
    volatile long refCount;
};

struct BSTSmartPointerIntrusiveRefCount
{
    template <class T> static void Detach(T* object)
    {
        if (_InterlockedDecrement(&object->refCount) == 0) {
            delete object;
        }
    }
};

template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount> class BSTSmartPointer
{
public:
    void reset()
    {
        T* old = pPtr;
        if (old) {
            pPtr = 0;
            RefCount::Detach(old);
        }
    }

    T* operator->() const { return pPtr; }
    operator bool() const { return pPtr != 0; }

private:
    T* pPtr;
};

namespace GameScript
{
    class DelayFunctor : public BSIntrusiveRefCounted
    {
    public:
        virtual ~DelayFunctor();
        static bool LoadAndCreate(const BSStorage& aStorage, unsigned int aScriptSaveVersion,
            BSTSmartPointer<DelayFunctor>& arspNewFunctor, bool& arDataValid);

    private:
        bool Load(const BSStorage& aStorage, unsigned int aScriptSaveVersion, bool& arDataValid);
        unsigned int uiStackID;
    };

    class DelayFunctorFactory
    {
    public:
        virtual ~DelayFunctorFactory();
        virtual void Create(BSTSmartPointer<DelayFunctor>& arspNewFunctor) const;
    };
}

extern bool DAT_145adc900;
extern const GameScript::DelayFunctorFactory* DAT_145adc910[31];

namespace GameScript
{
    // src: PC_PDB_2019 0x1412d4710
    bool DelayFunctor::LoadAndCreate(const BSStorage& aStorage, unsigned int aScriptSaveVersion,
        BSTSmartPointer<DelayFunctor>& arspNewFunctor, bool& arDataValid)
    {
        arspNewFunctor.reset();
        unsigned char type;
        bool loaded = false;
        if (aStorage.Read(sizeof(type), &type) == BSStorageDefs::kSuccess && type < 31) {
            const DelayFunctorFactory* factory = 0;
            const int index = type;
            if (!DAT_145adc900) {
                memset(DAT_145adc910, 0, sizeof(DAT_145adc910));
                DAT_145adc900 = true;
            }
            if (index < 31) {
                factory = DAT_145adc910[index];
            }
            loaded = factory != 0;
            if (loaded) {
                factory->Create(arspNewFunctor);
                if (arspNewFunctor) {
                    loaded = arspNewFunctor->Load(aStorage, aScriptSaveVersion, arDataValid);
                }
            }
        }
        return loaded && arspNewFunctor;
    }
}
}   // namespace f4m_1412d4710

// @f4 0x1412d4810
// GameScript::DelayFunctor::Load   bgsgamescriptdelayfunctor.cpp:103
namespace f4m_1412d4820 {
class Stream_1412d4820
{
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3();
    virtual int Read(uint32_t size, void* out);
};

class Object_1412d4820
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual bool Load(Stream_1412d4820* stream, uint32_t arg, void* extra);

    bool GameScript_DelayFunctor_Load(Stream_1412d4820* stream, uint32_t arg, void* extra);

    char pad08[4];
    uint32_t value;     // 0x0c
};

bool Object_1412d4820::GameScript_DelayFunctor_Load(Stream_1412d4820* stream, uint32_t arg, void* extra)
{
    uint32_t v;
    if (stream->Read(4, &v) == 0)
    {
        value = v;
        if (Load(stream, arg, extra))
            return true;
    }
    return false;
}
}   // namespace f4m_1412d4820

// @f4 0x1412d4890
// GameScript::DelayFunctorFactory::~DelayFunctorFactory   bgsgamescriptdelayfunctor.cpp:115
namespace f4m_1412d48a0 {
// The destructor of GameScript::DelayFunctorFactory: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

namespace GameScript {
// src: RTTI
class DelayFunctorFactory {
public:
    virtual ~DelayFunctorFactory();
};
}

GameScript::DelayFunctorFactory::~DelayFunctorFactory()
{
}
}   // namespace f4m_1412d48a0

// @f4 0x1412d48b0
// GameScript::DelayFunctorFactory::GetFactory   bgsgamescriptdelayfunctor.cpp:122
namespace f4m_1412d48c0 {
extern "C" void* memset_f(void* dest, int value, size_t size);
extern "C" char DAT_145adc900;
extern "C" void* DAT_145adc910;

extern "C" void* GameScript_DelayFunctorFactory_GetFactory(int index)
{
    if (DAT_145adc900 == 0) {
        memset_f(&DAT_145adc910, 0, 0xF8);
        DAT_145adc900 = 1;
    }
    if (index < 0x1F) {
        return (&DAT_145adc910)[index];
    }
    return nullptr;
}
}   // namespace f4m_1412d48c0

// @f4 0x1412d4910
// GameScript::DelayFunctorFactory::RegisterFactory   bgsgamescriptdelayfunctor.cpp:134
namespace f4m_1412d4920 {
extern "C" void* memset_f(void* dest, int value, size_t count);
extern "C" char DAT_145adc900;
extern "C" char DAT_145adc910;

extern "C" void GameScript_DelayFunctorFactory_RegisterFactory(int index, void* value)
{
    if (DAT_145adc900 == 0) {
        memset_f(&DAT_145adc910, 0, 0xF8);
        DAT_145adc900 = 1;
    }
    if (index < 0x1F) {
        reinterpret_cast<void**>(&DAT_145adc910)[index] = value;
    }
}
}   // namespace f4m_1412d4920

// @f4 0x1412d4970
// GameScript::DelayFunctorFactory::UnregisterFactory   bgsgamescriptdelayfunctor.cpp:146
namespace f4m_1412d4980 {
extern uint8_t DAT_145adc900;
extern void* DAT_145adc910[31];

void GameScript_DelayFunctorFactory_UnregisterFactory(int index)
{
    if (!DAT_145adc900)
    {
        memset(DAT_145adc910, 0, sizeof(DAT_145adc910));
        DAT_145adc900 = 1;
    }

    if (index < 0x1f)
        DAT_145adc910[index] = 0;
}
}   // namespace f4m_1412d4980

// @f4 0x1412d49c0
// BSTSmartPointer<GameScript::DelayFunctor,BSTSmartPointerIntrusiveRefCount>::operator=   bstsmartpointer.h:175
namespace f4m_1412d49d0 {
// A reference-counted object with a virtual destructor; the count lives at +0x8.  src: modding community (BSIntrusiveRefCounted)
struct RefObject {
    virtual ~RefObject();
    volatile long refCount;
};

// A counted pointer.  src: modding community (BSTSmartPointer)
struct RefPtr {
    RefObject* object;

    RefPtr* BSTSmartPointer_op_assign(RefObject* other);
};

// Takes a reference to the new object and releases the old one.
RefPtr* RefPtr::BSTSmartPointer_op_assign(RefObject* other)
{
    RefObject* old = object;
    if (other != old) {
        if (other)
            _InterlockedIncrement(&other->refCount);
        object = other;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            delete old;
    }
    return this;
}
}   // namespace f4m_1412d49d0

// @f4 0x1412d4a30
// GameScript::DelayFunctor::`scalar deleting destructor'
namespace f4m_1412d4a40 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVDelayFunctor@GameScript@@)
namespace GameScript {
    class DelayFunctor : public BSIntrusiveRefCounted {
    public:
        virtual ~DelayFunctor() {}
    };
}

// src: RTTI (slot 0 of GameScript::DelayFunctor's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GameScript::DelayFunctor* object, unsigned int flags)
{
    object->GameScript::DelayFunctor::~DelayFunctor();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1412d4a40

// @f4 0x1412d4a80
// GameScript::DelayFunctorFactory::`scalar deleting destructor'
namespace f4m_1412d4a90 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVDelayFunctorFactory@GameScript@@)
namespace GameScript {
    class DelayFunctorFactory {
    public:
        virtual ~DelayFunctorFactory() {}
    };
}

// src: RTTI (slot 0 of GameScript::DelayFunctorFactory's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(GameScript::DelayFunctorFactory* object, unsigned int flags)
{
    object->GameScript::DelayFunctorFactory::~DelayFunctorFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_1412d4a90

// @f4 0x1412d4ae0
// GameScript::`anonymous namespace'::InitializeFactories   bgsgamescriptdelayfunctor.cpp:23
namespace f4m_1412d4af0 {
void memset_f(char*, uint32_t, uint32_t);
extern char DAT_145adc910[];
extern uint8_t DAT_145adc900;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void GameScript_InitializeFactories()
{
    uint8_t value1 = DAT_145adc900;
    if (value1 == 0) {
        memset_f(DAT_145adc910, 0, 0xF8);
        DAT_145adc900 = 1;
    }
}
}   // namespace f4m_1412d4af0

// @f4 0x142ad24d0
// BSScript::Constants::`dynamic initializer for 'sBaseObjectNameC''   bsscriptconstants.h:46
namespace f4m_142ad24e0 {
struct BSFixedString;
extern BSFixedString sBaseObjectNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sBaseObjectNameC();
int atexit_f(void (*function)());

// Builds the global "ScriptObject" string and schedules its release.  src: STRING "ScriptObject"
int BSScript_Constants_init_sBaseObjectNameC()
{
    BSFixedString_ctor(&sBaseObjectNameC_f, "ScriptObject");
    return atexit_f(BSScript_Constants_destroy_sBaseObjectNameC);
}
}   // namespace f4m_142ad24e0

// @f4 0x142ad2500
// BSScript::Constants::`dynamic initializer for 'sEmptyStateNameC''   bsscriptconstants.h:42
namespace f4m_142ad2510 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sEmptyStateNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sEmptyStateNameC();

void BSScript_Constants_init_sEmptyStateNameC()
{
    BSFixedString_ctor(sEmptyStateNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sEmptyStateNameC);
}
}   // namespace f4m_142ad2510

// @f4 0x142ad2530
// BSScript::Constants::`dynamic initializer for 'sSelfVarNameC''   bsscriptconstants.h:45
namespace f4m_142ad2540 {
struct BSFixedString;
extern BSFixedString sSelfVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sSelfVarNameC();
int atexit_f(void (*function)());

// Builds the global "self" string and schedules its release.  src: STRING "self"
int BSScript_Constants_init_sSelfVarNameC()
{
    BSFixedString_ctor(&sSelfVarNameC_f, "self");
    return atexit_f(BSScript_Constants_destroy_sSelfVarNameC);
}
}   // namespace f4m_142ad2540

// @f4 0x142ad2560
// BSScript::Constants::`dynamic initializer for 'sStateVarNameC''   bsscriptconstants.h:44
namespace f4m_142ad2570 {
struct BSFixedString;
extern BSFixedString sStateVarNameC_f;
void BSFixedString_ctor(BSFixedString* string, const char* text);
void BSScript_Constants_destroy_sStateVarNameC();
int atexit_f(void (*function)());

// Builds the global "::State" string and schedules its release.  src: STRING "::State"
int BSScript_Constants_init_sStateVarNameC()
{
    BSFixedString_ctor(&sStateVarNameC_f, "::State");
    return atexit_f(BSScript_Constants_destroy_sStateVarNameC);
}
}   // namespace f4m_142ad2570

// @f4 0x142ad2590
// BSScript::Constants::`dynamic initializer for 'sUngroupedPropertyGroupNameC''   bsscriptconstants.h:43
namespace f4m_142ad25a0 {
extern unsigned char DAT_142c4bb83[];
extern unsigned char sUngroupedPropertyGroupNameC_f[];
void BSFixedString_ctor(void*, void*);
void atexit_f(void (*)());
void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC();

void BSScript_Constants_init_sUngroupedPropertyGroupNameC()
{
    BSFixedString_ctor(sUngroupedPropertyGroupNameC_f, DAT_142c4bb83);
    atexit_f(BSScript_Constants_destroy_sUngroupedPropertyGroupNameC);
}
}   // namespace f4m_142ad25a0

// @f4 0x142bf6e80
// BSScript::Constants::`dynamic atexit destructor for 'sBaseObjectNameC''
namespace f4m_142bf6e90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sBaseObjectNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sBaseObjectNameC() { BSFixedString_dtor(&sBaseObjectNameC_f); }
}   // namespace f4m_142bf6e90

// @f4 0x142bf6e90
// BSScript::Constants::`dynamic atexit destructor for 'sEmptyStateNameC''
namespace f4m_142bf6ea0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sEmptyStateNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sEmptyStateNameC() { BSFixedString_dtor(&sEmptyStateNameC_f); }
}   // namespace f4m_142bf6ea0

// @f4 0x142bf6ea0
// BSScript::Constants::`dynamic atexit destructor for 'sSelfVarNameC''
namespace f4m_142bf6eb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sSelfVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sSelfVarNameC() { BSFixedString_dtor(&sSelfVarNameC_f); }
}   // namespace f4m_142bf6eb0

// @f4 0x142bf6eb0
// BSScript::Constants::`dynamic atexit destructor for 'sStateVarNameC''
namespace f4m_142bf6ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sStateVarNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sStateVarNameC() { BSFixedString_dtor(&sStateVarNameC_f); }
}   // namespace f4m_142bf6ec0

// @f4 0x142bf6ec0
// BSScript::Constants::`dynamic atexit destructor for 'sUngroupedPropertyGroupNameC''
namespace f4m_142bf6ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char sUngroupedPropertyGroupNameC_f;
void BSFixedString_dtor(void *object);

void BSScript_Constants_destroy_sUngroupedPropertyGroupNameC() { BSFixedString_dtor(&sUngroupedPropertyGroupNameC_f); }
}   // namespace f4m_142bf6ed0
