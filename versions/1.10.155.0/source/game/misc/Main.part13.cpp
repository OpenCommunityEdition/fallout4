#include "f4_common.h"
#include <intrin.h>
#include "BSSpinLock.h"
#include "BSTArray.h"
#include <new>
#include "MemoryManager.h"
#include <string.h>
#include <time.h>
#include <windows.h>
#include "Setting.h"
#include <stdlib.h>
#include "NiRefObject.h"
#include "BSSimpleList.h"
#include <stdint.h>
#include "BSFixedString.h"
#include <atomic>
#include "BSScrapArray.h"
#include <cstdint>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x140d48a20
// NiPointer<SceneGraph>::operator=   nismartpointer.h:155
namespace f4m_140d48a30 {
// Private stand-ins (Q5 debt): reference-counted objects with the count at
// +0x08 and the scalar-deleting entry at vft slot 1 (insights R1400: called
// with 1 in edx to free).
struct RefCounted42a {
    virtual void reset();
    virtual void deleteSelf(unsigned long flags);
    long count;                       // 0x08
};

struct RefCell42a {
    RefCounted42a* held;              // 0x00
};

// Replaces the held pointer: raises the newcomer's count, stores it, then
// drops the predecessor, freeing it when the count reaches zero.
RefCell42a* NiPointer_op_assign(RefCell42a* self, RefCounted42a* next)
{
    RefCounted42a* prev = self->held;

    if (prev != next) {
        if (next != NULL) {
            _InterlockedIncrement(&next->count);
        }
        self->held = next;
        if (prev != NULL) {
            if (_InterlockedDecrement(&prev->count) == 0) {
                prev->deleteSelf(reinterpret_cast<unsigned long>(next));
            }
        }
    }

    return self;
}
}   // namespace f4m_140d48a30

// @f4 0x140d49670
// BGSDismembermentManager::`scalar deleting destructor'
namespace f4m_140d49680 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BGSDismembermentManager_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BGSDismembermentManager_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    BGSDismembermentManager_dtor(apArg1, apArg2);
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
}   // namespace f4m_140d49680

// @f4 0x140d4ce60
// BSAudioCallbacks::DoNothingPostProcessFunc   bsaudiodefines.h:46
namespace f4m_140d4ce70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSAudioCallbacks_DoNothingPostProcessFunc_2()
{
}
}   // namespace f4m_140d4ce70

// @f4 0x140d4d1a0
// BSSceneGraph::GetCullingProcess   bsscenegraph.h:78
namespace f4m_140d4d1b0 {
struct Obj {
    char m_pad_0x0[0x150];
    void* m_value;
};

void* BSSceneGraph_GetCullingProcess(Obj* self) { return self->m_value; }
}   // namespace f4m_140d4d1b0

// @f4 0x140d4d1b0
// TESImageSpaceModifier::GetEnable   tesimagespacemodifier.h:383
namespace f4m_140d4d1c0 {
extern uint8_t TESImageSpaceModifier_bEnable;

uint32_t TESImageSpaceModifier_GetEnable()
{
    return TESImageSpaceModifier_bEnable;
}
}   // namespace f4m_140d4d1c0

// @f4 0x140d4d1c0
// Main::GetFreezeNextFrame   main.h:309
namespace f4m_140d4d1d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint16_t unk28;
    uint8_t unk2A;
    uint8_t unk2B;
};

unsigned int Main_GetFreezeNextFrame(UnkObject* self) {
    return self->unk2B;
}
}   // namespace f4m_140d4d1d0

// @f4 0x140d4d1e0
// IOManager::GetPaused   iomanager.h:319
namespace f4m_140d4d1f0 {
// movzx eax, byte ptr [rcx + 0x1438]. // src: reasoned name

unsigned char IOManager_GetPaused(void* self, void* a2)
{
    return *(unsigned char*)((char*)self + 0x1438);
}
}   // namespace f4m_140d4d1f0

// @f4 0x140d4d500
// BSTSingletonSDM<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140d4d510 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bd0;
extern SingletonSource DAT_145aaac60;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDM_InitSDM_11()
{
    if (!DAT_1458d4bd0)
        DAT_1458d4bd0 = BGSDismembermentManager_ctor(&DAT_145aaac60);
}
}   // namespace f4m_140d4d510

// @f4 0x140d4e190
// BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager> > >::InitSDM   bstsingleton.h:101
namespace f4m_140d4e1a0 {
struct Singleton;
struct SingletonSource;
extern Singleton* DAT_1458d4bd0;
extern SingletonSource DAT_145aaac60;
Singleton* BGSDismembermentManager_ctor(SingletonSource* source);

// Creates the global object on first use.
void BSTSingletonSDMBase_InitSDM_12()
{
    if (!DAT_1458d4bd0)
        DAT_1458d4bd0 = BGSDismembermentManager_ctor(&DAT_145aaac60);
}
}   // namespace f4m_140d4e1a0

// @f4 0x140d4eee0
// BSTSingletonSDM<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140d4eef0 {
extern void* DAT_1458d4bd0;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDM_KillSDM_6()
{
    if (DAT_1458d4bd0 != 0)
    {
        BGSDismembermentManager_dtor(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
}
}   // namespace f4m_140d4eef0

// @f4 0x140d4fc40
// BSTSingletonSDMBase<BSTSDMTraits<BGSDismembermentManager,BSTSingletonSDMOpStaticBuffer<BGSDismembermentManager> > >::KillSDM   bstsingleton.h:128
namespace f4m_140d4fc50 {
extern void* DAT_1458d4bd0;
void BGSDismembermentManager_dtor(void*);

void BSTSingletonSDMBase_KillSDM_6()
{
    if (DAT_1458d4bd0 != 0)
    {
        BGSDismembermentManager_dtor(DAT_1458d4bd0);
        DAT_1458d4bd0 = 0;
    }
}
}   // namespace f4m_140d4fc50
