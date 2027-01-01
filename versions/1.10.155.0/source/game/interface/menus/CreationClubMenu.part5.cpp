#include "f4_common.h"
#include "BSTArray.h"
#include "MemoryManager.h"
#include <string.h>
#include <stdlib.h>
#include "BSSpinLock.h"
#include "Setting.h"
#include <functional>
#include "BSReadWriteLock.h"
#include "BSTArray_inst.h"
#include <type_traits>
#include <new>
#include <vector>
#include <stdint.h>
#include <cstdint>
#include <memory>
#include <intrin.h>

// @f4 0x140b46dd0
// CreationClubMenu::UpdateCreationClub_RenderLock   creationclubmenu.cpp:3858
namespace f4m_140b46de0 {
// src: reasoned name

void CreationClub_ProcessPendingImageLoads();
void* CreationClub_TryCleanUpTextureData();

void* CreationClubMenu_UpdateCreationClub_RenderLock()
{
    CreationClub_ProcessPendingImageLoads();
    return CreationClub_TryCleanUpTextureData();
}
}   // namespace f4m_140b46de0

// @f4 0x140b46df0
// CreationClubMenu::PreDisplay   creationclubmenu.cpp:3864
namespace f4m_140b46e00 {
// src: reasoned name

void CreationClub_ProcessPendingImageLoads();
void* CreationClub_TryCleanUpTextureData();

void* CreationClubMenu_PreDisplay()
{
    CreationClub_ProcessPendingImageLoads();
    return CreationClub_TryCleanUpTextureData();
}
}   // namespace f4m_140b46e00

// @f4 0x140b4b720
// CreationClub::StandardBnetCallbackFn   creationclubmenu.cpp:746
namespace f4m_140b4b730 {
// The registry lock.  src: reasoned name
extern "C" BSSpinLock CreationClub_AsyncLogLock;

// One registered object; the identifier sits after its header.  src: reasoned name
struct RegisteredObject {
    char pad00[0x14];
    uint32_t id;      // +0x14
};

extern "C" void BSReadWriteLock_LockForRead(BSSpinLock* lock);
extern "C" void BSReadWriteLock_UnlockRead(BSSpinLock* lock);
extern "C" void* CreationClub_GetAsyncRequestByID(void* key);

// Stores the identifier on the object registered under the given key.
void CreationClub_StandardBnetCallbackFn(uint32_t id, void* key)
{
    BSReadWriteLock_LockForRead(&CreationClub_AsyncLogLock);
    RegisteredObject* object = (RegisteredObject*)CreationClub_GetAsyncRequestByID(key);
    if (object != NULL)
        object->id = id;
    BSReadWriteLock_UnlockRead(&CreationClub_AsyncLogLock);
}
}   // namespace f4m_140b4b730

// @f4 0x140b56cb0
// CreationClub::VirtualKeyboardDone   creationclubmenu.cpp:2771
namespace f4m_140b56cc0 {
extern unsigned int CreationClub_QueuedActions;
extern char CreationClub_strEnteredText[];
unsigned __int64 BSStringT_Set(void*, unsigned __int64, unsigned int);

void CreationClub_VirtualKeyboardDone(void*, unsigned __int64 auiArg1)
{
	unsigned __int64 r0 = BSStringT_Set(CreationClub_strEnteredText, auiArg1, 0);
	unsigned __int64 v0 = r0;
	CreationClub_QueuedActions = CreationClub_QueuedActions | 8;
}
}   // namespace f4m_140b56cc0

// @f4 0x140b5a510
// CreationClub::BundleChildrenRequest::BundleChildrenRequest   creationclubmenu.cpp:603
namespace f4m_140b5a520 {
class BSTArrayHeapAllocator_FUN_141b10fd0 : public BSTArrayHeapAllocator
{
public:
    BSTArrayHeapAllocator_FUN_141b10fd0() throw();
};

struct BSTArrayBase_FUN_141b10d00 : public BSTArrayBase
{
    BSTArrayBase_FUN_141b10d00() throw();
};

template <class T>
class BSTArray_140b5a520 : public BSTArrayHeapAllocator_FUN_141b10fd0, public BSTArrayBase_FUN_141b10d00
{
public:
    BSTArray_140b5a520() throw() {}
};

struct MemberC_FUN_14256e890 { MemberC_FUN_14256e890() throw(); char data[8]; };

namespace CreationClub
{
    class CreationListRequest
    {
    public:
        CreationListRequest(uint32_t type, void* owner, void* extra) throw()
            : owner(owner), type(type), code(0x145), extra(extra) {}
        virtual ~CreationListRequest() throw() {}

        void* owner;
        uint32_t type;
        uint32_t code;
        void* extra;
        BSTArray_140b5a520<void*> items;    // 0x20
    };

    class BundleChildrenRequest : public CreationListRequest
    {
    public:
        BundleChildrenRequest(uint32_t type, void* owner, void* extra) throw();
        virtual ~BundleChildrenRequest() throw() {}

        MemberC_FUN_14256e890 c;
    };

}

CreationClub::BundleChildrenRequest::BundleChildrenRequest(uint32_t type, void* owner, void* extra) throw()
    : CreationListRequest(type, owner, extra)
{
}
}   // namespace f4m_140b5a520

// @f4 0x140b5c280
// CreationClub::AsyncModRequest::`scalar deleting destructor'
namespace f4m_140b5c290 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUAsyncModRequest@CreationClub@@)
namespace CreationClub {
    struct AsyncModRequest {
    public:
        virtual ~AsyncModRequest() {}
    };
}

// src: RTTI (slot 0 of CreationClub::AsyncModRequest's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::AsyncModRequest* object, unsigned int flags)
{
    object->CreationClub::AsyncModRequest::~AsyncModRequest();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c290

// @f4 0x140b5c530
// CreationClub::CreationChanged_ConfirmResetCallback::`scalar deleting destructor'
namespace f4m_140b5c540 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AUBSIntrusiveRefCounted@@; the intrusive reference count the modding community knows)
struct BSIntrusiveRefCounted {
public:
    uint32_t refCount;  // 00
};

// src: RTTI (.?AVIMessageBoxCallback@@)
class IMessageBoxCallback : public BSIntrusiveRefCounted {
public:
    virtual ~IMessageBoxCallback() {}
};

// src: RTTI (.?AUCreationChanged_ConfirmResetCallback@CreationClub@@)
namespace CreationClub {
    struct CreationChanged_ConfirmResetCallback : public IMessageBoxCallback {
    public:
        virtual ~CreationChanged_ConfirmResetCallback() {}
    };
}

// src: RTTI (slot 0 of CreationClub::CreationChanged_ConfirmResetCallback's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(CreationClub::CreationChanged_ConfirmResetCallback* object, unsigned int flags)
{
    object->CreationClub::CreationChanged_ConfirmResetCallback::~CreationChanged_ConfirmResetCallback();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_140b5c540

// @f4 0x140b5dec0
// CreationClub::DownloadedTextureData::SetTexture   creationclubmenu.cpp:430
namespace f4m_140b5ded0 {
void BSScaleformExternalTexture_SetTexture(void*);
void BSScaleformExternalTexture_QGamebryoTexture(void*);

void CreationClub_DownloadedTextureData_SetTexture(void* apArg1)
{
    BSScaleformExternalTexture_SetTexture(apArg1);
    BSScaleformExternalTexture_QGamebryoTexture(apArg1);
}
}   // namespace f4m_140b5ded0
