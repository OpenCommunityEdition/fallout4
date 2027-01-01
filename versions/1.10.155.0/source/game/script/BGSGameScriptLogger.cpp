#include "f4_common.h"
#include "MemoryManager.h"

// @f4 0x14131bae0
// GameScript::Logger::~Logger   bgsgamescriptlogger.cpp:18
namespace f4m_14131baf0 {
// The engine's fixed string; only its destructor is needed here.  src: reasoned name
class BSFixedString
{
public:
    ~BSFixedString();

    void* m_pData;  // 0x00
};

// The manager instance and its initialisation guard.  src: reasoned name
extern "C" uint8_t DAT_1438cc980[];
extern "C" uint32_t DAT_1438cce00;

extern "C" void MemoryManager_UpdateInitState(void* pObject, uint32_t* puiState);
extern "C" void BSLog_dtor(void* pBuffer);

// The manager, initialising the instance on first use.  src: reasoned name
inline MemoryManager* GetMemoryManager()
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return (MemoryManager*)DAT_1438cc980;
}

// The script log writer's base, whose destructor is the next step of the chain.  src: reasoned name
class _FUN_14270a220
{
public:
    virtual ~_FUN_14270a220();
};

namespace GameScript
{
// The script log writer.  src: RTTI (class key)
class Logger : public _FUN_14270a220
{
public:
    virtual ~Logger() throw();

    uint8_t m_auUnk008[0x98];
    BSFixedString m_kName;  // 0xA0
    void* m_pBuffer;        // 0xA8
};
}

// Frees the log buffer and the name.  src: reasoned name
GameScript::Logger::~Logger() throw()
{
    void* pBuffer = m_pBuffer;
    if (pBuffer != NULL)
    {
        BSLog_dtor(pBuffer);
        GetMemoryManager()->Deallocate(pBuffer, false);
    }
}
}   // namespace f4m_14131baf0

// @f4 0x14131bb60
// GameScript::Logger::Flush   bgsgamescriptlogger.cpp:25
namespace f4m_14131bb70 {
struct Obj { uint8_t unknown0[0x28]; uint32_t f28; };
Obj* GameScript_Logger_GetLog();
void BSLog_FlushBuffer(Obj* p, uint32_t v, bool flag);
// Resolves the current object and forwards it with its field set.
void GameScript_Logger_Flush()
{
    Obj* p = GameScript_Logger_GetLog();
    if (p)
        BSLog_FlushBuffer(p, p->f28, true);
}
}   // namespace f4m_14131bb70

// @f4 0x14131bb90
// GameScript::Logger::PostErrorImpl   bgsgamescriptlogger.cpp:35
namespace f4m_14131bba0 {
// A lazy resource owner: resolves its resource on first use.  src: symbol
class LazyResourceOwner14131bc40 {
public:
    void* GetResource();
};

// Constructs the name string in place.  src: traced callee
extern "C" void* BSFixedString_ctor(void* pName);
// Returns the text held by the name string.  src: traced callee
extern "C" const char* BSFixedString_QString(void* pName);
// Applies a named setting to the resource.  src: reasoned name
extern "C" void BSLog_WriteEntry(void* pResource, const char* pName, bool bFlag);

// Ownership-checked string; only its destructor is needed here.  src: reasoned name
class BSFixedString {
public:
    ~BSFixedString();
};

// The eight bytes of a name string.  src: reasoned name
struct NameHolder {
    char m_aucData[8];
};

// The object that supplies the name.  src: reasoned name
struct NameProvider {
    virtual void Unknown00();                 // +0x00
    virtual void GetName(NameHolder* pName);  // +0x08
};

// Applies the object's name to the resource and refreshes the cache at the
// requested level.  src: reasoned name
void GameScript_Logger_PostErrorImpl(LazyResourceOwner14131bc40* self, NameProvider* pObject,
                   int32_t iLevel)
{
    void* pResource = self->GetResource();
    if (pResource != NULL)
    {
        NameHolder name;
        BSFixedString_ctor(&name);
        pObject->GetName(&name);
        BSLog_WriteEntry(pResource, BSFixedString_QString(&name), false);
        ((BSFixedString*)&name)->~BSFixedString();
    }

    if (iLevel >= 2)
    {
        NameHolder name;
        BSFixedString_ctor(&name);
        pObject->GetName(&name);
        ((BSFixedString*)&name)->~BSFixedString();
    }
}
}   // namespace f4m_14131bba0

// @f4 0x14131bc30
// GameScript::Logger::GetLog   bgsgamescriptlogger.cpp:57
namespace f4m_14131bc40 {
struct MemoryManager14131bc40;
extern MemoryManager14131bc40 DAT_1438cc980;
extern int DAT_1438cce00;
extern bool DAT_14380e140;
void MemoryManager_UpdateInitState(MemoryManager14131bc40* pool, int* initFlag);
void* MemoryManager_Allocate(MemoryManager14131bc40* pool, size_t size, uint32_t alignment, bool aligned);
const char* BSFixedString_QString(void** str);
void* BSLog_ctor(void* mem, const char* path, const char* name, bool flag, uint32_t type, uint32_t flags);

struct LazyResourceOwner14131bc40 {
    char unk00[0x60];
    void* path;
    char unk68[0x38];
    void* name;
    void* resource;
    void* GetResource();
};

// src: reasoned name (creates the 0x58-byte resource on first use from the stored strings)
void* LazyResourceOwner14131bc40::GetResource()
{
    void* result = 0;
    if (DAT_14380e140) {
        if (!resource) {
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x58, 0, false);
            if (mem)
                result = BSLog_ctor(mem, BSFixedString_QString(&path), BSFixedString_QString(&name), true, 4, 0x800);
            resource = result;
        }
        result = resource;
    }
    return result;
}
}   // namespace f4m_14131bc40

// @f4 0x14131bd00
// GameScript::Logger::`scalar deleting destructor'
namespace f4m_14131bd10 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void GameScript_Logger_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* GameScript_Logger_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    GameScript_Logger_dtor(apArg1, apArg2);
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
}   // namespace f4m_14131bd10

// @f4 0x14131be00
// BSScript::ErrorLogger::ResetImpl   bsscripterrorlogger.h:105
namespace f4m_14131be10 {
// Does nothing (an empty override or callback).
void BSScript_ErrorLogger_ResetImpl()
{
}
}   // namespace f4m_14131be10
