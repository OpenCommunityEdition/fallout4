#include "f4_common.h"
#include "MemoryManager.h"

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
