#include "f4_common.h"
#include "MemoryManager.h"
#include <new>
#include <functional>
#include <memory>
#include <stdint.h>
#include <xutility>
#include <vector>
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <stdlib.h>
#include <atomic>

// @f4 0x1412a9bf0
// CameraZoomHandler::~CameraZoomHandler
namespace f4m_1412a9c00 {
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

// Returns memory to the game heap, setting the heap up first if needed.
inline void GameHeapFree(void* memory)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    MemoryManager_Deallocate(&DAT_1438cc980, memory, false);
}

struct SharedHandler;

int BSInputEnableLayer_DecRef(SharedHandler* handler) throw();

// Receiver of input events.  src: RTTI
class BSInputEventUser
{
public:
    virtual ~BSInputEventUser() {}

    uint8_t pad08[0x10];
};

// Input user that shares a handler; the last release frees it.
class SharedHandlerInputUser : public BSInputEventUser
{
public:
    void CameraZoomHandler_dtor();

    SharedHandler* handler;  // 0x18
};

// Destructor: releases the shared handler.
void SharedHandlerInputUser::CameraZoomHandler_dtor()
{
    SharedHandler* held = handler;
    if (held && BSInputEnableLayer_DecRef(held) == 0)
        GameHeapFree(held);
    this->BSInputEventUser::~BSInputEventUser();
}
}   // namespace f4m_1412a9c00
