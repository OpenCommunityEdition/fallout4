#include "f4_common.h"
#include "MemoryManager.h"
#include <cstring>
#include <stdint.h>
#include "BSFixedString.h"

// @f4 0x141b09b70
// BSCompanionIListener::~BSCompanionIListener   bscompanionilistener.cpp:31
namespace f4m_141b09b80 {
// The destructor of BSCompanionIListener: an empty body, so it only sets the class's own vtable.  src: RTTI (the vtable it stores)

// src: RTTI
class BSCompanionIListener {
public:
    virtual ~BSCompanionIListener();
};

BSCompanionIListener::~BSCompanionIListener()
{
}
}   // namespace f4m_141b09b80

// @f4 0x141b09b90
// BSCompanionIListener::Create   bscompanionilistener.cpp:36
namespace f4m_141b09ba0 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;

void BSCompanionDirectListener_ctor(void*);
void* MemoryManager_Allocate(void*, int, int, int);
void MemoryManager_UpdateInitState(void*, void*);

void BSCompanionIListener_Create()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    void* result = MemoryManager_Allocate(DAT_1438cc980, 48, 0, 0);
    if (result != 0) {
        BSCompanionDirectListener_ctor(result);
    }
}
}   // namespace f4m_141b09ba0

// @f4 0x141b09be0
// BSCompanionIListener::`scalar deleting destructor'
namespace f4m_141b09bf0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

// src: RTTI (.?AVBSCompanionIListener@@)
class BSCompanionIListener {
public:
    virtual ~BSCompanionIListener() {}
};

// src: RTTI (slot 0 of BSCompanionIListener's vtable: its scalar deleting destructor, written out). Runs the destructor
// chain, which only restores the base vtable, and returns the memory to the engine heap when bit 0 of flags is set.
void* ScalarDeletingDestructor(BSCompanionIListener* object, unsigned int flags)
{
    object->BSCompanionIListener::~BSCompanionIListener();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        DAT_1438cc980.Deallocate(object, false);
    }
    return object;
}
}   // namespace f4m_141b09bf0
