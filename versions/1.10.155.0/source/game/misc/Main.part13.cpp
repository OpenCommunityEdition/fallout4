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

// @f4 0x140d48050
// BSPackedTaskQueue::~BSPackedTaskQueue   bspackedtaskqueue.h:134
namespace f4m_140d48060 {
void* memset_f(void* destination, int value, size_t size); // memset (the statically linked CRT copy)

struct Reader_140d48060;
void BSTCommonScrapHeapMessageQueue_dtor(Reader_140d48060* reader);

struct Reader_140d48060
{
    virtual void unk00();
    virtual void unk01();
    virtual void unk02();
    virtual void unk03();
    virtual bool ReadLine(char* buffer); // slot 4

    void BSPackedTaskQueue_dtor(); // skip to the end
};

void Reader_140d48060::BSPackedTaskQueue_dtor()
{
    {
        char buffer[0x80];
        memset_f(buffer, 0, sizeof(buffer));
        while (ReadLine(buffer))
        {
        }
    }
    BSTCommonScrapHeapMessageQueue_dtor(this);
}
}   // namespace f4m_140d48060

// @f4 0x140d4af80
// BSFlattenedBoneTree::AdjustBonesWorldTranslate   bsflattenedbonetree.h:1110
namespace f4m_140d4af90 {
struct Vec3_140d4af90 {
    float x, y, z;
    void Add(const float* d) {
        x += d[0];
        y += d[1];
        z += d[2];
    }
};

struct Elem_140d4af90 {
    char pad[0x70];
    Vec3_140d4af90 pos;
    char pad2[0xa0 - 0x7c];
};

struct Owner_140d4af90 {
    char pad[0x140];
    int count;
    int pad2;
    Elem_140d4af90* elems;

    void BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* delta);
};

void Owner_140d4af90::BSFlattenedBoneTree_AdjustBonesWorldTranslate(const float* delta) {
    for (int i = 0; i < count; ++i) {
        Elem_140d4af90* e = &elems[i];
        e->pos.Add(delta);
    }
}
}   // namespace f4m_140d4af90

// @f4 0x140d4ce60
// BSAudioCallbacks::DoNothingPostProcessFunc   bsaudiodefines.h:46
namespace f4m_140d4ce70 {
// Same code as 0x140043a30 (matched). Original name unknown.

void BSAudioCallbacks_DoNothingPostProcessFunc_2()
{
}
}   // namespace f4m_140d4ce70

// @f4 0x140d4d170
// ScreenSplatter::GetCamera   screensplatter.h:137
namespace f4m_140d4d180 {
extern void* ScreenSplatter_spCamera;

void* ScreenSplatter_GetCamera()
{
    return ScreenSplatter_spCamera;
}
}   // namespace f4m_140d4d180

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

// @f4 0x140d4ed70
// BSPackedTaskQueue::Kill   bspackedtaskqueue.h:189
namespace f4m_140d4ed80 {
class Enumerator {
public:
    virtual ~Enumerator();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual bool Next(void* item);

    void BSPackedTaskQueue_Kill();
};

// Steps the enumerator to its end, discarding every item.
void Enumerator::BSPackedTaskQueue_Kill()
{
    char item[0x80];
    memset(item, 0, sizeof(item));
    while (Next(item)) {
    }
}
}   // namespace f4m_140d4ed80
