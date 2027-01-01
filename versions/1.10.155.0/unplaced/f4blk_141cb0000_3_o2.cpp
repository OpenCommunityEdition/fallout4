#include "f4_common.h"
#include <stdint.h>
#include "BSTEventSink.h"
#include <windows.h>
#include <intrin.h>
#include "MemoryManager.h"
#include "BSTArray.h"
#include <Windows.h>


// 1.10.163: 0x141cb3a64
namespace f4m_141cb3a64 {
namespace BSTextureStreamer {

struct ManagerPrimaryBase_141cb3a64 {
    virtual ~ManagerPrimaryBase_141cb3a64();
    char pad[0x48];
};

struct ManagerSecondaryBase_141cb3a64 {
    virtual ~ManagerSecondaryBase_141cb3a64();
};

class Manager : public ManagerPrimaryBase_141cb3a64, public ManagerSecondaryBase_141cb3a64 {
public:
    // src: RTTI 0x141cb3a64
    virtual ~Manager();
};

} // namespace BSTextureStreamer

template <class T>
void InstantiateVtable_141cb3a64() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141cb3a64<BSTextureStreamer::Manager>();
}   // namespace f4m_141cb3a64

// 1.10.163: 0x141cb3a70
namespace f4m_141cb3a70 {
namespace BSResource
{
    struct NameFoundEvent;
    namespace Archive2
    {
        class RegisteredEvent;
    }
}

// src: RTTI, thread state inferred from the event sink base offsets
class BSThread
{
public:
    virtual ~BSThread();

private:
    CRITICAL_SECTION lock;
    HANDLE thread;
    DWORD ownerThreadID;
    DWORD threadID;
    bool running;
    const char* name;
};

// src: RTTI
namespace BSTextureStreamer
{
    class ManagerThread : public BSThread
    {
        BSTEventSink<BSResource::NameFoundEvent> nameFoundSink;
    };

    class Manager : public ManagerThread,
                    public BSTEventSink<BSResource::Archive2::RegisteredEvent>
    {
    public:
        virtual ~Manager();
        Manager();
    };
}

// src: PC_PDB_2019 0x141cb3a70
// src: RTTI, the event sink bases share Manager's virtual destructor.
BSTextureStreamer::Manager::Manager()
{
}
}   // namespace f4m_141cb3a70

// 1.10.163: 0x141cb3a7c
namespace f4m_141cb3a7c {
namespace BSTextureStreamer {

struct ManagerPrimaryBase_141cb3a7c {
    virtual ~ManagerPrimaryBase_141cb3a7c();
    char pad[0x58];
};

struct ManagerSecondaryBase_141cb3a7c {
    virtual ~ManagerSecondaryBase_141cb3a7c();
};

class Manager : public ManagerPrimaryBase_141cb3a7c, public ManagerSecondaryBase_141cb3a7c {
public:
    // src: RTTI 0x141cb3a7c
    virtual ~Manager();
};

} // namespace BSTextureStreamer

template <class T>
void InstantiateVtable_141cb3a7c() {
    T obj;
    (void)&obj;
}

template void InstantiateVtable_141cb3a7c<BSTextureStreamer::Manager>();
}   // namespace f4m_141cb3a7c
