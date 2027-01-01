#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSHandleRefObject.h"
#include "NiRefObject.h"
#include "TESObjectREFR.h"
#include "TESForm.h"

// @f4 0x1409dd790
// `anonymous namespace'::VATSFaceEmotionManager::`scalar deleting destructor'
namespace f4m_1409dd7a0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
extern uint8_t DAT_142d11408[];
extern uint8_t DAT_142d11420[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* VATSFaceEmotionManager_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[1] = DAT_142d11420;
    self[0] = DAT_142d11408;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1409dd7a0

// @f4 0x142a74a00
// `anonymous namespace'::`dynamic initializer for 'mgr''   vatsemotions.cpp:84
namespace f4m_142a74a10 {
void destroy_mgr();
int atexit_f(void (*fn)());

// src: RTTI (the destroyed object DAT_143758c28 is statically initialised with the `anonymous namespace'::VATSFaceEmotionManager vtable)
// Registers the exit-time destructor of that `anonymous namespace'::VATSFaceEmotionManager object.
int RegisterExitDestructor_VATSFaceEmotionManager()
{
    return atexit_f(destroy_mgr);
}
}   // namespace f4m_142a74a10

// @f4 0x142bc67e0
// `anonymous namespace'::`dynamic atexit destructor for 'mgr''
namespace f4m_142bc67f0 {
namespace VATSEvents { struct ModeChange; }
class VATSCommand;

// Receiver of one kind of game event.
template <class T>
class BSTEventSink
{
public:
    virtual ~BSTEventSink() {}
};

class VATSFaceEmotionManager :
    public BSTEventSink<VATSEvents::ModeChange>,
    public BSTEventSink<VATSCommand>
{
};
extern VATSFaceEmotionManager DAT_143758c28;

// Exit-time destructor of the global object: every base class is destroyed, the last one first.
void destroy_mgr_2()
{
    DAT_143758c28.VATSFaceEmotionManager::~VATSFaceEmotionManager();
}
}   // namespace f4m_142bc67f0
