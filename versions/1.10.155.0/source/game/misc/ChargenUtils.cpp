#include "f4_common.h"
#include "BSSpinLock.h"
#include <intrin.h>
#include <emmintrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include <string.h>
#include "BSScrapArray.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <stdlib.h>
#include "NiPoint3.h"
#include "TESForm.h"
#include <type_traits>
#include "BSTEventSource.h"
#include <stddef.h>
#include "BSFixedString.h"
#include <new>
#include <cstdint>
#include "BSUntypedPointerHandle_21_5.h"
#include "BSPointerHandle.h"
#include "TESObjectREFR.h"

// @f4 0x140caaec0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140caaed0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140caaed0

// @f4 0x140caaf10
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140caaf20 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_4b841932_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1458cd0a0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140caaf20

// @f4 0x140caaf60
// BGSChargenUtils::BGSChargenUtils   chargenutils.cpp:86
namespace f4m_140caaf70 {
extern void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator *);
extern void BSTArrayBase_ctor(BSTArrayBase *);
struct EditArray {
  BSTArrayHeapAllocator storage;
  BSTArrayBase count;
  EditArray() {
    BSTArrayHeapAllocator_ctor(&storage);
    BSTArrayBase_ctor(&count);
  }
};
struct EditEventLock {
  volatile BSSpinLock lock;
  EditEventLock() {
    lock.owningThread = 0;
    lock.lockCount = 0;
  }
};
struct EditEventSource {
  EditEventLock lock;
  EditArray sinks, pendingRegistrations, pendingRemovals;
  bool notifying;
  EditEventSource() : notifying(false) {}
};
struct EditMap {
  unsigned long long storageState;
  unsigned state, capacity, freeCount, lastFree;
  const char *sentinel;
  void *allocator;
  void *entries;
  EditMap(const char *end)
      : capacity(0), freeCount(0), lastFree(0), sentinel(end), entries(0) {}
};
struct AppearanceGroup {
  unsigned kind, index, flags, selected;
  float parameters[6];
  BSTArrayHeapAllocator optionStorage;
  BSTArrayBase optionCount;
  struct {
    unsigned long long storageState;
    unsigned state, capacity, freeCount, lastFree;
    const char *sentinel;
    void *allocator;
    void *entries;
  } lookup;
  void BGSChargenUtils_UndoData_ctor();
  AppearanceGroup() { BGSChargenUtils_UndoData_ctor(); }
};
struct TESNPC;
extern TESNPC *TESDataHandler_CreateFormOfType(unsigned type);
extern void TESForm_SetTemporary(TESNPC *);
extern const char DAT_143788d60, DAT_1436cdad4, DAT_14377c8b4, DAT_143788d64,
    DAT_143788d68;
extern const char DAT_14377e3f4, DAT_143788d6c, DAT_143788d70, DAT_143788d74;

// src: reasoned from the two appearance-editing sessions allocated by
// LooksMenu.
struct AppearanceEditor : EditEventSource {
  void *actor;
  TESNPC *source;
  TESNPC *preview;
  TESNPC *previous;
  EditArray parts;
  void *currentPart;
  EditArray categories[10];
  EditMap features, presets, colors, shapes, textures, tints, details;
  EditArray choices;
  EditMap choicesById;
  EditArray selectedParts, selectedColors;
  void *currentSelection;
  EditArray changes, pendingChanges;
  int activeIndex;
  AppearanceGroup firstGroup, secondGroup, thirdGroup;
  EditMap edits;
  void *currentEdit;
  bool dirty, editable;
  void *undo;
  void *redo;
  void *editing;
  void *saved;
  void *pending;
  AppearanceEditor(void *actor, bool editable);
};
AppearanceEditor::AppearanceEditor(void *target, bool edit)
    : actor(target), source(0), preview(0), previous(0),
      features(&DAT_143788d60), presets(&DAT_1436cdad4), colors(&DAT_14377c8b4),
      shapes(&DAT_143788d64), textures(&DAT_143788d68), tints(&DAT_14377e3f4),
      details(&DAT_143788d6c), choicesById(&DAT_143788d70), currentSelection(0),
      activeIndex(-1), edits(&DAT_143788d74), currentEdit(0), dirty(false),
      editable(edit), undo(0), redo(0), editing(0), saved(0), pending(0) {
  preview = TESDataHandler_CreateFormOfType(45);
  TESForm_SetTemporary(preview);
}
}   // namespace f4m_140caaf70

// @f4 0x140cab280
// BGSChargenUtils::~BGSChargenUtils   chargenutils.cpp:93
namespace f4m_140cab290 {

// src: PC_PDB_2019 0x140cab290

namespace {
class DeletableView { public: virtual ~DeletableView(); };
class FaceGenView { public: long refCount; };
struct EntryQueueView { void* a; void* b; void* c; };
struct EntryDBView {
    char pad[0x22700];
    EntryQueueView kReleaseQueues[64];
    // Q14: the cursor is advanced by the streaming worker, so it is read volatile
    volatile unsigned int uiQueueIndex;
};
}

// BSTArrayHeapAllocator (data +0, capacity +8) followed by BSTArrayBase (size at +0x10).
struct BSTArrayCompact {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};
struct BSTEventSourceView {
    BSSpinLock kLock;
    BSTArrayCompact kSinks;
    BSTArrayCompact kPendingRegisters;
    BSTArrayCompact kPendingUnregisters;
    bool bNotifying;
    char padEventSource[0x68 - (0x8 + 3 * 0x18 + 1)];
};

extern "C" {
    extern char DAT_1438cc980[];
    extern unsigned int DAT_1438cce00;
    extern EntryDBView* DAT_1458d0800;
    void MemoryManager_UpdateInitState(char*, unsigned int*) throw();
    void MemoryManager_Deallocate(char*, void*, bool) throw();
    void BSTArrayBase_dtor(void*) throw();
    void BSTArrayHeapAllocator_Deallocate(void*) throw();
    void BSTArrayHeapAllocator_dtor(void*) throw();
    void BGSChargenUtils_ClearMetadata(void*) throw();
    void BSFaceGenUtils_FaceGenData_dtor(void*) throw();
    bool BSResource_EntryDBBaseUtil_ReleaseEntryAction(void*) throw();
    void BSResource_EntryQueue_Push(EntryQueueView*, void*) throw();

    void BSTScatterTableBase_dtor(void*) throw();
    void BSTScatterTableBase_dtor_2(void*) throw();
    void BGSCharacterTint_Entries_Clear(void*) throw();
    void BSTScatterTableBase_dtor_3(void*) throw();
    void BSTScatterTableBase_dtor_4(void*) throw();
    void BSTScatterTableBase_dtor_5(void*) throw();
    void BSTScatterTableBase_dtor_6(void*) throw();
    void BSTScatterTableBase_dtor_7(void*) throw();
    void BSTScatterTableBase_dtor_8(void*) throw();
    void BSTScatterTableBase_dtor_9(void*) throw();
    void BSTScatterTableBase_dtor_10(void*) throw();
    void BSTEventSource_dtor(void*) throw();
}

static inline void DestroyArray(BSTArrayCompact* p, unsigned int zero) {
    if (p->allocator.data) {
        BSTArrayHeapAllocator_Deallocate(p);
        p->base.size = zero;
    }
    BSTArrayBase_dtor(&p->base);
    BSTArrayHeapAllocator_dtor(&p->allocator);
}

class BGSChargenUtils {
public:
    // src: PC_PDB_2019 0x140cab290
    ~BGSChargenUtils() throw();
private:
    BSTEventSourceView kEventSource;
    DeletableView* pCacheNPC;
    char rest[0x540 - 0x70];
    FaceGenView* face;
    char tail[0x1352 - 0x548];
};

BGSChargenUtils::~BGSChargenUtils() throw()
{
    char* base = (char*)this;
    if (pCacheNPC)
        delete pCacheNPC;
    BGSChargenUtils_ClearMetadata(this);

    void** pSlot = (void**)&face;
    FaceGenView* pFace = *(FaceGenView**)pSlot;
    if (pFace) {
        if (_InterlockedDecrement(&pFace->refCount) == 0) {
            BSFaceGenUtils_FaceGenData_dtor(pFace);
            MemoryManager& mm = *(MemoryManager*)DAT_1438cc980;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState((char*)&mm, &DAT_1438cce00);
                MemoryManager_Deallocate((char*)&mm, pFace, false);
        }
    }

    for (int i = 3; i >= 0; --i) {
        void* pEntry = *--pSlot;
        if (pEntry) {
            EntryDBView* db = DAT_1458d0800;
            if (BSResource_EntryDBBaseUtil_ReleaseEntryAction(pEntry)) {
                unsigned int step = db->uiQueueIndex + 0x3f;
                BSResource_EntryQueue_Push(&db->kReleaseQueues[(unsigned __int64)step & 0x3f], pEntry);
            }
        }
    }

    BSTScatterTableBase_dtor(base + 0x4e8);
    BSTScatterTableBase_dtor_2(base + 0x4b8);
    unsigned int zero = 0;
    BGSCharacterTint_Entries_Clear(base + 0x498); DestroyArray((BSTArrayCompact*)(base + 0x498), zero);
    BSTScatterTableBase_dtor_2(base + 0x448);
    BGSCharacterTint_Entries_Clear(base + 0x428); DestroyArray((BSTArrayCompact*)(base + 0x428), zero);
    BSTScatterTableBase_dtor_2(base + 0x3d8);
    BGSCharacterTint_Entries_Clear(base + 0x3b8); DestroyArray((BSTArrayCompact*)(base + 0x3b8), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x370), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x358), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x338), zero);
    DestroyArray((BSTArrayCompact*)(base + 0x320), zero);
    BSTScatterTableBase_dtor_3(base + 0x2f8);
    DestroyArray((BSTArrayCompact*)(base + 0x2d8), zero);
    BSTScatterTableBase_dtor_4(base + 0x2b0);
    BSTScatterTableBase_dtor_5(base + 0x280);
    BSTScatterTableBase_dtor_6(base + 0x250);
    BSTScatterTableBase_dtor_7(base + 0x220);
    BSTScatterTableBase_dtor_8(base + 0x1f0);
    BSTScatterTableBase_dtor_9(base + 0x1c0);
    BSTScatterTableBase_dtor_10(base + 0x190);

    BSTArrayCompact* pArray = (BSTArrayCompact*)(base + 0x188);
    for (int i = 9; i >= 0; --i) {
        pArray = (BSTArrayCompact*)((char*)pArray - 0x18);
        DestroyArray(pArray, zero);
    }
    DestroyArray((BSTArrayCompact*)(base + 0x78), zero);
    BSTEventSource_dtor(this);
}
}   // namespace f4m_140cab290

// @f4 0x140cac800
// BGSChargenUtils::PreLoadAllPresetTextures   chargenutils.cpp:1977
namespace f4m_140cac810 {
void BSFaceGenManager_PreLoadPresetsTextures(char*, char*, char*, char*, uint32_t);
extern char* DAT_1458d0880;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSChargenUtils_PreLoadAllPresetTextures(char* arg0)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x510));
    char* value2 = *reinterpret_cast<char**>((arg0 + 0x70));
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x60));
    char* value4 = DAT_1458d0880;
    BSFaceGenManager_PreLoadPresetsTextures(value4, (arg0 + 0x540), value3, value2, value1);
}
}   // namespace f4m_140cac810

// @f4 0x140cac840
// BGSChargenUtils::UnloadAllPresetTextures   chargenutils.cpp:1983
namespace f4m_140cac850 {
extern void* DAT_1458d0880;
void BSFaceGenManager_UnloadPresetsTextures(void*);

void BGSChargenUtils_UnloadAllPresetTextures()
{
    BSFaceGenManager_UnloadPresetsTextures(DAT_1458d0880);
}
}   // namespace f4m_140cac850

// @f4 0x140cacc10
// BGSChargenUtils::RandomizeAll   chargenutils.cpp:146
namespace f4m_140cacc20 {
extern "C" void BGSChargenUtils_RandomizeHead(void* self);
extern "C" float BSRandom_FloatNeg1To1();
extern "C" void TESNPC_SetBodyMorphRegionValue(void* self, uint32_t a, float b);
extern "C" void BGSChargenUtils_RandomizeFacialBoneRegions(void* self);

struct Cls_140cacc20 {
    uint8_t unk00[0x60];
    void* unk60;
    uint8_t unk68[0x516 - 0x68];
    uint8_t unk516;
};

extern "C" void BGSChargenUtils_RandomizeAll(Cls_140cacc20* self)
{
    BGSChargenUtils_RandomizeHead(self);
    uint32_t i = 0;
    do {
        float f = BSRandom_FloatNeg1To1();
        void* p = self->unk60;
        TESNPC_SetBodyMorphRegionValue(p, i, f);
        void* p2 = self->unk60;
        void** vtbl = *reinterpret_cast<void***>(p2);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x0d])(p2, 0x4000);
        ++i;
        self->unk516 = 1;
    } while (i < 5);

    void* p3 = self->unk60;
    void** vtbl3 = *reinterpret_cast<void***>(p3);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl3[0x0d])(p3, 0x4000);

    BGSChargenUtils_RandomizeFacialBoneRegions(self);

    void* p4 = self->unk60;
    void** vtbl4 = *reinterpret_cast<void***>(p4);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl4[0x0d])(p4, 0x800);

    void* p5 = self->unk60;
    void** vtbl5 = *reinterpret_cast<void***>(p5);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl5[0x0d])(p5, 0x4000);
}
}   // namespace f4m_140cacc20

// @f4 0x140cacca0
// BGSChargenUtils::ResetAll   chargenutils.cpp:156
namespace f4m_140caccb0 {
extern "C" void BGSChargenUtils_ResetHead(void* self);
extern "C" void TESNPC_SetBodyMorphRegionValue(void* self, uint32_t index, float value);
extern "C" void BGSChargenUtils_ResetFacialBoneRegions(void* self);

struct Cls_140caccb0 {
    uint8_t unk00[0x60];
    void* unk60;
    uint8_t unk68[0x516 - 0x68];
    uint8_t unk516;
};

extern "C" void BGSChargenUtils_ResetAll(Cls_140caccb0* self)
{
    BGSChargenUtils_ResetHead(self);
    uint32_t i = 0;
    do {
        void* p = self->unk60;
        TESNPC_SetBodyMorphRegionValue(p, i, 0.0f);
        void* q = self->unk60;
        void** vtbl = *reinterpret_cast<void***>(q);
        reinterpret_cast<void(*)(void*, uint32_t)>(vtbl[0x0d])(q, 0x4000);
        ++i;
        self->unk516 = 1;
    } while (i < 5);
    BGSChargenUtils_ResetFacialBoneRegions(self);
    void* r = self->unk60;
    void** vtbl2 = *reinterpret_cast<void***>(r);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl2[0x0d])(r, 0x800);
    void* s = self->unk60;
    void** vtbl3 = *reinterpret_cast<void***>(s);
    reinterpret_cast<void(*)(void*, uint32_t)>(vtbl3[0x0d])(s, 0x4000);
}
}   // namespace f4m_140caccb0

// @f4 0x140cacd30
// BGSChargenUtils::CopyFromCharacterPreset   chargenutils.cpp:211
namespace f4m_140cacd40 {
extern "C" bool CopyNPCFaceDataToActor_f(void* object, void* entry);

struct List
{
    void** entries;
    uint8_t unknown008[8];
    uint32_t count;
};

struct Object
{
    uint8_t unknown000[0x58];
    void* field058;
    uint8_t unknown060[0x10];
    List* list070;
    uint8_t unknown078[0x498];
    uint32_t field510;
    uint8_t unknown514[4];
    uint8_t field518;
};

struct Global
{
    uint8_t unknown000[0x349c];
    uint32_t field349c;
};

extern "C" Global* DAT_1458d0880;

void BGSChargenUtils_CopyFromCharacterPreset(Object* object, uint32_t index)
{
    List* list = object->list070;
    int result;
    if (list != NULL && index < list->count)
    {
        void* entry = list->entries[index];
        if (entry != NULL && CopyNPCFaceDataToActor_f(object->field058, entry))
            result = 1;
        else
            result = 0;
    }
    else
        result = 0;

    object->field510 = index;
    object->field518 = (uint8_t)result;
    DAT_1458d0880->field349c = index;
}
}   // namespace f4m_140cacd40

// @f4 0x140cacda0
// BGSChargenUtils::CopyToActor   chargenutils.cpp:221
namespace f4m_140cacdb0 {
struct Obj {
    char m_pad_0[0x60];
    void* m_v;
};

extern "C" void CopyNPCFaceDataToActor_f(unsigned __int64, void*);
void BGSChargenUtils_CopyToActor(Obj* self, unsigned __int64 a) { CopyNPCFaceDataToActor_f(a, self->m_v); }
}   // namespace f4m_140cacdb0

// @f4 0x140cacdc0
// BGSChargenUtils::CopyToNPC   chargenutils.cpp:229
namespace f4m_140cacdd0 {
uint64_t TESNPC_CopyMorphAndHeadDataFromNPC(uint64_t, uint64_t);
uint64_t Actor_GetNPC(uint64_t);
uint64_t PlayerCharacter_FreeTintingData(uint64_t, uint64_t);
uint64_t BGSCharacterTint_Entries_CopyFrom(uint64_t, uint64_t);

extern uint64_t pPlayer_f;

void BGSChargenUtils_CopyToNPC(uint64_t arg1, uint64_t arg2)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    if (!(value1 == 0)) {
        TESNPC_CopyMorphAndHeadDataFromNPC(arg2, value1);
        const uint64_t value3 = pPlayer_f;
        const uint64_t callResult2 = Actor_GetNPC(value3);
        if (!(arg2 != callResult2)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg2 + 0x300);
            const uint64_t value6 = pPlayer_f;
            if (!(value5 == 0)) {
                const uint64_t value7 = *reinterpret_cast<const uint64_t*>(value6 + 0xd00);
                BGSCharacterTint_Entries_CopyFrom(value7, value5);
                return;
            }
            PlayerCharacter_FreeTintingData(value6, value5);
            return;
        }
        return;
    }
    return;
}
}   // namespace f4m_140cacdd0

// @f4 0x140cace30
// BGSChargenUtils::GetWeight   chargenutils.cpp:249
namespace f4m_140cace40 {
// BGSChargenUtils_GetWeight: returns the address of the part at +0x278 of the object held at +0x60.
// src: reasoned (name unknown)
struct Part_140cace40 {
    uint64_t unk00;  // 00
};

struct Inner_140cace40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    uint64_t unk60;  // 60
    uint64_t unk68;  // 68
    uint64_t unk70;  // 70
    uint64_t unk78;  // 78
    uint64_t unk80;  // 80
    uint64_t unk88;  // 88
    uint64_t unk90;  // 90
    uint64_t unk98;  // 98
    uint64_t unkA0;  // A0
    uint64_t unkA8;  // A8
    uint64_t unkB0;  // B0
    uint64_t unkB8;  // B8
    uint64_t unkC0;  // C0
    uint64_t unkC8;  // C8
    uint64_t unkD0;  // D0
    uint64_t unkD8;  // D8
    uint64_t unkE0;  // E0
    uint64_t unkE8;  // E8
    uint64_t unkF0;  // F0
    uint64_t unkF8;  // F8
    uint64_t unk100;  // 100
    uint64_t unk108;  // 108
    uint64_t unk110;  // 110
    uint64_t unk118;  // 118
    uint64_t unk120;  // 120
    uint64_t unk128;  // 128
    uint64_t unk130;  // 130
    uint64_t unk138;  // 138
    uint64_t unk140;  // 140
    uint64_t unk148;  // 148
    uint64_t unk150;  // 150
    uint64_t unk158;  // 158
    uint64_t unk160;  // 160
    uint64_t unk168;  // 168
    uint64_t unk170;  // 170
    uint64_t unk178;  // 178
    uint64_t unk180;  // 180
    uint64_t unk188;  // 188
    uint64_t unk190;  // 190
    uint64_t unk198;  // 198
    uint64_t unk1A0;  // 1A0
    uint64_t unk1A8;  // 1A8
    uint64_t unk1B0;  // 1B0
    uint64_t unk1B8;  // 1B8
    uint64_t unk1C0;  // 1C0
    uint64_t unk1C8;  // 1C8
    uint64_t unk1D0;  // 1D0
    uint64_t unk1D8;  // 1D8
    uint64_t unk1E0;  // 1E0
    uint64_t unk1E8;  // 1E8
    uint64_t unk1F0;  // 1F0
    uint64_t unk1F8;  // 1F8
    uint64_t unk200;  // 200
    uint64_t unk208;  // 208
    uint64_t unk210;  // 210
    uint64_t unk218;  // 218
    uint64_t unk220;  // 220
    uint64_t unk228;  // 228
    uint64_t unk230;  // 230
    uint64_t unk238;  // 238
    uint64_t unk240;  // 240
    uint64_t unk248;  // 248
    uint64_t unk250;  // 250
    uint64_t unk258;  // 258
    uint64_t unk260;  // 260
    uint64_t unk268;  // 268
    uint64_t unk270;  // 270
    Part_140cace40 part;  // 278
};

struct Object_140cace40 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    Inner_140cace40* inner;  // 60

    Part_140cace40* BGSChargenUtils_GetWeight();
};

Part_140cace40* Object_140cace40::BGSChargenUtils_GetWeight()
{
    return &inner->part;
}
}   // namespace f4m_140cace40

// @f4 0x140cace50
// BGSChargenUtils::SetWeight   chargenutils.cpp:240
namespace f4m_140cace60 {
void TESNPC_SetMorphWeight(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSChargenUtils_SetWeight(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    TESNPC_SetMorphWeight(value1);
    char* value3 = *reinterpret_cast<char**>((arg0 + 0x60));
    char* value4 = *reinterpret_cast<char**>(value3);
    (*reinterpret_cast<void (***)(char*, uint32_t)>(value3))[13](value3, 0x4000);
    *reinterpret_cast<uint8_t*>((arg0 + 0x516)) = 0x1;
}
}   // namespace f4m_140cace60

// @f4 0x140cad350
// BGSChargenUtils::GetBodyMorphRegionValue   chargenutils.cpp:494
namespace f4m_140cad360 {
// BGSChargenUtils_GetBodyMorphRegionValue: passes the call on to the object held at +0x60.
// src: reasoned (name unknown)
struct Inner_140cad360 {
    uint64_t unk00;  // 00

    void TESNPC_GetBodyMorphRegionValue();
};

struct Object_140cad360 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint64_t unk40;  // 40
    uint64_t unk48;  // 48
    uint64_t unk50;  // 50
    uint64_t unk58;  // 58
    Inner_140cad360* inner;  // 60

    void BGSChargenUtils_GetBodyMorphRegionValue();
};

void Object_140cad360::BGSChargenUtils_GetBodyMorphRegionValue()
{
    inner->TESNPC_GetBodyMorphRegionValue();
}
}   // namespace f4m_140cad360

// @f4 0x140cad360
// BGSChargenUtils::SetBodyMorphRegionValue   chargenutils.cpp:502
namespace f4m_140cad370 {
struct ControlledObject
{
	virtual void Unk00();
	virtual void Unk01();
	virtual void Unk02();
	virtual void Unk03();
	virtual void Unk04();
	virtual void Unk05();
	virtual void Unk06();
	virtual void Unk07();
	virtual void Unk08();
	virtual void Unk09();
	virtual void Unk0A();
	virtual void Unk0B();
	virtual void Unk0C();
	virtual void SetFlags(uint32_t a_flags);  // 68

	void TESNPC_SetBodyMorphRegionValue();
};

// src: reasoned - prepares the controlled object, sets its 0x4000 flag and marks the owner.
struct ControlOwner
{
	void BGSChargenUtils_SetBodyMorphRegionValue();

	uint64_t unk000;  // 000
	uint64_t unk008;  // 008
	uint64_t unk010;  // 010
	uint64_t unk018;  // 018
	uint64_t unk020;  // 020
	uint64_t unk028;  // 028
	uint64_t unk030;  // 030
	uint64_t unk038;  // 038
	uint64_t unk040;  // 040
	uint64_t unk048;  // 048
	uint64_t unk050;  // 050
	uint64_t unk058;  // 058
	ControlledObject* object;  // 060
	uint64_t unk068;  // 068
	uint64_t unk070;  // 070
	uint64_t unk078;  // 078
	uint64_t unk080;  // 080
	uint64_t unk088;  // 088
	uint64_t unk090;  // 090
	uint64_t unk098;  // 098
	uint64_t unk0A0;  // 0A0
	uint64_t unk0A8;  // 0A8
	uint64_t unk0B0;  // 0B0
	uint64_t unk0B8;  // 0B8
	uint64_t unk0C0;  // 0C0
	uint64_t unk0C8;  // 0C8
	uint64_t unk0D0;  // 0D0
	uint64_t unk0D8;  // 0D8
	uint64_t unk0E0;  // 0E0
	uint64_t unk0E8;  // 0E8
	uint64_t unk0F0;  // 0F0
	uint64_t unk0F8;  // 0F8
	uint64_t unk100;  // 100
	uint64_t unk108;  // 108
	uint64_t unk110;  // 110
	uint64_t unk118;  // 118
	uint64_t unk120;  // 120
	uint64_t unk128;  // 128
	uint64_t unk130;  // 130
	uint64_t unk138;  // 138
	uint64_t unk140;  // 140
	uint64_t unk148;  // 148
	uint64_t unk150;  // 150
	uint64_t unk158;  // 158
	uint64_t unk160;  // 160
	uint64_t unk168;  // 168
	uint64_t unk170;  // 170
	uint64_t unk178;  // 178
	uint64_t unk180;  // 180
	uint64_t unk188;  // 188
	uint64_t unk190;  // 190
	uint64_t unk198;  // 198
	uint64_t unk1A0;  // 1A0
	uint64_t unk1A8;  // 1A8
	uint64_t unk1B0;  // 1B0
	uint64_t unk1B8;  // 1B8
	uint64_t unk1C0;  // 1C0
	uint64_t unk1C8;  // 1C8
	uint64_t unk1D0;  // 1D0
	uint64_t unk1D8;  // 1D8
	uint64_t unk1E0;  // 1E0
	uint64_t unk1E8;  // 1E8
	uint64_t unk1F0;  // 1F0
	uint64_t unk1F8;  // 1F8
	uint64_t unk200;  // 200
	uint64_t unk208;  // 208
	uint64_t unk210;  // 210
	uint64_t unk218;  // 218
	uint64_t unk220;  // 220
	uint64_t unk228;  // 228
	uint64_t unk230;  // 230
	uint64_t unk238;  // 238
	uint64_t unk240;  // 240
	uint64_t unk248;  // 248
	uint64_t unk250;  // 250
	uint64_t unk258;  // 258
	uint64_t unk260;  // 260
	uint64_t unk268;  // 268
	uint64_t unk270;  // 270
	uint64_t unk278;  // 278
	uint64_t unk280;  // 280
	uint64_t unk288;  // 288
	uint64_t unk290;  // 290
	uint64_t unk298;  // 298
	uint64_t unk2A0;  // 2A0
	uint64_t unk2A8;  // 2A8
	uint64_t unk2B0;  // 2B0
	uint64_t unk2B8;  // 2B8
	uint64_t unk2C0;  // 2C0
	uint64_t unk2C8;  // 2C8
	uint64_t unk2D0;  // 2D0
	uint64_t unk2D8;  // 2D8
	uint64_t unk2E0;  // 2E0
	uint64_t unk2E8;  // 2E8
	uint64_t unk2F0;  // 2F0
	uint64_t unk2F8;  // 2F8
	uint64_t unk300;  // 300
	uint64_t unk308;  // 308
	uint64_t unk310;  // 310
	uint64_t unk318;  // 318
	uint64_t unk320;  // 320
	uint64_t unk328;  // 328
	uint64_t unk330;  // 330
	uint64_t unk338;  // 338
	uint64_t unk340;  // 340
	uint64_t unk348;  // 348
	uint64_t unk350;  // 350
	uint64_t unk358;  // 358
	uint64_t unk360;  // 360
	uint64_t unk368;  // 368
	uint64_t unk370;  // 370
	uint64_t unk378;  // 378
	uint64_t unk380;  // 380
	uint64_t unk388;  // 388
	uint64_t unk390;  // 390
	uint64_t unk398;  // 398
	uint64_t unk3A0;  // 3A0
	uint64_t unk3A8;  // 3A8
	uint64_t unk3B0;  // 3B0
	uint64_t unk3B8;  // 3B8
	uint64_t unk3C0;  // 3C0
	uint64_t unk3C8;  // 3C8
	uint64_t unk3D0;  // 3D0
	uint64_t unk3D8;  // 3D8
	uint64_t unk3E0;  // 3E0
	uint64_t unk3E8;  // 3E8
	uint64_t unk3F0;  // 3F0
	uint64_t unk3F8;  // 3F8
	uint64_t unk400;  // 400
	uint64_t unk408;  // 408
	uint64_t unk410;  // 410
	uint64_t unk418;  // 418
	uint64_t unk420;  // 420
	uint64_t unk428;  // 428
	uint64_t unk430;  // 430
	uint64_t unk438;  // 438
	uint64_t unk440;  // 440
	uint64_t unk448;  // 448
	uint64_t unk450;  // 450
	uint64_t unk458;  // 458
	uint64_t unk460;  // 460
	uint64_t unk468;  // 468
	uint64_t unk470;  // 470
	uint64_t unk478;  // 478
	uint64_t unk480;  // 480
	uint64_t unk488;  // 488
	uint64_t unk490;  // 490
	uint64_t unk498;  // 498
	uint64_t unk4A0;  // 4A0
	uint64_t unk4A8;  // 4A8
	uint64_t unk4B0;  // 4B0
	uint64_t unk4B8;  // 4B8
	uint64_t unk4C0;  // 4C0
	uint64_t unk4C8;  // 4C8
	uint64_t unk4D0;  // 4D0
	uint64_t unk4D8;  // 4D8
	uint64_t unk4E0;  // 4E0
	uint64_t unk4E8;  // 4E8
	uint64_t unk4F0;  // 4F0
	uint64_t unk4F8;  // 4F8
	uint64_t unk500;  // 500
	uint64_t unk508;  // 508
	uint32_t unk510;  // 510
	uint16_t unk514;  // 514
	bool     marked;  // 516
};

void ControlOwner::BGSChargenUtils_SetBodyMorphRegionValue()
{
	object->TESNPC_SetBodyMorphRegionValue();
	object->SetFlags(0x4000);
	marked = true;
}
}   // namespace f4m_140cad370

// @f4 0x140cad3a0
// BGSChargenUtils::ResetBodyMorphRegions   chargenutils.cpp:510
namespace f4m_140cad3b0 {
struct Object;
class Type1_60;

struct Object
{
	char pad00[0x60];
	Type1_60* p60;
	char pad68[0x4ae];
	unsigned char u516;
};

class Type1_60
{

public:
	virtual void V0();
	virtual void V1();
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10();
	virtual void V11();
	virtual void V12();
	virtual void V13(unsigned int);
};

void TESNPC_SetBodyMorphRegionValue(Type1_60*, unsigned int, float);

void BGSChargenUtils_ResetBodyMorphRegions(Object* apThis)
{
	unsigned int v0;
	v0 = 0;
	do
	{
	TESNPC_SetBodyMorphRegionValue(apThis->p60, v0, 0.0f);
	apThis->p60->V13(0x4000);
	apThis->u516 = 1;
	v0 = v0 + 1;
	} while ((v0) < 5);
}
}   // namespace f4m_140cad3b0

// @f4 0x140cad3f0
// BGSChargenUtils::RandomizeBodyMorphRegions   chargenutils.cpp:517
namespace f4m_140cad400 {
extern "C" float BSRandom_FloatNeg1To1();
extern "C" void TESNPC_SetBodyMorphRegionValue(void* self, uint32_t index, float value);

struct Cls_140cad400 {
    uint8_t unk00[0x60];
    void* ptr60;
    uint8_t unk68[0x516 - 0x68];
    uint8_t flag516;
};

extern "C" void BGSChargenUtils_RandomizeBodyMorphRegions(Cls_140cad400* self)
{
    uint32_t i = 0;
    do {
        float value = BSRandom_FloatNeg1To1();
        void* p = self->ptr60;
        TESNPC_SetBodyMorphRegionValue(p, i, value);
        void* p2 = self->ptr60;
        void** vtbl = *reinterpret_cast<void***>(p2);
        typedef void (*Fn)(void*, uint32_t);
        Fn fn = reinterpret_cast<Fn>(vtbl[0x68 / 8]);
        fn(p2, 0x4000);
        ++i;
        self->flag516 = 1;
    } while (i < 5);
    void* p3 = self->ptr60;
    void** vtbl2 = *reinterpret_cast<void***>(p3);
    typedef void (*Fn2)(void*, uint32_t);
    Fn2 fn2 = reinterpret_cast<Fn2>(vtbl2[0x68 / 8]);
    fn2(p3, 0x4000);
}
}   // namespace f4m_140cad400

// @f4 0x140cad450
// BGSChargenUtils::GetHairColorDefaultIndex   chargenutils.cpp:319
namespace f4m_140cad460 {
extern "C" int TESActorBase_GetSex(void* self);

struct Cls_140cad460 {
    uint8_t unk00[0x60];
    void* unk60;
    uint8_t unk68[0x10];
    void** unk78;
    uint8_t unk80[8];
    uint32_t unk88;
};

extern "C" uint32_t BGSChargenUtils_GetHairColorDefaultIndex(Cls_140cad460* self)
{
    void* npc = self->unk60;
    void* rbx = *reinterpret_cast<void**>(static_cast<uint8_t*>(npc) + 0x1b8);
    int sex = TESActorBase_GetSex(npc);
    void* r9 = *reinterpret_cast<void**>(static_cast<uint8_t*>(rbx) + static_cast<int64_t>(sex) * 8 + 0x698);
    if (r9 != nullptr) {
        r9 = *reinterpret_cast<void**>(static_cast<uint8_t*>(r9) + 0x28);
    } else {
        r9 = nullptr;
    }
    uint32_t r10d = self->unk88;
    uint32_t eax = 0xFFFFFFFF;
    if (r10d != 0) {
        uint32_t edx = 0;
        uint64_t r8 = 0;
        do {
            if (eax != 0xFFFFFFFF) {
                break;
            }
            void** rcx = self->unk78;
            if (*reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(rcx) + r8) == r9) {
                eax = edx;
            }
            ++edx;
            r8 += 8;
        } while (edx < r10d);
    }
    return eax;
}
}   // namespace f4m_140cad460

// @f4 0x140cad4d0
// BGSChargenUtils::GetHairColorIndex   chargenutils.cpp:326
namespace f4m_140cad4e0 {
class BGSColorForm;
class TESNPC
{
public:
    const BGSColorForm* GetHairColor() const;   // src: PC_PDB_2019 0x1405b5040
};

class BGSChargenUtils
{
public:
    unsigned int GetHairColorIndex() const;

    char pad00[0x60];
    TESNPC* pTargetNPC;                 // 0x60
    char pad68[0x10];
    BGSColorForm** hairColorsData;      // 0x78
    uint32_t hairColorsCapacity;        // 0x80
    uint32_t pad84;
    uint32_t hairColorsSize;            // 0x88
};

// src: PC_PDB_2019 0x140cad4e0
unsigned int BGSChargenUtils::GetHairColorIndex() const
{
    const BGSColorForm* color = pTargetNPC->GetHairColor();
    if (color)
    {
        unsigned int result = 0xffffffff;
        for (unsigned int i = 0; i < hairColorsSize && result == 0xffffffff; ++i)
        {
            if (hairColorsData[i] == color)
                result = i;
        }
        return result;
    }
    return 0xffffffff;
}
}   // namespace f4m_140cad4e0

// @f4 0x140cad530
// BGSChargenUtils::SetHairColor   chargenutils.cpp:334
namespace f4m_140cad540 {
struct BGSColorForm; // src: PDB 1.10.155

// TESNPC virtual order // src: PDB 1.10.155
class TESNPC
{
public:
    virtual void dtr_BaseFormComponent() = 0;
    virtual unsigned int GetFormComponentType() = 0;
    virtual void InitializeDataComponent() = 0;
    virtual void ClearDataComponent() = 0;
    virtual void InitComponent(TESNPC*) = 0;
    virtual void CopyComponent(void*, TESNPC*) = 0;
    virtual void CopyComponent_2(void*) = 0;
    virtual void InitializeData() = 0;
    virtual void ClearData() = 0;
    virtual bool Load(void*) = 0;
    virtual bool LoadPartial(void*) = 0;
    virtual bool LoadEdit(void*) = 0;
    virtual TESNPC* CreateDuplicateForm(bool, void*) = 0;
    virtual void AddChange(unsigned int flags) = 0; // slot 13, vtable +0x68 // src: PDB 1.10.155
};

// Callee // src: PDB 1.10.155 TESNPC::SetHairColor
extern void __fastcall TESNPC_SetHairColor(TESNPC* npc, BGSColorForm* color);

// BGSChargenUtils // src: PDB 1.10.155
class BGSChargenUtils
{
    char pad0_[0x60];

public:
    TESNPC* pTargetNPC; // +0x60 // src: PDB 1.10.155

private:
    char pad1_[0x10]; // +0x68

public:
    BSTArrayHeapAllocator HairColorsAAlloc; // +0x78 // src: PDB 1.10.155
    uint32_t HairColorsASize;               // +0x88 // src: PDB 1.10.155

private:
    char pad2_[0x518 - 0x8c]; // +0x8c

public:
    bool bNeedsFullUpdate; // +0x518 // src: PDB 1.10.155
};

// BGSChargenUtils_SetHairColor // src: PDB 1.10.155 BGSChargenUtils::SetHairColor
void __fastcall BGSChargenUtils_SetHairColor(BGSChargenUtils* this_, unsigned int auiIndex)
{
    if (auiIndex < this_->HairColorsASize)
    {
        BGSColorForm* color = static_cast<BGSColorForm**>(this_->HairColorsAAlloc.data)[auiIndex];
        if (color != nullptr)
        {
            TESNPC_SetHairColor(this_->pTargetNPC, color);
            this_->pTargetNPC->AddChange(2048);
            this_->bNeedsFullUpdate = true;
        }
    }
}
}   // namespace f4m_140cad540

// @f4 0x140cad580
// BGSChargenUtils::GetComplexionDefaultIndex   chargenutils.cpp:347
namespace f4m_140cad590 {
// addr: 0x140cad590
// src: public symbol name, PC_PDB_2019 0x140cad590

// SEX
enum SEX_140cad590 { SEX_MALE_140cad590, SEX_FEMALE_140cad590 };

// TESNPC
class TESNPC_140cad590 {
public:
    // TESNPC::GetSex
    SEX_140cad590 TESActorBase_GetSex();
};

struct ChargenRaceData_140cad590 {
    uint8_t pad000[0x698];
    void* defaultComplexion[2];
};

struct ChargenNPCView_140cad590 {
    uint8_t pad000[0x1b8];
    ChargenRaceData_140cad590* race;
};

struct ChargenFormRef_140cad590 {
    uint8_t pad00[0x10];
    void* form;
};

struct ChargenFormArray_140cad590 {
    void** data;
    uint8_t pad08[8];
    uint32_t size;
};

// BGSChargenUtils
struct BGSChargenUtils_140cad590 {
    uint8_t pad00[0x60];
    TESNPC_140cad590* npc;
    uint8_t pad68[0x28];
    ChargenFormArray_140cad590* complexions;
};

// BGSChargenUtils::GetComplexionDefaultIndex
int BGSChargenUtils_GetComplexionDefaultIndex(BGSChargenUtils_140cad590* self)
{
    if (self->complexions) {
        TESNPC_140cad590* npc = self->npc;
        ChargenRaceData_140cad590* race = ((ChargenNPCView_140cad590*)npc)->race;
        ChargenFormRef_140cad590* ref = (ChargenFormRef_140cad590*)race->defaultComplexion[npc->TESActorBase_GetSex()];
        void* def = ref ? ref->form : 0;
        int result = -1;
        ChargenFormArray_140cad590* arr = self->complexions;
        for (uint32_t i = 0; i < arr->size; ++i) {
            if (result != -1)
                break;
            if (arr->data[i] == def)
                result = i;
        }
        return result;
    }
    return -1;
}
}   // namespace f4m_140cad590

// @f4 0x140cad670
// BGSChargenUtils::SetComplexion   chargenutils.cpp:362
namespace f4m_140cad680 {
// Only the slot this file needs is named; the earlier ones keep the layout.
class TESForm {
public:
    virtual void VirtualSlot00();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void AddChange(uint32_t changeFlags);  // 13
};

// src: symbol map (TESNPC::SetFaceDetails is bound)
class TESNPC : public TESForm {
public:
    void SetFaceDetails(void* faceDetails);
};

// A BSTArray of face detail presets.
struct FaceDetailsArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// The face-editing owner of this setter; only the fields it touches are known.
struct FaceDetailsEditor {
    void ApplyFaceDetails(uint32_t index);

    char unknown[0x60];
    TESNPC* npc;                       // 60
    char unknown2[0x90 - 0x68];
    FaceDetailsArray* faceDetails;     // 90
    char unknown3[0x515 - 0x98];
    bool changed;                      // 515
};

// src: reasoned name. Gives the NPC the face details preset at index (if there is one), marks the NPC's face as
// changed (change flag 0x800) and remembers that something was edited.
void FaceDetailsEditor::ApplyFaceDetails(uint32_t index)
{
    FaceDetailsArray* presets = faceDetails;
    if (index < presets->base.size) {
        void* preset = ((void**)presets->heap.data)[index];
        if (preset) {
            npc->SetFaceDetails(preset);
            npc->AddChange(0x800);
            changed = true;
        }
    }
}
}   // namespace f4m_140cad680

// @f4 0x140cad6c0
// BGSChargenUtils::GetHeadPartDefaultIndex   chargenutils.cpp:376
namespace f4m_140cad6d0 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
};

class BGSHeadPart
{
public:
    enum HeadPartType
    {
        kTypeMisc = 0,
    };
};

class TESRace
{
public:
    BGSHeadPart* GetDefaultHeadPart(SEX aeSex, BGSHeadPart::HeadPartType aeType) const;
};

class TESNPC
{
public:
    SEX GetSex();

    uint8_t unk00[0x1b8];
    TESRace* pRace;
};

template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    uint32_t Find(const T& aItem) const
    {
        uint32_t idx = 0xffffffff;
        for (uint32_t i = 0; i < size; ++i)
        {
            if (idx != 0xffffffff)
                break;
            if (static_cast<T*>(data)[i] == aItem)
                idx = i;
        }
        return idx;
    }
};

class BGSChargenUtils
{
public:
    unsigned int GetHeadPartDefaultIndex(BGSHeadPart::HeadPartType aeType) const;

    uint8_t unk00[0x60];
    TESNPC* pTargetNPC;
    uint8_t unk68[0x30];
    BSTArray<BGSHeadPart*> HeadPartsA[10];
};

// src: PC_PDB_2019 0x140cad6d0
unsigned int BGSChargenUtils::GetHeadPartDefaultIndex(BGSHeadPart::HeadPartType aeType) const
{
    TESNPC* npc = pTargetNPC;
    TESRace* race = npc->pRace;
    BGSHeadPart* defaultPart = race->GetDefaultHeadPart(npc->GetSex(), aeType);
    return HeadPartsA[aeType].Find(defaultPart);
}
}   // namespace f4m_140cad6d0

// @f4 0x140cad750
// BGSChargenUtils::GetHeadPartIndex   chargenutils.cpp:385
namespace f4m_140cad760 {
struct ContainerEntry_140cad760 {
    uint8_t unk00[0x98];
    void* items;               
    uint8_t unk98[0x8];        
    uint32_t count;            
};

struct ContainerOwner_140cad760 {
    uint8_t unk00[0x60];
    void* unk60;               
};

void* TESNPC_GetHeadPart(void* owner, int index);

uint32_t BGSChargenUtils_GetHeadPartIndex(ContainerOwner_140cad760* owner, int index)
{
    void* target = TESNPC_GetHeadPart(owner->unk60, index);
    ContainerEntry_140cad760* entry = (ContainerEntry_140cad760*)((char*)owner + (int64_t)index * 24);
    uint32_t found = UINT32_MAX;
    for (uint32_t i = 0; i < entry->count && found == UINT32_MAX; ++i) {
        if (((void**)entry->items)[i] == target)
            found = i;
    }
    return found;
}
}   // namespace f4m_140cad760

// @f4 0x140cad7c0
// BGSChargenUtils::SetHeadPart   chargenutils.cpp:391
namespace f4m_140cad7d0 {
struct Item140cad7d0;
struct Race140cad7d0;

// src: symbol map
enum SEX { SEX_MALE, SEX_FEMALE };

// src: symbol map - TESNPC (slot 13 is TESForm::AddChange).
class TESNPC {
public:
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void AddChange(uint32_t changeFlags);

    SEX GetSex();

    uint8_t pad008[0x1b0];
    Race140cad7d0* race;   // 1b8
};

// Item currently in a slot, remove it, add one.
Item140cad7d0* TESNPC_GetHeadPart(TESNPC* npc, int slot);
void TESNPC_RemoveHeadPart(TESNPC* npc, Item140cad7d0* item, bool update);
void TESNPC_AddHeadPart(TESNPC* npc, Item140cad7d0* item, bool update, void* reserved, bool notify);
// The race's default item for a sex and slot.
Item140cad7d0* TESRace_GetDefaultHeadPart(Race140cad7d0* race, SEX sex, int slot);

struct Handle140cad7d0 {
    uint32_t value;
};
// Resolve the owner reference.
void* Actor_GetActorHandle(void* owner, Handle140cad7d0* handle);
// Notify the manager that a slot's item changed.
void TaskQueueInterface_QueueReplaceHeadPart(void* manager, void* reference, Item140cad7d0* oldItem, Item140cad7d0* newItem);
extern void* TaskQueueInterface_pInstance;

struct ItemList140cad7d0 {
    Item140cad7d0** data;   // 00
    uint64_t capacity;      // 08
    uint32_t size;          // 10
};

struct Editor140cad7d0 {
    uint8_t pad000[0x58];
    void* owner;                     // 058
    TESNPC* npc;                     // 060
    uint8_t pad068[0x30];
    ItemList140cad7d0 choices[3];    // 098
    uint8_t pad0e0[0x438];
    bool dirty;                      // 518

    void BGSChargenUtils_SetHeadPart(int slot, uint32_t index);
};

// Put choice `index` of the slot's list on the NPC (or the race default), and record the change.
void Editor140cad7d0::BGSChargenUtils_SetHeadPart(int slot, uint32_t index)
{
    Item140cad7d0* oldItem = TESNPC_GetHeadPart(npc, slot);
    if (oldItem != NULL)
    {
        TESNPC_RemoveHeadPart(npc, oldItem, true);
    }
    Item140cad7d0* newItem = NULL;
    if (index < choices[slot].size)
    {
        newItem = choices[slot].data[index];
    }
    if (newItem == NULL)
    {
        Race140cad7d0* race = npc->race;
        newItem = TESRace_GetDefaultHeadPart(race, npc->GetSex(), slot);
    }
    if (newItem != NULL)
    {
        TESNPC_AddHeadPart(npc, newItem, true, NULL, true);
    }
    if (oldItem != newItem)
    {
        npc->AddChange(0x800);
        if (slot == 2)
        {
            void* manager = TaskQueueInterface_pInstance;
            Handle140cad7d0 handle;
            TaskQueueInterface_QueueReplaceHeadPart(manager, Actor_GetActorHandle(owner, &handle), oldItem, newItem);
        }
        else
        {
            dirty = true;
        }
    }
}
}   // namespace f4m_140cad7d0

// @f4 0x140cad8c0
// BGSChargenUtils::GetHeadPartTypeFromFacialRegion   chargenutils.cpp:423
namespace f4m_140cad8d0 {
char* TESRace_GetFacialBoneRegion(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
uint32_t BGSChargenUtils_GetHeadPartTypeFromFacialRegion(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x1B8));
    char* result3 = TESRace_GetFacialBoneRegion(value2);
    if (result3 != 0) {
        uint32_t value4 = *reinterpret_cast<uint32_t*>((result3 + 0x3C));
        return value4;
    }
    return 0xA;
}
}   // namespace f4m_140cad8d0

// @f4 0x140cad900
// BGSChargenUtils::GetFacialRegionFromHeadPartType   chargenutils.cpp:432
namespace f4m_140cad910 {
// addr: 0x140cad910
// src: public symbol PC_PDB_2019 0x140cad910
// BGSChargenUtils::GetFacialRegionFromHeadPartType

void BSCRC32_GenerateCRC(uint32_t& result, uint32_t data, uint32_t start) throw();   // BSCRC32::GenerateCRC

struct RegionPair_140cad910 { int32_t key; int32_t value; };
struct RegionEntry_140cad910 : RegionPair_140cad910 { RegionEntry_140cad910* next; };
struct RegionMap_140cad910
{
    char pad[4];
    uint32_t capacity;
    char pad08[8];
    RegionEntry_140cad910* sentinel;
    char pad18[8];
    RegionEntry_140cad910* entries;
    __forceinline RegionEntry_140cad910* FindEntry(int32_t key) const
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(hash, key, 0);
        if (!entries) return 0;
        RegionEntry_140cad910* entry = &entries[hash & (capacity - 1)];
        if (!entry || !entry->next) return 0;
        do
        {
            if (entry->key == key) return entry;
            entry = entry->next;
        } while (entry && entry != sentinel);
        return 0;
    }
    __forceinline RegionPair_140cad910* Find(int32_t key) const
    {
        RegionEntry_140cad910* e = FindEntry(key);
        return e ? static_cast<RegionPair_140cad910*>(e) : 0;
    }
};

class BGSChargenUtils_140cad910
{
public:
    char pad0[0x280];
    RegionMap_140cad910 map;

    int32_t BGSChargenUtils_GetFacialRegionFromHeadPartType(int32_t aeType) const;
};

int32_t BGSChargenUtils_140cad910::BGSChargenUtils_GetFacialRegionFromHeadPartType(int32_t aeType) const
{
    int32_t result = -1;
    RegionPair_140cad910* found = map.Find(aeType);
    if (found)
        result = found->value;
    return result;
}
}   // namespace f4m_140cad910

// @f4 0x140cad990
// BGSChargenUtils::GetBanterEventFromFacialRegion   chargenutils.cpp:442
namespace f4m_140cad9a0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int& arCRC, unsigned int auiData, unsigned int auiStart);
}

struct LooksMenuEvent {
    enum EventType {
        EVENT_NONE = 0
    };
};

template <class Key, class Value>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* pNext;
};

// A hash map keyed by a CRC of the key.
template <class Key, class Value>
class BSTHashMap {
public:
    typedef BSTScatterTableEntry<Key, Value> Entry;

    const Entry* GetAt(const Entry* apTable, unsigned int aHashValue, const Key& aKey) const
    {
        const Entry* result = 0;
        if (apTable) {
            const Entry* entry = &apTable[aHashValue & (uiSize - 1)];
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    bool GetValue(const Key& aKey, Value& arValue) const
    {
        const Entry* entry = GetAt(pTable, Hash(aKey), aKey);
        if (entry) {
            arValue = entry->value;
            return true;
        }
        return false;
    }

    static unsigned int Hash(const Key& aKey)
    {
        unsigned int hash;
        BSCRC32::GenerateCRC(hash, aKey, 0);
        return hash;
    }

    uint64_t unk00;
    uint32_t unk08;
    uint32_t uiSize;
    uint32_t uiFree;
    uint32_t uiLastFree;
    Entry* pTerminator;
    uint64_t unk20;
    Entry* pTable;
};

class BGSChargenUtils {
public:
    LooksMenuEvent::EventType GetBanterEventFromFacialRegion(unsigned int auiRegionID) const;

    char pad000[0x2a8];
    BSTHashMap<unsigned int, LooksMenuEvent::EventType> RegionIDToEventTypeMap;
};

// src: PC_PDB_2019 0x140cad9a0
LooksMenuEvent::EventType BGSChargenUtils::GetBanterEventFromFacialRegion(unsigned int auiRegionID) const
{
    LooksMenuEvent::EventType eType = LooksMenuEvent::EVENT_NONE;
    RegionIDToEventTypeMap.GetValue(auiRegionID, eType);
    return eType;
}
}   // namespace f4m_140cad9a0

// @f4 0x140cada20
// BGSChargenUtils::GetFacialRegionFromTextureValue   chargenutils.cpp:452
namespace f4m_140cada30 {
namespace BSCRC32 {
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

struct TextureRegionEntry {
    unsigned int key;
    unsigned int value;
    TextureRegionEntry* next;
};

struct TextureRegionMap {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint64_t unk10;
    TextureRegionEntry* sentinel;
    uint64_t unk20;
    TextureRegionEntry* entries;

    __forceinline TextureRegionEntry* find(unsigned int key) const {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);
        TextureRegionEntry* table = entries;
        if (!table) {
            return 0;
        }
        TextureRegionEntry* found = 0;
        TextureRegionEntry* entry = &table[crc & (capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return found;
    }
};

class BGSChargenUtils {
public:
    unsigned int GetFacialRegionFromTextureValue(unsigned int auiTextureVal) const;

private:
    uint64_t unk00[55];
    TextureRegionMap TextureValueToFacialBoneRegionMap;
};

// src: PC_PDB_2019 0x140cada30
unsigned int BGSChargenUtils::GetFacialRegionFromTextureValue(unsigned int auiTextureVal) const
{
    unsigned int result = 0xFFFFFFFFu;
    TextureRegionEntry* entry = TextureValueToFacialBoneRegionMap.find(auiTextureVal);
    if (entry) {
        result = entry->value;
    }
    return result;
}
}   // namespace f4m_140cada30

// @f4 0x140cadbf0
// BGSChargenUtils::RandomizeHead   chargenutils.cpp:460
namespace f4m_140cadc00 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x60];
    Object2* m60; // +0x60
    uint8_t pad68[0x10];
    void* m78; // +0x78
    uint8_t pad80[0x8];
    unsigned int m88; // +0x88
    uint8_t pad8c[0x4];
    Object3* m90; // +0x90
    uint8_t pad98[0x10];
    unsigned char ma8; // +0xa8
    uint8_t pada9[0x46c];
    unsigned char m515; // +0x515
    uint8_t pad516[0x2];
    unsigned char m518; // +0x518
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void* vf13(int);
};

struct Object3
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
};

struct Object4
{
    int m0; // +0x0
};

unsigned char BGSHeadPart_GetMustHeadPartBeUnique(int);
void* TESNPC_SetHairColor(void*, void*);
void* TESNPC_SetFaceDetails(void*, void*);
void* BGSChargenUtils_SetHeadPart(Object*, int, int);
int BSRandom_UnsignedInt(int, int);

void BGSChargenUtils_RandomizeHead(Object* apArg1)
{
    int value2;
    if (apArg1->m88 != 0)
    {
        int result = BSRandom_UnsignedInt(0, apArg1->m88);
        value2 = result;
    }
    else
    {
        value2 = -1;
    }
    if ((unsigned int)value2 < apArg1->m88 && (((void**)apArg1->m78)[(unsigned int)value2]) != 0)
    {
        TESNPC_SetHairColor(apArg1->m60, ((void**)apArg1->m78)[(unsigned int)value2]);
        apArg1->m60->vf13(0x800);
        apArg1->m518 = 1;
    }
    int value6;
    if (apArg1->m90->m10 != 0)
    {
        int result4 = BSRandom_UnsignedInt(0, apArg1->m90->m10);
        value6 = result4;
    }
    else
    {
        value6 = -1;
    }
    if ((unsigned int)value6 < apArg1->m90->m10 && (((void**)apArg1->m90->m0)[(unsigned int)value6]) != 0)
    {
        TESNPC_SetFaceDetails(apArg1->m60, ((void**)apArg1->m90->m0)[(unsigned int)value6]);
        apArg1->m60->vf13(0x800);
        apArg1->m515 = 1;
    }
    int cur = 0;
    Object4* cur2 = (Object4*)&apArg1->ma8;
    do
    {
        unsigned char result7 = BGSHeadPart_GetMustHeadPartBeUnique(cur);
        if (result7 != 0)
        {
            int value13;
            if (cur2->m0 != 0)
            {
                int result8 = BSRandom_UnsignedInt(0, cur2->m0);
                value13 = result8;
            }
            else
            {
                value13 = -1;
            }
            BGSChargenUtils_SetHeadPart(apArg1, cur, value13);
        }
        cur = cur + 1;
        cur2 = (Object4*)((uint8_t*)cur2 + 0x18);
    } while (((unsigned int)(cur)) < 0xa);
    apArg1->m60->vf13(0x800);
}
}   // namespace f4m_140cadc00

// @f4 0x140cadd10
// BGSChargenUtils::GetFacialBoneRegionCount   chargenutils.cpp:527
namespace f4m_140cadd20 {
uint64_t TESActorBase_GetSex(uint64_t);

uint32_t BGSChargenUtils_GetFacialBoneRegionCount(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x60);
    const uint64_t value2 = *reinterpret_cast<const uint64_t*>(value1 + 0x1b8);
    const uint64_t callResult1 = TESActorBase_GetSex(value1);
    const uint64_t value4 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<int64_t>(static_cast<int32_t>(static_cast<uint32_t>(callResult1)))) * 8) + 0x698);
    if (!(value4 == 0)) {
        const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value4 + 0x40);
        if (!(value5 == 0)) {
            const uint32_t value6 = *reinterpret_cast<const uint32_t*>(value5 + 0x10);
            return value6;
        }
        return 0;
    }
    return 0;
}
}   // namespace f4m_140cadd20

// @f4 0x140cadd60
// BGSChargenUtils::GetFacialBoneRegionID   chargenutils.cpp:535
namespace f4m_140cadd70 {
extern "C" uint32_t TESActorBase_GetSex(void* self);
extern "C" void* TESRace_GetFacialBoneRegionByIndex(void* self, uint32_t a, uint32_t b);

extern "C" int BGSChargenUtils_GetFacialBoneRegionID(void* self, uint32_t arg)
{
    void* p = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 0x60);
    void* q = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(p) + 0x1b8);
    uint32_t v = TESActorBase_GetSex(p);
    void* r = TESRace_GetFacialBoneRegionByIndex(q, v, arg);
    if (r != nullptr) {
        return *reinterpret_cast<int*>(reinterpret_cast<uint8_t*>(r) + 0x88);
    }
    return -1;
}
}   // namespace f4m_140cadd70

// @f4 0x140caddc0
// BGSChargenUtils::GetFacialBoneRegionName   chargenutils.cpp:545
namespace f4m_140caddd0 {
char* TESRace_GetFacialBoneRegion(char*);
void BGSLocalizedString_QString(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BGSChargenUtils_GetFacialBoneRegionName(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    char* value2 = *reinterpret_cast<char**>((value1 + 0x1B8));
    char* result3 = TESRace_GetFacialBoneRegion(value2);
    if (result3 != 0) {
        BGSLocalizedString_QString((result3 + 0x28));
    }
}
}   // namespace f4m_140caddd0

// @f4 0x140cade00
// BGSChargenUtils::GetFacialBoneRegionValue   chargenutils.cpp:565
namespace f4m_140cade10 {
struct ChannelOverrides
{
    int32_t channel[6];
};

struct ChannelEntry
{
    uint32_t key;
    ChannelOverrides mapping;
    ChannelEntry* next;
};

struct ChannelTable
{
    uint32_t allocatorState;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeHint;
    ChannelEntry* chainEnd;
    void* allocator;
    ChannelEntry* entries;

    __forceinline void Find(const ChannelEntry*& found, ChannelEntry* buckets, uint32_t hash, uint32_t key) const
    {
        found = 0;
        if (buckets)
        {
            const ChannelEntry* slot = buckets + (static_cast<size_t>(capacity - 1) & hash);
            if (slot && slot->next)
            {
                do
                {
                    if (slot->key == key)
                    {
                        found = slot;
                        break;
                    }
                    slot = slot->next;
                } while (slot && slot != chainEnd);
            }
        }
    }

    __forceinline bool Lookup(uint32_t key, uint32_t hash, ChannelOverrides& mapping) const
    {
        const ChannelEntry* entry;
        Find(entry, entries, hash, key);
        bool found = entry != 0;
        if (found)
        {
            mapping.channel[0] = entry->mapping.channel[0];
            mapping.channel[1] = entry->mapping.channel[1];
            mapping.channel[2] = entry->mapping.channel[2];
            mapping.channel[3] = entry->mapping.channel[3];
            mapping.channel[4] = entry->mapping.channel[4];
            mapping.channel[5] = entry->mapping.channel[5];
        }
        return found;
    }

};

struct Components
{
    float x;
    float y;
    float z;
};

struct ChannelValues
{
    Components translation;
    Components rotation;
    Components scale;
};

struct ChannelCatalog;
struct AnimationGraph
{
    ChannelCatalog* Catalog() const
    {
        return *reinterpret_cast<ChannelCatalog* const*>(reinterpret_cast<const char*>(this) + 0x1b8);
    }
};

struct AnimationState
{
    float BGSChargenUtils_GetFacialBoneRegionValue(uint32_t key, int32_t channel);

    AnimationGraph* Graph() const
    {
        return *reinterpret_cast<AnimationGraph* const*>(reinterpret_cast<const char*>(this) + 0x60);
    }

    const ChannelTable& Overrides() const
    {
        return *reinterpret_cast<const ChannelTable*>(reinterpret_cast<const char*>(this) + 0x190);
    }
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void* TESRace_GetFacialBoneRegion(ChannelCatalog* catalog, uint32_t key);
void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
void TESNPC_GetFacialBoneRegionTransform(AnimationGraph* graph, uint32_t key, ChannelValues* values);

float AnimationState::BGSChargenUtils_GetFacialBoneRegionValue(uint32_t key, int32_t channel)
{
    float result = 0.0f;
    if (TESRace_GetFacialBoneRegion(this->Graph()->Catalog(), key))
    {
        bool negate = false;
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        ChannelOverrides mapping;
        if (this->Overrides().Lookup(key, hash, mapping))
        {
            if (channel <= 5)
            {
                const int32_t selection = mapping.channel[channel];
                channel = abs(selection) - 1;
                if (selection < 0)
                    negate = true;
            }
        }

        ChannelValues values =
        {
            { NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8 },
            { NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8 },
            { NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8 }
        };
        TESNPC_GetFacialBoneRegionTransform(this->Graph(), key, &values);
        switch (channel)
        {
        case 0: result = values.translation.x; break;
        case 1: result = values.translation.y; break;
        case 2: result = values.translation.z; break;
        case 3: result = values.rotation.x; break;
        case 4: result = values.rotation.y; break;
        case 5: result = values.rotation.z; break;
        case 6: result = values.scale.x; break;
        case 7: result = values.scale.y; break;
        case 8: result = values.scale.z; break;
        }
        if (negate)
            result *= -1.0f;
    }
    return result;
}
}   // namespace f4m_140cade10

// @f4 0x140cae000
// BGSChargenUtils::SetFacialBoneRegionValue   chargenutils.cpp:632
namespace f4m_140cae010 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
extern NiPoint3 NiPoint3_ZERO;
namespace BGSCharacterMorph {
enum Axis {
  PosX, PosY, PosZ, RotX, RotY, RotZ, ScaleX, ScaleY, ScaleZ
};
struct Transform {
  NiPoint3 kPosition, kRotation, kScale;
  Transform() {
    kPosition = NiPoint3_ZERO;
    kRotation = NiPoint3_ZERO;
    kScale = NiPoint3_ZERO;
  }
};
class FacialBoneRegion {
public:
  char data[0x88];
  unsigned uiID;
};
} // namespace BGSCharacterMorph
namespace BSCRC32 {
void GenerateCRC(unsigned &, unsigned, unsigned);
}
class TESRace {
public:
  BGSCharacterMorph::FacialBoneRegion *GetFacialBoneRegion(unsigned) const;
};
class TESNPC {
public:
  char form[0x1b8];
  TESRace *formRace;
  TESRace *GetRace() const { return formRace; }
  void GetFacialBoneRegionTransform(unsigned,
                                    BGSCharacterMorph::Transform &) const;
  void SetFacialBoneRegionTransform(unsigned,
                                    const BGSCharacterMorph::Transform &);
  void AddChange(unsigned flags) {
    (*(void (***)(TESNPC *, unsigned))this)[0x68 / 8](this, flags);
  }
};
class Actor;
class BGSChargenUtils {
public:
  struct AxisRemappingData {
    int axes[6];
  };
  struct RemapEntry {
    unsigned key;
    AxisRemappingData value;
    RemapEntry *next;
  };
  struct RemapMap {
    void *base;
    unsigned flags, capacity, freeCount, freeIndex;
    RemapEntry *sentinel;
    void *allocator;
    RemapEntry *entries;
    __forceinline bool Get(unsigned key, AxisRemappingData &out) const {
      unsigned hash;
      BSCRC32::GenerateCRC(hash, key, 0);
      RemapEntry *found = 0;
      if (entries) {
        RemapEntry *e = entries + (hash & (capacity - 1));
        if (e && e->next) {
          do {
            if (e->key == key) {
              found = e;
              break;
            }
            e = e->next;
          } while (e && e != sentinel);
        }
      }
      bool valid = found != 0;
      if (valid)
        out = found->value;
      return valid;
    }
  };
  char eventSource[0x58];
  Actor &rTargetActor;
  TESNPC *pTargetNPC;
  char pad0[0x188 - 0x68];
  RemapMap FacialBoneRegionAxisRemapping;
  char pad1[0x515 - 0x1b8];
  bool bDirty;
  void SetFacialBoneRegionValue(unsigned, BGSCharacterMorph::Axis, float);
};
using namespace BGSCharacterMorph;
// src: PC_PDB_2019 0x140cae010
void BGSChargenUtils::SetFacialBoneRegionValue(unsigned auiID, Axis aeAxis,
                                               float afValue) {
  FacialBoneRegion *region = pTargetNPC->GetRace()->GetFacialBoneRegion(auiID);
  if (region) {
    AxisRemappingData kaxisMap;
    if (FacialBoneRegionAxisRemapping.Get(auiID, kaxisMap) && aeAxis <= 5) {
      int mapped = kaxisMap.axes[aeAxis];
      aeAxis = static_cast<Axis>((mapped < 0 ? -mapped : mapped) - 1);
      if (mapped < 0)
        afValue *= -1.0f;
    }
    Transform ktransform;
    pTargetNPC->GetFacialBoneRegionTransform(auiID, ktransform);
    switch (aeAxis) {
    case PosX:
      ktransform.kPosition.x = afValue;
      break;
    case PosY:
      ktransform.kPosition.y = afValue;
      break;
    case PosZ:
      ktransform.kPosition.z = afValue;
      break;
    case RotX:
      ktransform.kRotation.x = afValue;
      break;
    case RotY:
      ktransform.kRotation.y = afValue;
      break;
    case RotZ:
      ktransform.kRotation.z = afValue;
      break;
    case ScaleX:
    case ScaleY:
    case ScaleZ:
      ktransform.kScale.x = afValue;
      break;
    }
    pTargetNPC->SetFacialBoneRegionTransform(region->uiID, ktransform);
    pTargetNPC->AddChange(0x800);
    bDirty = true;
  }
}
}   // namespace f4m_140cae010

// @f4 0x140cae200
// BGSChargenUtils::GetValidBoneRegionScalingAxis   chargenutils.cpp:695
namespace f4m_140cae210 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: the ids of its sliders at 0x70)
    enum Axis
    {
        AXIS_X = 0,
    };

    class FacialBoneRegion
    {
    public:
        unsigned int GetEffectiveAxes() const;

        char cRegionData[0x70];
        BSTArray<unsigned int> kSliderIDs;   // 0x70
    };
}

// src: PC_PDB_2019 (TESRace)
class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiID) const;
};

// src: PC_PDB_2019 (TESNPC: its race at 0x1b8)
class TESNPC
{
public:
    char cNPCData[0x1b8];
    TESRace* pRace;   // 0x1b8
};

// src: PC_PDB_2019 (BSTSet<unsigned int>: the capacity at 0x4, the end marker at 0x10, the entries at 0x20)
class SliderIDSet
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 0x0
        Entry* pNext;         // 0x8
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
        }
        return pFound;
    }

    bool Contains(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return Find(auiKey, uiHash) != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    char cData08[0x10 - 0x8];
    Entry* pEndMarker;         // 0x10
    char cData18[0x20 - 0x18];
    Entry* pEntries;           // 0x20
};

// The axis remapping of a bone region: for each axis a signed 1-based axis (names assumed).
struct AxisRemap
{
    int iAxis[6];
};

// src: PC_PDB_2019 (BSTHashMap<unsigned int, AxisRemap>: the capacity at 0x4, the end marker at 0x10, the entries at 0x20)
class AxisRemapMap
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 0x00
        AxisRemap kValue;     // 0x04
        Entry* pNext;         // 0x20
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
        }
        return pFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    char cData08[0x10 - 0x8];
    Entry* pEndMarker;         // 0x10
    char cData18[0x20 - 0x18];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BGSChargenUtils: the NPC at 0x60, the axis remaps at 0x190, the slider ids in use at 0x1f0)
class BGSChargenUtils
{
public:
    bool GetValidBoneRegionScalingAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);

    char cData00[0x60];
    TESNPC* pNPC;              // 0x60
    char cData68[0x190 - 0x68];
    AxisRemapMap kAxisRemaps;  // 0x190
    char cData1b8[0x1f0 - 0x1b8];
    SliderIDSet kSliderIDs;    // 0x1f0
};

// Whether the (remapped) axis is one the facial bone region can scale along.
// src: PC_PDB_2019 0x140cae210
bool BGSChargenUtils::GetValidBoneRegionScalingAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis)
{
    bool bValid = false;
    const TESRace* pRace = pNPC->pRace;
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pRace->GetFacialBoneRegion(auiID);
    if (pRegion)
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiID, 0);
        const AxisRemapMap::Entry* pEntry = kAxisRemaps.Find(auiID, uiHash);
        const bool bFound = pEntry != 0;
        int iAxis = aeAxis;
        AxisRemap kRemap;
        if (bFound)
            kRemap = pEntry->kValue;
        if (bFound && iAxis <= 5)
            iAxis = abs(kRemap.iAxis[iAxis]) - 1;
        bValid = (pRegion->GetEffectiveAxes() & (1 << iAxis)) > 0;
    }
    return bValid;
}
}   // namespace f4m_140cae210

// @f4 0x140cae310
// BGSChargenUtils::GetBoneRegionSliderExists   chargenutils.cpp:724
namespace f4m_140cae320 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiData, unsigned int auiSeed);
}

// src: modding community (BSTArray over the shared allocator and base)
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase
{
public:
    class const_iterator
    {
    public:
        explicit const_iterator(const T* apItem) : pItem(apItem) {}
        bool operator!=(const const_iterator& arRhs) const { return pItem != arRhs.pItem; }
        const_iterator& operator++()
        {
            ++pItem;
            return *this;
        }
        const T& operator*() const { return *pItem; }

    private:
        const T* pItem;
    };

    const_iterator begin() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data)); }
    const_iterator end() const { return const_iterator(size == 0 ? 0 : static_cast<const T*>(data) + size); }
};

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::FacialBoneRegion: the ids of its sliders at 0x70)
    class FacialBoneRegion
    {
    public:
        char cRegionData[0x70];
        BSTArray<unsigned int> kSliderIDs;   // 0x70
    };
}

// src: PC_PDB_2019 (TESRace)
class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiRegionID) const;
};

// src: PC_PDB_2019 (TESNPC: its race at 0x1b8)
class TESNPC
{
public:
    char cNPCData[0x1b8];
    TESRace* pRace;   // 0x1b8
};

// src: PC_PDB_2019 (BSTSet<unsigned int>: the capacity at 0x4, the end marker at 0x10, the entries at 0x20)
class SliderIDSet
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 0x0
        Entry* pNext;         // 0x8
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pEndMarker);
        }
        return pFound;
    }

    bool Contains(unsigned int auiKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        return Find(auiKey, uiHash) != 0;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;   // 0x04
    char cData08[0x10 - 0x8];
    Entry* pEndMarker;         // 0x10
    char cData18[0x20 - 0x18];
    Entry* pEntries;           // 0x20
};

// src: PC_PDB_2019 (BGSChargenUtils: the NPC at 0x60, the slider ids in use at 0x1f0)
class BGSChargenUtils
{
public:
    bool GetBoneRegionSliderExists(unsigned int auiRegionID) const;

    char cData00[0x60];
    TESNPC* pNPC;              // 0x60
    char cData68[0x1f0 - 0x68];
    SliderIDSet kSliderIDs;    // 0x1f0
};

// Whether any slider of a facial bone region is in use.
// src: PC_PDB_2019 0x140cae320
bool BGSChargenUtils::GetBoneRegionSliderExists(unsigned int auiRegionID) const
{
    bool bExists = false;
    const TESRace* pRace = pNPC->pRace;
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pRace->GetFacialBoneRegion(auiRegionID);
    if (pRegion)
    {
        for (BSTArray<unsigned int>::const_iterator it = pRegion->kSliderIDs.begin(), itEnd = pRegion->kSliderIDs.end(); it != itEnd; ++it)
        {
            if (kSliderIDs.Contains(*it))
            {
                bExists = true;
                break;
            }
        }
    }
    return bExists;
}
}   // namespace f4m_140cae320

// @f4 0x140cae400
// BGSChargenUtils::GetValidBoneRegionSliderAxis   chargenutils.cpp:751
namespace f4m_140cae410 {
// src: PC_PDB_2019 0x141b107a0
namespace BSCRC32 {
void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);
}

// src: PC_PDB_2019 0x1403724f0
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* element) : element(element) {}

    const T& operator*() const
    {
        return *element;
    }

    BSTArrayConstIterator& operator++()
    {
        ++element;
        return *this;
    }

    bool operator!=(const BSTArrayConstIterator& other) const
    {
        return element != other.element;
    }

private:
    const T* element;
};

// src: PC_PDB_2019 array allocator and base
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(data) + size);
    }
};

// src: PC_PDB_2019 scatter table types and reasoned member names
struct BSTDefaultScatterTable;

template <class Key, class Value, class Table = BSTDefaultScatterTable>
class BSTHashMap {
    struct Entry {
        Key key;
        Value value;
        const Entry* next;
    };

    unsigned __int64 : 64;
    unsigned int : 32;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    const Entry* sentinel;
    unsigned __int64 : 64;
    Entry* entries;

    const Entry* GetAt(const Entry* table, unsigned int crc, const Key& key) const
    {
        if (!table) {
            return nullptr;
        }
        const Entry* entry = table + (crc & (capacity - 1));
        const Entry* match = nullptr;
        if (entry && entry->next) {
            do {
                if (entry->key == key) {
                    match = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
        return match;
    }

public:
    bool GetAt(const Key& key, Value& value) const
    {
        unsigned int crc;
        BSCRC32::GenerateCRC(crc, key, 0);

        const Entry* entry = GetAt(entries, crc, key);
        if (entry) {
            value = entry->value;
            return true;
        }
        return false;
    }
};

// src: PC_PDB_2019 event source type and reasoned member names
template <class Event>
class BSTEventSink;

template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingUnregistrations;
    bool notifying;
};

// src: PC_PDB_2019 morph types and reasoned slider ID member name
namespace BGSCharacterMorph {
enum Axis : int;

class FacialBoneRegion {
    // Partial layout through the slider IDs.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;

public:
    BSTArray<unsigned int> sliderIDs;
};
}

// src: PC_PDB_2019 0x140604930
class TESRace {
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int id) const;
};

// src: RTTI for TESActorBase and TESNPC, reasoned for the race member
class TESActorBase {
    // Partial layout through the inherited actor form data.
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
    unsigned __int64 : 64;
};

class TESNPC : public TESActorBase {
    unsigned __int64 : 64;

public:
    TESRace* race;
};

// src: PC_PDB_2019 0x140cae410
class Actor;
class BGSColorForm;
class BGSTextureSet;
class BGSHeadPart;
struct ChargenCharacterUpdateEvent;

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent> {
    struct AxisRemappingData;

    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*>* pCharacterPresetsA;
    BSTArray<BGSColorForm*> HairColorsA;
    const BSTArray<BGSTextureSet*>* pComplexionsA;
    BSTArray<BGSHeadPart*> HeadPartsA[10];
    BSTHashMap<unsigned int, AxisRemappingData> FacialBoneRegionAxisRemapping;
    BSTHashMap<unsigned int, unsigned int> TextureValueToFacialBoneRegionMap;
    BSTHashMap<unsigned int, int> SliderAxisMapping;

public:
    bool GetValidBoneRegionSliderAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis);
};

// src: PC_PDB_2019 0x140cae410
bool BGSChargenUtils::GetValidBoneRegionSliderAxis(unsigned int auiID, BGSCharacterMorph::Axis aeAxis)
{
    bool validAxis = false;
    const TESRace* race = pTargetNPC->race;
    const BGSCharacterMorph::FacialBoneRegion* region = race->GetFacialBoneRegion(auiID);
    if (region) {
        auto slider = region->sliderIDs.begin();
        const auto end = region->sliderIDs.end();
        for (; slider != end; ++slider) {
            const unsigned int sliderID = *slider;
            int mappedAxis = 0;
            SliderAxisMapping.GetAt(sliderID, mappedAxis);
            if (abs(mappedAxis) - 1 == aeAxis) {
                validAxis = true;
            }
        }
    }
    return validAxis;
}
}   // namespace f4m_140cae410

// @f4 0x140cae540
// BGSChargenUtils::GetFacialBoneRegionSliderValue   chargenutils.cpp:773
namespace f4m_140cae550 {
// BGSChargenUtils::GetFacialBoneRegionSliderValue: the target NPC's morph slider value for one axis of a facial bone
// region: the region's first slider mapped to that axis (negated when it is mapped to the opposite direction).

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
    };
    uint32_t QSize() const { return size; }
    const T* QBuffer() const { return static_cast<const T*>(data); }
};

namespace BGSCharacterMorph
{
    enum Axis
    {
    };

    // src: reasoned layout (only the region's slider IDs are used here)
    class FacialBoneRegion
    {
    public:
        char pad00[0x70];
        BSTArray<unsigned int, BSTArrayHeapAllocator> SliderIDs;   // 0x70
    };
}

class TESRace
{
public:
    BGSCharacterMorph::FacialBoneRegion* GetFacialBoneRegion(unsigned int auiRegionID) const;
};

// src: reasoned layout (only the race at 0x1b8 is used here)
class TESNPC
{
public:
    float GetMorphSliderValue(unsigned int auiID) const;
    // src: reasoned name (the race from the NPC's race form component)
    TESRace* GetRace() const { return pRace; }

    char pad000[0x1b8];
    TESRace* pRace;   // 0x1b8
};

// BSTHashMap<unsigned int, int, BSTDefaultScatterTable>, as far as the lookup needs it.
class SliderAxisMap
{
public:
    struct Entry
    {
        unsigned int uiKey;   // 00
        int iValue;           // 04
        Entry* pNext;         // 08
    };

    const Entry* Find(unsigned int auiKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (pEntries)
        {
            const Entry* pEntry = &pEntries[auiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->uiKey == auiKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool GetValue(unsigned int auiKey, int& ariValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, auiKey, 0);
        const Entry* pEntry = Find(auiKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            ariValue = pEntry->iValue;
        return bFound;
    }

    char pad00[0xc];
    unsigned int uiCapacity;   // 0x0c
    unsigned int uiFree;       // 0x10
    unsigned int uiGood;       // 0x14
    Entry* pSentinel;          // 0x18
    char pad20[0x8];
    Entry* pEntries;           // 0x28
};

class BGSChargenUtils
{
public:
    float GetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis);

    char pad000[0x60];
    TESNPC* pTargetNPC;                 // 0x60
    char pad068[0x1e8 - 0x68];
    SliderAxisMap SliderAxisMapping;    // 0x1e8
};

// src: PC_PDB_2019 0x140cae550
float BGSChargenUtils::GetFacialBoneRegionSliderValue(unsigned int auiRegionID, BGSCharacterMorph::Axis aeAxis)
{
    const BGSCharacterMorph::FacialBoneRegion* pRegion = pTargetNPC->GetRace()->GetFacialBoneRegion(auiRegionID);
    unsigned int uiCount;
    if (pRegion && (uiCount = pRegion->SliderIDs.QSize()) != 0)
    {
        bool bNegative = false;
        int iAxis = 0;
        unsigned int uiSlider = 0xffffffff;
        const unsigned int* pIDs = pRegion->SliderIDs.QBuffer();
        const unsigned int* pEnd = pIDs + uiCount;
        // Q14: the walk uses the array's iterator against a plain end pointer (the iterator object takes the game's rbx)
        for (BSTArray<unsigned int, BSTArrayHeapAllocator>::const_iterator it(pIDs); it.p != pEnd; ++it)
        {
            unsigned int uiID = *it;
            if (SliderAxisMapping.GetValue(uiID, iAxis))
            {
                if (iAxis == aeAxis + 1)
                {
                    uiSlider = uiID;
                    break;
                }
                if (iAxis == -1 - aeAxis)
                {
                    bNegative = true;
                    uiSlider = uiID;
                    break;
                }
            }
        }
        if (iAxis)
        {
            float fValue = pTargetNPC->GetMorphSliderValue(uiSlider);
            if (bNegative)
                fValue *= -1.0f;
            return fValue;
        }
        return 0.0f;
    }
    return 0.0f;
}
}   // namespace f4m_140cae550

// @f4 0x140caea50
// BGSChargenUtils::GetFacialMorphPresetCount   chargenutils.cpp:907
namespace f4m_140caea60 {
// BGSChargenUtils::GetFacialMorphPresetCount (0x140caea60): how many morph presets the region's morph group has.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, (unsigned __int64)kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    template <class> friend class BSTScatterTableKernel;

    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    // Visit every value until the functor stops.
    template <class F>
    void ForEachImpl(F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

private:
    void Rehash();

protected:
    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}


template <class Traits>
class BSTScatterTableKernel : public BSTScatterTableBase<Traits>
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    struct NoOpPreviousValueFunctor
    {
    };

    entry_type* GetNewEntry(entry_type* apEntries);

    template <class F>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor);

    __forceinline void SetAt(const key_type& akKey, const value_type& akValue)
    {
        unsigned int uiHash = typename Traits::hash_policy()(akKey);
        NoOpPreviousValueFunctor kFunctor;
        while (!SetAt(this->pEntries, uiHash, akKey, akValue, kFunctor))
            this->Rehash();
    }
};


// Stores the value under the key; false when the table must grow first.
template <class Traits>
template <class F>
bool BSTScatterTableKernel<Traits>::SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& akKey, const value_type& akValue, F& arFunctor)
{
    if (!apEntries)
        return false;
    entry_type* pBucket = &apEntries[auiHash & (this->uiCapacity - 1)];
    if (!pBucket->pNext)
    {
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
        pBucket->pNext = this->pSentinel;
        --this->uiFree;
        return true;
    }
    entry_type* pEntry = pBucket;
    do
    {
        if (pEntry->kKey == akKey)
        {
            pEntry->kValue = akValue;
            return true;
        }
        pEntry = pEntry->pNext;
    } while (pEntry != this->pSentinel);

    entry_type* pFree = GetNewEntry(apEntries);
    if (!pFree)
        return false;
    entry_type* pHome = &apEntries[typename Traits::hash_policy()(pBucket->kKey) & (this->uiCapacity - 1)];
    if (pBucket == pHome)
    {
        pFree->kKey = akKey;
        pFree->kValue = akValue;
        pFree->pNext = pBucket->pNext;
        pBucket->pNext = pFree;
    }
    else
    {
        entry_type* pPrev = pHome;
        while (pPrev->pNext != pBucket)
            pPrev = pPrev->pNext;
        memcpy_s(pFree, sizeof(entry_type), pBucket, sizeof(entry_type));
        pPrev->pNext = pFree;
        pBucket->pNext = this->pSentinel;
        pBucket->kKey = akKey;
        pBucket->kValue = akValue;
    }
    return true;
}

template <class Key, class Value>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableKernel<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                      BSTScatterTableDefaultHashPolicy<Key>,
                                                                      BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                      8> >
{
};

namespace BGSCharacterMorph
{
    struct Group;
    struct Preset;
}

template <class T>
class PresetArray
{
public:
    void* pData;                // 00
    unsigned int uiCapacity;    // 08
    unsigned int uiPad0c;
    unsigned int uiSize;        // 10
};

class BGSChargenUtils
{
public:
    unsigned int GetFacialMorphPresetCount(unsigned int auiRegionID) const;
    const BGSCharacterMorph::Group* GetMorphGroupFromBoneRegion(unsigned int auiRegionID) const;

    char cPad000[0x2f0];
    BSTHashMap<const BGSCharacterMorph::Group*, PresetArray<BGSCharacterMorph::Preset>*> MorphPresets;   // 2f0
};

// src: PC_PDB_2019 0x140caea60
unsigned int BGSChargenUtils::GetFacialMorphPresetCount(unsigned int auiRegionID) const
{
    unsigned int uiCount = 0;
    do
    {
        const BGSCharacterMorph::Group* pGroup = GetMorphGroupFromBoneRegion(auiRegionID);
        if (!pGroup)
            break;
        PresetArray<BGSCharacterMorph::Preset>* pPresets;
        if (MorphPresets.GetValue(pGroup, pPresets))
            uiCount = pPresets->uiSize;
    } while (false);
    return uiCount;
}
}   // namespace f4m_140caea60

// @f4 0x140caeb00
// BGSChargenUtils::GetFacialMorphPresetName   chargenutils.cpp:923
namespace f4m_140caeb10 {
namespace detail
{
    template <class T, bool B> class BSFixedString;
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& arString);

namespace BSCRC32
{
    void GenerateCRC(uint32_t& aCRC, uint64_t aData, uint32_t aSeed);
}

struct Owner_140caf370;
void* ScatterTableFindValue_140caf370(Owner_140caf370* apOwner, unsigned int auiRegionID);

struct Preset_140caeb10
{
    char name[0x20];                    // 0x00
};

struct PresetArray_140caeb10
{
    Preset_140caeb10* pData;            // 0x00
    char pad08[0x8];
    uint32_t uiSize;                    // 0x10
};

struct MapEntry_140caeb10
{
    void* key;                          // 0x00
    PresetArray_140caeb10* value;       // 0x08
    MapEntry_140caeb10* next;           // 0x10
};

struct MorphPresetMap_140caeb10
{
    char pad00[0xc];
    uint32_t uiCapacity;                // 0x0c
    char pad10[0x8];
    MapEntry_140caeb10* pSentinel;      // 0x18
    char pad20[0x8];
    MapEntry_140caeb10* pEntries;       // 0x28

    MapEntry_140caeb10* FindEntry(void* const& key) const
    {
        uint32_t hash;
        BSCRC32::GenerateCRC(hash, (uint64_t)key, 0);
        MapEntry_140caeb10* out = 0;
        if (pEntries)
        {
            MapEntry_140caeb10* entry = &pEntries[hash & (uiCapacity - 1)];
            if (entry && entry->next)
            {
                do
                {
                    if (entry->key == key)
                    {
                        out = entry;
                        break;
                    }
                    entry = entry->next;
                } while (entry && entry != pSentinel);
            }
        }
        return out;
    }

    bool GetAt(void* const& key, PresetArray_140caeb10*& out) const
    {
        MapEntry_140caeb10* entry = FindEntry(key);
        bool found = entry != 0;
        if (found)
            out = entry->value;
        return found;
    }
};

class BGSChargenUtils_140caeb10
{
public:
    const char* BGSChargenUtils_GetFacialMorphPresetName(unsigned int auiRegionID, unsigned int auiPresetIndex) const;

    char pad00[0x2f0];
    MorphPresetMap_140caeb10 MorphPresets;      // 0x2f0
};

// addr: 0x140caeb10
// src: reasoned from PC_PDB_2019 0x140caeb10 (BGSChargenUtils::GetFacialMorphPresetName)
const char* BGSChargenUtils_140caeb10::BGSChargenUtils_GetFacialMorphPresetName(unsigned int auiRegionID, unsigned int auiPresetIndex) const
{
    const char* result = 0;
    void* pGroup = ScatterTableFindValue_140caf370((Owner_140caf370*)this, auiRegionID);
    if (pGroup)
    {
        PresetArray_140caeb10* presets;
        if (MorphPresets.GetAt(pGroup, presets))
        {
            if (auiPresetIndex <= presets->uiSize)
                result = GetTextAfterLocalizationId_1401b2e10(*reinterpret_cast<const detail::BSFixedString<char, true>*>(presets->pData[auiPresetIndex].name));
        }
    }
    return result;
}
}   // namespace f4m_140caeb10

// @f4 0x140caf1c0
// BGSChargenUtils::GetFacialRegionSupportsIntensity   chargenutils.cpp:1049
namespace f4m_140caf1d0 {
namespace BSCRC32 {
void GenerateCRC(unsigned int &aiCRC, unsigned int auiData, unsigned int aInitialValue);
}

namespace BGSCharacterMorph {
struct Group;
}
namespace BGSCharacterTint {
namespace Template {
struct Group;
struct Entry {
  char pad[0x1e];
  unsigned char flags;
};
}
}

template <class T> class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
  T &operator[](unsigned index) const { return static_cast<T *>(data)[index]; }
};

template <class K, class V> struct ScatterKernel {
  struct Entry {
    K key;
    V value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
  static unsigned Hash(const K &key) {
    unsigned hash;
    BSCRC32::GenerateCRC(hash, key, 0);
    return hash;
  }
  __forceinline Entry *Find(const K &key) const {
    unsigned hash = Hash(key);
    Entry *found = 0;
    if (entries) {
      Entry *e = &entries[hash & (capacity - 1)];
      if (e && e->next) {
        do {
          if (e->key == key) {
            found = e;
            break;
          }
          e = e->next;
        } while (e && e != sentinel);
      }
    }
    return found;
  }
  __forceinline bool GetAt(const K &key, V &out) const {
    Entry *found = Find(key);
    if (found) {
      out = found->value;
      return true;
    }
    return false;
  }
};
template <class K, class V> struct ScatterMap {
  void *tableState;
  ScatterKernel<K, V> kernel;
};

class BGSChargenUtils {
public:
  typedef BGSCharacterTint::Template::Group TintGroup;
  typedef BGSCharacterTint::Template::Entry TintEntry;
  char eventSourceAndArrays[0x218];
  ScatterMap<unsigned int, const BGSCharacterMorph::Group *> RegionIDToMorphGroupMap;
  ScatterMap<unsigned int, const TintGroup *> RegionIDToTintGroupMap;
  char otherMaps[0x320 - 0x278];
  BSTArray<const TintGroup *> FacePartCustomizationGroupsA;
  BSTArray<BSTArray<const TintEntry *> *> FacePartCustomizationGroupEntriesA;
  bool GetFacialRegionSupportsIntensity(unsigned int auiRegionID) const;
};

// src: PC_PDB_2019 0x140caf1d0
bool BGSChargenUtils::GetFacialRegionSupportsIntensity(unsigned int auiRegionID) const {
  bool bSupports = false;
  const BGSCharacterMorph::Group *pmorphGroup;
  RegionIDToMorphGroupMap.kernel.GetAt(auiRegionID, pmorphGroup);
  if (pmorphGroup) {
    bSupports = true;
  } else {
    const TintGroup *ptintGroup;
    if (RegionIDToTintGroupMap.kernel.GetAt(auiRegionID, ptintGroup) && ptintGroup) {
      unsigned int uiIndex = 0xffffffff;
      for (unsigned int i = 0; i < FacePartCustomizationGroupsA.size && uiIndex == 0xffffffff; ++i)
        if (FacePartCustomizationGroupsA[i] == ptintGroup)
          uiIndex = i;
      if (uiIndex < 0xffffffff) {
        BSTArray<const TintEntry *> *pentries = FacePartCustomizationGroupEntriesA[uiIndex];
        if (pentries && pentries->size)
          bSupports = ((*pentries)[0]->flags & 1) <= 0;
      }
    }
  }
  return bSupports;
}
}   // namespace f4m_140caf1d0

// @f4 0x140caf360
// BGSChargenUtils::GetMorphGroupFromBoneRegion   chargenutils.cpp:1081
namespace f4m_140caf370 {
extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);

struct Entry_140caf370 { uint32_t key; void* value; Entry_140caf370* next; };

struct Table_140caf370 {
    uint8_t pad0[0x4];
    uint32_t capacity;
    uint8_t pad8[0x8];
    Entry_140caf370* sentinel;
    uint8_t pad18[0x8];
    Entry_140caf370* entries;

    __forceinline Entry_140caf370* find(const uint32_t& key)
    {
        uint32_t hash;
        BSCRC32_GenerateCRC(&hash, key, 0);
        Entry_140caf370* result = 0;
        if (entries) {
            Entry_140caf370* e = &entries[hash & (capacity - 1)];
            if (e && e->next) {
                do {
                    if (e->key == key) { result = e; break; }
                    e = e->next;
                } while (e && e != sentinel);
            }
        }
        return result;
    }
};

struct Owner_140caf370 {
    uint8_t pad0[0x220];
    Table_140caf370 table;
};

// src: reasoned name (hash-table find returning the mapped value, or 0)
void* ScatterTableFindValue_140caf370(Owner_140caf370* table, uint32_t key)
{
    void* value = 0;
    Entry_140caf370* e = table->table.find(key);
    if (e)
        value = e->value;
    return value;
}
}   // namespace f4m_140caf370

// @f4 0x140caf3f0
// BGSChargenUtils::ResetFacialBoneRegion   chargenutils.cpp:553
namespace f4m_140caf400 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

class BGSCharacterMorph
{
public:
    struct Transform
    {
        float unknown000[3];
        float unknown00c[3];
        float unknown018[3];
    };
};

class TESNPC
{
public:
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010();
    virtual void unknown018();
    virtual void unknown020();
    virtual void unknown028();
    virtual void unknown030();
    virtual void unknown038();
    virtual void unknown040();
    virtual void unknown048();
    virtual void unknown050();
    virtual void unknown058();
    virtual void unknown060();
    virtual void unknown068(int);

    void SetFacialBoneRegionTransform(unsigned int region, const BGSCharacterMorph::Transform& transform);
};

class BGSChargenUtils
{
public:
    unsigned char unknown000[0x60];
    TESNPC* npc;
    unsigned char unknown068[0x4ad];
    uint8_t unknown515;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void BGSChargenUtils_ResetFacialBoneRegion(BGSChargenUtils* object, unsigned int region)
{
    BGSCharacterMorph::Transform transform;
    transform.unknown000[0] = NiPoint3_ZERO;
    transform.unknown000[1] = DAT_145c08da4;
    transform.unknown000[2] = DAT_145c08da8;
    transform.unknown00c[0] = NiPoint3_ZERO;
    transform.unknown00c[1] = DAT_145c08da4;
    transform.unknown00c[2] = DAT_145c08da8;
    transform.unknown018[0] = NiPoint3_ZERO;
    transform.unknown018[1] = DAT_145c08da4;
    transform.unknown018[2] = DAT_145c08da8;

    object->npc->SetFacialBoneRegionTransform(region, transform);
    object->unknown515 = 1;
    object->npc->unknown068(0x800);
}
}   // namespace f4m_140caf400

// @f4 0x140caf470
// BGSChargenUtils::ResetFacialBoneRegions   chargenutils.cpp:1089
namespace f4m_140caf480 {
// src: PC_PDB_2019 0x140caf480
// BGSChargenUtils::ResetFacialBoneRegions (Game/Misc/ChargenUtils.cpp): puts every facial bone region of the target
// NPC's race (for the NPC's sex) back to the identity transform and flags the face for an update.

// src: PC_PDB_2019 (NiPoint3, reduced)
struct NiPoint3
{
    NiPoint3(const NiPoint3& arSrc) : x(arSrc.x), y(arSrc.y), z(arSrc.z) {}

    float x;   // 00
    float y;   // 04
    float z;   // 08
};

extern const NiPoint3 NiPoint3_ZERO;   // NiPoint3::ZERO

namespace BGSCharacterMorph
{
    // src: PC_PDB_2019 (BGSCharacterMorph::Transform)
    struct Transform
    {
        Transform() : Position(NiPoint3_ZERO), Rotation(NiPoint3_ZERO), Scale(NiPoint3_ZERO) {}

        NiPoint3 Position;   // 00
        NiPoint3 Rotation;   // 0C
        NiPoint3 Scale;      // 18
    };
}

enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1
};

// src: PC_PDB_2019 (BSTArray<T, BSTArrayHeapAllocator>, reduced)
template <class T>
class BSTArray
{
public:
    T* begin() const
    {
        T* p = 0;
        if (uiSize)
            p = pData;
        return p;
    }

    T* end() const
    {
        T* p = 0;
        if (uiSize)
            p = pData + uiSize;
        return p;
    }

    T* pData;               // 00
    unsigned int uiCapacity;  // 08
    unsigned int uiPad0C;     // 0C
    unsigned int uiSize;      // 10
};

// src: PC_PDB_2019 (BGSFacialBoneRegion, reduced)
class BGSFacialBoneRegion
{
public:
    char unk00[0x88];
    unsigned int uiID;   // 88
};

// src: PC_PDB_2019 (TESRace::FaceRelatedData, reduced)
struct FaceRelatedData
{
    char unk00[0x40];
    BSTArray<BGSFacialBoneRegion*>* pFacialBoneRegionsA;   // 40
};

// src: PC_PDB_2019 (TESRace, reduced)
class TESRace
{
public:
    char unk00[0x698];
    FaceRelatedData* pFaceRelatedData[2];   // 698, indexed by SEX
};

// src: PC_PDB_2019 (TESNPC, reduced)
class TESNPC
{
public:
    enum
    {
        CHANGE_NPC_FACE = 0x800
    };

    virtual ~TESNPC();
    virtual void VirtualSlot01();
    virtual void VirtualSlot02();
    virtual void VirtualSlot03();
    virtual void VirtualSlot04();
    virtual void VirtualSlot05();
    virtual void VirtualSlot06();
    virtual void VirtualSlot07();
    virtual void VirtualSlot08();
    virtual void VirtualSlot09();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual bool AddChange(unsigned int auiChangeFlags);   // 13 (TESForm)

    SEX GetSex();
    void SetFacialBoneRegionTransform(unsigned int auiRegionID, const BGSCharacterMorph::Transform& arTransform);

    char unk08[0x1B8 - 0x08];
    TESRace* pRace;   // 1B8 (TESRaceForm::formRace)
};

// src: PC_PDB_2019 (BGSChargenUtils, reduced)
class BGSChargenUtils
{
public:
    void ResetFacialBoneRegions();

    char unk00[0x60];
    TESNPC* pTargetNPC;                 // 60
    char unk68[0x515 - 0x68];
    bool bNeedsFaceUpdate;              // 515
};

void BGSChargenUtils::ResetFacialBoneRegions()
{
    BGSCharacterMorph::Transform kIdentity;
    TESRace* pRace = pTargetNPC->pRace;
    FaceRelatedData* pFaceData = pRace->pFaceRelatedData[pTargetNPC->GetSex()];
    if (pFaceData && pFaceData->pFacialBoneRegionsA)
    {
        BSTArray<BGSFacialBoneRegion*>& rRegions = *pFaceData->pFacialBoneRegionsA;
        for (BGSFacialBoneRegion** pIter = rRegions.begin(), **pLast = rRegions.end(); pIter != pLast; ++pIter)
        {
            pTargetNPC->SetFacialBoneRegionTransform((*pIter)->uiID, kIdentity);
        }
    }
    pTargetNPC->AddChange(TESNPC::CHANGE_NPC_FACE);
    bNeedsFaceUpdate = true;
}
}   // namespace f4m_140caf480

// @f4 0x140caf560
// BGSChargenUtils::RandomizeFacialBoneRegions   chargenutils.cpp:1102
namespace f4m_140caf570 {
// src: PC_PDB_2019 for the iterator type; reasoned name for its current element.
template <class T>
class BSTArrayIterator {
public:
    BSTArrayIterator() : current(nullptr) {}
    explicit BSTArrayIterator(T* element) : current(element) {}

    T& operator*() const { return *current; }
    BSTArrayIterator& operator++()
    {
        ++current;
        return *this;
    }
    bool operator!=(const BSTArrayIterator& other) const
    {
        return current != other.current;
    }

private:
    T* current;
};

// src: PC_PDB_2019 for BSTArray and its iterator members.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayIterator<T> begin()
    {
        BSTArrayIterator<T> first;
        if (size) {
            first = BSTArrayIterator<T>(static_cast<T*>(data));
        }
        return first;
    }

    BSTArrayIterator<T> end()
    {
        return BSTArrayIterator<T>(size ? static_cast<T*>(data) + size : nullptr);
    }
};

// src: PC_PDB_2019
enum SEX : int;

namespace BGSCharacterMorph {
    // src: PC_PDB_2019 for the type and reasoned names for its components.
    struct Transform {
        NiPoint3 translation;
        NiPoint3 rotation;
        NiPoint3 scale;
    };

    // src: PC_PDB_2019 for the type and reasoned names for the region data.
    class FacialBoneRegion {
    public:
        std::aligned_storage<0x88, 8>::type boneRegionData;
        unsigned int regionID;
    };

    class Group;
    struct Preset;
}

class BGSColorForm;
class BGSHeadPart;
class BGSTextureSet;
class Actor;
class ChargenCharacterUpdateEvent;

namespace BSRandom {
    float FloatNeg1To1();  // src: PC_PDB_2019 0x141b12f30
}

// src: PC_PDB_2019 for the types and reasoned names for the face data.
class TESRace : public TESForm {
public:
    class FaceRelatedData {
    public:
        std::aligned_storage<0x40, 8>::type faceCustomizationData;
        BSTArray<BGSCharacterMorph::FacialBoneRegion*>* facialBoneRegions;
    };

    std::aligned_storage<0x678, 8>::type raceData;
    FaceRelatedData* faceRelatedData[2];
};

// src: PC_PDB_2019 for the class and member functions.
class TESNPC : public TESForm {
public:
    SEX GetSex();  // src: PC_PDB_2019 0x1405a2560
    void SetFacialBoneRegionTransform(unsigned int regionID,
                                      const BGSCharacterMorph::Transform& transform);  // src: PC_PDB_2019 0x1405b4890

    std::aligned_storage<0x198, 8>::type actorBaseData;
    TESRace* race;
};

// src: PC_PDB_2019 for the event source base and character generation fields.
template <class Event>
class BSTEventSource {
    std::aligned_storage<0x58, 8>::type eventSourceData;
};

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent> {
public:
    void RandomizeFacialBoneRegions();

private:
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*>* pCharacterPresetsA;
    BSTArray<BGSColorForm*> HairColorsA;
    const BSTArray<BGSTextureSet*>* pComplexionsA;
    BSTArray<BGSHeadPart*> HeadPartsA[10];
    std::aligned_storage<48, 8>::type FacialBoneRegionAxisRemapping;
    std::aligned_storage<48, 8>::type TextureValueToFacialBoneRegionMap;
    std::aligned_storage<48, 8>::type SliderAxisMapping;
    std::aligned_storage<48, 8>::type RegionIDToMorphGroupMap;
    std::aligned_storage<48, 8>::type RegionIDToTintGroupMap;
    std::aligned_storage<48, 8>::type HeadPartTypeToRegionIDMap;
    std::aligned_storage<48, 8>::type RegionIDToEventTypeMap;
    BSTArray<const BGSCharacterMorph::Group*> MorphGroupsA;
    std::aligned_storage<48, 8>::type MorphPresets;
    std::aligned_storage<24, 8>::type FacePartCustomizationGroupsA;
    std::aligned_storage<24, 8>::type FacePartCustomizationGroupEntriesA;
    const void* pSkinToneCustomizationPalette;
    std::aligned_storage<24, 8>::type FaceExtraGroupsA;
    std::aligned_storage<24, 8>::type FaceExtraEntriesA;
    unsigned int uiTempFaceExtra;
    std::aligned_storage<112, 8>::type kUndoData;
    std::aligned_storage<112, 8>::type kSaveData;
    std::aligned_storage<112, 8>::type DetailUndoData;
    std::aligned_storage<48, 8>::type MorphSliderDeltas;
    unsigned int uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate;
    bool bNeedsFaceUpdate;
};

extern const NiPoint3 NiPoint3_ZERO;

// src: PC_PDB_2019 0x140caf570
void BGSChargenUtils::RandomizeFacialBoneRegions()
{
    const NiPoint3& initial = NiPoint3_ZERO;
    BGSCharacterMorph::Transform ktransform = {
        { initial.x, initial.y, initial.z },
        { initial.x, initial.y, initial.z },
        { initial.x, initial.y, initial.z }
    };

    TESRace* race = pTargetNPC->race;
    TESRace::FaceRelatedData* faceData = race->faceRelatedData[pTargetNPC->GetSex()];
    if (faceData && faceData->facialBoneRegions) {
        for (BGSCharacterMorph::FacialBoneRegion* region : *faceData->facialBoneRegions) {
            ktransform.translation.x = BSRandom::FloatNeg1To1();
            ktransform.translation.y = BSRandom::FloatNeg1To1();
            ktransform.translation.z = BSRandom::FloatNeg1To1();
            ktransform.rotation.x = BSRandom::FloatNeg1To1();
            ktransform.rotation.y = BSRandom::FloatNeg1To1();
            ktransform.rotation.z = BSRandom::FloatNeg1To1();
            ktransform.scale.x = ktransform.scale.y = ktransform.scale.z = BSRandom::FloatNeg1To1();
            pTargetNPC->SetFacialBoneRegionTransform(region->regionID, ktransform);
        }
    }

    pTargetNPC->AddChange(0x800);
    bNeedsFaceUpdate = true;
}
}   // namespace f4m_140caf570

// @f4 0x140caf6c0
// BGSChargenUtils::ResetFacialMorphSliders   chargenutils.cpp:1123
namespace f4m_140caf6d0 {
void TESNPC_ResetMorphSliderValues(char*);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSChargenUtils_ResetFacialMorphSliders(char* arg0)
{
    char* value1 = *reinterpret_cast<char**>((arg0 + 0x60));
    TESNPC_ResetMorphSliderValues(value1);
    *reinterpret_cast<uint8_t*>((arg0 + 0x518)) = 0x1;
}
}   // namespace f4m_140caf6d0

// @f4 0x140caf6f0
// BGSChargenUtils::RandomizeFacialMorphSliders   chargenutils.cpp:1131
namespace f4m_140caf700 {
// BGSChargenUtils::RandomizeFacialMorphSliders: resets the target NPC's morph sliders, then gives every slider of
// every morph group a random value and applies one random preset of each group.

namespace BSCRC32
{
    void GenerateCRC(unsigned int& aruiCRC, unsigned __int64 auiValue, unsigned int auiSeed);
}

namespace BSRandom
{
    unsigned int UnsignedInt(unsigned int auiMin, unsigned int auiMax);
    float FloatNeg1To1();
}

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
};

namespace BGSCharacterMorph
{
    class Group
    {
    public:
        const BSTArray<unsigned int, BSTArrayHeapAllocator>& QSliderIDs() const { return *reinterpret_cast<const BSTArray<unsigned int, BSTArrayHeapAllocator>*>(reinterpret_cast<const char*>(this) + 0x20); }
    };

    class Preset
    {
    public:
        unsigned int QID() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0x1c); }
    private:
        char cBytes[0x20];
    };
}

typedef BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator> PresetArray;

// The presets of each morph group (a BSTHashMap: capacity +4, end marker +0x10, entries +0x20 of the table at +8).
class PresetMap
{
public:
    struct Entry
    {
        const BGSCharacterMorph::Group* pKey;   // 00
        PresetArray* pValue;                    // 08
        Entry* pNext;                           // 10
    };

    unsigned int QCapacity() const { return *reinterpret_cast<const unsigned int*>(reinterpret_cast<const char*>(this) + 0xc); }
    Entry* QSentinel() const { return *reinterpret_cast<Entry* const*>(reinterpret_cast<const char*>(this) + 0x18); }
    Entry* QEntries() const { return *reinterpret_cast<Entry* const*>(reinterpret_cast<const char*>(this) + 0x28); }

    const Entry* Find(const BGSCharacterMorph::Group* apKey, unsigned int auiHash) const
    {
        const Entry* pFound = 0;
        if (QEntries())
        {
            const Entry* pEntry = &QEntries()[auiHash & (QCapacity() - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->pKey == apKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != QSentinel());
            }
        }
        return pFound;
    }

    bool GetValue(const BGSCharacterMorph::Group* apKey, PresetArray*& arpValue) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, reinterpret_cast<unsigned __int64>(apKey), 0);
        const Entry* pEntry = Find(apKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            arpValue = pEntry->pValue;
        return bFound;
    }
};

class TESNPC
{
public:
    void ResetMorphSliderValues();
    void SetMorphSliderValue(unsigned int auiID, float afValue);
};

class BGSChargenUtils
{
public:
    void RandomizeFacialMorphSliders();

    TESNPC* QTargetNPC() const { return *reinterpret_cast<TESNPC* const*>(reinterpret_cast<const char*>(this) + 0x60); }
    const BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator>& QMorphGroups() const { return *reinterpret_cast<const BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator>*>(reinterpret_cast<const char*>(this) + 0x2d8); }
    const PresetMap& QMorphPresets() const { return *reinterpret_cast<const PresetMap*>(reinterpret_cast<const char*>(this) + 0x2f0); }
    bool& QNeedsFullUpdate() { return *reinterpret_cast<bool*>(reinterpret_cast<char*>(this) + 0x518); }
};

// src: PC_PDB_2019 0x140caf700
void BGSChargenUtils::RandomizeFacialMorphSliders()
{
    QTargetNPC()->ResetMorphSliderValues();
    QNeedsFullUpdate() = true;
    typedef BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator>::const_iterator GroupIt;
    for (GroupIt itGroup = QMorphGroups().begin(), itGroupEnd = QMorphGroups().end(); itGroup != itGroupEnd; ++itGroup)
    {
        const BGSCharacterMorph::Group* pGroup = *itGroup;
        typedef BSTArray<unsigned int, BSTArrayHeapAllocator>::const_iterator SliderIt;
        for (SliderIt it = pGroup->QSliderIDs().begin(), itEnd = pGroup->QSliderIDs().end(); it != itEnd; ++it)
        {
            unsigned int uiID = *it;
            float fValue = BSRandom::FloatNeg1To1();
            QTargetNPC()->SetMorphSliderValue(uiID, fValue);
        }
        PresetArray* pPresets;
        if (QMorphPresets().GetValue(pGroup, pPresets))
        {
            unsigned int uiID = (*pPresets)[BSRandom::UnsignedInt(0, pPresets->size) - 1].QID();
            float fValue = BSRandom::FloatNeg1To1();
            QTargetNPC()->SetMorphSliderValue(uiID, fValue);
        }
    }
    QNeedsFullUpdate() = true;
}
}   // namespace f4m_140caf700

// @f4 0x140caf870
// BGSChargenUtils::GetSkinToneColorCount   chargenutils.cpp:1154
namespace f4m_140caf880 {
struct Obj {
    char m_pad_0x0[0x350];
    char* m_value;
};

int BGSChargenUtils_GetSkinToneColorCount(Obj* self) { return self->m_value ? *(int*)(self->m_value + 0x40) : 0; }
}   // namespace f4m_140caf880

// @f4 0x140caf890
// BGSChargenUtils::GetSkinToneColor   chargenutils.cpp:1161
namespace f4m_140caf8a0 {
struct FUN_140caf8a0_Entry
{
    void*   value;
    uint8_t unk08[0x10];
};

struct FUN_140caf8a0_Data
{
    uint8_t              unk00[0x30];
    FUN_140caf8a0_Entry* entries; // 0x30
    uint8_t              unk38[8];
    uint32_t             count;   // 0x40
};

// Reasoned: the value of an entry of the data (0x350), none when out of range.
struct FUN_140caf8a0_Object
{
    void* BGSChargenUtils_GetSkinToneColor(uint32_t index) const;

    uint8_t             unk00[0x350];
    FUN_140caf8a0_Data* data; // 0x350
};

void* FUN_140caf8a0_Object::BGSChargenUtils_GetSkinToneColor(uint32_t index) const
{
    if (data && index < data->count)
        return data->entries[index].value;
    return NULL;
}
}   // namespace f4m_140caf8a0

// @f4 0x140caf8c0
// BGSChargenUtils::GetSkinToneColorIndex   chargenutils.cpp:1171
namespace f4m_140caf8d0 {
__int64 BGSCharacterTint_Entries_GetEntryByID(__int64, int);

int BGSChargenUtils_GetSkinToneColorIndex(__int64 obj)
{
    __int64 ptr;
    unsigned int result;
    unsigned int value;
    unsigned int value2;
    __int64 value3;
    __int64 ptr2;
    __int64 ptr3;
    unsigned int value4;
    __int64 value5;
    unsigned int value6;
    __int64 ptr4;
    unsigned int value7;
    ptr = *(__int64*)((char*)obj + 0x350);
    result = value | -1;
    if (ptr != 0) {
        value2 = *(unsigned short*)((char*)ptr + 0x1c);
        value3 = *(__int64*)((char*)*(__int64*)((char*)obj + 0x60) + 0x300);
        if (value3 == 0) goto done;
        ptr2 = BGSCharacterTint_Entries_GetEntryByID(value3, value2);
        if (ptr2 == 0) goto done;
        ptr3 = *(__int64*)((char*)obj + 0x350);
        value4 = *(int*)((char*)ptr2 + 0x18);
        value5 = 0;
        value6 = *(int*)((char*)ptr3 + 0x40);
        again:
        if ((unsigned int)value5 < value6) {
            ptr4 = *(__int64*)((char*)*(__int64*)((char*)ptr3 + 0x30) + (value5 + (value5 << 1)) * 8);
            if (ptr4 != 0) {
                if ((*(unsigned char*)((char*)ptr4 + 0x40) & 2) != 0) {
                    value7 = 0;
                } else {
                    value7 = *(int*)((char*)ptr4 + 0x30);
                }
                result = value7 == value4 ? (unsigned int)value5 : result;
            }
            value5 = (unsigned int)value5 + 1;
            if (result == -1) goto again;
        }
    }
    return result;
    done:
    return (unsigned int)*(int*)((char*)*(__int64*)((char*)obj + 0x350) + 0x28);
}
}   // namespace f4m_140caf8d0

// @f4 0x140caf970
// BGSChargenUtils::SetSkinToneColorIndex   chargenutils.cpp:1203
namespace f4m_140caf980 {
extern void* TESObjectREFR_pPlayerRefr;
extern const float DAT_142c4b198;
extern const float DAT_142c48d60;

class Actor
{
public:
    char reserved[8];
};

template <class T>
class BSTArray
{
public:
    T* pData;
    void* pAllocator;
    unsigned int uiCount;
    unsigned int uiCapacity;
};

namespace BGSCharacterTint {

class Entry;

class Entries : public BSTArray<Entry*>
{
public:
    Entry* GetEntryByID(unsigned short auiID) const;
};

class Entry
{
public:
    void* pVTable;
    void* pTemplate;
    unsigned short usIDLink;
    unsigned char cTintingValue;
};

} // namespace BGSCharacterTint

void BGSCharacterTint_Entries_CopyFrom(BSTArray<BGSCharacterTint::Entry*>* apDestination, BSTArray<BGSCharacterTint::Entry*>* apSource);

namespace BGSCharacterTint {
namespace Template {

class PaletteEntry
{
public:
    char reserved30[0x30];
    unsigned int uiValue;
    char reserved34[0xc];
    unsigned char ucFlags;
};

struct ColorValue
{
    PaletteEntry* pPaletteEntry;
    float fColor;
    unsigned int uiBlendOp;
    unsigned short usSwatchID;
    unsigned short reserved16;
};

class Palette
{
public:
    char reserved00[0x1c];
    unsigned short usPaletteID;
    char reserved1e[0x12];
    ColorValue* pColorValues;
    char reserved38[8];
    unsigned int uiColorCount;
    char reserved44[4];
};

} // namespace Template
} // namespace BGSCharacterTint

struct PlayerCharacterData
{
    char reserved[0xd00];
    BGSCharacterTint::Entries* pTintEntries;
};

extern PlayerCharacterData* volatile pPlayer_f;

class TESNPC
{
public:
    virtual void resize0() = 0;
    virtual void resize1() = 0;
    virtual void resize2() = 0;
    virtual void resize3() = 0;
    virtual void resize4() = 0;
    virtual void resize5() = 0;
    virtual void resize6() = 0;
    virtual void resize7() = 0;
    virtual void resize8() = 0;
    virtual void resize9() = 0;
    virtual void resize10() = 0;
    virtual void resize11() = 0;
    virtual void resize12() = 0;
    virtual void updateTintingData(unsigned int auiFlags) = 0;

    void SetTintingData(unsigned short auiID, float afValue, unsigned int auiExtra);

    char reserved08[0x2f8];
    BGSCharacterTint::Entries* pTintEntries;
    char reserved308[0x4f8];
};

void PlayerCharacter_FreeTintingData();

class BGSChargenUtils
{
public:
    void SetSkinToneColorIndex(unsigned int auiIndex);

    char reserved08[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    char reserved68[0x2e8];
    const BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    char reserved358[0x1bc];
    bool bNeedsCustomizationUpdate;
    char reserved515[0x33];
};

// src: PC_PDB_2019 0x140caf980
void BGSChargenUtils::SetSkinToneColorIndex(unsigned int auiIndex)
{
    const BGSCharacterTint::Template::Palette* pPalette = pSkinToneCustomizationPalette;
    if (!pPalette || auiIndex >= pPalette->uiColorCount)
        return;

    const BGSCharacterTint::Template::PaletteEntry* pPaletteEntry = pPalette->pColorValues[auiIndex].pPaletteEntry;
    unsigned int uiExtra;
    if (pPaletteEntry && !(pPaletteEntry->ucFlags & 2))
        uiExtra = pPaletteEntry->uiValue;
    else
        uiExtra = 0;

    const unsigned short usPaletteID = pPalette->usPaletteID;

    BGSCharacterTint::Entries* pTintEntries;
    if (&rTargetActor == TESObjectREFR_pPlayerRefr)
        pTintEntries = pPlayer_f->pTintEntries;
    else
        pTintEntries = pTargetNPC->pTintEntries;

    BGSCharacterTint::Entry* pEntry = pTintEntries ? pTintEntries->GetEntryByID(usPaletteID) : 0;
    float fTintValue = pEntry ? static_cast<float>(pEntry->cTintingValue) * DAT_142c4b198 : DAT_142c48d60;

    pTargetNPC->SetTintingData(usPaletteID, fTintValue, uiExtra);

    if (&rTargetActor == TESObjectREFR_pPlayerRefr)
    {
        TESNPC* pNPC = pTargetNPC;
        PlayerCharacterData* pPlayerData = pPlayer_f;
        pNPC->pTintEntries ? BGSCharacterTint_Entries_CopyFrom(pPlayerData->pTintEntries, pNPC->pTintEntries) : PlayerCharacter_FreeTintingData();
    }

    pTargetNPC->updateTintingData(0x800);
    bNeedsCustomizationUpdate = true;
}
}   // namespace f4m_140caf980

// @f4 0x140cafa90
// BGSChargenUtils::SetSkinToneValue   chargenutils.cpp:1232
namespace f4m_140cafaa0 {
namespace BGSCharacterTint {

struct Entry {
    char pad0[0x18];
    unsigned int uiTintValue;
};

namespace Template {

struct ColorValue {
    char pad0[0x30];
    unsigned int uiValue;
    char pad1[0x0C];
    unsigned char uiFlags;
};

struct PaletteColor {
    ColorValue* color;
    uint32_t parameters[4];
};

struct Palette {
    char pad0[0x1C];
    unsigned short usUniqueID;
    char pad1[0x0A];
    unsigned int uiDefaultIndex;
    char pad2[0x04];
    PaletteColor* pColorValues;
};

} // namespace Template
} // namespace BGSCharacterTint

struct TESNPC {
    virtual void slot00() = 0;
    virtual void slot01() = 0;
    virtual void slot02() = 0;
    virtual void slot03() = 0;
    virtual void slot04() = 0;
    virtual void slot05() = 0;
    virtual void slot06() = 0;
    virtual void slot07() = 0;
    virtual void slot08() = 0;
    virtual void slot09() = 0;
    virtual void slot10() = 0;
    virtual void slot11() = 0;
    virtual void slot12() = 0;
    virtual void AddChange(unsigned int uiFlags) = 0;

    char pad0[0x2F8];
    void* pTintingData;
};

struct PlayerCharacter {
    char pad0[0xD00];
    void* pTintingData;
};

struct BGSChargenUtils {
    char pad0[0x58];
    void* rTargetActor;
    TESNPC* pTargetNPC;
    char pad1[0x350 - 0x68];
    BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    char pad2[0x514 - 0x358];
    bool bNeedsCustomizationUpdate;

    void SetSkinToneValue(float afValue);
};

extern "C" {
extern void* TESObjectREFR_pPlayerRefr;
extern PlayerCharacter* pPlayer_f;

void BGSCharacterTint_Entries_CopyFrom(void* pDestination, void* pSource);
BGSCharacterTint::Entry* BGSCharacterTint_Entries_GetEntryByID(void* pEntries, unsigned short usUniqueID);
void TESNPC_SetTintingData(TESNPC* pNPC, unsigned short usUniqueID, float afValue, unsigned int uiValue);
void PlayerCharacter_FreeTintingData(PlayerCharacter* pPlayer);
}

void BGSChargenUtils::SetSkinToneValue(float afValue) // src: PC_PDB_2019 0x140cafaa0
{
    if (pSkinToneCustomizationPalette != nullptr)
    {
        unsigned short usUniqueID = pSkinToneCustomizationPalette->usUniqueID;

        void* pTintingData;
        if (rTargetActor == TESObjectREFR_pPlayerRefr)
            pTintingData = pPlayer_f->pTintingData;
        else
            pTintingData = pTargetNPC->pTintingData;

        unsigned int uiTintValue;
        BGSCharacterTint::Entry* pEntry;
        if (pTintingData != nullptr && (pEntry = BGSCharacterTint_Entries_GetEntryByID(pTintingData, usUniqueID)) != nullptr)
        {
            uiTintValue = pEntry->uiTintValue;
        }
        else
        {
            BGSCharacterTint::Template::ColorValue* pColor =
                pSkinToneCustomizationPalette->pColorValues[pSkinToneCustomizationPalette->uiDefaultIndex].color;
            if ((pColor->uiFlags & 2) != 0)
                uiTintValue = 0;
            else
                uiTintValue = pColor->uiValue;
        }

        TESNPC_SetTintingData(pTargetNPC, usUniqueID, afValue, uiTintValue);

        if (rTargetActor == TESObjectREFR_pPlayerRefr)
        {
            void* pTargetTint = pTargetNPC->pTintingData;
            if (pTargetTint != nullptr)
                BGSCharacterTint_Entries_CopyFrom(pPlayer_f->pTintingData, pTargetTint);
            else
                PlayerCharacter_FreeTintingData(pPlayer_f);
        }

        pTargetNPC->AddChange(0x800);
        bNeedsCustomizationUpdate = true;
    }
}
}   // namespace f4m_140cafaa0

// @f4 0x140cafbb0
// BGSChargenUtils::GetFacePartCustomizationGroupName   chargenutils.cpp:1267
namespace f4m_140cafbc0 {
uint64_t BGSLocalizedString_QString(uint64_t);

uint64_t BGSChargenUtils_GetFacePartCustomizationGroupName(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x330);
    if (!(static_cast<uint32_t>(arg2) >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x320);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        return BGSLocalizedString_QString(value3);
    }
    return static_cast<uint64_t>(0);
}
}   // namespace f4m_140cafbc0

// @f4 0x140cafbe0
// BGSChargenUtils::GetFacePartCustomizationEntryCount   chargenutils.cpp:1299
namespace f4m_140cafbf0 {
uint32_t BGSChargenUtils_GetFacePartCustomizationEntryCount(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x348);
    if (!(static_cast<uint32_t>(arg2) >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x338);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x10);
        return value4;
    }
    return 0;
}
}   // namespace f4m_140cafbf0

// @f4 0x140cafc10
// BGSChargenUtils::GetFacePartCustomizationEntryName   chargenutils.cpp:1314
namespace f4m_140cafc20 {
// One element of a row: its identifier sits at +0x8.
struct TextEntry {
    uint64_t unk00;
    void* id;
};

// A row of entry pointers: the element array at +0x0, the element count at +0x10.
struct TextRow {
    TextEntry** entries;
    uint8_t unk08[8];
    uint32_t count;
};

// The table: the row array at +0x338, the row count at +0x348.
struct TextTable {
    uint8_t unk000[0x338];
    TextRow** rows;
    uint8_t unk340[8];
    uint32_t rowCount;
};
const char* BGSLocalizedString_QString(const void* id);

const char* BGSChargenUtils_GetFacePartCustomizationEntryName(TextTable* table, uint32_t rowIndex, uint32_t entryIndex) {
    if (rowIndex < table->rowCount) {
        TextRow* row = table->rows[rowIndex];
        if (entryIndex < row->count) {
            TextEntry* entry = row->entries[entryIndex];
            if (entry != nullptr) {
                return BGSLocalizedString_QString(&entry->id);
            }
        }
    }
    return nullptr;
}
}   // namespace f4m_140cafc20

// @f4 0x140cafc50
// BGSChargenUtils::GetFacePartCustomizationEntrySlot   chargenutils.cpp:1329
namespace f4m_140cafc60 {
uint32_t BGSChargenUtils_GetFacePartCustomizationEntrySlot(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x348);
    if (!(static_cast<uint32_t>(arg2) >= value1)) {
        const uint64_t value2 = *reinterpret_cast<const uint64_t*>(arg1 + 0x338);
        const uint64_t value3 = *reinterpret_cast<const uint64_t*>(value2 + (static_cast<uint64_t>(static_cast<uint32_t>(arg2)) * 8));
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value3 + 0x10);
        if (!(static_cast<uint32_t>(arg3) >= value4)) {
            const uint64_t value5 = *reinterpret_cast<const uint64_t*>(value3);
            const uint64_t value6 = *reinterpret_cast<const uint64_t*>(value5 + (static_cast<uint64_t>(static_cast<uint32_t>(arg3)) * 8));
            if (!(value6 == 0)) {
                const uint32_t value7 = *reinterpret_cast<const uint32_t*>(value6 + 0x18);
                return value7;
            }
            return 0x1a;
        }
        return 0x1a;
    }
    return 0x1a;
}
}   // namespace f4m_140cafc60

// @f4 0x140cafc90
// BGSChargenUtils::GetFacePartCustomizationGroupIndexFromBoneRegion   chargenutils.cpp:1430
namespace f4m_140cafca0 {
// src: PC_PDB_2019 0x140cafca0
// Game/Misc/ChargenUtils.cpp

namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey, typename Traits::hash_policy()(kKey)); }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    T* QBuffer() const { return (T*)this->data; }
    T& operator[](unsigned int uiIndex) const { return QBuffer()[uiIndex]; }
};

template <class Event>
class BSTEventSink;

// src: modding community (names)
template <class Event>
class BSTEventSource
{
public:
    BSSpinLock kLock;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> SinksA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> PendingRegisterA;
    BSTArray<BSTEventSink<Event>*, BSTArrayHeapAllocator> PendingUnregisterA;
    bool bNotifying;
};

class Actor;
class TESNPC;
class BGSColorForm;
class BGSTextureSet;
class BGSHeadPart
{
public:
    enum HeadPartType
    {
    };
};

namespace BGSCharacterMorph
{
    class Group;
    struct Preset;
}

namespace BGSCharacterTint
{
    namespace Template
    {
        class Group;
        class Entry;
        class Palette;
    }
}

namespace LooksMenuEvent
{
    enum EventType
    {
    };
}

struct ChargenCharacterUpdateEvent;

// Members after FacePartCustomizationGroupEntriesA are not modelled.
class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent>
{
public:
    struct AxisRemappingData;

    unsigned int GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned int aRegionID) const;

    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*, BSTArrayHeapAllocator>* pCharacterPresetsA;
    BSTArray<BGSColorForm*, BSTArrayHeapAllocator> HairColorsA;
    const BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pComplexionsA;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> HeadPartsA[10];
    BSTHashMap<unsigned int, AxisRemappingData, BSTDefaultScatterTable> FacialBoneRegionAxisRemapping;
    BSTHashMap<unsigned int, unsigned int, BSTDefaultScatterTable> TextureValueToFacialBoneRegionMap;
    BSTHashMap<unsigned int, int, BSTDefaultScatterTable> SliderAxisMapping;
    BSTHashMap<unsigned int, const BGSCharacterMorph::Group*, BSTDefaultScatterTable> RegionIDToMorphGroupMap;
    BSTHashMap<unsigned int, const BGSCharacterTint::Template::Group*, BSTDefaultScatterTable> RegionIDToTintGroupMap;
    BSTHashMap<BGSHeadPart::HeadPartType, unsigned int, BSTDefaultScatterTable> HeadPartTypeToRegionIDMap;
    BSTHashMap<unsigned int, LooksMenuEvent::EventType, BSTDefaultScatterTable> RegionIDToEventTypeMap;
    BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator> MorphGroupsA;
    BSTHashMap<const BGSCharacterMorph::Group*, BSTArray<BGSCharacterMorph::Preset, BSTArrayHeapAllocator>*, BSTDefaultScatterTable> MorphPresets;
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FacePartCustomizationGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator> FacePartCustomizationGroupEntriesA;
};

unsigned int BGSChargenUtils::GetFacePartCustomizationGroupIndexFromBoneRegion(unsigned int aRegionID) const
{
    const BGSCharacterTint::Template::Group* pGroup = 0;
    RegionIDToTintGroupMap.GetValue(aRegionID, pGroup);
    unsigned int uiIndex = 0xFFFFFFFF;
    for (unsigned int i = 0; i < FacePartCustomizationGroupsA.size && uiIndex == 0xFFFFFFFF; ++i)
    {
        if (FacePartCustomizationGroupsA[i] == pGroup)
            uiIndex = i;
    }
    return uiIndex;
}
}   // namespace f4m_140cafca0

// @f4 0x140cafd60
// BGSChargenUtils::GetFacePartCustomizationEntryValue   chargenutils.cpp:1344
namespace f4m_140cafd70 {
// A refcounted element with a virtual value accessor.  src: reasoned name
class Element
{
public:
    virtual void Slot0();          // 0x00
    virtual float GetValue();      // 0x08

    uint8_t m_auUnk008[0x14];      // 0x08
    uint16_t m_uiAt1C;             // 0x1c
};

// One level of the element array.  src: reasoned name
struct ElementLevel
{
    Element** m_apElements;        // 0x00
    uint8_t m_auUnk008[8];         // 0x08
    uint32_t m_uiCount;            // 0x10
};

// The inner object with the lookup table at 0x300.  src: reasoned name
struct InnerObject
{
    uint8_t m_auUnk000[0x300];
    void* m_pTable;                // 0x300
};

// The outer object with the levels and the inner pointer.  src: reasoned name
struct OuterObject
{
    uint8_t m_auUnk000[0x60];
    InnerObject* m_pInner;         // 0x60
    uint8_t m_auUnk068[0x2d0];
    ElementLevel** m_apLevels;     // 0x338
    uint8_t m_auUnk340[8];         // 0x340
    uint32_t m_uiLevelCount;       // 0x348
};

// Looks up a record by the element's word key.  src: reasoned name
extern "C" void* BGSCharacterTint_Entries_GetEntryByID(void* pTable, uint16_t uiKey);

// The scale applied to the looked-up byte.  src: reasoned name
extern "C" float DAT_142c4b198;

// Returns the element's scaled value or its virtual fallback.  src: reasoned name
float BGSChargenUtils_GetFacePartCustomizationEntryValue(OuterObject* pOuter, uint32_t iLevel, uint32_t iIndex)
{
    if (iLevel >= pOuter->m_uiLevelCount ||
        iIndex >= pOuter->m_apLevels[iLevel]->m_uiCount)
        return 0.0f;

    ElementLevel* pLevel = pOuter->m_apLevels[iLevel];
    Element* pElement = pLevel->m_apElements[iIndex];
    if (pElement != NULL)
    {
        void* pTable = pOuter->m_pInner->m_pTable;
        if (pTable != NULL)
        {
            void* pRecord = BGSCharacterTint_Entries_GetEntryByID(pTable, pElement->m_uiAt1C);
            if (pRecord != NULL)
                return (float)*(uint8_t*)((char*)pRecord + 0x12) * DAT_142c4b198;
        }

        return pElement->GetValue();
    }
    return 0.0f;
}
}   // namespace f4m_140cafd70

// @f4 0x140cafe00
// BGSChargenUtils::SetFacePartCustomizationEntryValue   chargenutils.cpp:1395
namespace f4m_140cafe10 {
// src: PC_PDB_2019 0x140cafe10

namespace BGSCharacterTint {

enum EntryType { EntryType_Unknown = 0, EntryType_Value = 1 };
enum EntrySlot { EntrySlot_Unknown = 0 };

class Entry {
public:
    char pad0[0x18];
    unsigned int value;
    unsigned short id;
};

class Entries {
public:
    Entry* GetEntryByID(unsigned short) const;
};

EntryType GetEntryType(EntrySlot);

} // namespace BGSCharacterTint

struct ValueItem {
    char pad0[0x30];
    unsigned int value;
    char pad1[0x0c];
    unsigned int flags;
};

struct CustomizationEntry {
    char pad0[0x18];
    BGSCharacterTint::EntrySlot slot;
    unsigned short id;
    char pad2[0x0a];
    unsigned int arrayIndex;
    ValueItem** values;
    char pad3[0x08];
    unsigned int flags;
};

class TESNPC {
public:
    char pad0[0x300];
    BGSCharacterTint::Entries* tintEntries;
    void SetTintingData(unsigned short, float, unsigned int);
};

class Actor {
public:
    TESNPC* GetNPC() const;
};

class PlayerCharacter : public Actor {
public:
    void SetTintingData(unsigned short, float, unsigned int);
};

extern "C" PlayerCharacter* pPlayer_f;

struct GroupArray {
    void* data;
    char pad0[8];
    unsigned int size;
};

class BGSChargenUtils {
    char pad0[0x60];
    TESNPC* pTargetNPC;
    char pad1[0x2d0];
    GroupArray** pGroups;
    char pad2[8];
    unsigned int groupCount;
    char pad3[0x1c8];
    bool bNeedsFaceUpdate;
public:
    void SetFacePartCustomizationEntryValue(unsigned int auiGroupIndex,
        unsigned int auiEntryIndex, float afValue);
};

void BGSChargenUtils::SetFacePartCustomizationEntryValue(unsigned int auiGroupIndex,
    unsigned int auiEntryIndex, float afValue)
{
    if (auiGroupIndex >= groupCount)
        return;

    GroupArray* group = pGroups[auiGroupIndex];
    if (auiEntryIndex >= group->size)
        return;

    CustomizationEntry* entry = ((CustomizationEntry**)group->data)[auiEntryIndex];
    if (!entry)
        return;

    BGSCharacterTint::Entries* entries = pTargetNPC->tintEntries;
    BGSCharacterTint::Entry* tintEntry;
    if (entries)
        tintEntry = entries->GetEntryByID(entry->id);
    else
        tintEntry = 0;

    unsigned int value = 0xffffffff;
    if (BGSCharacterTint::GetEntryType(entry->slot) == BGSCharacterTint::EntryType_Value
        && afValue > 0.0f) {
        if (tintEntry)
            value = tintEntry->value;
        else if (entry->flags) {
            size_t index = entry->arrayIndex;
            ValueItem* item = entry->values[index * 3];
            if (item->flags & 2)
                value = 0;
            else
                value = item->value;
        }
    }

    if (pPlayer_f->GetNPC() == pTargetNPC)
        pPlayer_f->SetTintingData(entry->id, afValue, value);
    pTargetNPC->SetTintingData(entry->id, afValue, value);

    void** vtable = *(void***)pTargetNPC;
    ((void (*)(TESNPC*, unsigned int))vtable[13])(pTargetNPC, 0x800);
    bNeedsFaceUpdate = true;
}
}   // namespace f4m_140cafe10

// @f4 0x140caff30
// BGSChargenUtils::GetActiveFacePartCustomizationEntry   chargenutils.cpp:1366
namespace f4m_140caff40 {
class Actor;
class BGSColorForm;
class BGSHeadPart;
class BGSTextureSet;
class TESFile;
class TESForm;
class TESNPC;
struct ChargenCharacterUpdateEvent;

namespace BSStreamer
{
    class ScrapStreamer;
}

namespace BGSCharacterMorph
{
    struct Group;
}

namespace BGSCharacterTint
{
    class Entries;
    class Entry;

    enum EntrySlot
    {
        Slot_Masks_Start = 0,
        Slot_ForeheadMask = 0,
        Slot_EyesMask = 1,
        Slot_NoseMask = 2,
        Slot_EarsMask = 3,
        Slot_CheeksMask = 4,
        Slot_MouthMask = 5,
        Slot_NeckMask = 6,
        Slot_Palettes_Start = 7,
        Slot_LipColor = 7,
        Slot_CheekColor = 8,
        Slot_Eyeliner = 9,
        Slot_EyeSocketUpper = 10,
        Slot_EyeSocketLower = 11,
        Slot_SkinTone = 12,
        Slot_Paint = 13,
        Slot_Laugh_Lines = 14,
        Slot_Cheek_Color_Lower = 15,
        Slot_Nose = 0x10,
        Slot_Chin = 0x11,
        Slot_Neck = 0x12,
        Slot_Forehead = 0x13,
        Slot_Dirt = 0x14,
        Slot_Textures_Start = 0x15,
        Slot_Scars = 0x15,
        Slot_FaceDetail = 0x16,
        Slot_Brow = 0x17,
        Slot_Wrinkles = 0x18,
        Slot_Beard = 0x19,
        Slot_Count = 0x1a
    };

    namespace Template
    {
        class Entry;
        class Group;
        class Palette;
    }

    class Entry
    {
    public:
        virtual ~Entry();
        virtual bool GetIsIdentical(const Entry& arOther) const;
        virtual void CopyData(const Entry& arCopy);
        virtual void SetFromTemplateDefault(const Template::Entry& arEntry);
        virtual bool GetMatchesTemplateDefault(const Entry& arEntry) const;
        virtual unsigned int GetType() const = 0;
        virtual void LoadFromImpl(BSStreamer::ScrapStreamer& arStreamer);

        float GetValue() const { return cTintingValue * 0.01f; }

        Template::Entry* pTemplate;
        const unsigned short usIDLink;
        unsigned char cTintingValue;
        unsigned char pad13[0x5];
    };

    class Entries
    {
    public:
        Entry* GetEntryByID(unsigned short ausID) const;

        BSTArray<Entry*, BSTArrayHeapAllocator> EntriesA;
    };

    namespace Template
    {
        class Entry
        {
        public:
            virtual ~Entry();
            virtual float GetDefaultValue() const;
            virtual void InitItem(TESForm* apOwner);
            virtual void CopyData(const Entry& arCopy);
            virtual void LoadImpl(TESFile* apFile) = 0;

            unsigned short QID() const { return usUniqueID; }

            void* pNameData;
            void* pChargenConditions;
            BGSCharacterTint::EntrySlot eSlot;
            const unsigned short usUniqueID;
            unsigned char cFlags;
            unsigned char pad1F;
        };
    }
}

class TESNPC
{
public:
    uint64_t unk000[0x60];
    BGSCharacterTint::Entries* pTintingData;
};

class BGSChargenUtils : public BSTEventSource<ChargenCharacterUpdateEvent>
{
public:
    unsigned int GetFacePartCustomizationEntryCount(unsigned int auiGroupIndex) const
    {
        unsigned int uiEntryCount = 0;
        if (auiGroupIndex < FacePartCustomizationGroupEntriesA.size)
        {
            const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const* ppGroups =
                static_cast<const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const*>(
                    FacePartCustomizationGroupEntriesA.data);
            uiEntryCount = ppGroups[auiGroupIndex]->size;
        }
        return uiEntryCount;
    }

    bool GetFacePartCustomizationTemplateEntry(
        unsigned int auiGroupIndex,
        unsigned int auiEntryIndex,
        const BGSCharacterTint::Template::Entry*& arpOut) const
    {
        if (auiGroupIndex < FacePartCustomizationGroupEntriesA.size)
        {
            const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const* ppGroups =
                static_cast<const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* const*>(
                    FacePartCustomizationGroupEntriesA.data);
            const BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>* pEntries =
                ppGroups[auiGroupIndex];
            if (auiEntryIndex < pEntries->size)
            {
                const BGSCharacterTint::Template::Entry* const* ppEntries =
                    static_cast<const BGSCharacterTint::Template::Entry* const*>(pEntries->data);
                arpOut = ppEntries[auiEntryIndex];
                return arpOut != 0;
            }
        }
        return false;
    }

    unsigned int GetActiveFacePartCustomizationEntry(unsigned int aGroupIndex);

    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    TESNPC* pCacheNPC;
    const BSTArray<TESNPC*, BSTArrayHeapAllocator>* pCharacterPresetsA;
    BSTArray<BGSColorForm*, BSTArrayHeapAllocator> HairColorsA;
    const BSTArray<BGSTextureSet*, BSTArrayHeapAllocator>* pComplexionsA;
    BSTArray<BGSHeadPart*, BSTArrayHeapAllocator> HeadPartsA[10];
    uint64_t FacialBoneRegionAxisRemapping[6];
    uint64_t TextureValueToFacialBoneRegionMap[6];
    uint64_t SliderAxisMapping[6];
    uint64_t RegionIDToMorphGroupMap[6];
    uint64_t RegionIDToTintGroupMap[6];
    uint64_t HeadPartTypeToRegionIDMap[6];
    uint64_t RegionIDToEventTypeMap[6];
    BSTArray<const BGSCharacterMorph::Group*, BSTArrayHeapAllocator> MorphGroupsA;
    uint64_t MorphPresets[6];
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FacePartCustomizationGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
        FacePartCustomizationGroupEntriesA;
    const BGSCharacterTint::Template::Palette* pSkinToneCustomizationPalette;
    BSTArray<const BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator> FaceExtraGroupsA;
    BSTArray<BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
        FaceExtraEntriesA;
    unsigned int uiTempFaceExtra;
    uint64_t kUndoData[14];
    uint64_t kSaveData[14];
    uint64_t DetailUndoData[14];
    uint64_t MorphSliderDeltas[6];
    unsigned int uiLastCharacterPreset;
    bool bNeedsCustomizationUpdate;
    bool bNeedsFaceUpdate;
    bool bNeedsBodyUpdate;
    bool bNeedsMorphUpdate;
    bool bNeedsFullUpdate;
    bool bPlayableOnly;
    uint64_t CharacterCustomizationTextureArraysHandles[4];
    void* spCustomizationData;
};

// src: PC_PDB_2019 0x140caff40
unsigned int BGSChargenUtils::GetActiveFacePartCustomizationEntry(unsigned int aGroupIndex)
{
    unsigned int uiActiveIndex = 0xffffffff;
    unsigned int uiResultIndex = 0xffffffff;
    unsigned int uiEntryCount = GetFacePartCustomizationEntryCount(aGroupIndex);
    for (unsigned int uiIndex = 0; uiIndex < uiEntryCount && uiActiveIndex == 0xffffffff; ++uiIndex)
    {
        const BGSCharacterTint::Template::Entry* pEntry = 0;
        if (GetFacePartCustomizationTemplateEntry(aGroupIndex, uiIndex, pEntry))
        {
            BGSCharacterTint::Entries* pTints = pTargetNPC->pTintingData;
            BGSCharacterTint::Entry* pTintEntry = pTints ? pTints->GetEntryByID(pEntry->QID()) : 0;
            if (pTintEntry && pTintEntry->GetValue() > 0.0f)
                uiActiveIndex = uiIndex;
            else if (pEntry->GetDefaultValue() > 0.0f)
                uiResultIndex = uiIndex;
        }
    }
    return uiActiveIndex < 0xffffffff ? uiActiveIndex : uiResultIndex;
}
}   // namespace f4m_140caff40

// @f4 0x140cb0050
// BGSChargenUtils::GetFaceExtraGroupCount   chargenutils.cpp:1506
namespace f4m_140cb0060 {
struct C {
    long long unk00;
    long long unk08;
    long long unk10;
    long long unk18;
    long long unk20;
    long long unk28;
    long long unk30;
    long long unk38;
    long long unk40;
    long long unk48;
    long long unk50;
    long long unk58;
    long long unk60;
    long long unk68;
    long long unk70;
    long long unk78;
    long long unk80;
    long long unk88;
    long long unk90;
    long long unk98;
    long long unka0;
    long long unka8;
    long long unkb0;
    long long unkb8;
    long long unkc0;
    long long unkc8;
    long long unkd0;
    long long unkd8;
    long long unke0;
    long long unke8;
    long long unkf0;
    long long unkf8;
    long long unk100;
    long long unk108;
    long long unk110;
    long long unk118;
    long long unk120;
    long long unk128;
    long long unk130;
    long long unk138;
    long long unk140;
    long long unk148;
    long long unk150;
    long long unk158;
    long long unk160;
    long long unk168;
    long long unk170;
    long long unk178;
    long long unk180;
    long long unk188;
    long long unk190;
    long long unk198;
    long long unk1a0;
    long long unk1a8;
    long long unk1b0;
    long long unk1b8;
    long long unk1c0;
    long long unk1c8;
    long long unk1d0;
    long long unk1d8;
    long long unk1e0;
    long long unk1e8;
    long long unk1f0;
    long long unk1f8;
    long long unk200;
    long long unk208;
    long long unk210;
    long long unk218;
    long long unk220;
    long long unk228;
    long long unk230;
    long long unk238;
    long long unk240;
    long long unk248;
    long long unk250;
    long long unk258;
    long long unk260;
    long long unk268;
    long long unk270;
    long long unk278;
    long long unk280;
    long long unk288;
    long long unk290;
    long long unk298;
    long long unk2a0;
    long long unk2a8;
    long long unk2b0;
    long long unk2b8;
    long long unk2c0;
    long long unk2c8;
    long long unk2d0;
    long long unk2d8;
    long long unk2e0;
    long long unk2e8;
    long long unk2f0;
    long long unk2f8;
    long long unk300;
    long long unk308;
    long long unk310;
    long long unk318;
    long long unk320;
    long long unk328;
    long long unk330;
    long long unk338;
    long long unk340;
    long long unk348;
    long long unk350;
    long long unk358;
    long long unk360;
    long long unk368;
    long long unk370;
    long long unk378;
    unsigned int unk380;
};

unsigned int BGSChargenUtils_GetFaceExtraGroupCount(C* self)
{
    return self->unk380;
}
}   // namespace f4m_140cb0060

// @f4 0x140cb0060
// BGSChargenUtils::GetFaceExtraGroupName   chargenutils.cpp:1514
namespace f4m_140cb0070 {
struct TargetStruct
{
    uint8_t unk00[0x358];
    uint64_t* data;
    uint8_t unk358[8];
    uint32_t size;
};

extern "C" {
    extern const char* BGSLocalizedString_QString(const void* str);
}

extern "C" const char* BGSChargenUtils_GetFaceExtraGroupName(TargetStruct* self, uint32_t index)
{
    if (index < self->size)
    {
        void* item = (void*)self->data[index];
        return BGSLocalizedString_QString(item);
    }

    return nullptr;
}
}   // namespace f4m_140cb0070

// @f4 0x140cb0090
// BGSChargenUtils::GetFaceExtraCount   chargenutils.cpp:1520
namespace f4m_140cb00a0 {
struct TargetStruct
{
    uint8_t unk00[0x368];
    uint32_t size;
    uint8_t unk36c[4];
    uint64_t* data;
};

struct DataItem
{
    uint8_t unk00[0x10];
    uint32_t value;
};

extern "C" uint32_t BGSChargenUtils_GetFaceExtraCount(TargetStruct* self, uint32_t index)
{
    if (index < self->size)
    {
        DataItem* item = (DataItem*)self->data[index];
        return item->value;
    }

    return 0;
}
}   // namespace f4m_140cb00a0

// @f4 0x140cb00c0
// BGSChargenUtils::GetFaceExtraIntensity   chargenutils.cpp:1529
namespace f4m_140cb00d0 {
struct NPC_140cb00d0;
struct Object_140cb00d0;
struct Race_140cb00d0;
struct TintEntries_140cb00d0;

struct TintEntry_140cb00d0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint16_t unk10; 
    uint8_t intensity; 
};

struct RaceTintEntry_140cb00d0
{
    virtual float unk00();
    virtual float unk08();
};

struct TemplateEntry_140cb00d0
{
    uint64_t unk00; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint32_t unk18; 
    uint16_t id; 
    uint8_t flags; 
};

struct FaceExtraGroup_140cb00d0
{
    TemplateEntry_140cb00d0** entries; 
    uint64_t unk08; 
    uint32_t count; 
    uint32_t unk14; 
};

struct FaceExtraEntries_140cb00d0
{
    FaceExtraGroup_140cb00d0** entries; 
    uint64_t unk08; 
    uint32_t count; 
    uint32_t unk14; 
};

struct Object_140cb00d0
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038; 
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078; 
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8; 
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8; 
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138; 
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178; 
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0, unk1b8; 
    uint64_t unk1c0, unk1c8, unk1d0, unk1d8, unk1e0, unk1e8, unk1f0, unk1f8; 
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238; 
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278; 
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8; 
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8; 
    uint64_t unk300, unk308, unk310, unk318, unk320, unk328, unk330, unk338; 
    uint64_t unk340, unk348, unk350, unk358, unk360, unk368, unk370, unk378; 
    uint64_t unk380, unk388, unk390, unk398, unk3a0, unk3a8, unk3b0, unk3b8; 
    uint64_t unk3c0, unk3c8, unk3d0, unk3d8, unk3e0, unk3e8, unk3f0, unk3f8; 
    uint64_t unk400, unk408, unk410, unk418, unk420, unk428, unk430, unk438; 
    uint64_t unk440, unk448, unk450, unk458, unk460, unk468, unk470, unk478; 
    uint64_t unk480, unk488, unk490, unk498, unk4a0, unk4a8, unk4b0, unk4b8; 
    uint64_t unk4c0, unk4c8, unk4d0, unk4d8, unk4e0, unk4e8, unk4f0, unk4f8; 
    uint64_t unk500, unk508, unk510, unk518, unk520, unk528, unk530, unk538; 
    uint64_t unk540, unk548, unk550, unk558, unk560, unk568, unk570, unk578; 
    uint64_t unk580, unk588, unk590, unk598, unk5a0, unk5a8, unk5b0, unk5b8; 
    uint64_t unk5c0, unk5c8, unk5d0, unk5d8, unk5e0, unk5e8, unk5f0, unk5f8; 
    uint64_t unk600, unk608, unk610, unk618, unk620, unk628, unk630, unk638; 
    uint64_t unk640, unk648, unk650, unk658, unk660, unk668, unk670, unk678; 
    uint64_t unk680, unk688, unk690, unk698, unk6a0, unk6a8, unk6b0, unk6b8; 
    uint64_t unk6c0, unk6c8, unk6d0, unk6d8, unk6e0, unk6e8, unk6f0, unk6f8; 
    uint64_t unk700, unk708, unk710, unk718, unk720, unk728, unk730, unk738; 
    uint64_t unk740, unk748, unk750, unk758, unk760, unk768, unk770, unk778; 
    uint64_t unk780, unk788, unk790, unk798, unk7a0, unk7a8, unk7b0, unk7b8; 
    uint64_t unk7c0, unk7c8, unk7d0, unk7d8, unk7e0, unk7e8, unk7f0, unk7f8; 
    uint64_t unk800, unk808, unk810, unk818, unk820, unk828, unk830, unk838; 
    uint64_t unk840, unk848, unk850, unk858, unk860, unk868, unk870, unk878; 
    uint64_t unk880, unk888, unk890, unk898, unk8a0, unk8a8, unk8b0, unk8b8; 
    uint64_t unk8c0, unk8c8, unk8d0, unk8d8, unk8e0, unk8e8, unk8f0, unk8f8; 
    uint64_t unk900, unk908, unk910, unk918, unk920, unk928, unk930, unk938; 
    uint64_t unk940, unk948, unk950, unk958, unk960, unk968, unk970, unk978; 
    uint64_t unk980, unk988, unk990, unk998, unk9a0, unk9a8, unk9b0, unk9b8; 
    uint64_t unk9c0, unk9c8, unk9d0, unk9d8, unk9e0, unk9e8, unk9f0, unk9f8; 
    uint64_t unka00, unka08, unka10, unka18, unka20, unka28, unka30, unka38; 
    uint64_t unka40, unka48, unka50, unka58, unka60, unka68, unka70, unka78; 
    uint64_t unka80, unka88, unka90, unka98, unkaa0, unkaa8, unkab0, unkab8; 
    uint64_t unkac0, unkac8, unkad0, unkad8, unkae0, unkae8, unkaf0, unkaf8; 
    uint64_t unkb00, unkb08, unkb10, unkb18, unkb20, unkb28, unkb30, unkb38; 
    uint64_t unkb40, unkb48, unkb50, unkb58, unkb60, unkb68, unkb70, unkb78; 
    uint64_t unkb80, unkb88, unkb90, unkb98, unkba0, unkba8, unkbb0, unkbb8; 
    uint64_t unkbc0, unkbc8, unkbd0, unkbd8, unkbe0, unkbe8, unkbf0, unkbf8; 
    uint64_t unkc00, unkc08, unkc10, unkc18, unkc20, unkc28, unkc30, unkc38; 
    uint64_t unkc40, unkc48, unkc50, unkc58, unkc60, unkc68, unkc70, unkc78; 
    uint64_t unkc80, unkc88, unkc90, unkc98, unkca0, unkca8, unkcb0, unkcb8; 
    uint64_t unkcc0, unkcc8, unkcd0, unkcd8, unkce0, unkce8, unkcf0, unkcf8; 
    TintEntries_140cb00d0* unkD00; 
};

struct NPC_140cb00d0
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038; 
    uint64_t unk040, unk048, unk050, unk058, unk060, unk068, unk070, unk078; 
    uint64_t unk080, unk088, unk090, unk098, unk0a0, unk0a8, unk0b0, unk0b8; 
    uint64_t unk0c0, unk0c8, unk0d0, unk0d8, unk0e0, unk0e8, unk0f0, unk0f8; 
    uint64_t unk100, unk108, unk110, unk118, unk120, unk128, unk130, unk138; 
    uint64_t unk140, unk148, unk150, unk158, unk160, unk168, unk170, unk178; 
    uint64_t unk180, unk188, unk190, unk198, unk1a0, unk1a8, unk1b0; 
    Race_140cb00d0* unk1B8; 
    uint64_t unk1C0, unk1C8, unk1D0, unk1D8, unk1E0, unk1E8, unk1F0, unk1F8; 
    uint64_t unk200, unk208, unk210, unk218, unk220, unk228, unk230, unk238; 
    uint64_t unk240, unk248, unk250, unk258, unk260, unk268, unk270, unk278; 
    uint64_t unk280, unk288, unk290, unk298, unk2a0, unk2a8, unk2b0, unk2b8; 
    uint64_t unk2c0, unk2c8, unk2d0, unk2d8, unk2e0, unk2e8, unk2f0, unk2f8; 
    TintEntries_140cb00d0* unk300; 
};

struct ChargenState_140cb00d0
{
    uint64_t unk000, unk008, unk010, unk018, unk020, unk028, unk030, unk038; 
    uint64_t unk040, unk048, unk050, unk058; 
    NPC_140cb00d0* unk060;
    uint64_t unk068, unk070, unk078, unk080, unk088, unk090, unk098, unk0a0; 
    uint64_t unk0a8, unk0b0, unk0b8, unk0c0, unk0c8, unk0d0, unk0d8, unk0e0; 
    uint64_t unk0e8, unk0f0, unk0f8, unk100, unk108, unk110, unk118, unk120; 
    uint64_t unk128, unk130, unk138, unk140, unk148, unk150, unk158, unk160; 
    uint64_t unk168, unk170, unk178, unk180, unk188, unk190, unk198, unk1a0; 
    uint64_t unk1a8, unk1b0, unk1b8, unk1c0, unk1c8, unk1d0, unk1d8, unk1e0; 
    uint64_t unk1e8, unk1f0, unk1f8, unk200, unk208, unk210, unk218, unk220; 
    uint64_t unk228, unk230, unk238, unk240, unk248, unk250, unk258, unk260; 
    uint64_t unk268, unk270, unk278, unk280, unk288, unk290, unk298, unk2a0; 
    uint64_t unk2a8, unk2b0, unk2b8, unk2c0, unk2c8, unk2d0, unk2d8, unk2e0; 
    uint64_t unk2e8, unk2f0, unk2f8, unk300, unk308, unk310, unk318, unk320; 
    uint64_t unk328, unk330, unk338, unk340, unk348, unk350, unk358, unk360; 
    uint64_t unk368; 
    FaceExtraEntries_140cb00d0 unk370;
    uint32_t unk388;
};

extern Object_140cb00d0* pPlayer_f;
extern float DAT_142c4b1f0;
extern float DAT_142c4b198;

NPC_140cb00d0* Actor_GetNPC(Object_140cb00d0* actor);
TintEntry_140cb00d0* BGSCharacterTint_Entries_GetEntryByID(TintEntries_140cb00d0* entries, uint16_t id);
RaceTintEntry_140cb00d0* TESRace_GetTintingTemplateEntryByID(Race_140cb00d0* race, uint16_t id);

// src: PC_PDB_2019 0x140cb00d0
float BGSChargenUtils_GetFaceExtraIntensity(ChargenState_140cb00d0* state, uint32_t groupIndex, uint32_t entryIndex, bool includeTemp)
{
    float intensity = 0.0f;

    if (groupIndex < state->unk370.count &&
        (includeTemp || entryIndex != state->unk388))
    {
        FaceExtraGroup_140cb00d0* group = state->unk370.entries[groupIndex];
        if (group != 0 && entryIndex < group->count)
        {
            TemplateEntry_140cb00d0* entry = group->entries[entryIndex];
            if (entry != 0)
            {
                TintEntries_140cb00d0* extraEntries;
                {
                    NPC_140cb00d0* target = state->unk060;
                    if (Actor_GetNPC(pPlayer_f) == target)
                        extraEntries = pPlayer_f->unkD00;
                    else
                        extraEntries = target->unk300;
                }

                TintEntry_140cb00d0* tintEntry = 0;
                if (extraEntries != 0)
                    tintEntry = BGSCharacterTint_Entries_GetEntryByID(extraEntries, entry->id);

                if (tintEntry != 0)
                {
                    if ((entry->flags & 1) > 0)
                        intensity = DAT_142c4b1f0;
                    else
                        intensity = (float)tintEntry->intensity * DAT_142c4b198;
                }
                else
                {
                    Race_140cb00d0* race = state->unk060->unk1B8;
                    if (race != 0)
                    {
                        RaceTintEntry_140cb00d0* raceEntry = TESRace_GetTintingTemplateEntryByID(race, entry->id);
                        if (raceEntry != 0)
                            intensity = raceEntry->unk08();
                    }
                }
            }
        }
    }

    return intensity;
}
}   // namespace f4m_140cb00d0

// @f4 0x140cb0430
// BGSChargenUtils::GetFaceExtraColorCount   chargenutils.cpp:1632
namespace f4m_140cb0440 {
struct Entry_140cb0440
{
    char pad[0x18];
    uint32_t kind;     // 0x18
    char pad1c[0x24];
    uint32_t value;    // 0x40
};

struct Row_140cb0440
{
    Entry_140cb0440* Get(uint32_t i) const { if (i < count) { Entry_140cb0440** d = entries; return d[i]; } return 0; }
    Entry_140cb0440** entries;   // 0x00
    char pad08[8];
    uint32_t count;              // 0x10
};

struct Entry_140cb0440;
struct Table_140cb0440
{
    char pad[0x370];
    Row_140cb0440** rows;        // 0x370
    char pad378[8];
    uint32_t rowCount;           // 0x380
};

uint32_t BGSChargenUtils_GetFaceExtraColorCount(Table_140cb0440* table, uint32_t row, uint32_t column)
{
    uint32_t result = 0;
    if (row < table->rowCount)
    {
        Row_140cb0440* r = table->rows[row];
        if (r)
        {
            Entry_140cb0440* e = r->Get(column);
            if (e)
            {
                uint32_t kind = e->kind;
                if (kind - 7 <= 6 || kind == 0xf)
                    result = e->value;
            }
        }
    }
    return result;
}
}   // namespace f4m_140cb0440

// @f4 0x140cb0480
// BGSChargenUtils::GetFaceExtraName   chargenutils.cpp:1655
namespace f4m_140cb0490 {
namespace detail
{
    template <class C, bool I> class BSFixedString;
}

const char* GetTextAfterLocalizationId_1401b2e10(const detail::BSFixedString<char, true>& text);

// An entry whose localised name sits at 0x08.
struct Entry_140cb0490
{
    void*                                  unk00;
    detail::BSFixedString<char, true>*     unused;
};

// An array: data, then a 32-bit count at 0x10.
template <class T> struct Array_140cb0490
{
    T*       data;  // 0x00
    void*    unk08;
    uint32_t count; // 0x10
};

struct Object_140cb0490
{
    const char* BGSChargenUtils_GetFaceExtraName(uint32_t group, uint32_t index) const;

    uint8_t                              unk000[0x370];
    Array_140cb0490<char*>**             groups;     // 0x370
    void*                                unk378;
    uint32_t                             groupCount; // 0x380
};

// The localised text of entry [group][index], or null.
const char* Object_140cb0490::BGSChargenUtils_GetFaceExtraName(uint32_t group, uint32_t index) const
{
    if (group < groupCount)
    {
        Array_140cb0490<char*>* entries = groups[group];
        if (entries && index < entries->count)
        {
            char* entry = entries->data[index];
            if (entry)
            {
                return GetTextAfterLocalizationId_1401b2e10(*(const detail::BSFixedString<char, true>*)(entry + 8));
            }
        }
    }
    return NULL;
}
}   // namespace f4m_140cb0490

// @f4 0x140cb0630
// BGSChargenUtils::SetFaceExtraColorIndex   chargenutils.cpp:1730
namespace f4m_140cb0640 {
struct SubItem {
    unsigned char unk0[0x30];
    unsigned int unk30;
    unsigned char unk34[0xc];
    unsigned char flags;
};

struct Entry {
    SubItem* item;
    float f;
    unsigned int unkC;
    unsigned char unk10[0x8];
};

struct Node {
    unsigned char unk0[0x18];
    unsigned int type;
    unsigned short unk1c;
    unsigned char unk1e[0x12];
    Entry* entries;
};

struct Bucket {
    Node** nodes;
    unsigned char unk8[8];
    unsigned int count;
};

struct GlobalMgr {
    unsigned char unk0[0x3228];
    BSSpinLock lock;
};

struct Host {
    unsigned char unk0[0x60];
    void* unk60;
    unsigned char unk68[0x308];
    Bucket** buckets;
    unsigned char unk378[8];
    unsigned int bucketCount;
    unsigned char unk384[0x190];
    unsigned char dirty;

    void Apply(unsigned int bIdx, unsigned int nIdx, unsigned int eIdx);
};

extern GlobalMgr* DAT_1458d0880;
extern void* pPlayer_f;
extern void TESNPC_SetTintingData(void* a, unsigned short b, float c, unsigned int d);
extern void* Actor_GetNPC(void* mgr);
extern void PlayerCharacter_SetTintingData(void* mgr, unsigned short b, float c, unsigned int d);

void Host::Apply(unsigned int bIdx, unsigned int nIdx, unsigned int eIdx) {
    if (bIdx < bucketCount) {
        Bucket* b = buckets[bIdx];
        if (b && nIdx < b->count) {
            DAT_1458d0880->lock.Lock();
            Node* n = b->nodes[nIdx];
            if (n && ((unsigned int)(n->type - 7) <= 6 || n->type == 0xf)) {
                Entry* e = &n->entries[eIdx];
                SubItem* it = e->item;
                float f = e->f;
                unsigned int val = (it->flags & 2) ? 0 : it->unk30;
                TESNPC_SetTintingData(unk60, n->unk1c, f, val);
                if (Actor_GetNPC(pPlayer_f) == unk60) {
                    SubItem* it2 = n->entries[eIdx].item;
                    unsigned int val2 = (it2->flags & 2) ? 0 : it2->unk30;
                    PlayerCharacter_SetTintingData(pPlayer_f, n->unk1c, f, val2);
                }
                dirty = 1;
            }
            DAT_1458d0880->lock.Unlock();
        }
    }
}
}   // namespace f4m_140cb0640

// @f4 0x140cb0790
// BGSChargenUtils::ClearFaceExtras   chargenutils.cpp:1438
namespace f4m_140cb07a0 {
// addr: 0x140cb07a0
// src: PC_PDB_2019 0x140cb07a0
// src: reasoned, layout from PC_PDB_2019 0x140cb07a0
template <class T> class BSTArray_140cb07a0 {
public:
  class iterator_140cb07a0 {
  public:
    T* p;
    iterator_140cb07a0(T* a) : p(a) {}
    T& operator*() const { return *p; }
    iterator_140cb07a0& operator++() { ++p; return *this; }
    bool operator!=(const iterator_140cb07a0& o) const { return p != o.p; }
  };
  T* data; unsigned long long cap; unsigned int size;
  iterator_140cb07a0 begin() { return iterator_140cb07a0(size == 0 ? 0 : data); }
  iterator_140cb07a0 end() { return iterator_140cb07a0(size == 0 ? 0 : data + size); }
};
class Entry_140cb07a0 { public: char pad[0x1c]; unsigned short id; };
class TESNPC_140cb07a0 {
public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10(); virtual void v11(); virtual void v12();
  virtual void AddChange(unsigned int a);
  void TESNPC_SetTintingData(unsigned short a, float b, unsigned int c);
};
class Actor_140cb07a0 { public: TESNPC_140cb07a0* Actor_GetNPC() const; };
class PlayerCharacter_140cb07a0 : public Actor_140cb07a0 { public: void PlayerCharacter_SetTintingData(unsigned short a, float b, unsigned int c); };
extern PlayerCharacter_140cb07a0* pPlayer_f;
class BGSChargenUtils_140cb07a0 {
public:
  char pad0[0x60];
  TESNPC_140cb07a0* pTargetNPC;
  char pad1[0x370 - 0x68];
  BSTArray_140cb07a0<BSTArray_140cb07a0<Entry_140cb07a0*>*> faceExtras;
  char pad2[0x514 - 0x388];
  bool needsUpdate;
  void BGSChargenUtils_ClearFaceExtras();
};
void BGSChargenUtils_140cb07a0::BGSChargenUtils_ClearFaceExtras() {
  for (BSTArray_140cb07a0<Entry_140cb07a0*>* a : faceExtras) {
    for (Entry_140cb07a0* x : *a) {
      pTargetNPC->TESNPC_SetTintingData(x->id, 0.0f, 0xffffffff);
      if (pPlayer_f->Actor_GetNPC() == pTargetNPC)
        pPlayer_f->PlayerCharacter_SetTintingData(x->id, 0.0f, 0xffffffff);
    }
  }
  pTargetNPC->AddChange(0x800);
  needsUpdate = true;
}
}   // namespace f4m_140cb07a0

// @f4 0x140cb08a0
// BGSChargenUtils::RemoveTemporaryFaceExtra   chargenutils.cpp:1457
namespace f4m_140cb08b0 {
struct Object;
struct Object2;
struct Object3;
struct Object4;

struct Object
{
    uint8_t pad0[0x60];
    Object4* m60; // +0x60
    uint8_t pad68[0x308];
    void* m370; // +0x370
    uint8_t pad378[0x8];
    unsigned int m380; // +0x380
    uint8_t pad384[0x4];
    unsigned int m388; // +0x388
    uint8_t pad38c[0x188];
    unsigned char m514; // +0x514
};

struct Object2
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    unsigned int m10; // +0x10
};

struct Object3
{
    uint8_t pad0[0x1c];
    unsigned short m1c; // +0x1c
};

struct Object4
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13(int);
};

extern void* pPlayer_f;
void TESNPC_SetTintingData(void*, int, float, int);
void* Actor_GetNPC(void*);
void PlayerCharacter_SetTintingData(void*, int, float, int);

void BGSChargenUtils_RemoveTemporaryFaceExtra(Object* apArg1, int apArg2)
{
    if ((unsigned int)apArg2 < apArg1->m380 && (((void**)apArg1->m370)[(unsigned int)apArg2]) != 0)
    {
        Object2* sub = (Object2*)(((void**)apArg1->m370)[(unsigned int)apArg2]);
        if (apArg1->m388 < sub->m10)
        {
            Object3* sub2 = (Object3*)(((void**)sub->m0)[(unsigned int)apArg1->m388]);
            TESNPC_SetTintingData(apArg1->m60, sub2->m1c, 0.0f, -1);
            if ((void*)Actor_GetNPC(pPlayer_f) == (void*)apArg1->m60)
            {
                PlayerCharacter_SetTintingData(pPlayer_f, sub2->m1c, 0.0f, -1);
            }
            apArg1->m60->vf13(0x800);
            apArg1->m514 = 1;
            apArg1->m388 = 0xffffffff;
            return;
        }
        apArg1->m388 = 0xffffffff;
        return;
    }
    apArg1->m388 = 0xffffffff;
}
}   // namespace f4m_140cb08b0

// @f4 0x140cb0970
// BGSChargenUtils::GetHasFaceExtrasApplied   chargenutils.cpp:1477
namespace f4m_140cb0980 {
// BGSChargenUtils::GetHasFaceExtrasApplied: whether any face-extra tint of the target NPC is applied with a value
// above zero.

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase
{
public:
    struct const_iterator
    {
        const T* p;
        const_iterator(const T* ap) : p(ap) {}
        const T& operator*() const { return *p; }
        const_iterator& operator++() { ++p; return *this; }
        bool operator!=(const const_iterator& r) const { return p != r.p; }
    };
    const T* QBegin() const { return size == 0 ? 0 : static_cast<const T*>(data); }
    const T* QEnd() const { return size == 0 ? 0 : static_cast<const T*>(data) + size; }
    const_iterator begin() const { return const_iterator(QBegin()); }
    const_iterator end() const { return const_iterator(QEnd()); }
};

namespace BGSCharacterTint
{
    namespace Template
    {
        class Entry
        {
        public:
            unsigned short QID() const { return *reinterpret_cast<const unsigned short*>(reinterpret_cast<const char*>(this) + 0x1c); }
        };
    }

    class Entry
    {
    public:
        unsigned char QValue() const { return *(reinterpret_cast<const unsigned char*>(this) + 0x12); }
    };

    class Entries
    {
    public:
        Entry* GetEntryByID(unsigned short ausID) const;
    };
}

class TESNPC
{
public:
    BGSCharacterTint::Entries* QTintEntries() const { return *reinterpret_cast<BGSCharacterTint::Entries* const*>(reinterpret_cast<const char*>(this) + 0x300); }
};


typedef BSTArray<const BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator> TintTemplateArray;

class BGSChargenUtils
{
public:
    bool GetHasFaceExtrasApplied() const;

    TESNPC* QTargetNPC() const { return *reinterpret_cast<TESNPC* const*>(reinterpret_cast<const char*>(this) + 0x60); }
    const BSTArray<TintTemplateArray*, BSTArrayHeapAllocator>& QFaceExtraEntries() const { return *reinterpret_cast<const BSTArray<TintTemplateArray*, BSTArrayHeapAllocator>*>(reinterpret_cast<const char*>(this) + 0x370); }
};

// src: PC_PDB_2019 0x140cb0980
bool BGSChargenUtils::GetHasFaceExtrasApplied() const
{
    BGSCharacterTint::Entries* pTints = QTargetNPC()->QTintEntries();
    if (pTints)
    {
        typedef BSTArray<TintTemplateArray*, BSTArrayHeapAllocator>::const_iterator GroupIt;
        GroupIt itGroup = QFaceExtraEntries().begin();
        GroupIt itGroupEnd = QFaceExtraEntries().end();
        if (itGroup != itGroupEnd)
        {
            for (; itGroup != itGroupEnd; ++itGroup)
            {
                const TintTemplateArray& rEntries = **itGroup;
                for (TintTemplateArray::const_iterator it = rEntries.begin(), itEnd = rEntries.end(); it != itEnd; ++it)
                {
                    BGSCharacterTint::Entry* pEntry = pTints->GetEntryByID((*it)->QID());
                    if (pEntry && pEntry->QValue() * 0.01f > 0.0f)
                        return true;
                }
            }
            return false;
        }
        return false;
    }
    return false;
}
}   // namespace f4m_140cb0980

// @f4 0x140cb0ab0
// BGSChargenUtils::DoUpdate   chargenutils.cpp:2403
namespace f4m_140cb0ac0 {
class NiAVObject;
class BSFaceGenNiNode;
class AIProcess {
public:
  static void SetFaceGenLoadPending(void *);
  static void ClearFaceGenLoadPending(void *);
};
class TESObjectREFR;
template <unsigned I, unsigned A> class BSUntypedPointerHandle {};
template <class R, class H> class BSPointerHandle {
public:
  unsigned value;
  BSPointerHandle(const BSPointerHandle &h) : value(h.value) {}
};
typedef BSPointerHandle<TESObjectREFR, BSUntypedPointerHandle<21, 5>> RefHandle;
class TESObjectREFR {
public:
  struct Methods {
    void *referenceFunctions[140];
    NiAVObject *(*Get3D)(TESObjectREFR *);
  } *methods;
  RefHandle GetHandle();
};
class Actor : public TESObjectREFR {
public:
  char referenceState[0x2f8];
  AIProcess *currentProcess;
  char stateBeforeFlags[0x138];
  unsigned moreFlags;
  bool CanScaleFaceBones() const { return ((moreFlags >> 5) & 1) != 0; }
};
class TESNPC;
class BSFaceGenManager {
public:
  void BSFaceGenManager_QueueCustomizationTexturesForNPC(TESNPC *, NiAVObject *, bool, bool, void (*)(void *),
                     void (*)(void *), void *, void **);
};
class BSFixedString;
extern BSFaceGenManager *DAT_1458d0880;
extern void Actor_Reset3D(Actor *, bool, unsigned, bool, unsigned);
extern void BSTScatterTableKernel_NoOpFunctor(const BSFixedString &, float &);
extern void TESNPC_ScaleFaceBones(const TESNPC *, NiAVObject *, bool);
extern BSFaceGenNiNode *AIProcess_GetFaceSkinnedNode(AIProcess *);
extern bool AIProcess_QFaceGenLoadPending(const AIProcess *);

struct MorphTable {
  struct Entry {
    const BSFixedString &key;
    float value;
    Entry *next;
  };
  unsigned flags, capacity, freeCount, lastFree;
  Entry *sentinel;
  void *allocator;
  Entry *entries;
};
class BGSChargenUtils;
struct ApplyMorph {
  BSFaceGenNiNode *&head;
  BGSChargenUtils *owner;
};
extern void BSTScatterTableBase_ForEachImpl(MorphTable *, const ApplyMorph &);
class BGSChargenUtils {
public:
  char eventSource[0x58];
  Actor &rTargetActor;
  TESNPC *pTargetNPC;
  char appearance[0x4e0 - 0x68];
  struct {
    void *allocator;
    MorphTable table;
  } MorphSliderDeltas;
  unsigned uiLastCharacterPreset;
  bool bNeedsCustomizationUpdate, bNeedsFaceUpdate, bNeedsBodyUpdate,
      bNeedsMorphUpdate, bNeedsFullUpdate;
  char textureHandles[0x540 - 0x519];
  void *spCustomizationData;
  void DoUpdate();
};
// src: PC_PDB_2019 0x140cb0ac0
void BGSChargenUtils::DoUpdate() {
  if (bNeedsFaceUpdate && bNeedsBodyUpdate)
    bNeedsFullUpdate = true;
  if (bNeedsFullUpdate) {
    Actor_Reset3D(&rTargetActor, false, 0, true, 0);
    {
      MorphTable &table = MorphSliderDeltas.table;
      MorphTable::Entry *entry = table.entries;
      if (entry) {
        unsigned left = table.capacity;
        while (left--) {
          if (entry->next) {
            BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
            entry->next = 0;
          }
          ++entry;
        }
      } else
        table.capacity = 0;
      table.lastFree = table.freeCount = table.capacity;
    }
    bNeedsCustomizationUpdate = false;
    bNeedsMorphUpdate = false;
  } else if (bNeedsFaceUpdate) {
    if (rTargetActor.CanScaleFaceBones()) {
      NiAVObject *root = rTargetActor.methods->Get3D(&rTargetActor);
      TESNPC_ScaleFaceBones(pTargetNPC, root, false);
    } else {
      Actor_Reset3D(&rTargetActor, false, 0, true, 0);
      {
        MorphTable &table = MorphSliderDeltas.table;
        MorphTable::Entry *entry = table.entries;
        if (entry) {
          unsigned left = table.capacity;
          while (left--) {
            if (entry->next) {
              BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
              entry->next = 0;
            }
            ++entry;
          }
        } else
          table.capacity = 0;
        table.lastFree = table.freeCount = table.capacity;
      }
      bNeedsCustomizationUpdate = false;
    }
    bNeedsMorphUpdate = false;
  } else if (bNeedsBodyUpdate) {
    Actor_Reset3D(&rTargetActor, false, 0, true, 12);
    {
      MorphTable &table = MorphSliderDeltas.table;
      MorphTable::Entry *entry = table.entries;
      if (entry) {
        unsigned left = table.capacity;
        while (left--) {
          if (entry->next) {
            BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
            entry->next = 0;
          }
          ++entry;
        }
      } else
        table.capacity = 0;
      table.lastFree = table.freeCount = table.capacity;
    }
    bNeedsCustomizationUpdate = false;
    bNeedsMorphUpdate = false;
  } else if (bNeedsMorphUpdate) {
    Actor &actor = rTargetActor;
    AIProcess *process = actor.currentProcess;
    BSFaceGenNiNode *phead = AIProcess_GetFaceSkinnedNode(process);
    ApplyMorph apply = {phead, this};
    BSTScatterTableBase_ForEachImpl(&MorphSliderDeltas.table, apply);
    {
      MorphTable &table = MorphSliderDeltas.table;
      MorphTable::Entry *entry = table.entries;
      if (entry) {
        unsigned left = table.capacity;
        while (left--) {
          if (entry->next) {
            BSTScatterTableKernel_NoOpFunctor(entry->key, entry->value);
            entry->next = 0;
          }
          ++entry;
        }
      } else
        table.capacity = 0;
      table.lastFree = table.freeCount = table.capacity;
    }
    bNeedsMorphUpdate = false;
  }
  if (bNeedsCustomizationUpdate &&
      (!rTargetActor.currentProcess ||
       !AIProcess_QFaceGenLoadPending(rTargetActor.currentProcess))) {
    RefHandle href = rTargetActor.GetHandle();
    BSFaceGenManager *manager = DAT_1458d0880;
    manager->BSFaceGenManager_QueueCustomizationTexturesForNPC(
        pTargetNPC, rTargetActor.methods->Get3D(&rTargetActor), true, false,
        AIProcess::SetFaceGenLoadPending, AIProcess::ClearFaceGenLoadPending,
        reinterpret_cast<void *>(size_t(href.value)), &spCustomizationData);
    bNeedsCustomizationUpdate = false;
  }
  bNeedsFullUpdate = false;
  bNeedsFaceUpdate = false;
  bNeedsBodyUpdate = false;
}
}   // namespace f4m_140cb0ac0

// @f4 0x140cb0e10
// BGSChargenUtils::ForceFullUpdate   chargenutils.cpp:2482
namespace f4m_140cb0e20 {
uint64_t Actor_Reset3D(uint64_t, uint32_t, uint32_t, uint8_t, uint32_t);

uint64_t BGSChargenUtils_ForceFullUpdate(uint64_t arg1)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x58);
    const uint64_t callResult1 = Actor_Reset3D(value1, 0, 0, 1, 0);
    return callResult1;
}
}   // namespace f4m_140cb0e20

// @f4 0x140cb0e70
// BGSChargenUtils::CreateUndoPoint   chargenutils.cpp:1763
namespace f4m_140cb0e80 {
void BGSChargenUtils_CreatePoint(void*, void*, uint32_t, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls BGSChargenUtils_CreatePoint).
void BGSChargenUtils_CreateUndoPoint(void* p0, uint32_t p1, uint32_t p2)
{
    BGSChargenUtils_CreatePoint(p0, (static_cast<char*>(p0) + 0x390), p1, p2);
}
}   // namespace f4m_140cb0e80

// @f4 0x140cb0e90
// BGSChargenUtils::Undo   chargenutils.cpp:1769
namespace f4m_140cb0ea0 {
void BGSChargenUtils_RestorePoint(void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls BGSChargenUtils_RestorePoint).
void BGSChargenUtils_Undo(void* p0)
{
    BGSChargenUtils_RestorePoint(p0, (static_cast<char*>(p0) + 0x390));
}
}   // namespace f4m_140cb0ea0

// @f4 0x140cb0eb0
// BGSChargenUtils::ClearSaveData   chargenutils.cpp:1775
namespace f4m_140cb0ec0 {
// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSChargenUtils_ClearSaveData(char* arg0)
{
    *reinterpret_cast<uint32_t*>((arg0 + 0x400)) = 0x8;
    *reinterpret_cast<uint32_t*>((arg0 + 0x40C)) = 0xFFFFFFFF;
    *reinterpret_cast<uint32_t*>((arg0 + 0x404)) = 0xFFFFFFFF;
    *reinterpret_cast<uint32_t*>((arg0 + 0x408)) = 0x0;
}
}   // namespace f4m_140cb0ec0

// @f4 0x140cb0ee0
// BGSChargenUtils::CreateSavePoint   chargenutils.cpp:1782
namespace f4m_140cb0ef0 {
void BGSChargenUtils_CreatePoint(void*, void*, uint32_t, uint32_t);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls BGSChargenUtils_CreatePoint).
void BGSChargenUtils_CreateSavePoint(void* p0, uint32_t p1, uint32_t p2)
{
    BGSChargenUtils_CreatePoint(p0, (static_cast<char*>(p0) + 0x400), p1, p2);
}
}   // namespace f4m_140cb0ef0

// @f4 0x140cb0f00
// BGSChargenUtils::Load   chargenutils.cpp:1788
namespace f4m_140cb0f10 {
void BGSChargenUtils_RestorePoint(void*, void*);

// src: reasoned name (a forwarding stub: it rearranges its arguments and tail-calls BGSChargenUtils_RestorePoint).
void BGSChargenUtils_Load(void* p0)
{
    BGSChargenUtils_RestorePoint(p0, (static_cast<char*>(p0) + 0x400));
}
}   // namespace f4m_140cb0f10

// @f4 0x140cb0f20
// BGSChargenUtils::RevertCharacter   chargenutils.cpp:1880
namespace f4m_140cb0f30 {
extern bool CopyNPCFaceDataToActor_f(void*, void*);

// src: REASONED dispatches the two referenced objects before setting the observed flag.
void DispatchAndSetFlagAt518(uint8_t* context) {
    CopyNPCFaceDataToActor_f(*reinterpret_cast<void**>(context + 0x58),
                  *reinterpret_cast<void**>(context + 0x68));
    context[0x518] = 1;
}
}   // namespace f4m_140cb0f30

// @f4 0x140cb1190
// BGSChargenUtils::CreatePoint   chargenutils.cpp:1803
namespace f4m_140cb11a0 {
struct NiPoint3 {
  float x, y, z;
  NiPoint3 &operator=(const NiPoint3 &rhs) {
    x = rhs.x;
    y = rhs.y;
    z = rhs.z;
    return *this;
  }
};
extern NiPoint3 NiPoint3_ZERO;
struct MorphTransform {
  NiPoint3 kPosition, kRotation, kScale;
  MorphTransform() {
    kPosition = NiPoint3_ZERO;
    kRotation = NiPoint3_ZERO;
    kScale = NiPoint3_ZERO;
  }
};
class Actor;
class TESNPC {
public:
  char appearance[0x278];
  struct {
    float thin, muscular, large;
  } weight;
  char customization[0x300 - 0x284];
  void *tintEntries;
};
class BGSChargenUtils {
public:
  enum UndoType { Weight, Bone, HairColor, Hair, FacialHair, Tint, SkinTone, Sliders };
  struct UndoData {
    struct Vec3 {
      float x, y, z;
    };
    struct Transform {
      Vec3 Pos, Rot;
      float Scale;
    };
    UndoType eType;
    unsigned uiTargetID;
    float fFeatureModifier;
    union {
      unsigned uiFeatureIndex;
      Vec3 kWeight;
      Transform kTransform;
    };
    struct {
      void *entries;
      unsigned capacity;
      unsigned allocatorState;
      unsigned count;
    } kTintEntries;
    char MorphSliderValues[48];
  };
  char eventSource[0x58];
  Actor &rTargetActor;
  TESNPC *pTargetNPC;

private:
  void CreatePoint(UndoData &, UndoType, unsigned);
};
struct PlayerCharacter {
  char playerState[0xd00];
  void *tintEntries;
};
extern Actor *TESObjectREFR_pPlayerRefr;
extern PlayerCharacter *pPlayer_f;
extern void BGSCharacterTint_Entries_CopyFrom(void *, void *);
extern void BGSCharacterTint_Entries_Clear(void *);
extern void TESNPC_GetFacialBoneRegionTransform(TESNPC const *self, unsigned int auiRegionID, void *arTransform);
extern unsigned int BGSChargenUtils_GetHairColorIndex(BGSChargenUtils const *self);
extern unsigned int BGSChargenUtils_GetHeadPartIndex(BGSChargenUtils const *self, int aeType);
extern unsigned int BGSChargenUtils_GetFacialRegionFromHeadPartType(BGSChargenUtils const *self, int aeType);
extern unsigned int BGSChargenUtils_GetSkinToneColorIndex(BGSChargenUtils const *self);
extern void TESNPC_CopyMorphSlidersTo(TESNPC const *self, void *arCopyTo);
// src: PC_PDB_2019 0x140cb11a0
void BGSChargenUtils::CreatePoint(UndoData &arData, UndoType aeType, unsigned auiTargetRegion) {
  arData.uiFeatureIndex = ~0u;
  arData.fFeatureModifier = 0;
  arData.eType = aeType;
  arData.uiTargetID = auiTargetRegion;
  switch (aeType) {
  case Weight: {
    const TESNPC *npc = pTargetNPC;
    arData.kWeight.x = npc->weight.thin;
    arData.kWeight.y = npc->weight.muscular;
    arData.kWeight.z = npc->weight.large;
    break;
  }
  case Bone: {
    MorphTransform ktransform;
    TESNPC_GetFacialBoneRegionTransform(pTargetNPC, auiTargetRegion, &ktransform);
    arData.uiTargetID = auiTargetRegion;
    arData.kTransform.Pos.x = ktransform.kPosition.x;
    arData.kTransform.Pos.y = ktransform.kPosition.y;
    arData.kTransform.Pos.z = ktransform.kPosition.z;
    arData.kTransform.Rot.x = ktransform.kRotation.x;
    arData.kTransform.Rot.y = ktransform.kRotation.y;
    arData.kTransform.Rot.z = ktransform.kRotation.z;
    arData.kTransform.Scale = ktransform.kScale.x;
    TESNPC_CopyMorphSlidersTo(pTargetNPC, arData.MorphSliderValues);
    break;
  }
  case HairColor:
    arData.uiFeatureIndex = BGSChargenUtils_GetHairColorIndex(this);
    break;
  case Hair:
    arData.uiFeatureIndex = BGSChargenUtils_GetHeadPartIndex(this, 3);
    break;
  case FacialHair:
    arData.uiFeatureIndex = BGSChargenUtils_GetHeadPartIndex(this, 4);
    break;
  case Tint: {
    void *entries = &rTargetActor == TESObjectREFR_pPlayerRefr ? pPlayer_f->tintEntries : pTargetNPC->tintEntries;
    if (entries)
      BGSCharacterTint_Entries_CopyFrom(&arData.kTintEntries, entries);
    else
      BGSCharacterTint_Entries_Clear(&arData.kTintEntries);
    break;
  }
  case SkinTone: {
    const unsigned region = BGSChargenUtils_GetFacialRegionFromHeadPartType(this, 2);
    if (arData.uiTargetID == region)
      arData.uiFeatureIndex = BGSChargenUtils_GetHeadPartIndex(this, 2);
    else
      arData.uiFeatureIndex = BGSChargenUtils_GetSkinToneColorIndex(this);
    break;
  }
  case Sliders:
    TESNPC_CopyMorphSlidersTo(pTargetNPC, arData.MorphSliderValues);
    break;
  }
}
}   // namespace f4m_140cb11a0

// @f4 0x140cb1410
// BGSChargenUtils::RestorePoint   chargenutils.cpp:1887
namespace f4m_140cb1420 {
struct Actor;

struct TESNPC {
    virtual void slot_00() = 0;
    virtual void slot_01() = 0;
    virtual void slot_02() = 0;
    virtual void slot_03() = 0;
    virtual void slot_04() = 0;
    virtual void slot_05() = 0;
    virtual void slot_06() = 0;
    virtual void slot_07() = 0;
    virtual void slot_08() = 0;
    virtual void slot_09() = 0;
    virtual void slot_0a() = 0;
    virtual void slot_0b() = 0;
    virtual void slot_0c() = 0;
    virtual void Notify(uint32_t flags) = 0;
};

struct Entry {
    virtual void slot_00() = 0;
    virtual void slot_01() = 0;
    virtual void slot_02() = 0;
    virtual void slot_03() = 0;
    virtual void slot_04() = 0;
    virtual int GetKind() = 0;
    uint64_t field_08;
    uint16_t index;
    uint8_t weight;
    uint8_t field_13;
    uint32_t field_14;
};

struct PaletteEntry : Entry {
    uint32_t color;
};

struct Entries {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
    struct iterator {
        Entry** p;
        iterator(Entry** ptr) : p(ptr) {}
        Entry* operator*() const { return *p; }
        iterator& operator++() { ++p; return *this; }
        bool operator!=(const iterator& o) const { return p != o.p; }
    };
    iterator begin() const { return iterator(base.size == 0 ? 0 : static_cast<Entry**>(allocator.data)); }
    iterator end() const { return iterator(base.size == 0 ? 0 : static_cast<Entry**>(allocator.data) + base.size); }
};

struct Manager {
    char pad[0x3228];
    BSSpinLock lock;
};

struct Transform {
    float values[9];
};

struct Vec3 {
    float x;
    float y;
    float z;
};

struct ScratchInner {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    const void* vtable;
    void* field_18;
    void* data;
};

struct Scratch {
    uint32_t field_00;
    uint32_t field_04;
    ScratchInner inner;
};

extern Manager* DAT_1458d0880;
extern Actor* TESObjectREFR_pPlayerRefr;
extern void* pPlayer_f;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern char DAT_143715828;

void TESNPC_SetMorphWeight(TESNPC* record, Vec3* values);
void TESNPC_SetFacialBoneRegionTransform(TESNPC* record, uint32_t id, Transform* transform);
void TESNPC_CopyMorphSlidersTo(TESNPC* record, Scratch* scratch);
bool BSContainer_CompareMaps(Scratch* scratch, void* data);
void TESNPC_CopyMorphSlidersFrom(TESNPC* record, void* data);
void BSTScatterTableBase_dtor_2(ScratchInner* object);
void TESNPC_FreeTintingData(TESNPC* record, uint32_t arg);
void PlayerCharacter_FreeTintingData(void* player);
void TESNPC_SetTintingData(TESNPC* record, uint32_t index, float weight, uint32_t color);
void PlayerCharacter_SetTintingData(void* player, uint32_t index, float weight, uint32_t color);

class BGSChargenUtils {
public:
    enum UndoType {
        kWeightType = 0,
        kTransformType = 1,
        kHairColorType = 2,
        kHeadPart3 = 3,
        kHeadPart4 = 4,
        kTintType = 5,
        kSkinToneType = 6,
        kMorphSlidersType = 7
    };

    struct UndoData {
        UndoType eType;
        uint32_t uiTargetID;
        float fFeatureModifier;
        union {
            Vec3 kWeight;
            float kTransform[7];
            uint32_t uiFeatureIndex;
        };
        Entries kTintEntries;
        char MorphSliderValues[0x30];
    };

    char pad_00[0x58];
    Actor& rTargetActor;
    TESNPC* pTargetNPC;
    char pad_68[0x514 - 0x68];
    uint8_t flag514;
    uint8_t flag515;
    uint8_t flag516;
    uint8_t flag517;
    uint8_t flag518;

    void RestorePoint(UndoData& arData);
};

void BGSChargenUtils_SetHairColor(BGSChargenUtils* handler, uint32_t value);
void BGSChargenUtils_SetHeadPart(BGSChargenUtils* handler, uint32_t kind, uint32_t value);
uint32_t BGSChargenUtils_GetFacialRegionFromHeadPartType(BGSChargenUtils* handler, uint32_t kind);
void BGSChargenUtils_SetSkinToneColorIndex(BGSChargenUtils* handler, uint32_t value);

void BGSChargenUtils::RestorePoint(BGSChargenUtils::UndoData& arData)
{
    switch (arData.eType) {
    case kWeightType: {
        Vec3 kweight;
        kweight.x = arData.kWeight.x;
        kweight.y = arData.kWeight.y;
        kweight.z = arData.kWeight.z;
        TESNPC_SetMorphWeight(pTargetNPC, &kweight);
        pTargetNPC->Notify(0x4000);
        flag516 = 1;
        break;
    }
    case kTransformType: {
        Transform ktransform;
        ktransform.values[7] = DAT_145c08da4;
        ktransform.values[8] = DAT_145c08da8;
        ktransform.values[0] = arData.kTransform[0];
        ktransform.values[1] = arData.kTransform[1];
        ktransform.values[2] = arData.kTransform[2];
        ktransform.values[3] = arData.kTransform[3];
        ktransform.values[4] = arData.kTransform[4];
        ktransform.values[5] = arData.kTransform[5];
        ktransform.values[6] = arData.kTransform[6];
        TESNPC_SetFacialBoneRegionTransform(pTargetNPC, arData.uiTargetID, &ktransform);
        Scratch compareMap;
        compareMap.inner.count = 0;
        compareMap.inner.field_08 = 0;
        compareMap.inner.field_0c = 0;
        compareMap.inner.data = 0;
        compareMap.inner.vtable = &DAT_143715828;
        TESNPC_CopyMorphSlidersTo(pTargetNPC, &compareMap);
        if (!BSContainer_CompareMaps(&compareMap, arData.MorphSliderValues)) {
            TESNPC_CopyMorphSlidersFrom(pTargetNPC, arData.MorphSliderValues);
            flag518 = 1;
        } else {
            flag515 = 1;
        }
        pTargetNPC->Notify(0x800);
        BSTScatterTableBase_dtor_2(&compareMap.inner);
        break;
    }
    case kHairColorType:
        BGSChargenUtils_SetHairColor(this, arData.uiFeatureIndex);
        break;
    case kHeadPart3:
        BGSChargenUtils_SetHeadPart(this, 3, arData.uiFeatureIndex);
        break;
    case kHeadPart4:
        BGSChargenUtils_SetHeadPart(this, 4, arData.uiFeatureIndex);
        break;
    case kTintType: {
        DAT_1458d0880->lock.Lock();
        TESNPC_FreeTintingData(pTargetNPC, 0);
        if (&rTargetActor == TESObjectREFR_pPlayerRefr) {
            PlayerCharacter_FreeTintingData(pPlayer_f);
        }
        uint32_t color = 0xFFFFFFFF;
        for (Entry* entry : arData.kTintEntries) {
            if (entry->GetKind() == 1) {
                color = static_cast<PaletteEntry*>(entry)->color;
            }
            TESNPC_SetTintingData(pTargetNPC, entry->index, entry->weight * 0.01f, color);
            if (&rTargetActor == TESObjectREFR_pPlayerRefr) {
                PlayerCharacter_SetTintingData(pPlayer_f, entry->index, entry->weight * 0.01f, color);
            }
        }
        DAT_1458d0880->lock.Unlock();
        pTargetNPC->Notify(0x800);
        flag514 = 1;
        break;
    }
    case kSkinToneType:
        if (arData.uiTargetID == BGSChargenUtils_GetFacialRegionFromHeadPartType(this, 2)) {
            BGSChargenUtils_SetHeadPart(this, 2, arData.uiFeatureIndex);
        } else {
            BGSChargenUtils_SetSkinToneColorIndex(this, arData.uiFeatureIndex);
        }
        break;
    case kMorphSlidersType:
        TESNPC_CopyMorphSlidersFrom(pTargetNPC, arData.MorphSliderValues);
        flag518 = 1;
        break;
    }
}
}   // namespace f4m_140cb1420

// @f4 0x140cb1830
// <lambda_4e3f47fa3b747ce768e021529a9ec3da>::operator()   aiprocess.h:1380
namespace f4m_140cb1840 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_4e3f47fa_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140cb1840

// @f4 0x140cb1860
// <lambda_ee98ac1f09bf759349161131b058e17e>::operator()   aiprocess.h:1395
namespace f4m_140cb1870 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_ee98ac1f_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140cb1870

// @f4 0x140cb18a0
// `anonymous namespace'::CopyNPCFaceData   chargenutils.cpp:171
namespace f4m_140cb18b0 {
void TESNPC_CopyMorphAndHeadDataFromNPC();
char* Actor_GetNPC(char*);
char* PlayerCharacter_FreeTintingData(char*, char*);
char* BGSCharacterTint_Entries_CopyFrom(char*, char*);
extern char* pPlayer_f;

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
char* CopyNPCFaceData_f(char* arg0)
{
    TESNPC_CopyMorphAndHeadDataFromNPC();
    char* value2 = pPlayer_f;
    char* result3 = Actor_GetNPC(value2);
    if (arg0 == result3) {
        char* value4 = *reinterpret_cast<char**>((arg0 + 0x300));
        char* value5 = pPlayer_f;
        if (value4 != 0) {
            char* value6 = *reinterpret_cast<char**>((value5 + 0xD00));
            return BGSCharacterTint_Entries_CopyFrom(value6, value4);
        }
        return PlayerCharacter_FreeTintingData(value5, value4);
    }
    return result3;
}
}   // namespace f4m_140cb18b0

// @f4 0x140cb1900
// `anonymous namespace'::CopyNPCFaceDataToActor   chargenutils.cpp:187
namespace f4m_140cb1910 {
uint64_t Actor_GetNPC(uint64_t);
uint64_t TESNPC_CopyMorphAndHeadDataFromNPC(uint64_t, uint64_t);
class DispatchInterface140cb1910_6c {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
class DispatchInterface140cb1910_7a {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual void ReservedSlot8() = 0;
    virtual void ReservedSlot9() = 0;
    virtual void ReservedSlot10() = 0;
    virtual void ReservedSlot11() = 0;
    virtual void ReservedSlot12() = 0;
    virtual uint64_t Invoke(uint32_t) = 0;
};
uint64_t PlayerCharacter_FreeTintingData(uint64_t, uint64_t);
uint64_t BGSCharacterTint_Entries_CopyFrom(uint64_t, uint64_t);

extern uint64_t pPlayer_f;

uint8_t CopyNPCFaceDataToActor_f(uint64_t arg1, uint64_t arg2)
{
    const uint64_t callResult131 = Actor_GetNPC(arg1);
    if (!(callResult131 == 0)) {
        if (!(arg2 == 0)) {
            TESNPC_CopyMorphAndHeadDataFromNPC(callResult131, arg2);
            const uint64_t value421 = pPlayer_f;
            const uint64_t callResult491 = Actor_GetNPC(value421);
            if (!(callResult131 != callResult491)) {
                const uint64_t value591 = *reinterpret_cast<const uint64_t*>(callResult131 + 0x300);
                const uint64_t value661 = pPlayer_f;
                if (!(value591 == 0)) {
                    const uint64_t value781 = *reinterpret_cast<const uint64_t*>(value661 + 0xd00);
                    BGSCharacterTint_Entries_CopyFrom(value781, value591);
                } else {
                    PlayerCharacter_FreeTintingData(value661, value591);
                }
            }
            const uint64_t value971 = *reinterpret_cast<const uint64_t*>(callResult131);
            reinterpret_cast<DispatchInterface140cb1910_6c*>(callResult131)->Invoke(0x800);
            const uint64_t value1111 = *reinterpret_cast<const uint64_t*>(callResult131);
            reinterpret_cast<DispatchInterface140cb1910_7a*>(callResult131)->Invoke(0x4000);
            return 1;
        } else {
            return 0;
        }
    } else {
        return 0;
    }
}
}   // namespace f4m_140cb1910

// @f4 0x140cb19a0
// `anonymous namespace'::ForceFullUpdateHelper   chargenutils.cpp:202
namespace f4m_140cb19b0 {
struct Object;
void Actor_Reset3D(Object* object, void* a, void* b, bool c, uint32_t d);

// Calls the worker with defaults.
void ForceFullUpdateHelper_f(Object* object)
{
    Actor_Reset3D(object, 0, 0, true, 0);
}
}   // namespace f4m_140cb19b0

// @f4 0x140cb19f0
// <lambda_c78a9c1095e4317b1ca664c2def4360d>::operator()   chargenutils.cpp:1091
namespace f4m_140cb1a00 {
// Facial bone region data used by the character generation face copy. // src: PDB 1.10.155
struct FacialBoneRegion
{
    void* pOwner;           // +0x00
    const void* pTransform; // +0x08
};

// Owner object holding the target actor. // src: PDB 1.10.155
struct RegionOwner
{
    char pad[0x60];
    void* pNpc;             // +0x60
};

// Source of the bone-region index. // src: PDB 1.10.155
struct RegionIndexSource
{
    char pad[0x88];
    int regionIndex;        // +0x88
};

// TESNPC::SetFacialBoneRegionTransform // src: PDB 1.10.155
void TESNPC_SetFacialBoneRegionTransform(void* pNpc, int regionIndex, const void* pTransform);

// ChargenUtils lambda operator() // src: PDB 1.10.155
__int64 lambda_c78a9c10_op_call(const FacialBoneRegion* apRegion, const RegionIndexSource* a2)
{
    const RegionOwner* owner = (const RegionOwner*)apRegion->pOwner;
    TESNPC_SetFacialBoneRegionTransform(owner->pNpc, a2->regionIndex, apRegion->pTransform);
    return 1;
}
}   // namespace f4m_140cb1a00

// @f4 0x140cb1a40
// <lambda_3a03efb2d092934cec915800a308ed76>::operator()   chargenutils.cpp:1104
namespace f4m_140cb1a50 {
struct Arg1;
struct Object;
struct Type2_0;
struct Type3_8;

struct Arg1
{
	char pad00[0x88];
	unsigned int u88;
};

struct Object
{
	Type2_0* p0;
	Type3_8* p8;
};

struct Type2_0
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	float f18;
	float f1c;
	float f20;
};

struct Type3_8
{
	char pad00[0x60];
	unsigned __int64 u60;
};

float BSRandom_FloatNeg1To1();
void TESNPC_SetFacialBoneRegionTransform(unsigned __int64, unsigned int, Type2_0*);

unsigned int lambda_3a03efb2_op_call(Object* apThis, Arg1* apArg1)
{
	float r0 = BSRandom_FloatNeg1To1();
	apThis->p0->f0 = r0;
	float r1 = BSRandom_FloatNeg1To1();
	apThis->p0->f4 = r1;
	float r2 = BSRandom_FloatNeg1To1();
	apThis->p0->f8 = r2;
	float r3 = BSRandom_FloatNeg1To1();
	apThis->p0->fc = r3;
	float r4 = BSRandom_FloatNeg1To1();
	apThis->p0->f10 = r4;
	float r5 = BSRandom_FloatNeg1To1();
	apThis->p0->f14 = r5;
	float r6 = BSRandom_FloatNeg1To1();
	apThis->p0->f20 = r6;
	apThis->p0->f1c = r6;
	apThis->p0->f18 = r6;
	TESNPC_SetFacialBoneRegionTransform(apThis->p8->u60, apArg1->u88, apThis->p0);
	return 1;
}
}   // namespace f4m_140cb1a50

// @f4 0x140cb1b00
// <lambda_842d50aa9fd21a895aa20985d6b99979>::operator()   chargenutils.cpp:2002
namespace f4m_140cb1b10 {
class TESForm;

class FormOrder
{
public:
    int BGSListForm_GetItemIndex(const TESForm* form) const;
};

// Orders two forms by their position in the referenced list; missing forms sort first.
struct FormOrderCompare
{
    const FormOrder* const* order;

    int lambda_842d50aa_op_call(const TESForm* first, const TESForm* second) const;
};

int FormOrderCompare::lambda_842d50aa_op_call(const TESForm* first, const TESForm* second) const
{
    int firstIndex = first ? (*order)->BGSListForm_GetItemIndex(first) : -2;
    int secondIndex = second ? (*order)->BGSListForm_GetItemIndex(second) : -2;
    if (firstIndex < secondIndex)
        return -1;
    return firstIndex > secondIndex;
}
}   // namespace f4m_140cb1b10

// @f4 0x140cb1ba0
// <lambda_ba2194f8561a8eee819b80408b6ca9f3>::operator()   chargenutils.cpp:2063
namespace f4m_140cb1bb0 {
// addr: 0x140cb1bb0
// src: public symbol name, PC_PDB_2019 0x140cb1bb0

class TESObjectREFR;
class TESRace;

class TESCondition_140cb1bb0
{
public:
    bool TESCondition_IsTrue(TESObjectREFR* apRef, TESObjectREFR* apTarget) const;
};

class BGSHeadPart_140cb1bb0
{
public:
    bool BGSHeadPart_IsPlayable();
    bool BGSHeadPart_GetIsValidForRace(TESRace* apRace) const;

private:
    char cPad0[0x70];

public:
    char cFlags;                        // 0x070
    int  iType;                         // 0x074

private:
    char cPad1[0x168 - 0x078];

public:
    TESCondition_140cb1bb0 kCondition;            // 0x168
};

bool BGSHeadPart_GetMustHeadPartBeUnique(int aiValue);

// One per-type list of head parts: an inline heap allocator followed by the element count.
struct HeadPartList_140cb1bb0
{
    BSTArrayHeapAllocator allocator;    // 0x00
    BSTArrayBase base;                  // 0x10
};

// The head part lists of one character, one list per head part type.
class ChargenHeadPartStore_140cb1bb0
{
public:
    char cPad0[0x58];
    TESObjectREFR* pRef;                // 0x058
    char cPad1[0x98 - 0x60];
    HeadPartList_140cb1bb0 kParts[25];            // 0x098
    char cPad2[0x519 - (0x98 + 25 * 0x18)];

    bool bTestConditions;               // 0x519
};

class Functor_140cb1bb0
{
public:
    int lambda_ba2194f8_op_call(BGSHeadPart_140cb1bb0* apPart);

private:
    TESRace*& m_race;                   // 0x00
    int& m_gender;                      // 0x08
    ChargenHeadPartStore_140cb1bb0* m_store;      // 0x10
    TESObjectREFR*& m_ref;              // 0x18
};

static inline bool AddPartX(HeadPartList_140cb1bb0& kList, BGSHeadPart_140cb1bb0* apPart)
{
    const uint32_t uiCapacity = kList.allocator.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kList.allocator);
    const uint32_t uiIndex = kList.base.AddUninitialized(kFunctor, uiCapacity, sizeof(BGSHeadPart_140cb1bb0*));
    if (uiIndex == (uint32_t)-1)
        return false;
    BGSHeadPart_140cb1bb0** ppSlot = reinterpret_cast<BGSHeadPart_140cb1bb0**>(kList.allocator.data) + uiIndex;
    if (ppSlot)
        *ppSlot = apPart;
    return true;
}

int Functor_140cb1bb0::lambda_ba2194f8_op_call(BGSHeadPart_140cb1bb0* apPart)
{
    int bResult = 1;
    if (BGSHeadPart_GetMustHeadPartBeUnique(apPart->iType) && apPart->BGSHeadPart_GetIsValidForRace(m_race))
    {
        bool bFits;
        if (!m_gender)
            bFits = !(((unsigned int)apPart->cFlags >> 2) & 1);
        else
            bFits = !(((unsigned int)apPart->cFlags >> 1) & 1);
        if (bFits && (!m_store->bTestConditions || (apPart->BGSHeadPart_IsPlayable() && apPart->kCondition.TESCondition_IsTrue(m_store->pRef, m_ref))))
        {
            HeadPartList_140cb1bb0& kList = m_store->kParts[apPart->iType];
            const uint32_t uiCapacity = kList.allocator.capacity;
            BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> kFunctor(&kList.allocator);
            const uint32_t uiIndex = kList.base.AddUninitialized(kFunctor, uiCapacity, sizeof(BGSHeadPart_140cb1bb0*));
            if (uiIndex != (uint32_t)-1)
            {
                BGSHeadPart_140cb1bb0** ppSlot = reinterpret_cast<BGSHeadPart_140cb1bb0**>(kList.allocator.data) + uiIndex;
                if (ppSlot)
                    *ppSlot = apPart;
            }
        }
    }
    return bResult;
}
}   // namespace f4m_140cb1bb0

// @f4 0x140cb1cb0
// <lambda_e31c5500fd32bcae62008a944175aa26>::operator()   chargenutils.cpp:2097
namespace f4m_140cb1cc0 {
// The axis-mapping lambda of the character generator: reads one axis from a string such as "x", "-Y" or "z".
struct lambda_e31c5500fd32bcae62008a944175aa26
{
    bool operator()(int* arAxes, int aeAxisEntry, const char* apStringToParse) const;
};

// True when the string exists and is not empty.
static __forceinline bool HasText(const char* apString)
{
    return apString && *apString;
}

// src: PC_PDB_2019 0x140cb1cc0
// Lower-case letters name the first three axes and upper-case the next three; a leading '-' flips the axis. Returns
// whether the axis read differs from the default for that entry. An absent or empty string leaves the default.
// Q14: the null-or-empty test goes through the inlined HasText helper and the empty case falls into the common
// return: written as one condition with an early return the compiler folds the return value instead of reading it.
bool lambda_e31c5500fd32bcae62008a944175aa26::operator()(int* arAxes, int aeAxisEntry, const char* apStringToParse) const
{
    bool bChanged = false;
    if (!HasText(apStringToParse))
    {
        arAxes[aeAxisEntry] = aeAxisEntry;
    }
    else
    {
        unsigned int iNegative = (*apStringToParse == '-') ? 1 : 0;
        char cAxis = apStringToParse[iNegative];
        int iAxis;
        if (cAxis > 'a')
            iAxis = (char)(cAxis - 'x');
        else
            iAxis = (char)(cAxis - 'X');
        if (aeAxisEntry >= 3)
            iAxis += 3;
        ++iAxis;
        if (iNegative == 1)
            iAxis = -iAxis;
        arAxes[aeAxisEntry] = iAxis;
        if (iAxis != aeAxisEntry + 1)
            bChanged = true;
    }
    return bChanged;
}
}   // namespace f4m_140cb1cc0

// @f4 0x140cb1fe0
// <lambda_8c000339343030f6fa64a6528ff556fe>::operator()   chargenutils.cpp:2235
namespace f4m_140cb1ff0 {
namespace BGSCharacterMorph
{
    struct Group
    {
        BSFixedString name;
    };

    struct Region
    {
        char pad00[0x30];
        BSFixedString groupName;
        int regionType;
        int headPartType;
        char pad40[0x48];
        unsigned int formID;
    };
}

struct HeadPart;
struct HeadPartList : BSTArrayHeapAllocator, BSTArrayBase
{
    bool empty() const { return size == 0; }
    HeadPart* const* begin() const
    {
        return empty() ? 0 : static_cast<HeadPart* const*>(data);
    }

    HeadPart* const* end() const
    {
        return empty() ? 0 : static_cast<HeadPart* const*>(data) + size;
    }
};

struct RaceChargenData
{
    char pad00[0x698];
    const HeadPartList* const* headParts[2];
};

struct ChargenNPC
{
    char pad00[0x1b8];
    const RaceChargenData* race;
};

struct NoOpPreviousValueFunctor {};

namespace BSCRC32
{
    void GenerateCRC(unsigned int& crc, unsigned int value, unsigned int seed);

    template <class T>
    inline unsigned int CRC(const T& val, unsigned int seed = 0)
    {
        unsigned int crc;
        GenerateCRC(crc, static_cast<unsigned int>(val), seed);
        return crc;
    }
}

template <class Key, class Value>
struct ChargenTable;

typedef ChargenTable<unsigned int, const BGSCharacterMorph::Group*> MorphGroupTable;
typedef ChargenTable<int, unsigned int> HeadPartTable;

struct RegionVisitor;
struct HeadPartVisitor;

extern "C"
{
    unsigned int BSFixedString_QLength(const BSFixedString* string);
    int TESActorBase_GetSex(ChargenNPC* npc);
    int lambda_00ea0c62_op_call(const HeadPartVisitor* visitor, HeadPart* part);
    bool BSTScatterTableKernel_SetAt(MorphGroupTable* table, void* entries, unsigned int crc,
                       const unsigned int& formID, const BGSCharacterMorph::Group* const& group,
                       NoOpPreviousValueFunctor& previous);
    void BSTScatterTableBase_Rehash(MorphGroupTable* table);
    bool BSTScatterTableKernel_SetAt_2(HeadPartTable* table, void* entries, unsigned int crc,
                       const int& type, const unsigned int& formID, NoOpPreviousValueFunctor& previous);
    void BSTScatterTableBase_Rehash_2(HeadPartTable* table);
}

template <class Key, class Value>
struct ChargenTable
{
    char pad00[0x20];
    void* entries;
};

struct ChargenState
{
    char pad00[0x60];
    ChargenNPC* npc;
    char pad68[0x1b8];
    MorphGroupTable morphGroupMap;
    char pad248[0x38];
    HeadPartTable headPartMap;
    char pad2a8[0x30];
    const BGSCharacterMorph::Group* const* morphGroups;
};

struct RegionVisitor
{
    const unsigned int& groupCount;
    ChargenState* state;
};

struct HeadPartVisitor
{
    const BGSCharacterMorph::Region*& region;
    ChargenState*& state;
};

inline void SetAtMorph(MorphGroupTable* table, const unsigned int& key, const BGSCharacterMorph::Group* const& val)
{
    const unsigned int crc = BSCRC32::CRC(key);
    NoOpPreviousValueFunctor prev;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, crc, key, val, prev))
        BSTScatterTableBase_Rehash(table);
}
inline void SetAtHeadPart(HeadPartTable* table, const int& key, const unsigned int& val)
{
    const unsigned int crc = BSCRC32::CRC(key);
    NoOpPreviousValueFunctor prev;
    while (!BSTScatterTableKernel_SetAt_2(table, table->entries, crc, key, val, prev))
        BSTScatterTableBase_Rehash_2(table);
}

// src: PC_PDB_2019 0x140cb1ff0
extern "C" int lambda_8c000339_op_call(RegionVisitor* visitor, const BGSCharacterMorph::Region* apRegion)
{
    if (BSFixedString_QLength(&apRegion->groupName) != 0)
    {
        unsigned int index = 0;
        const unsigned int count = visitor->groupCount;
        if (count != 0)
        {
            ChargenState* state = visitor->state;
            const BSStringPool::Entry* name = apRegion->groupName.pData;
            const BGSCharacterMorph::Group* const* groups = state->morphGroups;
            do
            {
                const BGSCharacterMorph::Group* pgroup = *groups;
                if (pgroup->name.pData == name)
                {
                    unsigned int formID = apRegion->formID;
                    SetAtMorph(&state->morphGroupMap, formID, pgroup);

                    break;
                }
                ++index;
                ++groups;
            } while (index < count);
        }
    }

    if (apRegion->regionType < 0x1a)
    {
        HeadPartVisitor headPartVisitor = {apRegion, visitor->state};
        ChargenNPC* npc = headPartVisitor.state->npc;
        const RaceChargenData* race = npc->race;
        const int sex = TESActorBase_GetSex(npc);
        const HeadPartList* const* headParts = race->headParts[sex];
        if (headParts && *headParts)
        {
            const HeadPartList& parts = **headParts;
            HeadPart* const* part = parts.begin();
            HeadPart* const* end = parts.end();
            for (; part != end; ++part)
            {
                if (lambda_00ea0c62_op_call(&headPartVisitor, *part) != 1)
                    break;
            }
        }
    }

    {
        const int etype = apRegion->headPartType;
        if (etype != 10)
        {
            unsigned int formID = apRegion->formID;
            SetAtHeadPart(&visitor->state->headPartMap, etype, formID);
        }
    }
    return 1;
}
}   // namespace f4m_140cb1ff0

// @f4 0x140cb2270
// <lambda_1d5dc46afba3009ada1fbeda454d01f6>::operator()   chargenutils.cpp:2380
namespace f4m_140cb2280 {
// src: reasoned name (ChargenUtils.cpp lambda operator() from the PC PDB; the lambda type cannot be spelled, so the placeholder is kept)

extern "C" void BSCRC32_GenerateCRC_2(unsigned int& crc, unsigned __int64 key, unsigned int seed);
struct ChargenArray { char pad00[0x0c]; unsigned int value; };
struct ChargenEntry { void* key; ChargenArray* value; ChargenEntry* next; };
struct ChargenMap {
    char pad00[0x0c]; unsigned int count; char pad10[8];
    ChargenEntry* end; char pad20[8]; ChargenEntry* table;
};
struct ChargenLambda { ChargenMap* owner; };
static inline ChargenEntry* Find_140cb2280(ChargenMap* owner, void* key, unsigned int& crc)
{
    BSCRC32_GenerateCRC_2(crc, (unsigned __int64)key, 0);
    ChargenEntry* found = 0;
    ChargenEntry* e = owner->table;
    if (e) {
        e += (crc & (owner->count - 1));
        if (e && e->next) {
            do {
                if (e->key == key) {
                    found = e;
                    break;
                }
                e = e->next;
                if (!e) break;
                if (e == owner->end) break;
            } while (e);
        }
    }
    return found;
}

int lambda_1d5dc46a_op_call(ChargenLambda const* self, ChargenArray* apArray1A, ChargenArray* apArray2A)
{
    int result = 0;
    ChargenArray* value1 = 0;
    ChargenArray* value2 = 0;
    unsigned int crc1;
    unsigned int crc2;
    ChargenEntry* f = Find_140cb2280(self->owner, apArray1A, crc1);
    if (f) value1 = f->value;
    f = Find_140cb2280(self->owner, apArray2A, crc2);
    if (f) value2 = f->value;

    if (value1 && value2) {
        unsigned int a = value1->value;
        unsigned int b = value2->value;
        if (a < b) result = -1;
        else if (a > b) result = 1;
    }
    return result;
}
}   // namespace f4m_140cb2280

// @f4 0x140cb23c0
// <lambda_00ea0c628715a48165ff6d3ea1d66342>::operator()   chargenutils.cpp:2252
namespace f4m_140cb23d0 {
// The record that provides the key and the value's identifier.  src: reasoned name
struct Inner {
    char pad00[0x38];
    int32_t key;            // +0x38
    char pad3c[0x4c];
    int32_t value;          // +0x88
};

// The record that provides the compared key.  src: reasoned name
struct Other {
    char pad00[0x18];
    int32_t key;            // +0x18
};

// The request parameters.  src: reasoned name
struct Params {
    Inner** inner;          // +0x00
    void**  owner;          // +0x08
};

// The context the request is stored into.  src: reasoned name
struct Ctx {
    char pad00[0x10];
    Other** other;          // +0x10
    char pad18[0x08];
    uint32_t count;         // +0x20
};

// The hash set the request is inserted into.  src: reasoned name
struct Container {
    char pad00[0x20];
    void* table;            // +0x20
};

extern "C" void BSCRC32_GenerateCRC(uint32_t* hash, int32_t value, int32_t seed);
extern "C" bool BSTScatterTableKernel_SetAt_3(void* self, void* table, uint32_t hash, int32_t* value,
                              void* keyOwner, void* inserted);
extern "C" void BSTScatterTableBase_Rehash_3(void* self);

// Hashes one 32-bit value with the shared hash routine.  src: reasoned name
static inline uint32_t Hash(int32_t value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, value, 0);
    return hash;
}

// Inserts the request's value into the context's hash set.  src: reasoned name
int lambda_00ea0c62_op_call(Params* params, Ctx* ctx)
{
    if (ctx->count <= 0u)
        goto fail;

    Inner* inner = *params->inner;
    Other* other = *ctx->other;
    if (other->key != inner->key)
        goto fail;

    Container* set = (Container*)((char*)*params->owner + 0x250);
    int32_t value = inner->value;
    uint32_t hash = Hash(value);

    uint8_t inserted;
    while (!BSTScatterTableKernel_SetAt_3(set, set->table, hash, &value, &ctx, &inserted))
        BSTScatterTableBase_Rehash_3(set);

    return 0;
fail:
    return 1;
}
}   // namespace f4m_140cb23d0

// @f4 0x140cb24d0
// <lambda_ff875f0bba46d35ac85192862765c119>::operator()   chargenutils.cpp:2448
namespace f4m_140cb24e0 {
extern "C" void* DAT_1458d0880;
extern "C" void BSFaceGenManager_ApplyCharGenMorphToHead(void* a, void* b, void* c, void* d, float e);

extern "C" int lambda_ff875f0b_op_call(void* self, void* arg2, float arg3)
{
    void* r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) + 8);
    void* rdx = *reinterpret_cast<void**>(self);
    rdx = *reinterpret_cast<void**>(rdx);
    r8 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(r8) + 0x60);
    BSFaceGenManager_ApplyCharGenMorphToHead(DAT_1458d0880, rdx, r8, arg2, arg3);
    return 1;
}
}   // namespace f4m_140cb24e0

// @f4 0x140cb2530
// <lambda_baecf9f4a96ef290c0566aff9971b37b>::operator()   chargenutils.cpp:2506
namespace f4m_140cb2540 {
extern char DAT_1438cc980;      // the memory manager
extern int DAT_1438cce00;       // its initialization state (2 = ready)
extern uint32_t DAT_143788d50;

void MemoryManager_UpdateInitState(void* manager, int* state) throw();

class Object_FUN_141ce68c0 {
public:
    static void* operator new(size_t size) throw() {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        return reinterpret_cast<MemoryManager*>(&DAT_1438cc980)->Allocate(size, 0, false);
    }

    Object_FUN_141ce68c0(uint32_t id, uint32_t a, bool b) throw();

    virtual void Slot0() throw();
    virtual void DeleteThis() throw();

    volatile long refCount;         // 0x08
    char pad0c[0x78 - 0xc];
};

struct Request_140cb2540 {
    int mode;
};

void lambda_baecf9f4_op_call(Request_140cb2540* request, Object_FUN_141ce68c0** out)
{
    Object_FUN_141ce68c0* object = new Object_FUN_141ce68c0(DAT_143788d50, 1, request->mode == 1);
    Object_FUN_141ce68c0* old = *out;
    if (old != object) {
        if (object)
            _InterlockedIncrement(&object->refCount);
        *out = object;
        if (old && _InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis();
    }
}
}   // namespace f4m_140cb2540

// @f4 0x140cb25e0
// <lambda_59ca4cf5907afcb9711ff679301d8896>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cb25f0 {
// Object whose first word keys the handle it owns.
struct HandleOwner
{
    uint32_t key;   // +0x00
};

// Opaque entry of the global handle store.
struct HandleEntry;

// The store keeps its entry table 0x200 bytes into the global object.
extern HandleEntry* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_2(void* table, void* entry, uint32_t key);

// Drops the handle held through the pointer to pointer when it is set.
bool lambda_59ca4cf5_op_call(HandleOwner* owner, void** handle)
{
    void* entry = *handle;
    if (entry)
    {
        BSResource_Streamer_RescheduleEntry_2((char*)DAT_1438ccfd8 + 0x200, entry, owner->key);
    }
    return false;
}
}   // namespace f4m_140cb25f0

// @f4 0x140cb2660
// <lambda_a5562af7ba43f30d5ad424f49bbea70f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140cb2670 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a5562af7_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140cb2670

// @f4 0x140cb2720
// <lambda_30ad0095dfb8a9b9eddeccc4f9141684>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cb2730 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_30ad0095_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140cb2730

// @f4 0x140cb2740
// <lambda_30ad0095dfb8a9b9eddeccc4f9141684>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cb2750 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_30ad0095(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140cb2750

// @f4 0x140cb2790
// <lambda_972f113a330ae7da93dacad24d53f97f>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140cb27a0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_972f113a_op_call(void* context, ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cb27a0

// @f4 0x140cb27e0
// <lambda_972f113a330ae7da93dacad24d53f97f>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140cb27f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_972f113a(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_140cb27f0

// @f4 0x140cb2880
// <lambda_c9d60f976d0847dc20be40a90ce4b43f>::operator()   aiprocess.h:1441
namespace f4m_140cb2890 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target** target;
};

void BSTArray_Add(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_c9d60f97_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140cb2890

// @f4 0x140cb28c0
// <lambda_2eb2466705c27b448a0854e5f08e590f>::operator()   aiprocess.h:1453
namespace f4m_140cb28d0 {
void BSTArray_Add_2(void* apArg1);

int lambda_2eb24667_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140cb28d0

// @f4 0x140cb29e0
// <lambda_00ef01cef188a1d6402347c97cb57fea>::operator()   aiprocess.h:1441
namespace f4m_140cb29f0 {
struct Form_140cb29f0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140cb29f0
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140cb29f0** form);

struct Functor_140cb29f0
{
    const uint8_t* formType;
    Collector_140cb29f0** collector;

    uint32_t operator()(Form_140cb29f0** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_00ef01ce_op_call(Functor_140cb29f0* self, Form_140cb29f0** form)
{
    return (*self)(form);
}
}   // namespace f4m_140cb29f0

// @f4 0x140cb2a10
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:415
namespace f4m_140cb2a20 {
// Texture entry cache: a lock-free-read, open-addressed table of resource entries keyed by ID.
// src: PC_PDB_2019 0x140cb2a20

extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct ResourceID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct TextureEntry;
struct TextureEntryCache;

extern TextureEntry DAT_1436f10c8;
extern uint32_t DAT_1438cce00;
extern unsigned char DAT_1438cc980[];

void MemoryManager_UpdateInitState(void* manager, uint32_t* initFence);
void* MemoryManager_Allocate(void* manager, size_t size, uint32_t alignment, bool aligned);
void* BSResource_DAP_Allocate(uint32_t size);
void BSResource_DAP_Deallocate(void* memory);
void BSResource_EntryBase_ctor(TextureEntry* entry, const ResourceID& id);
TextureEntry** BSResource_REntryCache_Search(const TextureEntryCache* cache, const ResourceID& id, const TextureEntry* tombstone);
TextureEntry* BSResource_REntryCache_Create(TextureEntryCache* cache, const ResourceID& id);
void BSResource_REntryCache_RemoveTombstones(TextureEntryCache* cache);

struct TextureEntry {
    ResourceID id;
    volatile long refCount;
    uint64_t cacheLink;
    uint64_t texture;
    uint64_t loadState;
    uint32_t flags;

    TextureEntry* Construct(const ResourceID& arID)
    {
        BSResource_EntryBase_ctor(this, arID);
        texture = 0;
        loadState = 0;
        flags = 0;
        return this;
    }
    void IncRef() { _InterlockedIncrement(&refCount); }
};

template <class T>
struct BSTAtomicValue {
    T value;

    T CompareExchange(T aNewValue, T aComparand)
    {
        return _InterlockedCompareExchange(&value, aNewValue, aComparand);
    }
    void Exchange(T aNewValue)
    {
        _mm_mfence();
        _InterlockedExchange(&value, aNewValue);
    }
    void Decrement() { _InterlockedDecrement(&value); }
};

inline void* MemoryAllocate(size_t size)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    return MemoryManager_Allocate(DAT_1438cc980, size, 0, false);
}

struct SpinWait {
    uint32_t uiCount;

    void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

inline void InsertEntry(TextureEntry** appTable, uint32_t auiSize, TextureEntry* apEntry)
{
    const uint32_t uiMask = auiSize - 1;
    uint32_t uiIndex = apEntry->id.uiFile & uiMask;
    uint32_t uiProbes = uiMask;
    do {
        if (!appTable[uiIndex]) {
            appTable[uiIndex] = apEntry;
            uiProbes = 1;
        } else {
            uiIndex = (uiIndex * 5 + 1) & uiMask;
        }
    } while (--uiProbes);
}

struct TextureEntryCache {
    BSTAtomicValue<volatile long> Ctrl;
    TextureEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

    void LockRead(SpinWait& arWait)
    {
        long iCurrent = Ctrl.value & 0x7fffffff;
        for (;;) {
            const long iPrevious = Ctrl.CompareExchange(iCurrent + 1, iCurrent);
            if (iPrevious == iCurrent)
                break;
            if (iPrevious < 0) {
                arWait.Wait();
                iCurrent = Ctrl.value;
            } else {
                iCurrent = iPrevious;
            }
            iCurrent &= 0x7fffffff;
        }
    }
    void UnlockRead()
    {
        _mm_mfence();
        Ctrl.Decrement();
    }
    bool TryUpgrade(SpinWait& arWait)
    {
        const bool bUpgraded = Ctrl.CompareExchange(static_cast<long>(0x80000000), 1) == 1;
        if (!bUpgraded) {
            Ctrl.Decrement();
            arWait.Wait();
            return false;
        }
        _mm_mfence();
        return true;
    }
    void UnlockWrite() { Ctrl.Exchange(0); }

    TextureEntry* BSResource_REntryCache_Acquire(const ResourceID& arID, void (&arFunctor)(const TextureEntry&));
};

TextureEntry* TextureEntryCache::BSResource_REntryCache_Acquire(const ResourceID& arID, void (&arFunctor)(const TextureEntry&))
{
    TextureEntry* pEntry = 0;
    SpinWait kWait = { 0 };
    do {
        LockRead(kWait);
        TextureEntry** ppEntry = BSResource_REntryCache_Search(this, arID, &DAT_1436f10c8);
        uint32_t uiTombstone = 0;
        if (ppEntry) {
            TextureEntry* pExisting = *ppEntry;
            uiTombstone = pExisting == &DAT_1436f10c8;
            if (!uiTombstone && pExisting) {
                pExisting->IncRef();
                pEntry = pExisting;
                UnlockRead();
                continue;
            }
            if (Active + 1 < MaxActive) {
                if (TryUpgrade(kWait)) {
                    pEntry = BSResource_REntryCache_Create(this, arID);
                    arFunctor(*pEntry);
                    if (TableSize > 32 && TombstoneCount > TableSize / 2) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertEntry(ppTable, TableSize, pEntry);
                    } else {
                        *ppEntry = pEntry;
                        TombstoneCount -= uiTombstone;
                    }
                    ++Active;
                    ++Misses;
                    UnlockWrite();
                }
                continue;
            }
        }
        if (TryUpgrade(kWait)) {
            const uint32_t uiNewSize = TableSize << 1;
            TextureEntry** ppNewTable = static_cast<TextureEntry**>(BSResource_DAP_Allocate(uiNewSize * sizeof(TextureEntry*)));
            memset(ppNewTable, 0, uiNewSize * sizeof(TextureEntry*));
            for (uint32_t i = 0; i < TableSize; ++i) {
                TextureEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1436f10c8)
                    InsertEntry(ppNewTable, uiNewSize, pOld);
            }
            void* pMemory = MemoryAllocate(sizeof(TextureEntry));
            pEntry = pMemory ? static_cast<TextureEntry*>(pMemory)->Construct(arID) : 0;
            arFunctor(*pEntry);
            InsertEntry(ppNewTable, uiNewSize, pEntry);
            BSResource_DAP_Deallocate(ppTable);
            TableSize = uiNewSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            const uint32_t uiMax = uiNewSize * 2 / 3;
            MaxActive = uiMax < 16 ? 16 : uiMax;
            ++Active;
            ++Misses;
            UnlockWrite();
        }
    } while (!pEntry);
    return pEntry;
}
}   // namespace f4m_140cb2a20

// @f4 0x140cb2da0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:415
namespace f4m_140cb2db0 {
extern "C" __declspec(dllimport) void __stdcall Sleep(uint32_t dwMilliseconds);

extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, uint32_t* apInitState);

public:
    void* Allocate(size_t auiSize, uint32_t auiAlign, bool abAligned);

    static __forceinline MemoryManager& Instance()
    {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return reinterpret_cast<MemoryManager&>(DAT_1438cc980);
    }
};

template <class T>
class BSTAtomicValue {
public:
    union {
        T Value;
        long lValue;
    };

    __forceinline uint32_t CompareExchange(T aExpected, T aDesired)
    {
        return static_cast<uint32_t>(_InterlockedCompareExchange(
            &lValue,
            static_cast<long>(aDesired),
            static_cast<long>(aExpected)));
    }

    __forceinline uint32_t Increment()
    {
        return static_cast<uint32_t>(_InterlockedIncrement(&lValue));
    }

    __forceinline uint32_t Decrement()
    {
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t DecrementRelease()
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedDecrement(&lValue));
    }

    __forceinline uint32_t ExchangeRelease(T aDesired)
    {
        _mm_mfence();
        return static_cast<uint32_t>(_InterlockedExchange(&lValue, static_cast<long>(aDesired)));
    }
};

struct BSTSmartPointerIntrusiveRefCount {};

template <class T, class RefManager = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
    T* pPtr;
};

template <class T>
class NiPointer {
public:
    T* m_pObject;
    __forceinline NiPointer() : m_pObject(0) {}
};

class NiTexture;
namespace BSTextureDB { struct DBTraits {}; }

namespace anon_140cb2db0 {
class CacheWrapper;
}

namespace BSResource {

class Stream;

struct ID {
    uint32_t uiFile;
    uint32_t uiExt;
    uint32_t uiDir;
};

struct DAP {
    static void* Allocate(uint32_t auiBytes);
    static void Deallocate(void* apPtr);
};

namespace SDirectory2 {
class Cursor;
bool Retrieve(Cursor& arCursor, BSTSmartPointer<Stream>& aspStream);
}

template <class TTraits>
class EntryDB {};

template <class TTraits, class TDB>
struct EntryDBTraits {
    struct CArgs {};
};

struct EntryBase {
    ID NameID;
    BSTAtomicValue<volatile uint32_t> Ctrl;
    BSTSmartPointer<Stream> pStream;
};

} // namespace BSResource

extern "C" void* BSResource_EntryBase_ctor(BSResource::EntryBase* apThis, const BSResource::ID& arID);
extern "C" void BSResource_REntryCache_RemoveTombstones(void* apThis);

namespace BSResource {

template <class TType, class TCArgs>
class Entry : public EntryBase {
public:
    Entry* pNext;
    TType Data;
    uint32_t UserFlags;

    __forceinline static Entry* AllocEntry(const ID& arID)
    {
        Entry* p = static_cast<Entry*>(MemoryManager::Instance().Allocate(sizeof(Entry), 0, false));
        if (p) {
            BSResource_EntryBase_ctor(p, arID);
            p->pNext = 0;
            p->Data.m_pObject = 0;
            p->UserFlags = 0;
            return p;
        }
        return 0;
    }
};

template <class TType, class TCArgs, class TAlloc, uint32_t N>
struct EntryCacheTraits {
    typedef Entry<TType, TCArgs> TEntry;
};

template <class TTraits>
class REntryCache {
public:
    typedef typename TTraits::TEntry TEntry;

    BSTAtomicValue<volatile uint32_t> Ctrl;
    TEntry** ppTable;
    uint32_t TableSize;
    uint32_t TombstoneCount;
    uint32_t Active;
    uint32_t MaxActive;
    uint32_t Misses;

private:
    friend class anon_140cb2db0::CacheWrapper;
    TEntry** Search(const ID& arID, const TEntry* const apSentinel) const;

public:
    TEntry* Create(const ID& arID);
};

} // namespace BSResource

typedef BSResource::EntryCacheTraits<
    NiPointer<NiTexture>,
    BSResource::EntryDBTraits<BSTextureDB::DBTraits, BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,
    BSResource::DAP,
    64> CacheTraits_140cb2db0;

extern "C" CacheTraits_140cb2db0::TEntry DAT_1436f10c8;

namespace anon_140cb2db0 {

struct RetrieveLambda {
    BSResource::SDirectory2::Cursor** ppCursor;

    __forceinline void operator()(CacheTraits_140cb2db0::TEntry* apEntry) const
    {
        BSResource::SDirectory2::Retrieve(**ppCursor, apEntry->pStream);
    }
};

struct SpinBackoff {
    uint32_t uiCount;
    __forceinline SpinBackoff() : uiCount(0) {}
    __forceinline void Wait()
    {
        if (uiCount < 10000) {
            ++uiCount;
            Sleep(0);
        } else {
            Sleep(1);
        }
    }
};

static __forceinline void InsertFresh(CacheTraits_140cb2db0::TEntry** appTable, uint32_t auiTableSize, CacheTraits_140cb2db0::TEntry* apEntry)
{
    uint32_t mask = auiTableSize - 1;
    uint32_t idx = mask;
    idx &= (&apEntry->NameID.uiFile)[0];
    uint32_t rem = mask;
    do {
        if (appTable[idx] == 0) {
            appTable[idx] = apEntry;
            rem = 1;
        } else {
            idx = (idx * 5 + 1) & mask;
        }
    } while (--rem != 0);
}

class CacheWrapper : public BSResource::REntryCache<CacheTraits_140cb2db0> {
public:
    __forceinline bool CompareUpgrade()
    {
        return Ctrl.CompareExchange(1, 0x80000000U) == 1;
    }

    TEntry* AcquireImpl(const BSResource::ID& arID, const RetrieveLambda& arFunctor);
};

// src: PC_PDB_2019 0x140cb2db0
CacheWrapper::TEntry* CacheWrapper::AcquireImpl(
    const BSResource::ID& arID,
    const RetrieveLambda& arFunctor)
{
    TEntry* pResult = 0;
    SpinBackoff spinCount;
    do {
        uint32_t expected = Ctrl.Value & 0x7fffffffU;
        uint32_t prev = Ctrl.CompareExchange(expected, expected + 1);
        while (prev != expected) {
            if (static_cast<int32_t>(prev) < 0) {
                spinCount.Wait();
                expected = Ctrl.Value;
            } else {
                expected = prev;
            }
            expected &= 0x7fffffffU;
            prev = Ctrl.CompareExchange(expected, expected + 1);
        }

        TEntry** ppSlot = Search(arID, &DAT_1436f10c8);
        if (ppSlot) {
            TEntry* pFound = *ppSlot;
            uint32_t isTombstone = (pFound == &DAT_1436f10c8);
            if (!isTombstone && pFound) {
                pFound->Ctrl.Increment();
                pResult = pFound;
                Ctrl.DecrementRelease();
                continue;
            }
            if (Active + 1 < MaxActive) {
                bool bUpgraded = CompareUpgrade();
                if (!bUpgraded) {
                    Ctrl.Decrement();
                    spinCount.Wait();
                } else {
                    _mm_mfence();
                    pResult = Create(arID);
                    arFunctor(pResult);
                    if (TableSize > 0x20 && TombstoneCount > (TableSize >> 1)) {
                        BSResource_REntryCache_RemoveTombstones(this);
                        InsertFresh(ppTable, TableSize, pResult);
                        ++Active;
                        ++Misses;
                    } else {
                        *ppSlot = pResult;
                        TombstoneCount -= isTombstone;
                        ++Active;
                        ++Misses;
                    }
                    Ctrl.ExchangeRelease(0);
                }
                continue;
            }
        }

        bool bUpgraded = CompareUpgrade();
        if (!bUpgraded) {
            Ctrl.Decrement();
            spinCount.Wait();
        } else {
            _mm_mfence();
            uint32_t newSize = TableSize << 1;
            TEntry** ppNewTable = static_cast<TEntry**>(BSResource::DAP::Allocate(newSize * 8));
            memset(ppNewTable, 0, static_cast<size_t>(newSize) * 8);
            for (uint32_t i = 0; i < TableSize; ++i) {
                TEntry* pOld = ppTable[i];
                if (pOld && pOld != &DAT_1436f10c8) {
                    InsertFresh(ppNewTable, newSize, pOld);
                }
            }
            pResult = TEntry::AllocEntry(arID);
            arFunctor(pResult);
            InsertFresh(ppNewTable, newSize, pResult);
            BSResource::DAP::Deallocate(ppTable);
            TableSize = newSize;
            ppTable = ppNewTable;
            TombstoneCount = 0;
            uint32_t newMax = (newSize * 2) / 3;
            if (newMax < 16) {
                newMax = 16;
            }
            ++Active;
            ++Misses;
            MaxActive = newMax;
            Ctrl.ExchangeRelease(0);
        }
    } while (!pResult);

    return pResult;
}

} // namespace anon_140cb2db0
}   // namespace f4m_140cb2db0

// @f4 0x140cb3150
// BSTArray<BGSHeadPart *,BSTArrayHeapAllocator>::Add<std::nullptr_t>   bstarray.inl:629
namespace f4m_140cb3160 {
// Append one uninitialised pair-sized element to an engine array and clear it.
// src: reasoned name (engine array append idiom, measured at 0x141041bd0).
struct PairArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

uint32_t BSTArray_Add_3(PairArray* array) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        void** slot = static_cast<void**>(array->allocator.data) + index;
        if (slot) {
            *slot = 0;
        }
    }
    return index;
}
}   // namespace f4m_140cb3160

// @f4 0x140cb31b0
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::Add<BGSCharacterTint::Template::Entry *>   bstarray.inl:629
namespace f4m_140cb31c0 {
// An array of pointers grown on demand: the element count lives in its base.
class PointerArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Appends the pointer, growing the block when it is full, and returns its index.
uint32_t BSTArray_Add_4(PointerArray* array, void* value)
{
    const uint32_t available = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->base.AddUninitialized(allocator, available, sizeof(void*));
    if (index != uint32_t(-1))
        new (static_cast<void**>(array->data) + index) void*(value);
    return index;
}
}   // namespace f4m_140cb31c0

// @f4 0x140cb3210
// ArrayPartitionRecursive<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,<lambda_1d5dc46afba3009ada1fbeda454d01f6>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140cb3220 {
class PipboyObject;

namespace {
struct ItemEntrySorter {};
}

extern int lambda_1d5dc46a_op_call(const void* self, PipboyObject* apP0, PipboyObject* apP1);

template <class T, class A>
class BSTArray : public A, public BSTArrayBase {
public:
    T* QBuffer() { return static_cast<T*>(this->data); }
    T& operator[](unsigned index) { return QBuffer()[index]; }
};

template <class T, class F, class A>
unsigned ArrayPartitionRecursive(BSTArray<T,A>&, const F&, unsigned, unsigned);

typedef PipboyObject* ItemPtr;
typedef ItemEntrySorter ItemOrder;

template <>
// src: PC_PDB_2019 0x140c14d10
unsigned ArrayPartitionRecursive<ItemPtr, ItemOrder, BSTArrayHeapAllocator>(
    BSTArray<ItemPtr,BSTArrayHeapAllocator>& arArray, const ItemOrder& arFunctor,
    unsigned aiLowIndex, unsigned aiHighIndex)
{
    unsigned left = aiLowIndex;
    const ItemPtr& pivot = arArray[aiLowIndex];
    unsigned last = aiHighIndex;
    while (left < last) {
        while (left < last && lambda_1d5dc46a_op_call(&arFunctor, arArray[last], pivot) > 0)
            --last;
        while (left < last && lambda_1d5dc46a_op_call(&arFunctor, arArray[left], pivot) <= 0)
            ++left;
        if (left < last) {
            ItemPtr* buffer = arArray.QBuffer();
            ItemPtr* lower = buffer + left;
            ItemPtr* upper = buffer + last;
            ItemPtr temp = *lower;
            *lower = *upper;
            *upper = temp;
        }
    }
    ItemPtr& first = arArray[aiLowIndex];
    ItemPtr& end = arArray[last];
    ItemPtr temp = first;
    first = end;
    end = temp;
    return last;
}
}   // namespace f4m_140cb3220

// @f4 0x140cb3300
// ArrayPartitionRecursive<BGSColorForm *,<lambda_842d50aa9fd21a895aa20985d6b99979>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140cb3310 {
// src: PC_PDB_2019 0x140cb3310

class TESForm {
public:
	void* vfptr;
};

class BGSColorForm : public TESForm {
};

class BGSListForm {
public:
	int GetItemIndex(const TESForm* apForm) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct ColorListOrderFunctor {
	BGSListForm*& rpList;

	int GetIndex(const BGSColorForm* apColor) const
	{
		if (apColor)
			return rpList->GetItemIndex(apColor);
		return -2;
	}

	int operator()(BGSColorForm* apLeft, BGSColorForm* apRight) const
	{
		int iLeft = GetIndex(apLeft);
		int iRight = GetIndex(apRight);
		if (iLeft < iRight)
			return -1;
		return iLeft > iRight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSColorForm*, ColorListOrderFunctor, BSTArrayHeapAllocator>(BSTArray<BGSColorForm*, BSTArrayHeapAllocator>&, const ColorListOrderFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140cb3310

// @f4 0x140cb3480
// ArrayPartitionRecursive<BGSHeadPart *,<lambda_842d50aa9fd21a895aa20985d6b99979>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140cb3490 {
// src: PC_PDB_2019 0x140cb3490

class TESForm {
public:
	void* vfptr;
};

class BGSHeadPart : public TESForm {
};

class BGSListForm {
public:
	int GetItemIndex(const TESForm* apForm) const;
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
	T& operator[](uint32_t aiIndex) { T* pData = static_cast<T*>(Allocator::data); return pData[aiIndex]; }
};

struct HeadPartListOrderFunctor {
	BGSListForm*& rpList;

	int GetIndex(const BGSHeadPart* apHeadPart) const
	{
		if (apHeadPart)
			return rpList->GetItemIndex(apHeadPart);
		return -2;
	}

	int operator()(BGSHeadPart* apLeft, BGSHeadPart* apRight) const
	{
		int iLeft = GetIndex(apLeft);
		int iRight = GetIndex(apRight);
		if (iLeft < iRight)
			return -1;
		return iLeft > iRight;
	}
};

template <class T, class Functor, class Allocator>
unsigned int ArrayPartitionRecursive(BSTArray<T, Allocator>& arArray, const Functor& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
	unsigned int uiLow = aiLowIndex;
	unsigned int uiHigh = aiHighIndex;
	T& kPivot = arArray[aiLowIndex];

	while (uiLow < uiHigh) {
		while (uiLow < uiHigh && arFunctor(arArray[uiHigh], kPivot) > 0)
			--uiHigh;
		while (uiLow < uiHigh && arFunctor(arArray[uiLow], kPivot) <= 0)
			++uiLow;
		if (uiLow < uiHigh) {
			T& kLeft = arArray[uiLow];
			T& kRight = arArray[uiHigh];
			T kTemp = kLeft;
			kLeft = kRight;
			kRight = kTemp;
		}
	}
	T& kFirst = arArray[aiLowIndex];
	T& kLast = arArray[uiHigh];
	T kTemp = kFirst;
	kFirst = kLast;
	kLast = kTemp;
	return uiHigh;
}

template unsigned int ArrayPartitionRecursive<BGSHeadPart*, HeadPartListOrderFunctor, BSTArrayHeapAllocator>(BSTArray<BGSHeadPart*, BSTArrayHeapAllocator>&, const HeadPartListOrderFunctor&, unsigned int, unsigned int);
}   // namespace f4m_140cb3490

// @f4 0x140cb3600
// ArrayPartitionRecursive<BGSCharacterTint::Template::Group const *,<lambda_4fa838c3b7a5cf3be7e2c5621433e8fb>,BSTArrayHeapAllocator>   bstarrayalg.inl:49
namespace f4m_140cb3610 {
struct Item_140cb3610 {
    uint8_t pad00[0xc];
    uint32_t key;               // 0x0c
};

struct ItemArray_140cb3610 {
    Item_140cb3610** data;
    uint32_t capacity;
    uint32_t size;
};

struct ItemCompare_140cb3610 {
    int operator()(const Item_140cb3610* a, const Item_140cb3610* b) const
    {
        if (a->key < b->key)
            return -1;
        if (a->key > b->key)
            return 1;
        return 0;
    }
};

template <class T>
inline void Swap_140cb3610(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

// Quicksort partition step around the item at `lo`; returns the pivot's final index.
uint32_t ArrayPartitionRecursive_f(ItemArray_140cb3610& items, ItemCompare_140cb3610 compare, uint32_t lo, uint32_t hi)
{
    uint64_t first = lo;
    Item_140cb3610*& pivot = items.data[first];
    while (lo < hi) {
        while (lo < hi && compare(items.data[hi], pivot) > 0)
            --hi;
        while (lo < hi && compare(items.data[lo], pivot) <= 0)
            ++lo;
        if (lo < hi)
            Swap_140cb3610(items.data[lo], items.data[hi]);
    }
    Item_140cb3610** a = &items.data[first];
    Item_140cb3610** b = &items.data[hi];
    Item_140cb3610* tmp = *a;
    *a = *b;
    *b = tmp;
    return hi;
}
}   // namespace f4m_140cb3610

// @f4 0x140cb36d0
// ArrayQuickSortRecursive<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,<lambda_1d5dc46afba3009ada1fbeda454d01f6>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140cb36e0 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_2(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_f(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140cb36e0

// @f4 0x140cb3760
// ArrayQuickSortRecursive<BGSColorForm *,<lambda_842d50aa9fd21a895aa20985d6b99979>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140cb3770 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_3(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_2(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_3(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_2(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140cb3770

// @f4 0x140cb37f0
// ArrayQuickSortRecursive<BGSHeadPart *,<lambda_842d50aa9fd21a895aa20985d6b99979>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140cb3800 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_4(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_3(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_4(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_3(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140cb3800

// @f4 0x140cb3880
// ArrayQuickSortRecursive<BGSCharacterTint::Template::Group const *,<lambda_4fa838c3b7a5cf3be7e2c5621433e8fb>,BSTArrayHeapAllocator>   bstarrayalg.inl:75
namespace f4m_140cb3890 {
struct SortedRange {
    char pad[0x10];
    unsigned int count;
};

unsigned int ArrayPartitionRecursive_f(SortedRange* range, void* items, unsigned int low, unsigned int high);

void ArrayQuickSortRecursive_4(SortedRange* range, void* items, unsigned int low, unsigned int high)
{
    while (low < high) {
        unsigned int split = ArrayPartitionRecursive_f(range, items, low, high);
        if (split != 0) {
            ArrayQuickSortRecursive_4(range, items, low, split - 1);
        }
        if (split >= range->count - 1) {
            break;
        }
        low = split + 1;
    }
}
}   // namespace f4m_140cb3890

// @f4 0x140cb3910
// BSCRC32::CRC<BGSCharacterMorph::Group const *>   bscrc32.h:107
namespace f4m_140cb3920 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140cb3920

// @f4 0x140cb3930
// BSCRC32::CRC<BGSCharacterMorph::Group const *>   bscrc32.h:96
namespace f4m_140cb3940 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_2(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140cb3940

// @f4 0x140cb3950
// BSCRC32::CRC<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *>   bscrc32.h:107
namespace f4m_140cb3960 {
extern "C" {
void BSCRC32_GenerateCRC_2(uint32_t* out, uint64_t value, uint32_t seed);
}

// BSCRC32_CRC_3: hash a 64-bit value with the supplied seed.
uint32_t BSCRC32_CRC_3(uint64_t* value, uint32_t seed)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *value, seed);
    return hash;
}
}   // namespace f4m_140cb3960

// @f4 0x140cb3970
// BSCRC32::CRC<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *>   bscrc32.h:96
namespace f4m_140cb3980 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSCRC32_CRC_4(Key** key, int flags, Context* context)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, flags);
    return handle.value;
}
}   // namespace f4m_140cb3980

// @f4 0x140cb3990
// ClearArray<BGSCharacterTint::Template::Entry const ,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140cb39a0 {
// ClearArray_f: deletes every item an array points to; then, when the array has a buffer, empties it and, when asked,
// also gives the buffer back. The items are a private polymorphic stand-in; the array uses the shared include/ types.

class Item
{
public:
    virtual ~Item();
};

struct ItemArray
{
    Item** begin() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }

    void ClearArray_f(bool release);

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void ItemArray::ClearArray_f(bool release)
{
    for (Item* item : *this)
        delete item;
    if (allocator.data)
    {
        if (release)
            allocator.Deallocate();
        base.size = 0;
    }
}
}   // namespace f4m_140cb39a0

// @f4 0x140cb3a20
// ClearArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>,BSTArrayHeapAllocator>   bstarrayalg.h:137
namespace f4m_140cb3a30 {
void BSTArray_ForEach(char*, uint64_t*);
void BSTArrayHeapAllocator_Deallocate(char*);

// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void ClearArray_2(char* arg0, uint8_t arg1)
{
    uint64_t out1;
    BSTArray_ForEach(arg0, &out1);
    char* value2 = *reinterpret_cast<char**>(arg0);
    if (value2 != 0) {
        if (arg1 != 0) {
            BSTArrayHeapAllocator_Deallocate(arg0);
        }
        *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = 0;
    }
}
}   // namespace f4m_140cb3a30

// @f4 0x140cb3dd0
// Find<BGSColorForm *,ArrayEqualFunctor<BGSColorForm *,BGSColorForm *>,BSTArrayHeapAllocator,BGSColorForm *>   bstarrayalg.h:197
namespace f4m_140cb3de0 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_f(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3de0

// @f4 0x140cb3e20
// Find<BGSColorForm *,ArrayEqualFunctor<BGSColorForm *,BGSColorForm const *>,BSTArrayHeapAllocator,BGSColorForm const *>   bstarrayalg.h:197
namespace f4m_140cb3e30 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_2(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3e30

// @f4 0x140cb3e70
// Find<BGSColorForm *,BSTArrayHeapAllocator,BGSColorForm *>   bstarrayalg.h:220
namespace f4m_140cb3e80 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_3(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3e80

// @f4 0x140cb3ec0
// Find<BGSColorForm *,BSTArrayHeapAllocator,BGSColorForm const *>   bstarrayalg.h:220
namespace f4m_140cb3ed0 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_4(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3ed0

// @f4 0x140cb3f10
// Find<BGSCharacterTint::Template::Group const *,ArrayEqualFunctor<BGSCharacterTint::Template::Group const *,BGSCharacterTint::Template::Group const *>,BSTArrayHeapAllocator,BGSCharacterTint::Template::   bstarrayalg.h:197
namespace f4m_140cb3f20 {
struct BSTPointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

int32_t Find_5(BSTPointerArray* array, void* const* key, uint32_t startIndex) {
    int32_t index = -1;
    for (uint32_t i = startIndex; i < array->base.size && index == -1; ++i) {
        if (static_cast<void**>(array->allocator.data)[i] == *key) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3f20

// @f4 0x140cb3f60
// Find<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator,BGSCharacterTint::Template::Group const *>   bstarrayalg.h:220
namespace f4m_140cb3f70 {
struct PointerArray {
    void** elements;
    uint32_t capacity;
    uint32_t field_c;
    uint32_t size;
};
int32_t Find_6(PointerArray* array, void* const& item)
{
    int32_t index = -1;
    for (uint32_t i = 0; i < array->size && index == -1; ++i) {
        if (array->elements[i] == item) {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140cb3f70

// @f4 0x140cb3fb0
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Entry const > >   bstarray.h:676
namespace f4m_140cb3fc0 {
class Item
{
public:
    virtual void unknown000(int value);
};

class ItemArray
{
public:
    bool empty() const { return count == 0; }
    Item** begin() const { return empty() ? 0 : data; }
    Item** end() const { return empty() ? 0 : data + count; }

    uint32_t BSTArray_ForEach_2();

    Item** data;
    uint8_t unknown010[0x8];
    uint32_t count;
};

uint32_t ItemArray::BSTArray_ForEach_2()
{
    for (Item* item : *this)
    {
        if (item != 0)
            item->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140cb3fc0

// @f4 0x140cb4010
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const *   bstarray.h:676
namespace f4m_140cb4020 {
class MemoryManager;
extern MemoryManager DAT_1438cc980;  // the MemoryManager singleton
extern unsigned int DAT_1438cce00;   // its initialisation state (2 = ready)

class MemoryManager
{
public:
	static MemoryManager& GetSingleton()
	{
		if (DAT_1438cce00 != 2)
			UpdateInitState((char*)&DAT_1438cc980, &DAT_1438cce00);
		return DAT_1438cc980;
	}
	void Deallocate(void* apMemory, bool abAligned);

protected:
	static void UpdateInitState(char* apManager, unsigned int* apState);
};

namespace BSContainer
{
	enum ForEachResult
	{
		Stop = 0,
		Continue = 1
	};

	template <class T> struct ArrayElementDeleter
	{
		__forceinline ForEachResult operator()(T*& arpElement)
		{
			delete arpElement;
			return Continue;
		}
	};
}

// BSTArrayBase::~BSTArrayBase and BSTArrayHeapAllocator::~BSTArrayHeapAllocator, called by placeholder as BSTArray.h asks.
void BSTArrayBase_dtor(BSTArrayBase* apBase);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* apAllocator);

template <class T, class Allocator> class BSTArray : public Allocator, public BSTArrayBase
{
public:
	struct iterator
	{
		T* p;
		iterator(T* ap) : p(ap) {}
		bool operator!=(const iterator& o) const { return p != o.p; }
		iterator& operator++() { ++p; return *this; }
		T& operator*() const { return *p; }
	};

	static void operator delete(void* apMemory) { MemoryManager::GetSingleton().Deallocate(apMemory, false); }

	~BSTArray()
	{
		if (this->data)
		{
			this->Deallocate();
			this->size = 0;
		}
		BSTArrayBase_dtor(this);
		BSTArrayHeapAllocator_dtor(this);
	}

	iterator begin() { return !this->size ? 0 : (T*)this->data; }
	iterator end() { return !this->size ? 0 : (T*)this->data + this->size; }

	template <class F> BSContainer::ForEachResult ForEach(F& functor)
	{
		for (auto& element : *this)
		{
			if (functor(element) == BSContainer::Stop)
				return BSContainer::Stop;
		}
		return BSContainer::Continue;
	}
};

namespace BGSCharacterTint { class Template { public: class Entry; }; }

// src: PC_PDB_2019 0x140cb4020
template BSContainer::ForEachResult BSTArray<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>::ForEach<BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> > >(BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const*, BSTArrayHeapAllocator> >& functor);
}   // namespace f4m_140cb4020

// @f4 0x140cb40d0
// BSTArray<BGSCharacterTint::Template::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_00ea0c628715a48165ff6d3ea1d66342> >   bstarray.h:712
namespace f4m_140cb40e0 {
struct Item;
struct Context;

uint32_t lambda_00ea0c62_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_3(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_00ea0c62_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140cb40e0

// @f4 0x140cb4140
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::ForEach<<lambda_3a03efb2d092934cec915800a308ed76> >   bstarray.h:700
namespace f4m_140cb4150 {
struct Item;
struct Context;

uint32_t lambda_3a03efb2_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_4(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_3a03efb2_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140cb4150

// @f4 0x140cb41b0
// BSTArray<BGSCharacterMorph::Group *,BSTArrayHeapAllocator>::ForEach<<lambda_5214f09a63670a28d3049fe4f54db03c> >   bstarray.h:700
namespace f4m_140cb41c0 {
struct Item;
struct Context;

uint32_t lambda_5214f09a_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_5(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_5214f09a_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140cb41c0

// @f4 0x140cb4220
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::ForEach<<lambda_8c000339343030f6fa64a6528ff556fe> >   bstarray.h:700
namespace f4m_140cb4230 {
struct Item;
struct Context;

uint32_t lambda_8c000339_op_call(Context* context, Item* item);

// The engine array as the shared header lays it out: allocator (data, capacity), then the count.
struct ItemArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    Item** begin() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data); }
    Item** end() const { return base.size == 0 ? 0 : static_cast<Item**>(allocator.data) + base.size; }
};

// Calls a function on each element until one returns something other than 1.
uint32_t BSTArray_ForEach_6(ItemArray* items, Context* context)
{
    Item** it = items->begin();
    Item** end = items->end();
    uint32_t result = 1;
    while (it != end) {
        result = lambda_8c000339_op_call(context, *it);
        if (result != 1)
            break;
        ++it;
    }
    return result;
}
}   // namespace f4m_140cb4230

// @f4 0x140cb42a0
// BSTArray<BGSCharacterMorph::FacialBoneRegion *,BSTArrayHeapAllocator>::ForEach<<lambda_c78a9c1095e4317b1ca664c2def4360d> >   bstarray.h:700
namespace f4m_140cb42b0 {
struct BGSCharacterMorph
{
    struct Transform;
};

class TESNPC
{
public:
    void SetFacialBoneRegionTransform(unsigned int region, const BGSCharacterMorph::Transform& transform);
};

struct BoneRegion
{
    uint8_t unknown000[0x88];
    uint32_t unknown088;
};

struct Holder
{
    uint8_t unknown000[0x60];
    TESNPC* npc;
};

struct FacialData
{
    Holder* holder;
    BGSCharacterMorph::Transform* transform;
};

struct BoneRegionArray
{
    BoneRegion** items;
    uint8_t unknown008[0x8];
    uint32_t count;
};

uint32_t BSTArray_ForEach_7(BoneRegionArray* regionArray, FacialData* source)
{
    BoneRegion** current = regionArray->count == 0 ? 0 : regionArray->items;
    BoneRegion** end = regionArray->count == 0 ? 0 : regionArray->items + regionArray->count;
    for (; current != end; ++current)
    {
        source->holder->npc->SetFacialBoneRegionTransform((*current)->unknown088, *source->transform);
    }
    return 1;
}
}   // namespace f4m_140cb42b0

// @f4 0x140cb43b0
// TESDataHandler::ForEachFormOfType<<lambda_ba2194f8561a8eee819b80408b6ca9f3> >   tesdatahandler.h:413
namespace f4m_140cb43c0 {
struct PointerArray : BSTArrayHeapAllocator, BSTArrayBase {
    bool empty() const { return size == 0; }
    void** begin() const { return empty() ? 0 : static_cast<void**>(data); }
    void** end() const { return empty() ? 0 : static_cast<void**>(data) + size; }
};

struct ListOwner {
    uint8_t field_00[0x68];
    PointerArray lists[1];
};

int lambda_ba2194f8_op_call(void* context, void* item);

void TESDataHandler_ForEachFormOfType(ListOwner* owner, int index, void* context)
{    PointerArray& list = owner->lists[index];
    for (void* item : list) {
        if (item != nullptr && lambda_ba2194f8_op_call(context, item) == 0) {
            break;
        }
    }
}
}   // namespace f4m_140cb43c0

// @f4 0x140cb4430
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned i   bstscattertable.h:1505
namespace f4m_140cb4440 {
// The game's heap.  src: modding community (Buffout 4 PDB)
class MemoryManager {
public:
    // MemoryManager::UpdateInitState  // src: modding community (Buffout 4 PDB)
    static void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
    void Deallocate(void* memory, bool aligned);
};

// The MemoryManager singleton.  src: reasoned
extern MemoryManager DAT_1438cc980;
// Its init state (2 when ready).  src: reasoned
extern uint32_t DAT_1438cce00;

inline MemoryManager& GetMemoryManager()
{
    if (DAT_1438cce00 != 2) {
        MemoryManager::MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

namespace BSContainer {
// What a functor tells a walk over a container.  src: modding community (Buffout 4 PDB, name); values src: reasoned
enum ForEachResult {
    kStop,
    kContinue
};

// A functor that deletes every item of an array of pointers.  src: modding community (Buffout 4 PDB)
template <class T>
struct ArrayElementDeleter {
    ForEachResult operator()(T*& item) const
    {
        delete item;
        return kContinue;
    }
};
}

// The engine's dynamic array: its allocator, then the element count.  src: modding community (Buffout 4 PDB, name);
// layout src: shared header
template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    bool empty() const { return size == 0; }
    T* begin() { return empty() ? 0 : static_cast<T*>(this->data); }
    T* end() { return empty() ? 0 : static_cast<T*>(this->data) + size; }

    // Calls the functor on each item until it says to stop.  src: modding community (Buffout 4 PDB)
    template <class F>
    BSContainer::ForEachResult ForEach(F& functor);
};

// A hash table: ids to values.  src: modding community (Buffout 4 PDB, name); layout src: reasoned (capacity at +4,
// entries at +0x20; an empty entry has no next)
class FloatTable {
public:
    struct Entry {
        uint32_t key;
        float value;
        Entry* next;
    };

    // BSTScatterTableBase<...>::ForEachImpl<_lambda_a826d9467652dd06118a827192ed2c7d_>  // src: modding community (Buffout 4 PDB)
    template <class F>
    void BSTScatterTableBase_ForEachImpl_2(F& functor);

    uint32_t pad00;
    uint32_t capacity;
    uint8_t pad08[0x18];
    Entry* entries;
};

// _lambda_a826d9467652dd06118a827192ed2c7d_: the work done on each entry (its type has no name in C++).
struct Worka826d946 {
    // _lambda_a826d9467652dd06118a827192ed2c7d_::operator()  // src: modding community (Buffout 4 PDB)
    BSContainer::ForEachResult lambda_a826d946_op_call(uint32_t& key, float& value);

    BSContainer::ForEachResult operator()(uint32_t& key, float& value) { return lambda_a826d946_op_call(key, value); }
};

// Calls the functor on each used entry until it says to stop.
template <>
void FloatTable::BSTScatterTableBase_ForEachImpl_2<Worka826d946>(Worka826d946& functor)
{
    Entry* entry = 0;
    Entry* last = 0;
    if (entries) {
        last = entries + capacity;
        entry = entries;
        bool found = false;
        while (!found && entry < last) {
            if (entry->next) {
                found = true;
            } else {
                ++entry;
            }
        }
    }
    Entry* stop = entries ? entries + capacity : 0;
    BSContainer::ForEachResult result = BSContainer::kContinue;
    while (entry != stop && result == BSContainer::kContinue) {
        result = functor(entry->key, entry->value);
        do {
            ++entry;
        } while (entry < last && !entry->next);
    }
}
}   // namespace f4m_140cb4440

// @f4 0x140cb44d0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1505
namespace f4m_140cb44e0 {
namespace BSCRC32
{
    void GenerateCRC(unsigned int& uiCRC, unsigned __int64 uiData, unsigned int uiSeed);
    void GenerateCRC(unsigned int& uiCRC, unsigned int uiData, unsigned int uiSeed);
}

namespace BSContainer
{
    enum ForEachResult
    {
        kStop = 0,
        kContinue = 1
    };
}

template <class T1, class T2>
struct BSTTuple
{
    T1 first;
    T2 second;
};

struct BSTScatterTableDefaultKVStorage
{
};

template <class Key>
struct BSTScatterTableDefaultHashPolicy
{
    unsigned int operator()(const Key& kKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, kKey, 0);
        return uiHash;
    }
};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry
{
    Key kKey;
    Value kValue;
    BSTScatterTableEntry* pNext;
};

template <class Entry>
struct BSTScatterTableHeapAllocator
{
};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int N>
struct BSTScatterTableTraits
{
    typedef Key key_type;
    typedef Value value_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
    typedef HashPolicy hash_policy;
};

// src: modding community (layout)
template <class Traits>
class BSTScatterTableBase
{
public:
    typedef typename Traits::key_type key_type;
    typedef typename Traits::value_type value_type;
    typedef typename Traits::entry_type entry_type;

    bool QContainsKey(const key_type& kKey) const { return QContainsKeyImpl(kKey); }
    template <class V>
    bool GetValue(const key_type& kKey, V& rValue) const { return GetValueImpl(kKey, typename Traits::hash_policy()(kKey), rValue); }
    entry_type* GetEntry(const key_type& kKey) const { return FindImpl(kKey); }

    class const_iterator
    {
    public:
        const_iterator(entry_type* apData, unsigned int auiCapacity) : pEntry(0), pEnd(0)
        {
            if (apData)
            {
                pEnd = apData + auiCapacity;
                pEntry = apData;
                while (!Done())
                    ++pEntry;
            }
        }
        // The end position.
        explicit const_iterator(entry_type* apEntry) : pEntry(apEntry), pEnd(apEntry) {}
        bool Done() const { return pEntry >= pEnd || pEntry->pNext; }
        const_iterator& operator++()
        {
            do
            {
                ++pEntry;
            } while (pEntry < pEnd && !pEntry->pNext);
            return *this;
        }
        bool operator!=(const const_iterator& rhs) const { return pEntry != rhs.pEntry; }
        entry_type& operator*() const { return *pEntry; }
        entry_type* operator->() const { return pEntry; }
        entry_type* pEntry;
        entry_type* pEnd;
    };
    const_iterator begin() const { return const_iterator(pEntries, uiCapacity); }
    const_iterator end() const { return const_iterator(pEntries ? pEntries + uiCapacity : 0); }
    unsigned int QSize() const { return uiCapacity - uiFree; }

protected:
    entry_type* FindImpl(const key_type& kKey, unsigned int uiHash) const
    {
        entry_type* pFound = 0;
        if (pEntries)
        {
            entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext)
            {
                do
                {
                    if (pEntry->kKey == kKey)
                    {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                    if (!pEntry)
                        break;
                } while (pEntry != pSentinel);
            }
        }
        return pFound;
    }

    bool QContainsKeyImpl(const key_type& kKey) const;

public:
    // Visit every value until the functor stops.
    template <class F>
    __forceinline void ForEachImpl(const F& aFunctor) const
    {
        const_iterator it = begin();
        const_iterator itEnd = end();
        BSContainer::ForEachResult eResult = BSContainer::kContinue;
        for (; it != itEnd && eResult == BSContainer::kContinue; ++it)
            eResult = aFunctor(it->kKey, it->kValue);
    }

    template <class V>
    bool GetValueImpl(const key_type& kKey, unsigned int uiHash, V& rValue) const
    {
        entry_type* pEntry = FindImpl(kKey, uiHash);
        bool bFound = pEntry ? true : false;
        if (bFound)
            rValue = pEntry->kValue;
        return bFound;
    }

    unsigned int uiPad00;
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    unsigned __int64 uiAllocatorPad;
    entry_type* pEntries;
};

template <class Traits>
inline bool BSTScatterTableBase<Traits>::QContainsKeyImpl(const key_type& kKey) const
{
    unsigned int uiHash = typename Traits::hash_policy()(kKey);
    entry_type* pFound = 0;
    if (pEntries)
    {
        entry_type* pEntry = &pEntries[uiHash & (uiCapacity - 1)];
        if (pEntry && pEntry->pNext)
        {
            do
            {
                if (pEntry->kKey == kKey)
                {
                    pFound = pEntry;
                    break;
                }
                pEntry = pEntry->pNext;
                if (!pEntry)
                    break;
            } while (pEntry != pSentinel);
        }
    }
    return pFound ? true : false;
}

struct BSTDefaultScatterTable;

// The scatter table sits at +8: MSVC gives the second empty base a byte, padded to the table's alignment.
template <class Key, class Value, class Table>
class BSTHashMap : public BSTScatterTableDefaultHashPolicy<Key>, public BSTScatterTableDefaultKVStorage,
                   public BSTScatterTableBase<BSTScatterTableTraits<Key, Value, BSTScatterTableDefaultKVStorage,
                                                                    BSTScatterTableDefaultHashPolicy<Key>,
                                                                    BSTScatterTableHeapAllocator<BSTScatterTableEntry<Key, Value, BSTScatterTableDefaultKVStorage> >,
                                                                    8> >
{
};


class BSFaceGenNiNode;
class TESNPC;
class BSFaceGenManager
{
public:
    void ApplyCharGenMorphToHead(BSFaceGenNiNode* apFaceNode, const TESNPC* apNPC, const BSFixedString& arMorph, float afValue);
};
// The face-gen manager singleton (unnamed in the symbol map).
extern BSFaceGenManager* DAT_1458d0880;

// src: reasoned layout (only the NPC at +0x60 is used here)
struct ChargenMorphTarget
{
    char cData[0x60];
    const TESNPC* pNPC;
};

// The lambda passed to ForEach (captures the face node and the target by reference): apply every morph.
struct ApplyMorphFunctor
{
    BSContainer::ForEachResult operator()(const BSFixedString& arMorph, const float& afValue) const
    {
        DAT_1458d0880->ApplyCharGenMorphToHead(rpFaceNode, rTarget.pNPC, arMorph, afValue);
        return BSContainer::kContinue;
    }
    BSFaceGenNiNode*& rpFaceNode;
    const ChargenMorphTarget& rTarget;
};

typedef BSTScatterTableBase<BSTScatterTableTraits<const BSFixedString&, float, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<const BSFixedString&>, BSTScatterTableHeapAllocator<BSTScatterTableEntry<const BSFixedString&, float, BSTScatterTableDefaultKVStorage> >, 8> > TargetTable;

// BSTScatterTableBase<...>::ForEachImpl<ApplyMorphFunctor>; the functor type cannot be named in a matching symbol
// (lambda or anonymous namespace), so the instantiation is written out here.
// src: PC_PDB_2019 0x140cb44e0
void BSTScatterTableBase_ForEachImpl(const TargetTable* apTable, const ApplyMorphFunctor& aFunctor)
{
    apTable->ForEachImpl(aFunctor);
}
}   // namespace f4m_140cb44e0

// @f4 0x140cb46c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolic   bstscattertable.h:342
namespace f4m_140cb46d0 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140cb46d0

// @f4 0x140cb4730
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:342
namespace f4m_140cb4740 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_2(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140cb4740

// @f4 0x140cb47a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:342
namespace f4m_140cb47b0 {
struct TableEntry
{
	uint32_t key;
	void* value;
	TableEntry* next;
};

struct TableHeader
{
	uint32_t unk00;
	uint32_t capacity;
	uint64_t unk08;
	TableEntry* sentinel;
};

// Finds the entry for key in the bucket chain and copies its value out.
bool BSTScatterTableKernel_GetAt_3(TableHeader* table, TableEntry* entries, uint32_t hash, const uint32_t* key, void** value)
{
	TableEntry* found = NULL;
	if (entries)
	{
		TableEntry* entry = &entries[hash & (table->capacity - 1)];
		if (entry && entry->next)
		{
			do
			{
				if (entry->key == *key)
				{
					found = entry;
					break;
				}
				entry = entry->next;
			} while (entry && entry != table->sentinel);
		}
	}
	bool ok = found != NULL;
	if (ok)
		*value = found->value;
	return ok;
}
}   // namespace f4m_140cb47b0

// @f4 0x140cb4810
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:342
namespace f4m_140cb4820 {
struct Node {
    uint64_t key;
    uint64_t val;
    Node* next;
};

struct Map {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    Node* end;

    bool BSTScatterTableKernel_GetAt_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal);
};

bool Map::BSTScatterTableKernel_GetAt_4(Node* buckets, uint32_t hash, const uint64_t* key, uint64_t* outVal) {
    Node* found = 0;
    if (buckets) {
        Node* nd = &buckets[(capacity - 1) & hash];
        if (nd && nd->next) {
            do {
                if (nd->key == *key) {
                    found = nd;
                    break;
                }
                nd = nd->next;
            } while (nd && nd != end);
        }
    }
    bool ok = (found != 0);
    if (ok) {
        *outVal = found->val;
    }
    return ok;
}
}   // namespace f4m_140cb4820

// @f4 0x140cb4880
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:342
namespace f4m_140cb4890 {
class BGSChargenUtils {
public:
    struct AxisRemappingData {
        int remappedAxes[6];
    };
};

template <class Key, class Value> struct BSTScatterTableDefaultKVStorage {
    Key key;
    Value value;
};

template <class Key, class Value, template <class, class> class Storage>
struct BSTScatterTableEntry : Storage<Key, Value> {
    BSTScatterTableEntry* pNext;
};

template <class Key> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry> struct BSTScatterTableHeapAllocator {};
template <class Key, class Value, template <class, class> class Storage, class Hash, class Allocator,
          unsigned int InitialSize>
struct BSTScatterTableTraits {
    typedef Key KeyType;
    typedef BSTScatterTableEntry<Key, Value, Storage> EntryType;
    typedef Hash HashPolicy;
};

template <class Traits> class BSTScatterTableKernel : private Traits, private Traits::HashPolicy {
    typedef typename Traits::EntryType Entry;
    typedef typename Traits::KeyType Key;

public:
    template <class Value>
    bool GetAt(const Entry* apTable, unsigned int auiHashValue, const Key& aKey, Value& aValue) const;

private:
    const Entry* FindEntry(const Entry* apTable, unsigned int auiHashValue, const Key& aKey) const
    {
        const Entry* result = nullptr;
        if (apTable) {
            const Entry* entry = apTable + (auiHashValue & (uiSize - 1));
            if (entry && entry->pNext) {
                do {
                    if (entry->key == aKey) {
                        result = entry;
                        break;
                    }
                    entry = entry->pNext;
                } while (entry && entry != pTerminator);
            }
        }
        return result;
    }

    unsigned int uiSize;
    unsigned int uiFree;
    unsigned int uiLastFree;
    Entry* pTerminator;
};

typedef BSTScatterTableEntry<unsigned int, BGSChargenUtils::AxisRemappingData,
                             BSTScatterTableDefaultKVStorage> ScatterEntry;
typedef BSTScatterTableTraits<unsigned int, BGSChargenUtils::AxisRemappingData,
                             BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                             BSTScatterTableHeapAllocator<ScatterEntry>, 8> ScatterTraits;

// src: PC_PDB_2019 0x140cb4890
template <>
template <>
bool BSTScatterTableKernel<ScatterTraits>::GetAt(const ScatterEntry* apTable, unsigned int auiHashValue,
                                                const unsigned int& aKey,
                                                BGSChargenUtils::AxisRemappingData& aValue) const
{
    const ScatterEntry* entry = FindEntry(apTable, auiHashValue, aKey);
    const bool found = entry != nullptr;
    if (found)
        aValue = entry->value;
    return found;
}
}   // namespace f4m_140cb4890

// @f4 0x140cb4970
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:962
namespace f4m_140cb4980 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140cb4980

// @f4 0x140cb4a30
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:962
namespace f4m_140cb4a40 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_2(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140cb4a40

// @f4 0x140cb4af0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:962
namespace f4m_140cb4b00 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);

// Returns a block to the main heap, initialising the heap on first use.
inline void FreeMemory(void* memory)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(memory, false);
}

// Value part of a scatter-table entry (seven dwords at +0x04).
struct ScatterValue {
    uint32_t unk00; // +0x04 in the entry
    uint32_t unk04; // +0x08
    uint32_t unk08; // +0x0C
    uint32_t unk0C; // +0x10
    uint32_t unk10; // +0x14
    uint32_t unk14; // +0x18
    uint32_t unk18; // +0x1C
};

// One 0x28-byte scatter-table entry: key, value, chain link (0 when the slot is empty).
struct ScatterEntry {
    uint32_t key;       // +0x00
    ScatterValue value; // +0x04
    ScatterEntry* next; // +0x20
};

typedef void (*ScatterEntryVisitor)(uint32_t* key, ScatterValue* value);

// Scatter table keyed by a dword.
struct ScatterTable {
    uint32_t unk00;         // +0x00
    uint32_t capacity;      // +0x04
    uint32_t freeCount;     // +0x08
    uint32_t good;          // +0x0C
    ScatterEntry* sentinel; // +0x10
    void* unk18;            // +0x18
    ScatterEntry* entries;  // +0x20

    void BSTScatterTableBase_KillTable_3(ScatterEntryVisitor visit, bool freeMemory);
};

// Passes every used entry to visit and empties it, then optionally frees the entry block.
void ScatterTable::BSTScatterTableBase_KillTable_3(ScatterEntryVisitor visit, bool freeMemory)
{
    ScatterEntry* entry = entries;
    if (entry) {
        uint32_t remaining = capacity;
        while (remaining) {
            --remaining;
            if (entry->next) {
                visit(&entry->key, &entry->value);
                entry->next = 0;
            }
            ++entry;
        }
        if (freeMemory) {
            FreeMemory(entries);
            capacity = 0;
            entries = 0;
        }
    } else {
        capacity = 0;
    }
    freeCount = capacity;
    good = capacity;
}
}   // namespace f4m_140cb4b00

// @f4 0x140cb4bb0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:962
namespace f4m_140cb4bc0 {
extern "C" void MemoryManager_UpdateInitState(void *pool, int *state);
extern "C" void MemoryManager_Deallocate(void *pool, void *block, unsigned int mode);
extern "C" int DAT_1438cce00;
extern "C" unsigned char DAT_1438cc980[8];

struct NodeStub
{
    unsigned int unk00;
    unsigned int field4;
    void *field8;
};

struct OwnerStub
{
    unsigned int unk00;
    unsigned int count;
    unsigned int field8;
    unsigned int fieldC;
    void *unk10;
    void *unk18;
    NodeStub *list;

    void BSTScatterTableBase_KillTable_4(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag);
};

// src: reasoned name - runs a callback over each list node, optionally frees the block, and resets the counts.
void OwnerStub::BSTScatterTableBase_KillTable_4(void (*callback)(NodeStub *, unsigned int *), unsigned char freeFlag)
{
    NodeStub *node = this->list;

    if (node != 0) {
        unsigned int count = this->count;
        while (count != 0) {
            --count;
            if (node->field8 != 0) {
                callback(node, &node->field4);
                node->field8 = 0;
            }
            ++node;
        }

        if (freeFlag) {
            void *block = this->list;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            this->count = 0;
            this->list = 0;
        }
    } else {
        this->count = 0;
    }

    unsigned int c = this->count;
    this->field8 = c;
    this->fieldC = c;
}
}   // namespace f4m_140cb4bc0

// @f4 0x140cb4c70
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:962
namespace f4m_140cb4c80 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_5(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140cb4c80

// @f4 0x140cb4d30
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:962
namespace f4m_140cb4d40 {
struct PoolEntry {
    char field_00[8];
    char payload[8];
    void* handle;
};

struct PoolOwner {
    char field_00[4];
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0C;
    char field_10[0x10];
    PoolEntry* entries;
};

struct PoolAllocator;

extern int DAT_1438cce00;
extern PoolAllocator DAT_1438cc980;

void MemoryManager_UpdateInitState(PoolAllocator* allocator, int* state);
void MemoryManager_Deallocate(PoolAllocator* allocator, void* block, int flags);

void BSTScatterTableBase_KillTable_6(PoolOwner* owner, void (*release)(PoolEntry*, void*), bool freeEntries)
{
    PoolEntry* entry = owner->entries;
    if (entry != 0) {
        uint32_t remaining = owner->count;
        while (remaining != 0) {
            remaining--;
            if (entry->handle != 0) {
                release(entry, entry->payload);
                entry->handle = 0;
            }
            entry++;
        }
        if (freeEntries) {
            PoolEntry* block = owner->entries;
            if (DAT_1438cce00 != 2) {
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
            owner->count = 0;
            owner->entries = 0;
        }
    } else {
        owner->count = 0;
    }
    owner->field_08 = owner->count;
    owner->field_0C = owner->count;
}
}   // namespace f4m_140cb4d40

// @f4 0x140cb4df0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:962
namespace f4m_140cb4e00 {
struct MapEntry_140cb4e00
{
    void* key;                      
    uint64_t value;                 
    MapEntry_140cb4e00* next;       
};

struct HashMap_140cb4e00
{
    uint32_t unk00;
    uint32_t count;                 
    uint32_t unk08;                 
    uint32_t unk0c;                 
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_140cb4e00* buckets;    
};

typedef void (*EntryCallback_140cb4e00)(void* key, uint64_t* value);

extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void MemoryManager_UpdateInitState(uint64_t* global, int* flag);
struct OwnedObject;
void MemoryManager_Deallocate(uint64_t* global, OwnedObject* block, int mode);

void BSTScatterTableBase_KillTable_7(HashMap_140cb4e00* map, EntryCallback_140cb4e00 callback, bool freeBuckets)
{
    MapEntry_140cb4e00* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    callback(entry->key, &entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, (OwnedObject*)entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_140cb4e00

// @f4 0x140cb4eb0
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:962
namespace f4m_140cb4ec0 {
struct Entry {
    void* field_00;
    void* data;
    void* flag;
};

struct Container {
    uint32_t field_00;
    uint32_t count;
    uint32_t field_08;
    uint32_t field_0c;
    void* field_10;
    void* field_18;
    Entry* entries;
};

extern void BSTArray_dtor(void* object);
extern int DAT_1438cce00;
extern char DAT_1438cc980;
extern void MemoryManager_UpdateInitState(void* heap, void* state);
extern void MemoryManager_Deallocate(void* heap, void* memory, bool flag);

// Releases the data of every entry in a container and optionally the entry storage.
void BSTScatterTableBase_KillTable_8(Container* container, int unused, bool freeStorage)
{
    Entry* entries = container->entries;
    if (entries) {
        uint32_t remaining = container->count;
        if (remaining != 0) {
            Entry* entry = entries;
            do {
                --remaining;
                if (entry->flag) {
                    void* data = entry->data;
                    if (data) {
                        BSTArray_dtor(data);
                        if (DAT_1438cce00 != 2)
                            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
                        MemoryManager_Deallocate(&DAT_1438cc980, data, false);
                    }
                    entry->flag = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeStorage) {
            void* storage = container->entries;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, storage, false);
            container->count = 0;
            container->entries = 0;
        }
    } else {
        container->count = 0;
    }
    container->field_08 = container->count;
    container->field_0c = container->count;
}
}   // namespace f4m_140cb4ec0

// @f4 0x140cb4fb0
// QuickSort<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,<lambda_1d5dc46afba3009ada1fbeda454d01f6>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140cb4fc0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_f(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_2(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_f(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_f(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140cb4fc0

// @f4 0x140cb5030
// QuickSort<BGSColorForm *,<lambda_842d50aa9fd21a895aa20985d6b99979>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140cb5040 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_3(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_2(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_2(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_3(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_2(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_2(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140cb5040

// @f4 0x140cb50b0
// QuickSort<BGSHeadPart *,<lambda_842d50aa9fd21a895aa20985d6b99979>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140cb50c0 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_4(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_3(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_3(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_4(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_3(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_3(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140cb50c0

// @f4 0x140cb5130
// QuickSort<BGSCharacterTint::Template::Group const *,<lambda_4fa838c3b7a5cf3be7e2c5621433e8fb>,BSTArrayHeapAllocator>   bstarrayalg.inl:99
namespace f4m_140cb5140 {
// Counted-range helper pair: find an entry in [0, count - 1], then visit the spans on either side.
struct CountedList {
    void* field_00;
    void* field_08;
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(CountedList* list, void* key, uint32_t first, uint32_t last);
void ArrayQuickSortRecursive_4(CountedList* list, void* key, uint32_t first, uint32_t last);

void QuickSort_4(CountedList* list, void* key) {
    uint32_t count = list->count;
    if (count > 1) {
        uint32_t last = count - 1;
        if (last != 0) {
            uint32_t found = ArrayPartitionRecursive_f(list, key, 0, last);
            if (found != 0) {
                ArrayQuickSortRecursive_4(list, key, 0, found - 1);
            }
            if (found < list->count - 1) {
                ArrayQuickSortRecursive_4(list, key, found + 1, last);
            }
        }
    }
}
}   // namespace f4m_140cb5140

// @f4 0x140cb5330
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:438
namespace f4m_140cb5340 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140cb5340

// @f4 0x140cb54a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:438
namespace f4m_140cb54b0 {
struct HashEntry
{
    uint32_t key;
    uintptr_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_2(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uintptr_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_3(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uintptr_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}
}   // namespace f4m_140cb54b0

// @f4 0x140cb57b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:438
namespace f4m_140cb57c0 {

struct HashEntry
{
    uint32_t key;
    uint32_t value;
    HashEntry* next;
};

struct HashTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    HashEntry* chainEnd;
};

extern HashEntry* BSTScatterTableKernel_GetNewEntry_3(HashTable* table, HashEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline void Fill(HashEntry* entry, HashEntry* next, const uint32_t* key, const uint32_t* value)
{
    entry->key = *key;
    entry->value = *value;
    entry->next = next;
}

inline HashEntry* Find(HashTable* table, HashEntry* start, const uint32_t* key)
{
    HashEntry* entry = start;
    do {
        if (entry->key == *key) {
            return entry;
        }
        entry = entry->next;
    } while (entry != table->chainEnd);
    return 0;
}

// Inserts a key and value into a chained scatter table, or updates the value of an existing key.
bool BSTScatterTableKernel_SetAt_4(HashTable* table, HashEntry* entries, uint32_t hash, const uint32_t* key, const uint32_t* value)
{
    bool inserted = false;
    if (entries) {
        HashEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            Fill(bucket, table->chainEnd, key, value);
            --table->freeCount;
            inserted = true;
        } else {
            HashEntry* found = Find(table, bucket, key);
            if (found) {
                found->value = *value;
                inserted = true;
            } else {
                HashEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_3(table, entries);
                if (freeEntry) {
                    uint32_t residentHash;
                    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
                    HashEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
                    if (bucket == home) {
                        Fill(freeEntry, bucket->next, key, value);
                        bucket->next = freeEntry;
                    } else {
                        while (home->next != bucket) {
                            home = home->next;
                        }
                        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                        home->next = freeEntry;
                        Fill(bucket, table->chainEnd, key, value);
                    }
                    inserted = true;
                }
            }
        }
    }
    return inserted;
}

}   // namespace f4m_140cb57c0

// @f4 0x140cb5920
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolic   bstscattertable.h:438
namespace f4m_140cb5930 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_4(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_5(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_5(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_4(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cb5930

// @f4 0x140cb5a90
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:438
namespace f4m_140cb5aa0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
struct ScatterTableEntry {
    uint64_t           key;
    uint64_t           value;
    ScatterTableEntry* next;

    void Set(const uint64_t& newKey, const uint64_t& newValue, ScatterTableEntry* nextEntry) {
        key   = newKey;
        value = newValue;
        next  = nextEntry;
    }
};

struct BSTScatterTable;

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry_5(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_6(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt_6(
    ScatterTableEntry* entries,
    uint32_t           hash,
    const uint64_t*    key,
    const uint64_t*    value) {
    bool result = false;
    if (entries) {
        ScatterTableEntry* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            entry->Set(*key, *value, sentinel);
            --freeCount;
            result = true;
        } else {
            ScatterTableEntry* cur = entry;
            do {
                if (cur->key == *key) {
                    cur->value = *value;
                    result     = true;
                    break;
                }
                cur = cur->next;
            } while (cur != sentinel);

            if (!result) {
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_5(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key, 0);
                    ScatterTableEntry* home = &entries[existingHash & (capacity - 1)];
                    if (entry == home) {
                        freeEntry->Set(*key, *value, entry->next);
                        entry->next = freeEntry;
                    } else {
                        while (home->next != entry) {
                            home = home->next;
                        }
                        memcpy_s(
                            freeEntry,
                            sizeof(ScatterTableEntry),
                            entry,
                            sizeof(ScatterTableEntry));
                        home->next = freeEntry;
                        entry->Set(*key, *value, sentinel);
                    }
                    result = true;
                }
            }
        }
    }
    return result;
}
}   // namespace f4m_140cb5aa0

// @f4 0x140cb5c00
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1058
namespace f4m_140cb5c10 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_4(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_7(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_7(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_4(table);
    }
}
}   // namespace f4m_140cb5c10

// @f4 0x140cb5c90
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1058
namespace f4m_140cb5ca0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_2(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash(object);
}
}   // namespace f4m_140cb5ca0

// @f4 0x140cb5d20
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:1058
namespace f4m_140cb5d30 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_3(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_3(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_3(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_3(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_3(object);
}
}   // namespace f4m_140cb5d30

// @f4 0x140cb5db0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1058
namespace f4m_140cb5dc0 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_8(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_5(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_4(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_8(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_5(object);
}
}   // namespace f4m_140cb5dc0

// @f4 0x140cb5e40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1058
namespace f4m_140cb5e50 {
struct Key {
    uint32_t value;
};

struct Object {
    char field_00[0x20];
    void* field_20;
};

void BSCRC32_GenerateCRC(Key* key, uint32_t id, uint32_t flag);
bool BSTScatterTableKernel_SetAt_4(Object* object, void* first, uint32_t key, uint32_t* id, void* arg, void* extra);
void BSTScatterTableBase_Rehash_6(Object* object);

// Retries an operation until it succeeds.
void BSTScatterTableBase_SetAtImpl_5(Object* object, uint32_t* id, void* arg, void* extra)
{
    Key key;
    BSCRC32_GenerateCRC(&key, *id, 0);
    uint32_t value = key.value;
    while (!BSTScatterTableKernel_SetAt_4(object, object->field_20, value, id, arg, extra))
        BSTScatterTableBase_Rehash_6(object);
}
}   // namespace f4m_140cb5e50

// @f4 0x140cb5ed0
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:1058
namespace f4m_140cb5ee0 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_7(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_5(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_6(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_7(table);
    }
}
}   // namespace f4m_140cb5ee0

// @f4 0x140cb5f60
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:1058
namespace f4m_140cb5f70 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash_8(ScatterTable* table);
void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt_6(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl_7(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash_8(table);
    }
}
}   // namespace f4m_140cb5f70

// @f4 0x140cb6010
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArr   bstarray.inl:43
namespace f4m_140cb6020 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cb6020

// @f4 0x140cb6030
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140cb6040 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_2(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cb6040

// @f4 0x140cb6050
// BSTArray<BGSCharacterMorph::Group const *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterMorph::Group const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140cb6060 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_3(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cb6060

// @f4 0x140cb6070
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140cb6080 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_4(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cb6080

// @f4 0x140cb6090
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140cb60a0 {
void BSTArrayHeapAllocator_ctor(void* alloc);
void BSTArrayBase_ctor(void* base);
struct Obj { BSTArrayHeapAllocator alloc; BSTArrayBase base; };
// Constructs the array's allocator and base.
Obj* BSTArray_ctor_5(Obj* self)
{
    BSTArrayHeapAllocator_ctor(self);
    BSTArrayBase_ctor(&self->base);
    return self;
}
}   // namespace f4m_140cb60a0

// @f4 0x140cb60b0
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>   bstarray.inl:56
namespace f4m_140cb60c0 {
void* BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void* BSTArrayBase_ctor(BSTArrayBase* base);
bool BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor* reserve,
                   uint32_t capacity, uint32_t elementSize);

// An array of 32-byte records, built on the stack or inside another object.
class RecordArray : public BSTArrayHeapAllocator
{
public:
    BSTArrayBase base;  // 0x10
};

// Builds the array with room for the requested number of records and returns it.
RecordArray* BSTArray_ctor_6(RecordArray* array, uint32_t initialCapacity)
{
    BSTArrayHeapAllocator_ctor(array);
    BSTArrayBase_ctor(&array->base);
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> reserve(array);
    BSTArrayBase_InitialReserve(&array->base, &reserve, initialCapacity, 32);
    return array;
}
}   // namespace f4m_140cb60c0

// @f4 0x140cb6270
// BSTEventSource<ChargenCharacterUpdateEvent>::BSTEventSource<ChargenCharacterUpdateEvent>   bstevent.h:126
namespace f4m_140cb6280 {
// The array halves' constructors.  src: BSTArray.h note
void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
void BSTArrayBase_ctor(BSTArrayBase* base);

// A heap array: the block, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;

    Array()
    {
        BSTArrayHeapAllocator_ctor(&heap);
        BSTArrayBase_ctor(&base);
    }
};

// A spin lock whose fields are shared between threads.  src: modding community (BSSpinLock)
struct Lock {
    volatile uint32_t owningThread;
    volatile uint32_t lockCount;

    Lock() : owningThread(0), lockCount(0) {}
};

// Three lists behind one lock.  src: reasoned name
struct LockedLists140CB6280 {
    Lock lock;
    Array first;
    Array second;
    Array third;
    bool flag;

    LockedLists140CB6280();
};

// Starts unlocked with empty lists.
LockedLists140CB6280::LockedLists140CB6280() : flag(false)
{
}
}   // namespace f4m_140cb6280

// @f4 0x140cb64a0
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::BSTObjectAre   bstobjectarena.h:145
namespace f4m_140cb64b0 {
void BSTObjectArenaScrapAllocBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x8];
    void* field1;
    void* field2;
    void* field3;
    void* field4;
    void* field5;
    void* field6;
    int32_t field7;
};

void* BSTObjectArena_ctor(void* apArg1)
{
    BSTObjectArenaScrapAllocBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field3 = nullptr;
    obj->field4 = nullptr;
    obj->field1 = nullptr;
    obj->field2 = (uint8_t*)apArg1 + 8;
    obj->field5 = nullptr;
    obj->field6 = nullptr;
    obj->field7 = 0;
    return apArg1;
}
}   // namespace f4m_140cb64b0

// @f4 0x140cb69e0
// BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs>::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSText   bsresourceentry.h:140
namespace f4m_140cb69f0 {
void BSResource_EntryBase_ctor(void*);

struct Object
{
    uint8_t pad0[0x18];
    void* field1;
    void* field2;
    int32_t field3;
};

void* BSResource_Entry_ctor(void* apArg1)
{
    BSResource_EntryBase_ctor(apArg1);
    Object* obj = static_cast<Object*>(apArg1);
    obj->field1 = nullptr;
    obj->field2 = nullptr;
    obj->field3 = 0;
    return apArg1;
}
}   // namespace f4m_140cb69f0

// @f4 0x140cb6aa0
// BGSChargenUtils::UndoData::UndoData   chargenutils.h:306
namespace f4m_140cb6ab0 {
// src: PC_PDB_2019 (real names from the f4decomp shared symbol map)

struct UndoData
{
    uint32_t unknown000;
    uint32_t unknown004;
    uint32_t unknown008;
    uint32_t unknown00c;
    uint8_t unknown010[0x18];
    BSTArrayHeapAllocator unknown028;
    BSTArrayBase unknown038;
    uint8_t unknown03c[0x10];
    uint32_t unknown04c;
    uint32_t unknown050;
    uint32_t unknown054;
    const char* unknown058;
    uint8_t unknown060[0x8];
    void* unknown068;
};

extern "C" const char DAT_143715828[];

extern "C" void BSTArrayHeapAllocator_ctor(BSTArrayHeapAllocator* allocator);
extern "C" void BSTArrayBase_ctor(BSTArrayBase* base);

UndoData* BGSChargenUtils_UndoData_ctor(UndoData* object)
{
    BSTArrayHeapAllocator* allocator = &object->unknown028;
    uint32_t zero = 0;
    BSTArrayBase* base = &object->unknown038;

    object->unknown000 = 8;
    object->unknown004 = 0xffffffff;
    object->unknown00c = 0xffffffff;
    object->unknown008 = zero;

    BSTArrayHeapAllocator_ctor(allocator);
    BSTArrayBase_ctor(base);

    if (allocator->data != nullptr)
        base->size = zero;

    base->size = zero;
    object->unknown04c = zero;
    object->unknown050 = zero;
    object->unknown054 = zero;
    object->unknown068 = nullptr;
    object->unknown058 = DAT_143715828;
    return object;
}
}   // namespace f4m_140cb6ab0

// @f4 0x140cb6b20
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::~BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTAr   bstarray.inl:155
namespace f4m_140cb6b30 {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cb6b30

// @f4 0x140cb6b60
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::~BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cb6b70 {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BSTEventSinkChargenCharacterUpdateEventPtrArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cb6b70

// @f4 0x140cb6ba0
// BSTArray<BGSCharacterMorph::Group const *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterMorph::Group const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cb6bb0 {
struct BGSCharacterMorph_Group;  // BGSCharacterMorph::Group
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterMorph::Group*, BSTArrayHeapAllocator>
struct BGSCharacterMorph_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_4();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterMorph_GroupPtrArray::BSTArray_dtor_4()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cb6bb0

// @f4 0x140cb6be0
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cb6bf0 {
struct BGSCharacterTint_Template_Entry;  // BGSCharacterTint::Template::Entry
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Entry*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_EntryPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_5();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_EntryPtrArray::BSTArray_dtor_5()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cb6bf0

// @f4 0x140cb6c20
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::~BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140cb6c30 {
struct BGSCharacterTint_Template_Group;  // BGSCharacterTint::Template::Group
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSCharacterTint::Template::Group*, BSTArrayHeapAllocator>
struct BGSCharacterTint_Template_GroupPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_6();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSCharacterTint_Template_GroupPtrArray::BSTArray_dtor_6()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140cb6c30

// @f4 0x140cb6d50
// BSTEventSource<ChargenCharacterUpdateEvent>::~BSTEventSource<ChargenCharacterUpdateEvent>
namespace f4m_140cb6d60 {
struct ArrayStorage {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

struct Object {
    void* vtable;
    ArrayStorage first;
    ArrayStorage second;
    ArrayStorage third;
};

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// Destroys the three arrays of the object, last member first.
void BSTEventSource_dtor(Object* object) {
    {
        ArrayStorage& array = object->third;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->second;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }

    {
        ArrayStorage& array = object->first;
        if (array.allocator.data) {
            array.allocator.Deallocate();
            array.base.size = 0;
        }
        BSTArrayBase_dtor(&array.base);
        BSTArrayHeapAllocator_dtor(&array.allocator);
    }
}
}   // namespace f4m_140cb6d60

// @f4 0x140cb6ed0
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::~BSTObjectAr   bstobjectarena.h:149
namespace f4m_140cb6ee0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);
void BSTObjectArenaScrapAllocBase_dtor(ObjectArena* arena);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    arena->head = next;
}

// Drops every queued slot, frees all blocks (used and spare), then finishes the clear.
void BSTObjectArena_dtor(ObjectArena* arena)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    BSTObjectArenaScrapAllocBase_dtor(arena);
}
}   // namespace f4m_140cb6ee0

// @f4 0x140cb7060
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1024
namespace f4m_140cb7070 {
// One chained hash-table slot.
struct HashEntry_140cb7070
{
    void* key;        // 00
    uint64_t unk08;   // 08
    HashEntry_140cb7070* next;  // 10
};

// The table: bucket array at 0x20.
struct HashTable_140cb7070
{
    int unk00;
    uint32_t count;    // 04
    uint32_t limit;    // 08
    uint32_t unk0C;    // 0C
    void* end;         // 10
    int unk18;
    int unk1C;
    HashEntry_140cb7070* buckets;  // 20
};

struct OwnedObject;
extern uint64_t DAT_1438cc980;
extern int DAT_1438cce00;

void BSTScatterTableKernel_NoOpFunctor(void* key, uint64_t* value);
void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

// Releases every node of the table and frees its bucket array.
void BSTScatterTableBase_dtor(HashTable_140cb7070* table)
{
    HashEntry_140cb7070* entry = table->buckets;
    if (entry != 0)
    {
        uint32_t remaining = table->count;
        while (remaining != 0)
        {
            --remaining;
            if (entry->next != 0)
            {
                BSTScatterTableKernel_NoOpFunctor(entry->key, &entry->unk08);
                entry->next = 0;
            }
            ++entry;
        }
        OwnedObject* block = (OwnedObject*)table->buckets;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, block, 0);
        table->count = 0;
        table->limit = 0;
        table->buckets = 0;
        table->unk0C = 0;
    }
    else
    {
        table->count = 0;
        table->limit = 0;
        table->unk0C = 0;
    }
}
}   // namespace f4m_140cb7070

// @f4 0x140cb7120
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1024
namespace f4m_140cb7130 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_2(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_7(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_2(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cb7130

// @f4 0x140cb71e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:1024
namespace f4m_140cb71f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_3(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_6(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_3(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cb71f0

// @f4 0x140cb72a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1024
namespace f4m_140cb72b0 {
extern "C" {
void BSTScatterTableKernel_NoOpFunctor_4(void* entry, void* val);
void MemoryManager_UpdateInitState(void* a, void* b);
void MemoryManager_Deallocate(void* a, void* b, uint64_t c);
extern uint32_t DAT_1438cce00;
extern uint32_t DAT_1438cc980;
}

void BSTScatterTableBase_dtor_10(uint8_t* self)
{
    uint8_t* entries = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (entries) {
        uint32_t count = *reinterpret_cast<uint32_t*>(self + 4);
        while (count) {
            --count;
            if (*reinterpret_cast<void**>(entries + 32)) {
                BSTScatterTableKernel_NoOpFunctor_4(entries, entries + 4);
                *reinterpret_cast<void**>(entries + 32) = nullptr;
            }
            entries += 40;
        }
        void* buf = *reinterpret_cast<void**>(self + 0x20);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, buf, 0);
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    } else {
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
    }
}
}   // namespace f4m_140cb72b0

// @f4 0x140cb7360
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1024
namespace f4m_140cb7370 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void BSTScatterTableKernel_NoOpFunctor_5(void* key, void* val);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void BSTScatterTableBase_dtor_4(uint8_t* self) {
    uint8_t* table = *reinterpret_cast<uint8_t**>(self + 0x20);
    if (table != nullptr) {
        uint32_t i = *reinterpret_cast<const uint32_t*>(self + 4);
        while (i != 0) {
            --i;
            if (*reinterpret_cast<void* const*>(table + 8) != nullptr) {
                BSTScatterTableKernel_NoOpFunctor_5(table, table + 4);
                *reinterpret_cast<void**>(table + 8) = nullptr;
            }
            table += 0x10;
        }
        HeapFree(*reinterpret_cast<void**>(self + 0x20));
        *reinterpret_cast<uint64_t*>(self + 4) = 0;
        *reinterpret_cast<void**>(self + 0x20) = nullptr;
        *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
        return;
    }
    *reinterpret_cast<uint64_t*>(self + 4) = 0;
    *reinterpret_cast<uint32_t*>(self + 0xc) = 0;
}
}   // namespace f4m_140cb7370

// @f4 0x140cb7420
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:1024
namespace f4m_140cb7430 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_6(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_3(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_6(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cb7430

// @f4 0x140cb74e0
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:1024
namespace f4m_140cb74f0 {
struct Entry {
    void* value;
    void* owner;
    void* data;
};

struct Collection {
    uint32_t type;
    uint32_t size;
    uint32_t capacity;
    uint32_t flags;
    void* first;
    void* second;
    Entry* entries;
};

void BSTScatterTableKernel_NoOpFunctor_7(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor_11(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor_7(entry, &entry->owner);
                entry->data = 0;
            }
            ++entry;
        }
        Entry* memory = object->entries;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, memory, 0);
        object->size = 0;
        object->capacity = 0;
        object->entries = 0;
        object->flags = 0;
        return;
    }
    object->size = 0;
    object->capacity = 0;
    object->flags = 0;
}
}   // namespace f4m_140cb74f0

// @f4 0x140cb7730
// BGSChargenUtils::UndoData::~UndoData
namespace f4m_140cb7740 {
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

class Inner_FUN_1405cc030
{
public:
    ~Inner_FUN_1405cc030() throw();
    void* data[2];
};

template <class T>
class BSTArray_140cb7740 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_140cb7740() throw()
    {
        BGSCharacterTint_Entries_Clear();
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }

    void BGSCharacterTint_Entries_Clear() throw();
};

class Owner_140cb7740
{
public:
    void BGSChargenUtils_UndoData_dtor();

    char pad00[0x28];
    BSTArray_140cb7740<void*> items;    // 0x28
    char pad40[0x48 - 0x40];
    Inner_FUN_1405cc030 inner;          // 0x48
};

void Owner_140cb7740::BGSChargenUtils_UndoData_dtor()
{
    this->Owner_140cb7740::~Owner_140cb7740();
}
}   // namespace f4m_140cb7740

// @f4 0x140cb7a00
// BSContainer::ArrayElementDeleter<BGSCharacterTint::Template::Entry const >::operator()   bstarrayalg.h:114
namespace f4m_140cb7a10 {
struct Interface
{
    virtual void unknown000(int value) = 0;
};

int BSContainer_ArrayElementDeleter_op_call(void* owner, Interface* object)
{
    if (object != NULL)
    {
        object->unknown000(1);
    }
    return 1;
}
}   // namespace f4m_140cb7a10

// @f4 0x140cb7a30
// BSContainer::ArrayElementDeleter<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> >::operator()   bstarrayalg.h:114
namespace f4m_140cb7a40 {
extern int DAT_1438cce00;
extern char DAT_1438cc980[];

void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MemoryManager_UpdateInitState(void*, void*);
void MemoryManager_Deallocate(void*, void*, int);

// A heap-backed array whose allocator lives at offset 0 and element count at 0x10.
struct GuardedArray {
    BSTArrayHeapAllocator allocator;
    uint32_t count;
};

// src: reasoned name - clears the guarded array and registers the change.
int ClearAndNotifyGuardedArray(void*, GuardedArray* obj)
{
    if (!obj)
        return 1;

    if (obj->allocator.data) {
        obj->allocator.Deallocate();
        obj->count = 0;
    }

    BSTArrayBase_dtor(&obj->count);
    BSTArrayHeapAllocator_dtor(obj);

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, obj, 0);

    return 1;
}
}   // namespace f4m_140cb7a40

// @f4 0x140cb7ad0
// BSContainer::HashMapDeleter<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *>::operator()   bsthashmaputils.h:36
namespace f4m_140cb7ae0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor(void*, void*, void*);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

int BSContainer_HashMapDeleter_op_call(void* apArg1, void* apArg2, void* apArg3)
{
    if (apArg3 != 0)
    {
        BSTArray_dtor(apArg3, apArg2, apArg3);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, apArg3, 0);
    }
    return 1;
}
}   // namespace f4m_140cb7ae0

// @f4 0x140cb7b20
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140cb7b30 {
extern int DAT_1438cce00;
extern char DAT_1438cc980;

void BSTArrayBase_dtor(void* object);
void BSTArrayHeapAllocator_dtor(void* object);
void MemoryManager_UpdateInitState(void* context, void* kind);
void MemoryManager_Deallocate(void* context, void* memory, uint32_t flags);

// Array object: allocator block at offset 0, element count at 0x10.
struct ArrayObject {
    BSTArrayHeapAllocator allocator;
    uint32_t size;
};

// Releases the array contents, then frees the object itself when the
// destructor flags ask for deallocation.
void* BSTArray_scalar_deleting_destructor(ArrayObject* object, uint32_t flags)
{
    if (object->allocator.data != 0) {
        object->allocator.Deallocate();
        object->size = 0;
    }
    BSTArrayBase_dtor(&object->size);
    BSTArrayHeapAllocator_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140cb7b30

// @f4 0x140cb7ba0
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140cb7bb0 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void BSTArray_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* BSTArray_scalar_deleting_destructor_2(void* apArg1, int apArg2)
{
    BSTArray_dtor(apArg1, apArg2);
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
}   // namespace f4m_140cb7bb0

// @f4 0x140cb7c00
// BSTScatterTableEntry<BSFixedString const &,float,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cb7c10 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140cb7c10

// @f4 0x140cb7c50
// BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cb7c60 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_2(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140cb7c60

// @f4 0x140cb7ca0
// BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cb7cb0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_3(void** self, uint32_t flags) {
    self[2] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140cb7cb0

// @f4 0x140cb7cf0
// BSTScatterTableEntry<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cb7d00 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_4(void** self, uint32_t flags) {
    self[4] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140cb7d00

// @f4 0x140cb7d40
// BSTScatterTableEntry<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cb7d50 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* BSTScatterTableEntry_scalar_deleting_destructor_5(void** self, uint32_t flags) {
    self[1] = nullptr;
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_140cb7d50

// @f4 0x140cb7d90
// BSTScatterTableEntry<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140cb7da0 {
extern int DAT_1438cce00;
extern uint64_t DAT_1438cc980;

struct OwnedObject
{
    uint64_t unk00;
    uint64_t unk08;
    void* payload;             // 0x10
};

void MemoryManager_UpdateInitState(uint64_t* heap, int* state);
void MemoryManager_Deallocate(uint64_t* heap, OwnedObject* object, int mode);

void* BSTScatterTableEntry_scalar_deleting_destructor_6(OwnedObject* object, uint32_t flags)
{
    object->payload = 0;

    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_140cb7da0

// @f4 0x140cb7de0
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::`scalar deleting dest
namespace f4m_140cb7df0 {
// The global heap and its singleton state (2 = initialised).
extern char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, int* state);
void MemoryManager_Deallocate(void* heap, void* block, bool aligned);

struct Object140cb7df0 {
    void* vftable;  // 00
    char pad08[8];
    void* link;     // 10

    Object140cb7df0* BSTScatterTableEntry_scalar_deleting_destructor_7(uint32_t flags);
};

// Scalar deleting destructor: clear the link, then free the object when asked.
Object140cb7df0* Object140cb7df0::BSTScatterTableEntry_scalar_deleting_destructor_7(uint32_t flags)
{
    link = NULL;
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140cb7df0

// @f4 0x140cb7e40
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:562
namespace f4m_140cb7e50 {
struct _140cb7e50_VolInt {
    volatile long v;
    _140cb7e50_VolInt() {}
    explicit _140cb7e50_VolInt(long x) : v(x) {}
};

static __forceinline long _140cb7e50_Cas(volatile long* p, volatile long d, volatile long e) {
    return _InterlockedCompareExchange(p, d, e);
}


struct _140cb7e50_Lock;


extern "C" {
    __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);
    void __fastcall BSResource_REntryCache_AcquireIfExistImpl(_140cb7e50_Lock* self, void* arg);
}


struct _140cb7e50_Lock {
    _140cb7e50_VolInt lock;

    __forceinline void LockRead() {
        uint32_t spins = 0;
        int32_t cur = lock.v & 0x7FFFFFFF;
        long prev = _140cb7e50_Cas(&lock.v, cur + 1, cur);
        while (prev != cur) {
            if (prev < 0) {
                if (spins < 10000) {
                    ++spins;
                    Sleep(0);
                } else {
                    Sleep(1);
                }
                cur = lock.v & 0x7FFFFFFF;
            } else {
                cur = prev & 0x7FFFFFFF;
            }
            prev = _140cb7e50_Cas(&lock.v, cur + 1, cur);
        }
    }

    // Acquires shared read spin lock, invokes helper, and releases lock.
    // src: reasoned name
    void WithReadLock_140cb7e50(void* arg);
};


void _140cb7e50_Lock::WithReadLock_140cb7e50(void* arg) {
    LockRead();
    BSResource_REntryCache_AcquireIfExistImpl(this, arg);
    _InterlockedDecrement(&lock.v);
}
}   // namespace f4m_140cb7e50

// @f4 0x140cb7ef0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:296
namespace f4m_140cb7f00 {
struct Key
{
    uint32_t lo;    // 00
    uint32_t hi;    // 04
    uint32_t extra; // 08

    uint64_t Wide() const { return ((uint64_t)hi << 32) | lo; }
    bool operator==(const Key& a_rhs) const { return (Wide() == a_rhs.Wide()) & (extra == a_rhs.extra); }
};

struct Entry
{
    Key key;                // 00
    volatile long refCount; // 0C
};

extern Entry DAT_1436f10c8;

Entry** BSResource_REntryCache_Search(void* a_map, const Key* a_key, Entry* a_sentinel);

Entry* BSResource_REntryCache_AcquireIfExistImpl(void* a_map, const Key* a_key)
{
    Entry* result = 0;
    Entry** slot = BSResource_REntryCache_Search(a_map, a_key, &DAT_1436f10c8);
    if (slot) {
        Entry* entry = *slot;
        if (entry && entry != &DAT_1436f10c8 && entry->key == *a_key) {
            _InterlockedIncrement(&entry->refCount);
            _mm_mfence();
            result = entry;
        }
    }
    return result;
}
}   // namespace f4m_140cb7f00

// @f4 0x140cb7f70
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Acq   bsresourceentrycache.h:92
namespace f4m_140cb7f80 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

struct BSSafeSleep
{
	unsigned int uiCount;

	void Wait()
	{
		if (uiCount < 10000)
		{
			++uiCount;
			Sleep(0);
		}
		else
			Sleep(1);
	}
};

struct Ctrl
{
	volatile long iValue;

	long CompareExchange(volatile long aiComparand, volatile long aiExchange)
	{
		return _InterlockedCompareExchange(&iValue, aiExchange, aiComparand);
	}
};

void BSResource_REntryCache_AcquireReadCtrl(Ctrl* apCtrl, BSSafeSleep& arSleep)
{
	long iExpected = apCtrl->iValue & 0x7fffffff;
	long iOld;
	while ((iOld = apCtrl->CompareExchange(iExpected, iExpected + 1)) != iExpected)
	{
		if (iOld < 0)
		{
			arSleep.Wait();
			iExpected = apCtrl->iValue;
		}
		else
			iExpected = iOld;
		iExpected &= 0x7fffffff;
	}
}
}   // namespace f4m_140cb7f80

// @f4 0x140cb8000
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140cb8010 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_5(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cb8010

// @f4 0x140cb8060
// BSTArray<BGSCharacterMorph::Group const *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140cb8070 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_6(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cb8070

// @f4 0x140cb80c0
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140cb80d0 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_7(PointerArray* array, void* const& item) {
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&array->allocator);
    uint32_t index = array->base.AddUninitialized(functor, array->allocator.capacity, 8);
    if (index != 0xffffffff) {
        void** elements = static_cast<void**>(array->allocator.data);
        void** slot = &elements[index];
        if (slot) {
            *slot = item;
        }
    }
    return index;
}
}   // namespace f4m_140cb80d0

// @f4 0x140cb8120
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Add   bstobjectarena.h:176
namespace f4m_140cb8130 {
// A block pool that counts its slots at +0x38.  src: reasoned name (PointerBlockPool)
struct PointerBlockPool {
    char unknown000[0x38];
    uint32_t count;
};

void** BSTObjectArena_Reserve(PointerBlockPool* pool);

// Stores the pointer in a fresh slot and returns the slot's index.
uint32_t BSTObjectArena_Add(PointerBlockPool* pool, void* const* value)
{
    void** slot = BSTObjectArena_Reserve(pool);
    if (slot)
        *slot = *value;
    return pool->count - 1;
}
}   // namespace f4m_140cb8130

// @f4 0x140cb8190
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cb81a0 {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 8  /* sizeof(BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*) */);
}
}   // namespace f4m_140cb81a0

// @f4 0x140cb81d0
// BSTArray<BGSCharacterMorph::Group const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cb81e0 {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterMorph_Group;

// A BSTArray of BGSCharacterMorph::Group pointers: the heap block followed by the element count.
struct BGSCharacterMorphGroupArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized(BGSCharacterMorphGroupArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterMorph_Group*));
}
}   // namespace f4m_140cb81e0

// @f4 0x140cb8210
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cb8220 {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterTint_Template_Entry;

// A BSTArray of BGSCharacterTint::Template::Entry pointers: the heap block followed by the element count.
struct BGSCharacterTintEntryArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_2(BGSCharacterTintEntryArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Entry*));
}
}   // namespace f4m_140cb8220

// @f4 0x140cb8250
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140cb8260 {
// Element type of the array; only its pointer is ever stored.
struct BGSCharacterTint_Template_Group;

// A BSTArray of BGSCharacterTint::Template::Group pointers: the heap block followed by the element count.
struct BGSCharacterTintGroupArray {
    BSTArrayHeapAllocator heap;
    BSTArrayBase base;
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t BSTArray_AddUninitialized_3(BGSCharacterTintGroupArray* array)
{
    uint32_t currentCapacity = array->heap.capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(&array->heap);
    return array->base.AddUninitialized(allocator, currentCapacity, sizeof(BGSCharacterTint_Template_Group*));
}
}   // namespace f4m_140cb8260

// @f4 0x140cb8290
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString const &,float,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cb82a0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb82a0

// @f4 0x140cb82e0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cb82f0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_2(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb82f0

// @f4 0x140cb8330
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cb8340 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_3(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8340

// @f4 0x140cb8380
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cb8390 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_4(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 40;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8390

// @f4 0x140cb83d0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cb83e0 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_5(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 16;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb83e0

// @f4 0x140cb8420
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140cb8430 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_6(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8430

// @f4 0x140cb8470
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVSt   bstscattertable.h:1665
namespace f4m_140cb8480 {
class MemoryManager;
class ArrayAllocator;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t bytes, uint32_t alignment, bool aligned);

void* BSTScatterTableHeapAllocator_Allocate_7(ArrayAllocator*, uint32_t count)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    const size_t elementSize = 24;
    return MemoryManager_Allocate(&DAT_1438cc980, count * elementSize, 0, false);
}
}   // namespace f4m_140cb8480

// @f4 0x140cb84c0
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Begin   bstobjectarena.h:554
namespace f4m_140cb84d0 {
struct Cursor {
    char* position;
    void* owner;

    Cursor() {}
    Cursor(char* positionValue, void* ownerValue) : position(positionValue), owner(ownerValue) {}
};

struct Container {
    char pad_00[8];
    void* field_08;
    char pad_10[8];
    char* field_18;
    char pad_20[8];
    char* field_28;
    char* field_30;
};

inline Cursor EmptyCursor(Container* container)
{
    char* begin = container->field_28;
    if (container->field_18 != 0) {
        char* limit = container->field_18 + 0x400;
        if (begin >= limit) {
            char* target = *reinterpret_cast<char**>(limit);
            if (target != 0) {
                begin = target;
            }
        }
    }
    return Cursor(begin, 0);
}

inline Cursor FilledCursor(Container* container)
{
    void* owner = container->field_08;
    return Cursor(owner != 0 ? container->field_30 : 0, owner);
}

// Builds a cursor from the container's two position fields and stores it in the result.
Cursor* BSTObjectArena_Begin(Container* container, Cursor* result)
{
    *result = container->field_30 == container->field_28 ? EmptyCursor(container) : FilledCursor(container);
    return result;
}
}   // namespace f4m_140cb84d0

// @f4 0x140cb8570
// BSTArray<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cb8580 {
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocator;  // BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*

// BSTArray<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BSTArrayHeapAllocator>
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cb8580

// @f4 0x140cb85a0
// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent> *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cb85b0 {
struct BSTEventSinkChargenCharacterUpdateEvent;  // BSTEventSink<ChargenCharacterUpdateEvent>

// BSTArray<BSTEventSink<ChargenCharacterUpdateEvent>*, BSTArrayHeapAllocator>
struct BSTEventSinkChargenCharacterUpdateEventPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void BSTEventSinkChargenCharacterUpdateEventPtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140cb85b0

// @f4 0x140cb85d0
// BSTArray<BGSCharacterMorph::Group const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cb85e0 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_Clear(BSTArrayOfPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140cb85e0

// @f4 0x140cb8600
// BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cb8610 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfIdPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_Clear_2(BSTArrayOfIdPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140cb8610

// @f4 0x140cb8630
// BSTArray<BGSCharacterTint::Template::Group const *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140cb8640 {
// BSTArray<T*, BSTArrayHeapAllocator> with a plain-pointer element: the allocator block, a spare word,
// then the element count.  src: modding community (array layout)
struct BSTArrayOfFormPointers : BSTArrayHeapAllocator, BSTArrayBase {
};

// Empties the array; the elements are plain pointers, so only the block may need freeing.
void BSTArray_Clear_3(BSTArrayOfFormPointers* self, bool freeMemory)
{
    if (self->data != nullptr) {
        if (freeMemory) {
            self->Deallocate();
        }
        self->size = 0;
    }
}
}   // namespace f4m_140cb8640

// @f4 0x140cb86a0
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Clear   bstobjectarena.h:367
namespace f4m_140cb86b0 {
// One block of the arena: 128 slots, then the link to the next block.
struct ArenaPage
{
    void* slots[128];
    ArenaPage* next;
};

struct ObjectArena
{
    void* unknown00;
    ArenaPage* head;        // 08: oldest block
    ArenaPage** tailLink;   // 10
    ArenaPage* current;     // 18: block being filled
    ArenaPage* freePages;   // 20
    void** writePos;        // 28
    void** readPos;         // 30
    uint32_t count;         // 38
};

void BSTObjectArenaScrapAlloc_Deallocate(ObjectArena* arena, ArenaPage* page);

inline void ReleaseHead(ObjectArena* arena, ArenaPage* page, ArenaPage* next, bool release)
{
    if (page == arena->current) {
        arena->writePos = 0;
        arena->readPos = 0;
        arena->tailLink = &arena->head;
        arena->current = 0;
    } else {
        arena->readPos = next->slots;
    }
    if (release) {
        BSTObjectArenaScrapAlloc_Deallocate(arena, page);
    } else {
        page->next = arena->freePages;
        arena->freePages = arena->head;
    }
    arena->head = next;
}

// Drops every queued slot; blocks are freed when release is set, else kept on the spare list.
void BSTObjectArena_Clear(ObjectArena* arena, bool release)
{
    while (arena->count) {
        ArenaPage* page = arena->head;
        ++arena->readPos;
        if (arena->readPos >= page->slots + 128) {
            ArenaPage* next = page->next;
            ReleaseHead(arena, page, next, release);
        }
        --arena->count;
    }
    while (arena->head) {
        ArenaPage* next = arena->head->next;
        ReleaseHead(arena, arena->head, next, release);
    }
    arena->current = 0;
    arena->writePos = 0;
    arena->readPos = 0;
    arena->tailLink = &arena->head;
    if (release) {
    while (arena->freePages) {
        ArenaPage* next = arena->freePages->next;
        BSTObjectArenaScrapAlloc_Deallocate(arena, arena->freePages);
        arena->freePages = next;
    }
    }
}
}   // namespace f4m_140cb86b0

// @f4 0x140cb87f0
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::ClearFront   bstobjectarena.h:346
namespace f4m_140cb8800 {
// BSTObjectArena_ClearFront: drops the oldest slot of a pool that keeps its slots in linked blocks of 128. When the first block is
// used up it is unlinked and either given back to the allocator or kept on the free list; the pool starts over
// when that block was also the last. The pool is a private stand-in.

struct SlotBlock
{
    void* slots[128];
    SlotBlock* next;
};

struct SlotPool
{
    void BSTObjectArena_ClearFront(bool releaseBlock);

    uint8_t unknown000[8];
    SlotBlock* head;
    SlotBlock** tail;
    SlotBlock* current;
    SlotBlock* freeBlocks;
    void** writeCursor;
    void** readCursor;
    uint32_t count;
};

void BSTObjectArenaScrapAlloc_Deallocate(SlotPool* pool, SlotBlock* block);

void SlotPool::BSTObjectArena_ClearFront(bool releaseBlock)
{
    ++readCursor;
    if (readCursor >= head->slots + 128)
    {
        SlotBlock* next = head->next;
        if (head == current)
        {
            tail = &head;
            writeCursor = 0;
            readCursor = 0;
            current = 0;
        }
        else
        {
            readCursor = next->slots;
        }
        if (releaseBlock)
        {
            BSTObjectArenaScrapAlloc_Deallocate(this, head);
        }
        else
        {
            head->next = freeBlocks;
            freeBlocks = head;
        }
        head = next;
    }
    --count;
}
}   // namespace f4m_140cb8800

// @f4 0x140cb8900
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:209
namespace f4m_140cb8910 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg0) = value1;
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arg3);
        *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = value2;
        uint32_t value3 = *reinterpret_cast<uint32_t*>((arg3 + 0x4));
        *reinterpret_cast<uint32_t*>((arg0 + 0x8)) = value3;
        uint32_t value4 = *reinterpret_cast<uint32_t*>((arg3 + 0x8));
        *reinterpret_cast<uint32_t*>((arg0 + 0xC)) = value4;
        uint32_t value5 = *reinterpret_cast<uint32_t*>((arg3 + 0xC));
        *reinterpret_cast<uint32_t*>((arg0 + 0x10)) = value5;
        uint32_t value6 = *reinterpret_cast<uint32_t*>((arg3 + 0x10));
        *reinterpret_cast<uint32_t*>((arg0 + 0x14)) = value6;
        uint32_t value7 = *reinterpret_cast<uint32_t*>((arg3 + 0x14));
        *reinterpret_cast<char**>((arg0 + 0x20)) = arg1;
        *reinterpret_cast<uint32_t*>((arg0 + 0x18)) = value7;
    }
}
}   // namespace f4m_140cb8910

// @f4 0x140cb8940
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:209
namespace f4m_140cb8950 {
// src: reasoned name (a short helper written out from its behaviour; its real name is not known yet).
void BSTScatterTableKernel_ConstructEntry_2(char* arg0, char* arg1, char* arg2, char* arg3)
{
    if (arg0 != 0) {
        uint32_t value1 = *reinterpret_cast<uint32_t*>(arg2);
        *reinterpret_cast<uint32_t*>(arg0) = value1;
        uint32_t value2 = *reinterpret_cast<uint32_t*>(arg3);
        *reinterpret_cast<char**>((arg0 + 0x8)) = arg1;
        *reinterpret_cast<uint32_t*>((arg0 + 0x4)) = value2;
    }
}
}   // namespace f4m_140cb8950

// @f4 0x140cb8960
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolic   bstscattertable.h:209
namespace f4m_140cb8970 {
void BSTScatterTableKernel_ConstructEntry_3(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140cb8970

// @f4 0x140cb8980
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:209
namespace f4m_140cb8990 {
void BSTScatterTableKernel_ConstructEntry_4(void* apArg1, void* apArg2, void* apArg3, void* apArg4)
{
    if (apArg1 != nullptr)
    {
        void* ptr = *(void**)apArg3;
        *(void**)apArg1 = ptr;

        void* ptr1 = *(void**)apArg4;
        *(void**)((uint8_t*)apArg1 + 8) = ptr1;
        *(void**)((uint8_t*)apArg1 + 0x10) = apArg2;
    }
}
}   // namespace f4m_140cb8990

// @f4 0x140cb89a0
// TESNPC::CopyMorphSlidersTo   tesnpc.h:685
namespace f4m_140cb89b0 {
// Clears the live entries of a slot array and resets its counters, then lets the owner's tracker know.
struct SlotEntry {
    uint32_t unk00;
    uint32_t key;
    void* held;
};

struct SlotArray {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;
    uint32_t used;
    uint32_t peak;
    uint64_t unk18;
    uint64_t unk20;
    SlotEntry* entries;
};

struct SlotOwner {
    void* unk000;
    void* unk008;
    void* unk010;
    void* unk018;
    void* unk020;
    void* unk028;
    void* unk030;
    void* unk038;
    void* unk040;
    void* unk048;
    void* unk050;
    void* unk058;
    void* unk060;
    void* unk068;
    void* unk070;
    void* unk078;
    void* unk080;
    void* unk088;
    void* unk090;
    void* unk098;
    void* unk0A0;
    void* unk0A8;
    void* unk0B0;
    void* unk0B8;
    void* unk0C0;
    void* unk0C8;
    void* unk0D0;
    void* unk0D8;
    void* unk0E0;
    void* unk0E8;
    void* unk0F0;
    void* unk0F8;
    void* unk100;
    void* unk108;
    void* unk110;
    void* unk118;
    void* unk120;
    void* unk128;
    void* unk130;
    void* unk138;
    void* unk140;
    void* unk148;
    void* unk150;
    void* unk158;
    void* unk160;
    void* unk168;
    void* unk170;
    void* unk178;
    void* unk180;
    void* unk188;
    void* unk190;
    void* unk198;
    void* unk1A0;
    void* unk1A8;
    void* unk1B0;
    void* unk1B8;
    void* unk1C0;
    void* unk1C8;
    void* unk1D0;
    void* unk1D8;
    void* unk1E0;
    void* unk1E8;
    void* unk1F0;
    void* unk1F8;
    void* unk200;
    void* unk208;
    void* unk210;
    void* unk218;
    void* unk220;
    void* unk228;
    void* unk230;
    void* unk238;
    void* unk240;
    void* unk248;
    void* unk250;
    void* unk258;
    void* unk260;
    void* unk268;
    void* unk270;
    void* unk278;
    void* unk280;
    void* unk288;
    void* unk290;
    void* unk298;
    void* unk2A0;
    void* unk2A8;
    void* unk2B0;
    void* unk2B8;
    void* unk2C0;
    void* unk2C8;
    void* unk2D0;
    void* unk2D8;
    void* unk2E0;
    void* unk2E8;
    void* unk2F0;
    void* tracker2f8;
};

void BSTScatterTableKernel_NoOpFunctor_8(SlotEntry* entry, uint32_t* key);
void BSTHashMapBase_CopyTo(void* tracker, SlotArray* array);

void TESNPC_CopyMorphSlidersTo(SlotOwner* self, SlotArray* array)
{
    SlotEntry* e = array->entries;
    if (e) {
        uint32_t n = array->count;
        if (n) {
            do {
                --n;
                if (e->held) {
                    BSTScatterTableKernel_NoOpFunctor_8(e, &e->key);
                    e->held = 0;
                }
                ++e;
            } while (n);
        }
    } else {
        array->count = 0;
    }
    array->used = array->count;
    array->peak = array->count;
    if (self->tracker2f8) {
        BSTHashMapBase_CopyTo(self->tracker2f8, array);
    }
}
}   // namespace f4m_140cb89b0

// @f4 0x140cb8a40
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Cre   bsresourceentrycache.h:770
namespace f4m_140cb8a50 {
struct HeapObject {
    uint8_t field_00[0x18];
    void* field_18;
    void* field_20;
    uint32_t field_28;
};

extern char DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(char* heap, int* state);
void* MemoryManager_Allocate(char* heap, size_t size, uint32_t alignment, bool flag);
void BSResource_EntryBase_ctor(HeapObject* object, void* argument);

// Allocates a heap object, initialises its base and clears its trailing fields.
HeapObject* BSResource_REntryCache_Create(void* owner, void* argument)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    HeapObject* object = static_cast<HeapObject*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(HeapObject), 0, false));
    if (object) {
        BSResource_EntryBase_ctor(object, argument);
        object->field_18 = 0;
        object->field_20 = 0;
        object->field_28 = 0;
        return object;
    }
    return 0;
}
}   // namespace f4m_140cb8a50

// @f4 0x140cb8ac0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSFixedString const &,float,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cb8ad0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8ad0

// @f4 0x140cb8b00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cb8b10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_2(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8b10

// @f4 0x140cb8b40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cb8b50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_3(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8b50

// @f4 0x140cb8b80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cb8b90 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_4(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8b90

// @f4 0x140cb8bc0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cb8bd0 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_5(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8bd0

// @f4 0x140cb8c00
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140cb8c10 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_6(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8c10

// @f4 0x140cb8c40
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVSt   bstscattertable.h:1666
namespace f4m_140cb8c50 {
class MemoryManager;

extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

extern void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
extern void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

void BSTScatterTableHeapAllocator_Deallocate_7(void*, void* block)
{
    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);

    MemoryManager_Deallocate(&DAT_1438cc980, block, false);
}
}   // namespace f4m_140cb8c50

// @f4 0x140cb8df0
// BSTHashMapBase<BSTHashMapTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTDefaultScatterTable<unsigned int,BGSChargenUtils::AxisRemappingData> > >::GetAt   bsthashmap.h:211
namespace f4m_140cb8e00 {
// BSTHashMapBase_GetAt: hashes a 32-bit key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cb8e00
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_5(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
};

struct Owner_140cb8e00
{
	void*           vtbl;   // 00
	Table_140cb8e00 table;  // 08

	void BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value);
};
void Owner_140cb8e00::BSTHashMapBase_GetAt(const uint32_t& a_key, void* a_value)
{
	Table_140cb8e00* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_5(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140cb8e00

// @f4 0x140cb8e90
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:301
namespace f4m_140cb8ea0 {
struct HashEntry_140cb8ea0 {
    void** key;       
    void* value;      
    HashEntry_140cb8ea0* next;  
};

struct HashTable_140cb8ea0 {
    uint32_t unk00;       
    uint32_t bucketCount; 
    uint32_t unk08;       
    uint32_t unk0c;       
    HashEntry_140cb8ea0* end;       
};

HashEntry_140cb8ea0* BSTScatterTableKernel_GetAt_6(HashTable_140cb8ea0* table, HashEntry_140cb8ea0* buckets, uint32_t hash, void** key)
{
    HashEntry_140cb8ea0* found = 0;
    if (buckets != 0) {
        HashEntry_140cb8ea0* entry = &buckets[(table->bucketCount - 1) & hash];
        if (entry != 0 && entry->next != 0) {
            void* wanted = *key;
            do {
                if (*entry->key == wanted) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != 0 && entry != table->end);
        }
    }
    return found;
}
}   // namespace f4m_140cb8ea0

// @f4 0x140cb8ef0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:301
namespace f4m_140cb8f00 {
// One entry of the hash map: key, value, chain link.
struct Entry140cb8f00 {
    uint32_t key;            // 00
    void* value;             // 08
    Entry140cb8f00* next;    // 10 (null when the slot is empty)
};

// A BSTScatterTable keyed by uint32_t.
struct ScatterTable140cb8f00 {
    char pad00[4];
    uint32_t capacity;          // 04
    char pad08[8];
    Entry140cb8f00* sentinel;   // 10 (end of chain)

    Entry140cb8f00* BSTScatterTableKernel_GetAt_7(Entry140cb8f00* entries, uint32_t hash, const uint32_t& key);
};

// BSTScatterTable::find: the entry for `key` in the chain of its bucket, or null.
Entry140cb8f00* ScatterTable140cb8f00::BSTScatterTableKernel_GetAt_7(Entry140cb8f00* entries, uint32_t hash, const uint32_t& key)
{
    Entry140cb8f00* result = NULL;
    if (entries != NULL)
    {
        Entry140cb8f00* entry = &entries[hash & (capacity - 1)];
        if (entry != NULL && entry->next != NULL)
        {
            do
            {
                if (entry->key == key)
                {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry != NULL && entry != sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140cb8f00

// @f4 0x140cb8f50
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:301
namespace f4m_140cb8f60 {
struct TableEntry {
    uint32_t key;
    uint32_t pad04;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_8(TableEntry* table, uint32_t hash, const uint32_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint32_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cb8f60

// @f4 0x140cb8fb0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:301
namespace f4m_140cb8fc0 {
struct Table
{
    uint8_t unknown000[4];
    uint32_t mask;
    uint8_t unknown008[8];
    void* sentinel;
};

struct Entry
{
    uint32_t key;
    uint8_t unknown004[0x1c];
    void* next;
};

Entry* BSTScatterTableKernel_GetAt_9(Table* table, Entry* buckets, uint32_t hash, uint32_t* key)
{
    Entry* result = NULL;
    if (buckets != NULL)
    {
        uint32_t index = (table->mask - 1) & hash;
        Entry* entry = &buckets[index];
        if (entry != NULL && entry->next != NULL)
        {
            uint32_t target = *key;
            do
            {
                if (entry->key == target)
                {
                    result = entry;
                    break;
                }
                entry = (Entry*)entry->next;
            }
            while (entry != NULL && entry != (Entry*)table->sentinel);
        }
    }
    return result;
}
}   // namespace f4m_140cb8fc0

// @f4 0x140cb9060
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolic   bstscattertable.h:301
namespace f4m_140cb9070 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_10(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_10(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cb9070

// @f4 0x140cb90c0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:301
namespace f4m_140cb90d0 {
struct TableEntry {
    uint64_t key;
    uint64_t value;
    TableEntry* next;
};

struct HashTable {
    uint32_t unk00;
    uint32_t capacity;
    uint64_t unk08;
    TableEntry* sentinel;

    TableEntry* BSTScatterTableKernel_GetAt_11(TableEntry* table, uint32_t hash, const uint64_t& key) const; // src: reasoned name (BSTScatterTable find)
};

TableEntry* HashTable::BSTScatterTableKernel_GetAt_11(TableEntry* table, uint32_t hash, const uint64_t& key) const {
    TableEntry* res = 0;
    if (table) {
        TableEntry* entry = &table[hash & (capacity - 1)];
        if (entry && entry->next) {
            uint64_t k = key;
            do {
                if (entry->key == k) {
                    res = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != sentinel);
        }
    }
    return res;
}
}   // namespace f4m_140cb90d0

// @f4 0x140cb9170
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1133
namespace f4m_140cb9180 {
struct ScatterEntry140cb9180 {
    BSFixedString* key;
    float value;
    ScatterEntry140cb9180* next;
};

struct ScatterTable140cb9180 {
    uint8_t pad00[0x4];
    uint32_t capacity;
    uint8_t pad08[0x8];
    ScatterEntry140cb9180* sentinel;
    uint8_t pad18[0x8];
    ScatterEntry140cb9180* entries;
};

extern void BSCRC32_GenerateCRC_2(uint32_t* hash, uint64_t key, uint32_t seed);

template <typename Traits>
class BSTScatterTableBase {
public:
    bool GetAtImpl(BSFixedString const& aKey, float& aValue) const;
};

// src: PC_PDB_2019 0x140cb9180
bool BSTScatterTableBase<int>::GetAtImpl(BSFixedString const& aKey, float& aValue) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, (uint64_t)aKey.pData, 0);

    ScatterEntry140cb9180* result = 0;
    ScatterEntry140cb9180* entries = ((ScatterTable140cb9180*)this)->entries;
    if (entries) {
        ScatterEntry140cb9180* entry = &entries[hash & (((ScatterTable140cb9180*)this)->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key->pData == aKey.pData) {
                    result = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != ((ScatterTable140cb9180*)this)->sentinel);
        }
    }

    bool found = result != 0;
    if (found)
        aValue = result->value;
    return found;
}
}   // namespace f4m_140cb9180

// @f4 0x140cb9210
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1133
namespace f4m_140cb9220 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cb9220
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cb9220* next;
};

struct HashMap_140cb9220
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cb9220* sentinel;
    uint64_t unk18;
    HashMapEntry_140cb9220* entries;
};

bool BSTScatterTableBase_GetAtImpl(const HashMap_140cb9220* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140cb9220* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cb9220* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140cb9220

// @f4 0x140cb92a0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:1133
namespace f4m_140cb92b0 {
void BSCRC32_GenerateCRC(uint32_t* a_result, uint32_t a_key, uint32_t a_seed);

struct HashMapEntry_140cb92b0
{
    uint32_t key;
    uint32_t pad04;
    void* value;
    HashMapEntry_140cb92b0* next;
};

struct HashMap_140cb92b0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashMapEntry_140cb92b0* sentinel;
    uint64_t unk18;
    HashMapEntry_140cb92b0* entries;
};

bool BSTScatterTableBase_GetAtImpl_2(const HashMap_140cb92b0* a_map, const uint32_t& a_key, void*& a_value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, a_key, 0);

    const HashMapEntry_140cb92b0* found = 0;
    if (a_map->entries) {
        const HashMapEntry_140cb92b0* entry = &a_map->entries[hash & (a_map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == a_key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != a_map->sentinel);
        }
    }

    bool result = found != 0;
    if (result) {
        a_value = found->value;
    }
    return result;
}
}   // namespace f4m_140cb92b0

// @f4 0x140cb9330
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1133
namespace f4m_140cb9340 {
// BSTScatterTableBase_GetAtImpl_3: hashes a 32-bit key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, uint32_t a_data, uint32_t a_seed);  // hashes a 32-bit key

struct Table_140cb9340
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_GetAt_5(void* a_entries, uint32_t a_hash, const uint32_t& a_key, void* a_value);
	void BSTScatterTableBase_GetAtImpl_3(const uint32_t& a_key, void* a_value);
};

void Table_140cb9340::BSTScatterTableBase_GetAtImpl_3(const uint32_t& a_key, void* a_value)
{
	Table_140cb9340* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	t->BSTScatterTableKernel_GetAt_5(t->entries, hash, a_key, a_value);
}
}   // namespace f4m_140cb9340

// @f4 0x140cb9380
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1133
namespace f4m_140cb9390 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_4(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140cb9390

// @f4 0x140cb9410
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:1133
namespace f4m_140cb9420 {
void BSCRC32_GenerateCRC_2(uint32_t *hash, const void *key, uint32_t unk);

// One chained entry of the map: the key, the value and the next entry.
struct HashEntry {
    const void *key;    // +0x00
    uint64_t value;     // +0x08
    HashEntry *next;    // +0x10
};

// The map: a bucket array of chained entries plus the end marker it stops at.
struct HashTable {
    uint32_t unk000;      // +0x00
    uint32_t mask;        // +0x04
    uint32_t unk008;      // +0x08
    uint32_t unk00c;      // +0x0c
    HashEntry *end;       // +0x10
    uint64_t unk018;      // +0x18
    HashEntry *buckets;   // +0x20
};

bool BSTScatterTableBase_GetAtImpl_5(HashTable *table, const void **key, uint64_t *out)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);

    HashEntry *found = 0;
    HashEntry *buckets = table->buckets;
    if (buckets) {
        uint64_t index = (table->mask - 1) & (uint64_t)hash;
        HashEntry *entry = &buckets[index];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
                if (!entry)
                    break;
            } while (entry != table->end);
        }
    }

    bool result = found != 0;
    if (result)
        *out = found->value;

    return result;
}
}   // namespace f4m_140cb9420

// @f4 0x140cb94b0
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:1133
namespace f4m_140cb94c0 {
void BSCRC32_GenerateCRC_2(uint32_t* result, uint64_t key, uint32_t seed);

struct HashEntry_140cb94c0
{
    uint64_t key;
    uint64_t value;
    HashEntry_140cb94c0* next;
};

struct HashMap_140cb94c0
{
    uint32_t unk00;
    uint32_t capacity;
    uint32_t unk08;
    uint32_t unk0C;
    HashEntry_140cb94c0* sentinel;
    uint64_t unk18;
    HashEntry_140cb94c0* entries;
};

bool BSTScatterTableBase_GetAtImpl_6(HashMap_140cb94c0* map, const uint64_t* key, uint64_t* value)
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    HashEntry_140cb94c0* found = nullptr;
    if (map->entries) {
        HashEntry_140cb94c0* entry = &map->entries[hash & (map->capacity - 1)];
        if (entry && entry->next) {
            do {
                if (entry->key == *key) {
                    found = entry;
                    break;
                }
                entry = entry->next;
            } while (entry && entry != map->sentinel);
        }
    }
    bool result = found != nullptr;
    if (result) {
        *value = found->value;
    }
    return result;
}
}   // namespace f4m_140cb94c0

// @f4 0x140cb9550
// BSTScatterTableBase<BSTScatterTableTraits<enum BGSHeadPart::HeadPartType,unsigned int,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<enum BGSHeadPart::HeadPartType>,BSTScatterTableHe   bstscattertable.h:1133
namespace f4m_140cb9560 {
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

bool BSTScatterTableBase_GetAtImpl_7(const void* table, const uint32_t* key, uint32_t* outValue)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);

    const uint8_t* base = static_cast<const uint8_t*>(table);
    const uint8_t* entries = *reinterpret_cast<const uint8_t* const*>(base + 0x20);
    const uint8_t* found = nullptr;

    if (entries != nullptr) {
        uint32_t capacity = *reinterpret_cast<const uint32_t*>(base + 0x4);
        const uint8_t* entry = entries + (static_cast<size_t>(hash & (capacity - 1)) << 4);
        if (entry != nullptr && *reinterpret_cast<const uint8_t* const*>(entry + 0x8) != nullptr) {
            do {
                if (*reinterpret_cast<const uint32_t*>(entry) == *key) {
                    found = entry;
                    break;
                }
                entry = *reinterpret_cast<const uint8_t* const*>(entry + 0x8);
            } while (entry != nullptr && entry != *reinterpret_cast<const uint8_t* const*>(base + 0x10));
        }
    }

    bool ok = (found != nullptr);
    if (ok) {
        *outValue = *reinterpret_cast<const uint32_t*>(found + 0x4);
    }
    return ok;
}
}   // namespace f4m_140cb9560

// @f4 0x140cb9620
// BSResource::EntryDBBase<BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> > >::GetEntry   bsresourceentrydb.h:795
namespace f4m_140cb9630 {
struct Handle {
    void* value;
};

struct Owner {
    char pad_a[0x80];
    char table;
};

extern void* BSResource_REntryCache_Acquire(char* table, void* key, void (*callback)());
extern void BSResource_REntryCache_NoOpFunctor();
extern void* BSResource_REntryCache_AcquireIfExist(char* table, void* key);
extern void BSResource_SDirectory2_GetReader(Handle* handle);
extern bool BSResource_SDirectory2_Exists(void* value, void* key);
extern void* BSResource_REntryCache_Acquire_2(char* table, void* key, Handle** handle);
extern void SDirectory2_HandlePolicy_ReleaseReader(void* value);

// Finds or creates an entry and stores it through the output pointer.
bool BSResource_EntryDBBase_GetEntry(Owner* owner, void* key, void** output, bool create)
{
    void* entry;
    if (create) {
        entry = BSResource_REntryCache_Acquire(&owner->table, key, BSResource_REntryCache_NoOpFunctor);
    } else {
        entry = BSResource_REntryCache_AcquireIfExist(&owner->table, key);
        if (!entry) {
            Handle handle;
            BSResource_SDirectory2_GetReader(&handle);
            if (BSResource_SDirectory2_Exists(handle.value, key)) {
                Handle* pointer = &handle;
                entry = BSResource_REntryCache_Acquire_2(&owner->table, key, &pointer);
            }
            SDirectory2_HandlePolicy_ReleaseReader(handle.value);
        }
    }
    *output = entry;
    return entry != 0;
}
}   // namespace f4m_140cb9630

// @f4 0x140cb96f0
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:236
namespace f4m_140cb9700 {
// The same machine code as BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString>,BSTStaticHashMapBase<BSFixedString,IBSTCreator<IProcedure>*,256,BSTScatterTableDefaultHashPolicy>::Allocator<BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>>,256>>::GetNewEntry(BSTScatterTableEntry<BSFixedString,IBSTCreator<IProcedure>*,BSTScatterTableDefaultKVStorage>*) (0x140011ca0); the declarations below are named after that copy's types.

// BSTScatterTableEntry<BSFixedString, IBSTCreator<IProcedure>*>: one slot of the hash table.
struct BSFixedStringIBSTCreatorIProcedureEntry {
    void* key;
    void* value;
    BSFixedStringIBSTCreatorIProcedureEntry* next;
};

// BSTScatterTableKernel for keys BSFixedString and values IBSTCreator<IProcedure>*: the counts of a hash table.
struct BSFixedStringIBSTCreatorIProcedureEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry_6(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry_6(BSFixedStringIBSTCreatorIProcedureEntry* entries)
{
    BSFixedStringIBSTCreatorIProcedureEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cb9700

// @f4 0x140cb9750
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:236
namespace f4m_140cb9760 {
// BSTScatterTableEntry<uint, BGSCharacterMorph::Group*>: one slot of the hash table.
struct UintBGSCharacterMorph_GroupEntry {
    uint32_t key;
    void* value;
    UintBGSCharacterMorph_GroupEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCharacterMorph::Group*: the counts of a hash table.
struct UintBGSCharacterMorph_GroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCharacterMorph_GroupEntry* GetNewEntry(UintBGSCharacterMorph_GroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCharacterMorph_GroupEntry* UintBGSCharacterMorph_GroupEntryKernel::GetNewEntry(UintBGSCharacterMorph_GroupEntry* entries)
{
    UintBGSCharacterMorph_GroupEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cb9760

// @f4 0x140cb97b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:236
namespace f4m_140cb97c0 {
// BSTScatterTableEntry<uint, BGSCharacterTint::Template::Group*>: one slot of the hash table.
struct UintBGSCharacterTint_Template_GroupEntry {
    uint32_t key;
    void* value;
    UintBGSCharacterTint_Template_GroupEntry* next;
};

// BSTScatterTableKernel for keys uint and values BGSCharacterTint::Template::Group*: the counts of a hash table.
struct UintBGSCharacterTint_Template_GroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    UintBGSCharacterTint_Template_GroupEntry* GetNewEntry(UintBGSCharacterTint_Template_GroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
UintBGSCharacterTint_Template_GroupEntry* UintBGSCharacterTint_Template_GroupEntryKernel::GetNewEntry(UintBGSCharacterTint_Template_GroupEntry* entries)
{
    UintBGSCharacterTint_Template_GroupEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cb97c0

// @f4 0x140cb9810
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:236
namespace f4m_140cb9820 {
class ScatterTable
{
public:
    struct Entry
    {
        unsigned char unknown000[0x20];
        Entry* next;
    };

    Entry* BSTScatterTableKernel_GetNewEntry_7(Entry* entries);

    unsigned char unknown000[4];
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeIndex;
};

ScatterTable::Entry* ScatterTable::BSTScatterTableKernel_GetNewEntry_7(Entry* entries)
{
    Entry* entry = 0;
    if (freeCount != 0)
    {
        uint32_t mask = capacity - 1;
        do
        {
            freeIndex = (freeIndex - 1) & mask;
            Entry* candidate = &entries[freeIndex];
            if (candidate->next == 0)
                entry = candidate;
        } while (entry == 0);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cb9820

// @f4 0x140cb9870
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:236
namespace f4m_140cb9880 {
struct HashEntry_140cb9880
{
    uint64_t value;     // 00
    HashEntry_140cb9880* next;    // 08
};

struct HashTable_140cb9880
{
    uint32_t unk00;       // 00
    uint32_t capacity;    // 04
    uint32_t freeCount;   // 08
    uint32_t freeOffset;  // 0C
};

// Finds an unused entry in the table's storage, scanning down from the last free slot.
HashEntry_140cb9880* BSTScatterTableKernel_GetNewEntry_3(HashTable_140cb9880* table, HashEntry_140cb9880* entries)
{
    HashEntry_140cb9880* result = 0;
    if (table->freeCount != 0) {
        uint32_t mask = table->capacity - 1;
        do {
            table->freeOffset = (table->freeOffset - 1) & mask;
            HashEntry_140cb9880* entry = &entries[table->freeOffset];
            if (entry->next == 0) {
                result = entry;
            }
        } while (result == 0);
        --table->freeCount;
    }
    return result;
}
}   // namespace f4m_140cb9880

// @f4 0x140cb98c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolic   bstscattertable.h:236
namespace f4m_140cb98d0 {
// BSTScatterTableEntry<BGSCharacterMorph::Group*, BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>*>: one slot of the hash table.
struct BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry {
    void* key;
    void* value;
    BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* next;
};

// BSTScatterTableKernel for keys BGSCharacterMorph::Group* and values BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>*: the counts of a hash table.
struct BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* GetNewEntry(BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntryKernel::GetNewEntry(BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* entries)
{
    BGSCharacterMorph_GroupBSTArrayBGSCharacterMorph_PresetBSTArrayHeapAllocatorEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cb98d0

// @f4 0x140cb9920
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:236
namespace f4m_140cb9930 {
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>*, BGSCharacterTint::Template::Group*>: one slot of the hash table.
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry {
    void* key;
    void* value;
    BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* next;
};

// BSTScatterTableKernel for keys BSTArray<BGSCharacterTint::Template::Entry*,BSTArrayHeapAllocator>* and values BGSCharacterTint::Template::Group*: the counts of a hash table.
struct BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntryKernel {
    uint32_t pad00;
    uint32_t capacity;   // a power of two
    uint32_t freeCount;
    uint32_t freeIndex;  // where the search for a free entry goes on

    // BSTScatterTableKernel::GetNewEntry  // src: modding community (Buffout 4 PDB)
    BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* GetNewEntry(BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntryKernel::GetNewEntry(BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* entries)
{
    BSTArrayBGSCharacterTint_Template_EntryBSTArrayHeapAllocatorBGSCharacterTint_Template_GroupEntry* entry = nullptr;
    if (freeCount) {
        uint32_t mask = capacity - 1;
        do {
            freeIndex = (freeIndex - 1) & mask;
            if (!entries[freeIndex].next) {
                entry = &entries[freeIndex];
            }
        } while (!entry);
        --freeCount;
    }
    return entry;
}
}   // namespace f4m_140cb9930

// @f4 0x140cb99a0
// BSTScatterTableDefaultHashPolicy<BSFixedString const &>::Hash   bstscattertable.h:1634
namespace f4m_140cb99b0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140cb99b0

// @f4 0x140cb99c0
// BSTScatterTableDefaultHashPolicy<BGSCharacterMorph::Group const *>::Hash   bstscattertable.h:1634
namespace f4m_140cb99d0 {
struct Key;
struct Context;

// A 32-bit handle.  src: reasoned name
struct Handle {
    uint32_t value;
};

void BSCRC32_GenerateCRC_2(Handle* handle, Key* key, int flags);

// Returns the handle for the key.
uint32_t BSTScatterTableDefaultHashPolicy_Hash_2(Context* context, Key** key)
{
    Handle handle;
    BSCRC32_GenerateCRC_2(&handle, *key, 0);
    return handle.value;
}
}   // namespace f4m_140cb99d0

// @f4 0x140cb99e0
// BSTScatterTableDefaultHashPolicy<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *>::Hash   bstscattertable.h:1634
namespace f4m_140cb99f0 {
void BSCRC32_GenerateCRC_2(uint32_t* hash, const char* key, uint32_t seed);

struct BSCStringHashPolicy {
    uint32_t operator()(const char* const& key) const;
};

// src: reasoned name (hashes a string key for a scatter table)
uint32_t BSCStringHashPolicy::operator()(const char* const& key) const
{
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    return hash;
}
}   // namespace f4m_140cb99f0

// @f4 0x140cb9c50
// BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator>::InitialReserve   bstarray.inl:1486
namespace f4m_140cb9c60 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
struct Array {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;

    void BSTArray_InitialReserve(uint32_t count);
};

void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t count, uint32_t itemSize);

// Reserves room for the count, growing through the allocator.
void Array::BSTArray_InitialReserve(uint32_t count)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(&allocator);
    BSTArrayBase_InitialReserve(&base, functor, count, 32);
}
}   // namespace f4m_140cb9c60

// @f4 0x140cb9d80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:148
namespace f4m_140cb9d90 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140cb9d90

// @f4 0x140cb9d90
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:148
namespace f4m_140cb9da0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_2()
{
}
}   // namespace f4m_140cb9da0

// @f4 0x140cb9da0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:148
namespace f4m_140cb9db0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_3()
{
}
}   // namespace f4m_140cb9db0

// @f4 0x140cb9db0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:148
namespace f4m_140cb9dc0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_4()
{
}
}   // namespace f4m_140cb9dc0

// @f4 0x140cb9dc0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:148
namespace f4m_140cb9dd0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_5()
{
}
}   // namespace f4m_140cb9dd0

// @f4 0x140cb9dd0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolic   bstscattertable.h:148
namespace f4m_140cb9de0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_6()
{
}
}   // namespace f4m_140cb9de0

// @f4 0x140cb9de0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:148
namespace f4m_140cb9df0 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor_7()
{
}
}   // namespace f4m_140cb9df0

// @f4 0x140cb9df0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::NoO   bsresourceentrycache.h:69
namespace f4m_140cb9e00 {
// Does nothing (an empty override or callback).
void BSResource_REntryCache_NoOpFunctor()
{
}
}   // namespace f4m_140cb9e00

// @f4 0x140cb9e00
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::PageEnd   bstobjectarena.h:66
namespace f4m_140cb9e10 {
void* BSTObjectArena_PageEnd(void* rcx)
{
    return (void*)((uintptr_t)rcx + 0x400);
}
}   // namespace f4m_140cb9e10

// @f4 0x140cb9e10
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::PageEndT   bstobjectarena.h:68
namespace f4m_140cb9e20 {
// Object holding a second part at offset 0x400.
struct LargeObject
{
    uint8_t pad000[0x400];
    uint8_t tail[1];  // 0x400

    uint8_t* BSTObjectArena_PageEndT();
};

// Returns the part that starts at offset 0x400.
uint8_t* LargeObject::BSTObjectArena_PageEndT()
{
    return tail;
}
}   // namespace f4m_140cb9e20

// @f4 0x140cb9e20
// BGSCharacterMorph::FacialBoneRegion::QAssociatedHeadPartType   bgscharactermorph.h:198
namespace f4m_140cb9e30 {
struct GetterTarget_140cb9e30
{
    int unk00;
    int unk04;
    int unk08;
    int unk0c;
    int unk10;
    int unk14;
    int unk18;
    int unk1c;
    int unk20;
    int unk24;
    int unk28;
    int unk2c;
    int unk30;
    int unk34;
    int unk38;
    int unk3c;
};

// Reads the 32-bit value at offset 0x3c.
int BGSCharacterMorph_FacialBoneRegion_QAssociatedHeadPartType(const GetterTarget_140cb9e30* object)
{
    return object->unk3c;
}
}   // namespace f4m_140cb9e30

// @f4 0x140cb9e30
// BGSCharacterMorph::FacialBoneRegion::QAssociatedMorphGroupName   bgscharactermorph.h:192
namespace f4m_140cb9e40 {
struct Stand {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;

    uint64_t* BGSCharacterMorph_FacialBoneRegion_QAssociatedMorphGroupName();
};

// Returns the address of the member at +0x30.
uint64_t* Stand::BGSCharacterMorph_FacialBoneRegion_QAssociatedMorphGroupName()
{
    return &unk30;
}
}   // namespace f4m_140cb9e40

// @f4 0x140cb9e40
// BGSCharacterMorph::FacialBoneRegion::QAssociatedMorphSliders   bgscharactermorph.h:209
namespace f4m_140cb9e50 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint64_t unk38;
    uint64_t unk40;
    uint64_t unk48;
    uint64_t unk50;
    uint64_t unk58;
    uint64_t unk60;
    uint64_t unk68;
    uint8_t unk70;
};

void* BGSCharacterMorph_FacialBoneRegion_QAssociatedMorphSliders(UnkObject* self) {
    return &self->unk70;
}
}   // namespace f4m_140cb9e50

// @f4 0x140cb9e50
// BGSCharacterMorph::FacialBoneRegion::QAssociatedTintSlot   bgscharactermorph.h:195
namespace f4m_140cb9e60 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* BGSCharacterMorph_FacialBoneRegion_QAssociatedTintSlot(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_140cb9e60

// @f4 0x140cb9e60
// TESRace::QAvailableHairColors   tesrace.h:606
namespace f4m_140cb9e70 {
struct FUN_140cb9e70_Struct {
    uint8_t unk00[0x698];
    void* unk698[0x1];
};

struct FUN_140cb9e70_Data {
    uint8_t unk00[0x20];
    void* unk20;
};

extern "C" void* TESRace_QAvailableHairColors(FUN_140cb9e70_Struct* self, int32_t index)
{
    void** array = (void**)self->unk698;
    void* ptr = array[index];

    if (ptr != nullptr)
    {
        FUN_140cb9e70_Data* data = (FUN_140cb9e70_Data*)ptr;
        return data->unk20;
    }

    return nullptr;
}
}   // namespace f4m_140cb9e70

// @f4 0x140cb9e80
// TESRace::QAvailableHeadPresets   tesrace.h:608
namespace f4m_140cb9e90 {
// Per-sex face data attached to a race; pPresetNPCsA holds the chargen head presets. // src: PDB 1.10.155
struct FaceRelatedData // src: PDB 1.10.155
{
    void* unk00;
    void* unk08;
    void* unk10;
    FaceRelatedData* pPresetNPCsA; // 0x18
};

struct TESRace // src: PDB 1.10.155
{
    char unk000[0x698];
    FaceRelatedData* pFaceRelatedData[2]; // 0x698
};

// TESRace::QAvailableHeadPresets -- returns the head preset list for a sex. // src: PDB 1.10.155
FaceRelatedData* __fastcall TESRace_QAvailableHeadPresets(TESRace* thisPtr, int aeSex)
{
    FaceRelatedData* result = thisPtr->pFaceRelatedData[aeSex];
    if (result != nullptr)
        return result->pPresetNPCsA;
    return result;
}
}   // namespace f4m_140cb9e90

// @f4 0x140cb9ea0
// BGSHeadPart::QChargenConditions   bgsheadpart.h:134
namespace f4m_140cb9eb0 {
struct Obj { char m_pad[1]; };
Obj* BGSHeadPart_QChargenConditions(Obj* self) { return (Obj*)((char*)self + 0x168); }
}   // namespace f4m_140cb9eb0

// @f4 0x140cb9eb0
// BGSCharacterTint::Template::Group::QChargenIndex   bgscharactertint.h:441
namespace f4m_140cb9ec0 {
// The object this getter reads.
struct UnkObject_140cb9ec0 {
    int32_t unk00;  // +0x00
    int32_t unk04;  // +0x04
    int32_t unk08;  // +0x08
    int32_t unk0c;  // +0x0c
};

int32_t Template_Group_QChargenIndex(UnkObject_140cb9ec0 *object)
{
    return object->unk0c;
}
}   // namespace f4m_140cb9ec0

// @f4 0x140cb9ec0
// BGSChargenUtils::QComplexionCount   chargenutils.h:142
namespace f4m_140cb9ed0 {
// The record the owner below points to at +0x90; a 32-bit value at +0x10.
struct LinkedRecord_140cb9ed0
{
	void* unk00;
	void* unk08;
	unsigned int m_value;  // 10
};

// An object pointing to a record at +0x90 (its earlier fields are not known here).
struct RecordHolder_140cb9ed0
{
	void* unk00;
	void* unk08;
	void* unk10;
	void* unk18;
	void* unk20;
	void* unk28;
	void* unk30;
	void* unk38;
	void* unk40;
	void* unk48;
	void* unk50;
	void* unk58;
	void* unk60;
	void* unk68;
	void* unk70;
	void* unk78;
	void* unk80;
	void* unk88;
	LinkedRecord_140cb9ed0* m_record;  // 90

	unsigned int BGSChargenUtils_QComplexionCount() const;
};

// The 32-bit value at +0x10 of the linked record.
unsigned int RecordHolder_140cb9ed0::BGSChargenUtils_QComplexionCount() const
{
	return m_record->m_value;
}
}   // namespace f4m_140cb9ed0

// @f4 0x140cb9ed0
// BGSColorForm::QConditions   bgscolorform.h:60
namespace f4m_140cb9ee0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
};

void* BGSColorForm_QConditions(UnkObject* self) {
    return &self->unk38;
}
}   // namespace f4m_140cb9ee0

// @f4 0x140cb9ee0
// BGSCharacterTint::Template::Palette::QDefaultIndex   bgscharactertint.h:354
namespace f4m_140cb9ef0 {
// Stand-in for the block this accessor reads a counter from.
struct CounterBlock
{
    void *unk00;
    void *unk08;
    void *unk10;
    void *unk18;
    void *unk20;
    int unk28;
};

int Template_Palette_QDefaultIndex(CounterBlock *self)
{
    return self->unk28;
}
}   // namespace f4m_140cb9ef0

// @f4 0x140cb9ef0
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::QEmpty   bstobjectarena.h:157
namespace f4m_140cb9f00 {
class NiAVObject {
public:
    bool BSTObjectArena_QEmpty();

    void* vtable;
    uint8_t pad8[0x30];
    uint32_t flags;
};

bool NiAVObject::BSTObjectArena_QEmpty()
{
    return flags == 0;
}
}   // namespace f4m_140cb9f00

// @f4 0x140cb9f00
// BGSCharacterTint::Template::Group::QEntryCount   bgscharactertint.h:446
namespace f4m_140cb9f10 {
struct ObjectWithValue20 {
  void *unk00;
  void *unk08;
  void *unk10;
  void *unk18;
  uint32_t value20;
};

// src: reasoned name: reads the 32-bit value at offset 0x20.
uint32_t ReadValue20(const ObjectWithValue20 *object) {
  return object->value20;
}
}   // namespace f4m_140cb9f10

// @f4 0x140cb9f10
// TESRace::QFaceDetailsTextureSets   tesrace.h:970
namespace f4m_140cb9f20 {
// TESRace::FaceRelatedData  // src: PDB 1.10.155
struct FaceRelatedData
{
    void* pTintingTemplate;
    void* pFaceDetailsTextureSetsA; // src: PDB 1.10.155
};

// TESRace  // src: PDB 1.10.155
struct TESRace
{
    char pad0[0x698];
    FaceRelatedData* pFaceRelatedData[2]; // src: PDB 1.10.155
};

// TESRace::QFaceDetailsTextureSets  // src: PDB 1.10.155
FaceRelatedData* TESRace_QFaceDetailsTextureSets(TESRace* aThis, int aeSex)
{
    FaceRelatedData* result = aThis->pFaceRelatedData[aeSex];
    if (result != nullptr)
        return (FaceRelatedData*)result->pFaceDetailsTextureSetsA;
    return result;
}
}   // namespace f4m_140cb9f20

// @f4 0x140cb9f30
// BGSCharacterTint::Template::Entry::QIsChargenDetail   bgscharactertint.h:247
namespace f4m_140cb9f40 {
// An object with a flag byte at +0x1E (its earlier fields are not known here).
struct FlaggedObject
{
	void* unk00;
	void* unk08;
	void* unk10;
	int unk18;
	short unk1C;
	unsigned char m_flags;  // 1E

	bool Template_Entry_QIsChargenDetail() const;
};

// Tests flag bit 1.
bool FlaggedObject::Template_Entry_QIsChargenDetail() const
{
	return (m_flags & 2) > 0;
}
}   // namespace f4m_140cb9f40

// @f4 0x140cb9f40
// BSTScatterTableDefaultKVStorage<BSFixedString const &,float>::QKey   bstscattertable.h:1615
namespace f4m_140cb9f50 {
struct UnkObject_140cb9f50
{
    void* unk00;
};

// Returns the pointer stored in the object's first slot.
void* BSTScatterTableDefaultKVStorage_QKey(UnkObject_140cb9f50* object)
{
    return object->unk00;
}
}   // namespace f4m_140cb9f50

// @f4 0x140cb9f50
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCharacterMorph::Group const *>::QKey   bstscattertable.h:1615
namespace f4m_140cb9f60 {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_2(void* object)
{
    return object;
}
}   // namespace f4m_140cb9f60

// @f4 0x140cb9f60
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCharacterTint::Template::Group const *>::QKey   bstscattertable.h:1615
namespace f4m_140cb9f70 {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableDefaultKVStorage_QKey_3(void* object)
{
    return object;
}
}   // namespace f4m_140cb9f70

// @f4 0x140cb9f70
// BSTScatterTableDefaultKVStorage<unsigned int,BGSChargenUtils::AxisRemappingData>::QKey   bstscattertable.h:1615
namespace f4m_140cb9f80 {
// Returns its argument unchanged.
void *BSTScatterTableDefaultKVStorage_QKey_4(void *value)
{
    return value;
}
}   // namespace f4m_140cb9f80

// @f4 0x140cb9f80
// BSTScatterTableDefaultKVStorage<unsigned int,enum LooksMenuEvent::EventType>::QKey   bstscattertable.h:1615
namespace f4m_140cb9f90 {
void* BSTScatterTableDefaultKVStorage_QKey_5(void* value)
{
    return value;
}
}   // namespace f4m_140cb9f90

// @f4 0x140cb9f90
// BSTScatterTableDefaultKVStorage<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *>::QKey   bstscattertable.h:1615
namespace f4m_140cb9fa0 {
void* BSTScatterTableDefaultKVStorage_QKey_6(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fa0

// @f4 0x140cb9fa0
// BSTScatterTableDefaultKVStorage<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *>::QKey   bstscattertable.h:1615
namespace f4m_140cb9fb0 {
void* BSTScatterTableDefaultKVStorage_QKey_7(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fb0

// @f4 0x140cb9fb0
// BSTScatterTableEntry<BSFixedString const &,float,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cb9fc0 {
__int64 BSTScatterTableEntry_QKey(const __int64* value)
{
    return *value;
}
}   // namespace f4m_140cb9fc0

// @f4 0x140cb9fc0
// BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cb9fd0 {
void* BSTScatterTableEntry_QKey_2(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fd0

// @f4 0x140cb9fd0
// BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cb9fe0 {
void* BSTScatterTableEntry_QKey_3(void* value)
{
    return value;
}
}   // namespace f4m_140cb9fe0

// @f4 0x140cb9fe0
// BSTScatterTableEntry<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cb9ff0 {
void* BSTScatterTableEntry_QKey_4(void* value)
{
    return value;
}
}   // namespace f4m_140cb9ff0

// @f4 0x140cb9ff0
// BSTScatterTableEntry<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cba000 {
void* BSTScatterTableEntry_QKey_5(void* value)
{
    return value;
}
}   // namespace f4m_140cba000

// @f4 0x140cba000
// BSTScatterTableEntry<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cba010 {
// src: reasoned name (returns the object it is called on)
void* ReturnSelf140cba010(void* object)
{
    return object;
}
}   // namespace f4m_140cba010

// @f4 0x140cba010
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140cba020 {
// Identity accessor: hands the object pointer back unchanged.
void* BSTScatterTableEntry_QKey_6(void* object)
{
    return object;
}
}   // namespace f4m_140cba020

// @f4 0x140cba020
// BGSCharacterTint::Template::Entry::QName   bgscharactertint.h:239
namespace f4m_140cba030 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void BGSLocalizedString_QString(void*);

void Template_Entry_QName(Object* apArg1)
{
    BGSLocalizedString_QString(&apArg1->m8);
}
}   // namespace f4m_140cba030

// @f4 0x140cba030
// BGSCharacterTint::Template::Group::QName   bgscharactertint.h:436
namespace f4m_140cba040 {
void BGSLocalizedString_QString();

void Template_Group_QName(void)
{
    BGSLocalizedString_QString();
    return;
}
}   // namespace f4m_140cba040

// @f4 0x140cba040
// BGSColorForm::QPlayable   bgscolorform.h:54
namespace f4m_140cba050 {
// BGSColorForm_QPlayable: the lowest bit of the flags at +0x40.
// src: reasoned (name unknown)
struct Object_140cba050 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    uint64_t unk20;  // 20
    uint64_t unk28;  // 28
    uint64_t unk30;  // 30
    uint64_t unk38;  // 38
    uint32_t flags;  // 40

    uint32_t BGSColorForm_QPlayable();
};

uint32_t Object_140cba050::BGSColorForm_QPlayable()
{
    return flags & 1;
}
}   // namespace f4m_140cba050

// @f4 0x140cba050
// BGSCharacterMorph::Preset::QPlayable   bgscharactermorph.h:64
namespace f4m_140cba060 {
// src: REASONED returns the field with the observed unsigned shift or mask applied.
uint32_t MaskByteAt18By1(const uint8_t* fields) {
    return static_cast<uint32_t>(fields[24]) & 0x1;
}
}   // namespace f4m_140cba060

// @f4 0x140cba060
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::QSize   bstobjectarena.h:154
namespace f4m_140cba070 {
struct UnkObject_140cba070
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    int unk38;
};

// Returns the 32-bit value stored at offset 0x38.
int BSTObjectArena_QSize(UnkObject_140cba070* object)
{
    return object->unk38;
}
}   // namespace f4m_140cba070

// @f4 0x140cba070
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:163
namespace f4m_140cba080 {
extern char DAT_143788d74;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_143788d74;
}
}   // namespace f4m_140cba080

// @f4 0x140cba080
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:163
namespace f4m_140cba090 {
extern int DAT_143788d64;

// Returns the address of a global; what it holds is not known yet.
int* BSTScatterTableKernel_QTerminatorAddr_2()
{
    return &DAT_143788d64;
}
}   // namespace f4m_140cba090

// @f4 0x140cba090
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:163
namespace f4m_140cba0a0 {
extern char DAT_143788d68;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_3() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_3() const
{
    return &DAT_143788d68;
}
}   // namespace f4m_140cba0a0

// @f4 0x140cba0a0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:163
namespace f4m_140cba0b0 {
extern char DAT_143788d60;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_4() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_4() const
{
    return &DAT_143788d60;
}
}   // namespace f4m_140cba0b0

// @f4 0x140cba0b0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:163
namespace f4m_140cba0c0 {
extern char DAT_143788d6c;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_5() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_5() const
{
    return &DAT_143788d6c;
}
}   // namespace f4m_140cba0c0

// @f4 0x140cba0c0
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolic   bstscattertable.h:163
namespace f4m_140cba0d0 {
extern char DAT_143788d70;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_6() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_6() const
{
    return &DAT_143788d70;
}
}   // namespace f4m_140cba0d0

// @f4 0x140cba0d0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:163
namespace f4m_140cba0e0 {
extern char DAT_143788d78;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr_7() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr_7() const
{
    return &DAT_143788d78;
}
}   // namespace f4m_140cba0e0

// @f4 0x140cba0e0
// BSTScatterTableDefaultKVStorage<BSFixedString const &,float>::QValue   bstscattertable.h:1616
namespace f4m_140cba0f0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba0f0

// @f4 0x140cba0f0
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCharacterMorph::Group const *>::QValue   bstscattertable.h:1616
namespace f4m_140cba100 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba100

// @f4 0x140cba100
// BSTScatterTableDefaultKVStorage<unsigned int,BGSCharacterTint::Template::Group const *>::QValue   bstscattertable.h:1616
namespace f4m_140cba110 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba110

// @f4 0x140cba110
// BSTScatterTableDefaultKVStorage<unsigned int,BGSChargenUtils::AxisRemappingData>::QValue   bstscattertable.h:1616
namespace f4m_140cba120 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue_4(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140cba120

// @f4 0x140cba120
// BSTScatterTableDefaultKVStorage<unsigned int,enum LooksMenuEvent::EventType>::QValue   bstscattertable.h:1616
namespace f4m_140cba130 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableDefaultKVStorage_QValue_5(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140cba130

// @f4 0x140cba130
// BSTScatterTableDefaultKVStorage<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *>::QValue   bstscattertable.h:1616
namespace f4m_140cba140 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba140

// @f4 0x140cba140
// BSTScatterTableDefaultKVStorage<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *>::QValue   bstscattertable.h:1616
namespace f4m_140cba150 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba150

// @f4 0x140cba150
// BSTScatterTableEntry<BSFixedString const &,float,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cba160 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba160

// @f4 0x140cba160
// BSTScatterTableEntry<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cba170 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_2(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba170

// @f4 0x140cba170
// BSTScatterTableEntry<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cba180 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_3(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba180

// @f4 0x140cba180
// BSTScatterTableEntry<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cba190 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_4(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140cba190

// @f4 0x140cba190
// BSTScatterTableEntry<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cba1a0 {
struct UnkObject {
    uint32_t unk00;
    uint8_t unk04;
};

void* BSTScatterTableEntry_QValue_5(UnkObject* self) {
    return &self->unk04;
}
}   // namespace f4m_140cba1a0

// @f4 0x140cba1a0
// BSTScatterTableEntry<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cba1b0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_6(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba1b0

// @f4 0x140cba1b0
// BSTScatterTableEntry<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140cba1c0 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue_7(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140cba1c0

// @f4 0x140cba1c0
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:916
namespace f4m_140cba1d0 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC_2(unsigned int* hash, unsigned __int64 key, unsigned int seed);

struct Entry_FUN_140cba1d0
{
    unsigned __int64* key;
    void* value[1];
    Entry_FUN_140cba1d0* next;
};

struct Table_FUN_140cba1d0
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cba1d0* entries;
};

void BSTScatterTableKernel_SetAt_9(Table_FUN_140cba1d0* table, Entry_FUN_140cba1d0* entries, unsigned int hash, Entry_FUN_140cba1d0* source);

void BSTScatterTableBase_Rehash_4(Table_FUN_140cba1d0* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cba1d0* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cba1d0* entries = (Entry_FUN_140cba1d0*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cba1d0), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140cba1d0* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC_2(&hash, *e->key, 0);
                BSTScatterTableKernel_SetAt_9(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cba1d0

// @f4 0x140cba2e0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:916
namespace f4m_140cba2f0 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_10(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash();
};

void BSTScatterTable::BSTScatterTableBase_Rehash() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_10(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba2f0

// @f4 0x140cba3f0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:916
namespace f4m_140cba400 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint32_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_11(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint32_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_3();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_3() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_11(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba400

// @f4 0x140cba500
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:916
namespace f4m_140cba510 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cba510
{
    unsigned int key;
    unsigned int pad04;
    void* value[3];
    Entry_FUN_140cba510* next;
};

struct Table_FUN_140cba510
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cba510* entries;
};

void BSTScatterTableKernel_SetAt_12(Table_FUN_140cba510* table, Entry_FUN_140cba510* entries, unsigned int hash, Entry_FUN_140cba510* source);

void BSTScatterTableBase_Rehash_5(Table_FUN_140cba510* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cba510* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cba510* entries = (Entry_FUN_140cba510*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cba510), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140cba510* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_12(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cba510

// @f4 0x140cba610
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:916
namespace f4m_140cba620 {
// Hash table grow: doubles the slot count (8 when empty), makes a new slot
// array, marks every slot empty, then re-inserts each used old slot and frees
// the old array.

extern int DAT_1438cce00;
extern char DAT_1438cc980;

void MemoryManager_UpdateInitState(void* heap, void* initState);
void* MemoryManager_Allocate(void* heap, size_t size, unsigned int alignment, bool aligned);
void MemoryManager_Deallocate(void* heap, void* memory, bool aligned);
void BSCRC32_GenerateCRC(unsigned int* hash, unsigned int key, unsigned int seed);

struct Entry_FUN_140cba620
{
    unsigned int key;
    unsigned int pad04;
    Entry_FUN_140cba620* next;
};

struct Table_FUN_140cba620
{
    unsigned int pad00;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    void* pad10;
    void* sentinel;
    Entry_FUN_140cba620* entries;
};

void BSTScatterTableKernel_SetAt_13(Table_FUN_140cba620* table, Entry_FUN_140cba620* entries, unsigned int hash, Entry_FUN_140cba620* source);

void BSTScatterTableBase_Rehash_6(Table_FUN_140cba620* table)
{
    unsigned int oldCapacity = table->capacity;
    Entry_FUN_140cba620* oldEntries = table->entries;
    unsigned int newCapacity = oldCapacity ? oldCapacity * 2 : 8;

    if (DAT_1438cce00 != 2)
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    Entry_FUN_140cba620* entries = (Entry_FUN_140cba620*)MemoryManager_Allocate(&DAT_1438cc980, (size_t)newCapacity * sizeof(Entry_FUN_140cba620), 0, false);
    table->capacity = newCapacity;
    table->freeCount = newCapacity;
    table->entries = entries;
    table->freeIndex = newCapacity;

    if (entries)
    {
        for (unsigned int n = newCapacity; n; --n)
        {
            entries->next = 0;
            ++entries;
        }
    }

    if (oldEntries)
    {
        Entry_FUN_140cba620* e = oldEntries;
        while (oldCapacity)
        {
            --oldCapacity;
            if (e->next)
            {
                unsigned int hash;
                BSCRC32_GenerateCRC(&hash, e->key, 0);
                BSTScatterTableKernel_SetAt_13(table, table->entries, hash, e);
            }
            ++e;
        }
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, oldEntries, false);
    }
}
}   // namespace f4m_140cba620

// @f4 0x140cba720
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:916
namespace f4m_140cba730 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_14(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_7();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_7() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_14(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba730

// @f4 0x140cba830
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:916
namespace f4m_140cba840 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);

// src: reasoned
extern "C" MemoryManager DAT_1438cc980;
// src: reasoned
extern "C" uint32_t DAT_1438cce00;

// src: modding community
struct MemoryManager {
    static MemoryManager* GetSingleton() {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        return &DAT_1438cc980;
    }
};

// BSTScatterTable<uint64_t, uint64_t> entry; value type unverified  // src: modding community
struct ScatterEntry {
    uint64_t key;
    uint64_t value;
    ScatterEntry* next;
};

// src: modding community
struct BSTScatterTable;
// src: reasoned
extern "C" void BSTScatterTableKernel_SetAt_15(
    BSTScatterTable* table,
    ScatterEntry* entries,
    uint32_t hash,
    ScatterEntry* sourceEntry);

// BSTScatterTable  // src: modding community
struct BSTScatterTable {
    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFree;
    const ScatterEntry* sentinel;
    uint64_t allocatorTag;
    ScatterEntry* entries;

    // BSTScatterTable<uint64_t, uint64_t>::Grow instantiation; exact owner unverified
    void BSTScatterTableBase_Rehash_8();
};

void BSTScatterTable::BSTScatterTableBase_Rehash_8() {
    uint32_t oldCapacity = capacity;
    ScatterEntry* oldEntries = entries;
    uint32_t newCapacity = (oldCapacity != 0) ? (oldCapacity * 2) : 8;

    ScatterEntry* newEntries = static_cast<ScatterEntry*>(
        MemoryManager_Allocate(
            MemoryManager::GetSingleton(),
            static_cast<size_t>(newCapacity) * sizeof(ScatterEntry),
            0,
            false));
    capacity = newCapacity;
    freeCount = newCapacity;
    entries = newEntries;
    lastFree = newCapacity;

    if (newEntries) {
        ScatterEntry* cur = newEntries;
        for (uint32_t count = newCapacity; count != 0; --count) {
            cur->next = nullptr;
            ++cur;
        }
    }

    if (oldEntries) {
        ScatterEntry* entry = oldEntries;
        uint32_t remaining = oldCapacity;
        while (remaining != 0) {
            --remaining;
            if (entry->next != nullptr) {
                uint32_t hash;
                BSCRC32_GenerateCRC_2(&hash, entry->key, 0);
                BSTScatterTableKernel_SetAt_15(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140cba840

// @f4 0x140cba950
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::RemoveHeadPa   bstobjectarena.h:105
namespace f4m_140cba960 {
struct Entry
{
    uint8_t unknown000[0x400];
    Entry* parent;
};

struct List
{
    uint8_t unknown000[0x8];
    Entry* head;
    Entry** headLink;
    Entry* tail;
    Entry* unknown020;
    Entry* unknown028;
    Entry* unknown030;
};

void BSTObjectArenaScrapAlloc_Deallocate(List* list, Entry* entry);

void BSTObjectArena_RemoveHeadPage(List* list, bool removeNow)
{
    Entry** headLink = &list->head;
    Entry* head = *headLink;
    Entry* parent = head->parent;
    if (head == list->tail)
    {
        list->headLink = headLink;
        list->unknown028 = NULL;
        list->unknown030 = NULL;
        list->tail = NULL;
    }
    else
    {
        list->unknown030 = parent;
    }
    if (removeNow)
    {
        BSTObjectArenaScrapAlloc_Deallocate(list, head);
        *headLink = parent;
    }
    else
    {
        Entry* stored = list->unknown020;
        head->parent = stored;
        Entry* previousHead = *headLink;
        *headLink = parent;
        list->unknown020 = previousHead;
    }
}
}   // namespace f4m_140cba960

// @f4 0x140cba9d0
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Rem   bsresourceentrycache.h:881
namespace f4m_140cba9e0 {
extern "C" void BSTObjectArenaScrapAllocBase_ctor(void* q);
extern "C" void* BSTObjectArenaScrapAlloc_Allocate(void* q, size_t size);
extern "C" void BSTObjectArena_dtor(void* q);
extern "C" uint8_t DAT_1436f10c8;

struct _140cba9e0_Entry {
    uint32_t hash;
};

struct BSTScatterTable_140cba9e0 {
    uint64_t f00;
    _140cba9e0_Entry** buckets;
    uint32_t bucketCount;
    uint32_t freeSlots;
    uint32_t count;

    void RehashClearTombstones();
};

struct _140cba9e0_Page {
    _140cba9e0_Entry* items[128];
    _140cba9e0_Page* next;
};

struct _140cba9e0_Iter {
    _140cba9e0_Entry** cur;
    _140cba9e0_Page* page;

    _140cba9e0_Iter(_140cba9e0_Entry** c, _140cba9e0_Page* p) : cur(c), page(p) {}
    bool operator!=(const _140cba9e0_Iter& o) const { return cur != o.cur; }
    void operator++() {
        ++cur;
        if (cur >= page->items + 128) {
            page = page->next;
            if (page) {
                cur = page->items;
            }
        }
    }
};

struct _140cba9e0_Alloc {
    uint64_t unk00;
    _140cba9e0_Alloc() { BSTObjectArenaScrapAllocBase_ctor(this); }
};

struct _140cba9e0_ChunkQueue {
    _140cba9e0_Alloc alloc;
    _140cba9e0_Page* head;
    _140cba9e0_Page** tailNext;
    _140cba9e0_Page* tail;
    _140cba9e0_Page* freeList;
    _140cba9e0_Entry** tailEnd;
    _140cba9e0_Entry** headPtr;
    uint32_t count;

    _140cba9e0_ChunkQueue()
        : alloc()
        , head(NULL)
        , tailNext(&head)
        , tail(NULL)
        , freeList(NULL)
        , tailEnd(NULL)
        , headPtr(NULL)
        , count(0) {
    }

    ~_140cba9e0_ChunkQueue() {
        BSTObjectArena_dtor(this);
    }

    _140cba9e0_Entry** AllocSlot() {
        if (!tail || tailEnd == tail->items + 128) {
            _140cba9e0_Page* page = freeList;
            if (page) {
                freeList = page->next;
            } else {
                page = (_140cba9e0_Page*)BSTObjectArenaScrapAlloc_Allocate(this, sizeof(_140cba9e0_Page));
            }
            if (page) {
                page->next = NULL;
                *tailNext = page;
                tailNext = &page->next;
                tail = page;
            } else {
                tail = NULL;
            }
            if (!headPtr) {
                headPtr = (_140cba9e0_Entry**)tail;
            }
            tailEnd = tail->items;
        }
        ++count;
        return tailEnd++;
    }

    _140cba9e0_Entry** EndPtr() const {
        _140cba9e0_Entry** e = tailEnd;
        if (tail && e >= tail->items + 128 && tail->next) {
            e = tail->next->items;
        }
        return e;
    }

    _140cba9e0_Iter Begin() const {
        return (headPtr == tailEnd)
            ? _140cba9e0_Iter(EndPtr(), NULL)
            : _140cba9e0_Iter(head ? headPtr : NULL, head);
    }

    _140cba9e0_Iter End() const {
        return _140cba9e0_Iter(EndPtr(), NULL);
    }
};

// Rehashes table buckets to purge tombstone sentinels using a temporary chunk queue.
// src: reasoned name
void BSTScatterTable_140cba9e0::RehashClearTombstones() {
    if (count != 0) {
        _140cba9e0_ChunkQueue queue;
        for (uint32_t i = 0; i < bucketCount; ++i) {
            _140cba9e0_Entry* const* slot = &buckets[i];
            _140cba9e0_Entry* e = *slot;
            if (e && e != (_140cba9e0_Entry*)&DAT_1436f10c8) {
                _140cba9e0_Entry** dst = queue.AllocSlot();
                if (dst) {
                    *dst = *slot;
                }
            }
        }

        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;

        _140cba9e0_Iter it = queue.Begin();
        _140cba9e0_Iter end = queue.End();
        while (it != end) {
            _140cba9e0_Entry* e = *it.cur;
            uint32_t mask = bucketCount - 1;
            _140cba9e0_Entry** b = buckets;
            uint32_t idx = e->hash & mask;
            uint32_t probes = mask;
            do {
                if (!b[idx]) {
                    b[idx] = e;
                    probes = 1;
                } else {
                    idx = (idx * 5 + 1) & mask;
                }
            } while (--probes != 0);
            ++it;
        }
    } else {
        memset(buckets, 0, (size_t)bucketCount * 8);
        freeSlots = 0;
    }
}
}   // namespace f4m_140cba9e0

// @f4 0x140cbac50
// BSResource::EntryDB<BSTextureDB::DBTraits>::RequestUserCreate   bsresourceentrydb.h:1483
namespace f4m_140cbac60 {
// BSResource_EntryDB_RequestUserCreate: finds the object for a key in the owner's table (BSResource_REntryCache_Acquire with the matcher BSResource_REntryCache_NoOpFunctor) and
// hands it to the given holder (BSResource_RHandleType_op_assign); when the holder already holds that object it is cleared first. Returns
// BSResource_EntryDBBaseUtil_RequestUserCreateAction's answer for the object, or 8 when there is none. The owner, its table, the holder and the object are
// private stand-ins in own words.

struct FoundObject;
struct ObjectTable;

typedef void (*Matcher)(void* item);

void BSResource_REntryCache_NoOpFunctor(void* item);   // the matcher
FoundObject* BSResource_REntryCache_Acquire(ObjectTable* table, void* key, Matcher matcher);
uint32_t BSResource_EntryDBBaseUtil_RequestUserCreateAction(FoundObject* object);

struct ObjectHolder
{
    void BSResource_RHandleType_op_assign(FoundObject* object);   // holds the object

    FoundObject* object;
};

struct ObjectTable
{
    uint8_t unknown000[0x8];
};

struct TableOwner
{
    uint32_t BSResource_EntryDB_RequestUserCreate(void* key, ObjectHolder& holder);

    uint8_t unknown000[0x180];
    ObjectTable table;
};

uint32_t TableOwner::BSResource_EntryDB_RequestUserCreate(void* key, ObjectHolder& holder)
{
    uint32_t result = 8;
    FoundObject* found = BSResource_REntryCache_Acquire(&table, key, BSResource_REntryCache_NoOpFunctor);
    if (found)
    {
        if (holder.object == found)
            holder.BSResource_RHandleType_op_assign(0);
        result = BSResource_EntryDBBaseUtil_RequestUserCreateAction(found);
    }
    holder.BSResource_RHandleType_op_assign(found);
    return result;
}
}   // namespace f4m_140cbac60

// @f4 0x140cbacc0
// BSTObjectArena<BSResource::Entry<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs> *,BSTObjectArenaScrapAlloc,128>::Reserve   bstobjectarena.h:72
namespace f4m_140cbacd0 {
struct SlotBlock {
    void* slots[128];
    SlotBlock* next;
};

struct SlotQueue {
    char pad[0x10];
    SlotBlock** linkTail;
    SlotBlock* current;
    SlotBlock* spare;
    void** cursor;
    SlotBlock* first;
    unsigned int count;
};

void* BSTObjectArenaScrapAlloc_Allocate(SlotQueue* queue, unsigned long long size);

void** BSTObjectArena_Reserve(SlotQueue* queue)
{
    if (queue->current == 0 || queue->cursor == queue->current->slots + 128) {
        SlotBlock* block = queue->spare;
        if (block != 0) {
            queue->spare = block->next;
        } else {
            block = static_cast<SlotBlock*>(BSTObjectArenaScrapAlloc_Allocate(queue, sizeof(SlotBlock)));
        }
        if (block != 0) {
            block->next = 0;
            *queue->linkTail = block;
            queue->linkTail = &block->next;
        }
        queue->current = block;
        queue->cursor = block->slots;
        if (queue->first == 0) {
            queue->first = block;
        }
    }
    void** slot = queue->cursor;
    ++queue->count;
    queue->cursor = slot + 1;
    return slot;
}
}   // namespace f4m_140cbacd0

// @f4 0x140cbad50
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Sea   bsresourceentrycache.h:814
namespace f4m_140cbad60 {
struct HashKey_140cbad60
{
    unsigned int low;    // 00
    unsigned int high;   // 04
    unsigned int extra;  // 08
};

struct HashTable
{
    void* unk00;            // 00
    HashKey_140cbad60** entries;      // 08
    unsigned int capacity;  // 10
};

static unsigned long long CombineKey(const HashKey_140cbad60* key)
{
    return ((unsigned long long)key->high << 32) | key->low;
}

HashKey_140cbad60** BSResource_REntryCache_Search(HashTable* table, const HashKey_140cbad60* key, HashKey_140cbad60* removed)
{
    unsigned int probes = table->capacity;
    unsigned int mask = probes - 1;
    HashKey_140cbad60** result = 0;
    unsigned int index = key->low & mask;
    do {
        HashKey_140cbad60** slot = &table->entries[index];
        HashKey_140cbad60* entry = *slot;
        if (entry == 0) {
            if (result == 0) {
                result = slot;
            }
            probes = 1;
        } else if (entry == removed) {
            if (result == 0) {
                result = slot;
            }
            index = (index * 5 + 1) & mask;
        } else {
            bool sameId = CombineKey(entry) == CombineKey(key);
            bool sameExtra = entry->extra == key->extra;
            if (sameId & sameExtra) {
                result = slot;
                probes = 1;
            } else {
                index = (index * 5 + 1) & mask;
            }
        }
    } while (--probes != 0);
    return result;
}
}   // namespace f4m_140cbad60

// @f4 0x140cbae80
// BSTScatterTableKernel<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterT   bstscattertable.h:370
namespace f4m_140cbae90 {
struct FixedStr_140cbae90 { const void* pData; };
struct ScatterEntry_140cbae90 {
    const FixedStr_140cbae90* key;
    uint8_t val[8];
    ScatterEntry_140cbae90* next;
};

struct ScatterTable_140cbae90;
extern ScatterEntry_140cbae90* BSTScatterTableKernel_GetNewEntry_6(ScatterTable_140cbae90* table, ScatterEntry_140cbae90* entries);
extern void BSCRC32_GenerateCRC_2(uint32_t* outHash, const void* key, uint32_t seed);

struct ScatterTable_140cbae90 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cbae90* sentinel;

    bool SetAt(ScatterEntry_140cbae90* entries, uint32_t hash, ScatterEntry_140cbae90* srcEntry);
};

// src: PC_PDB_2019 0x140cbae90
bool ScatterTable_140cbae90::SetAt(ScatterEntry_140cbae90* entries, uint32_t hash, ScatterEntry_140cbae90* srcEntry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cbae90* entry = &entries[hash & (capacity - 1)];
        if (!entry->next) {
            memcpy_s(entry, sizeof(ScatterEntry_140cbae90), srcEntry, sizeof(ScatterEntry_140cbae90));
            entry->next = sentinel;
            --freeCount;
            result = true;
        } else {
            ScatterEntry_140cbae90* freeEntry = BSTScatterTableKernel_GetNewEntry_6(this, entries);
            uint32_t existingHash;
                    BSCRC32_GenerateCRC_2(&existingHash, entry->key->pData, 0);
            ScatterEntry_140cbae90* home = &entries[existingHash & (capacity - 1)];
            if (entry == home) {
                memcpy_s(freeEntry, sizeof(ScatterEntry_140cbae90), srcEntry, sizeof(ScatterEntry_140cbae90));
                freeEntry->next = entry->next;
                entry->next = freeEntry;
            } else {
                while (home->next != entry) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(ScatterEntry_140cbae90), entry, sizeof(ScatterEntry_140cbae90));
                home->next = freeEntry;
                memcpy_s(entry, sizeof(ScatterEntry_140cbae90), srcEntry, sizeof(ScatterEntry_140cbae90));
                entry->next = sentinel;
            }
            result = true;
        }
    }
    return result;
}
}   // namespace f4m_140cbae90

// @f4 0x140cbafe0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:370
namespace f4m_140cbaff0 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_10(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cbaff0

// @f4 0x140cbb130
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAll   bstscattertable.h:370
namespace f4m_140cbb140 {
struct ScatterEntry
{
    uint32_t key;
    uint64_t value;
    ScatterEntry* next;
};

struct ScatterTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    ScatterEntry* chainEnd;
};

extern ScatterEntry* BSTScatterTableKernel_GetNewEntry_2(ScatterTable* table, ScatterEntry* entries);
extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_11(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
{
    bool inserted = false;
    if (entries) {
        ScatterEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
            bucket->next = table->chainEnd;
            --table->freeCount;
            inserted = true;
        } else {
            ScatterEntry* freeEntry = BSTScatterTableKernel_GetNewEntry_2(table, entries);
            uint32_t residentHash;
            BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
            ScatterEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeEntry, sizeof(*freeEntry), source, sizeof(*source));
                freeEntry->next = bucket->next;
                bucket->next = freeEntry;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
                home->next = freeEntry;
                memcpy_s(bucket, sizeof(*bucket), source, sizeof(*source));
                bucket->next = table->chainEnd;
            }
            inserted = true;
        }
    }
    return inserted;
}
}   // namespace f4m_140cbb140

// @f4 0x140cbb280
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<   bstscattertable.h:370
namespace f4m_140cbb290 {
struct ScatterEntry_140cbb290 {
    uint32_t key;
    uint8_t valueBytes[0x1c];
    ScatterEntry_140cbb290* next;
};

struct ScatterTable_140cbb290;
extern ScatterEntry_140cbb290* BSTScatterTableKernel_GetNewEntry_7(ScatterTable_140cbb290* table, ScatterEntry_140cbb290* entries);
extern void BSCRC32_GenerateCRC(uint32_t* outHash, uint32_t key, uint32_t seed);

struct ScatterTable_140cbb290 {
    uint32_t flagsOrReserved;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t lastFreeIndex;
    ScatterEntry_140cbb290* sentinel;

    // src: reasoned name (insert pre-packed scatter table entry without growing)
    bool InsertEntry(ScatterEntry_140cbb290* entries, uint32_t hash, const ScatterEntry_140cbb290* entry);
};

bool ScatterTable_140cbb290::InsertEntry(ScatterEntry_140cbb290* entries, uint32_t hash, const ScatterEntry_140cbb290* entry) {
    bool result = false;
    if (entries) {
        ScatterEntry_140cbb290* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(ScatterEntry_140cbb290), entry, sizeof(ScatterEntry_140cbb290));
            bucket->next = sentinel;
            --freeCount;
        } else {
            ScatterEntry_140cbb290* freeSlot = BSTScatterTableKernel_GetNewEntry_7(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC(&existingHash, bucket->key, 0);
            ScatterEntry_140cbb290* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(ScatterEntry_140cbb290), entry, sizeof(ScatterEntry_140cbb290));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(ScatterEntry_140cbb290), bucket, sizeof(ScatterEntry_140cbb290));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(ScatterEntry_140cbb290), entry, sizeof(ScatterEntry_140cbb290));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140cbb290

// @f4 0x140cbb3d0
// BSTScatterTableKernel<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:370
namespace f4m_140cbb3e0 {
struct SetEntry
{
    uint32_t key;
    SetEntry* next;
};

struct SetTable
{
    uint32_t unknown;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeCursor;
    SetEntry* chainEnd;
};

extern void BSCRC32_GenerateCRC(uint32_t* result, uint32_t key, uint32_t seed);

inline SetEntry* GetFreeEntry(SetTable* table, SetEntry* entries)
{
    SetEntry* result = 0;
    if (table->freeCount) {
        do {
            table->freeCursor = (table->freeCursor - 1) & (table->capacity - 1);
            SetEntry* entry = &entries[table->freeCursor];
            if (!entry->next) {
                result = entry;
            }
        } while (!result);
        --table->freeCount;
    }
    return result;
}

// Inserts a copy of value at its hash slot; a slot held by another chain's entry is moved to a free slot first.
bool BSTScatterTableKernel_SetAt_13(SetTable* table, SetEntry* entries, uint32_t hash, const SetEntry* value)
{
    if (entries) {
    SetEntry* bucket = &entries[size_t(hash) & (table->capacity - 1)];
    if (!bucket->next) {
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
        --table->freeCount;
        return true;
    }
    SetEntry* freeEntry = GetFreeEntry(table, entries);
    uint32_t residentHash;
    BSCRC32_GenerateCRC(&residentHash, bucket->key, 0);
    SetEntry* home = &entries[size_t(residentHash) & (table->capacity - 1)];
    if (bucket == home) {
        memcpy_s(freeEntry, sizeof(*freeEntry), value, sizeof(*value));
        freeEntry->next = bucket->next;
        bucket->next = freeEntry;
    } else {
        while (home->next != bucket) {
            home = home->next;
        }
        memcpy_s(freeEntry, sizeof(*freeEntry), bucket, sizeof(*bucket));
        home->next = freeEntry;
        memcpy_s(bucket, sizeof(*bucket), value, sizeof(*value));
        bucket->next = table->chainEnd;
    }
    return true;
    }
    return false;
}
}   // namespace f4m_140cbb3e0

// @f4 0x140cbb560
// BSTScatterTableKernel<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolic   bstscattertable.h:370
namespace f4m_140cbb570 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_14(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_4(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_14(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_4(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140cbb570

// @f4 0x140cbb6b0
// BSTScatterTableKernel<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,   bstscattertable.h:370
namespace f4m_140cbb6c0 {
// BSTScatterTable<uint64_t, uint64_t>  // src: modding community
class BSTScatterTable {
public:
    // src: modding community
    struct Entry {
        uint64_t key;
        uint64_t value;
        Entry* next;
    };

    uint32_t tableFlags;
    uint32_t capacity;
    uint32_t freeCount;
    uint32_t freeOffset;
    Entry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertNoGrow instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt_15(Entry* entries, uint32_t hash, const Entry* entry);
};

extern "C" {
// src: reasoned
BSTScatterTable::Entry* BSTScatterTableKernel_GetNewEntry_5(BSTScatterTable* table, BSTScatterTable::Entry* entries);
// src: reasoned
void BSCRC32_GenerateCRC_2(uint32_t* outHash, uint64_t key, uint32_t seed);
}

bool BSTScatterTable::BSTScatterTableKernel_SetAt_15(Entry* entries, uint32_t hash, const Entry* entry) {
    bool result = false;
    if (entries) {
        Entry* bucket = &entries[hash & (capacity - 1)];
        if (!bucket->next) {
            memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
            bucket->next = sentinel;
            --freeCount;
        } else {
            Entry* freeSlot = BSTScatterTableKernel_GetNewEntry_5(this, entries);
            uint32_t existingHash;
            BSCRC32_GenerateCRC_2(&existingHash, bucket->key, 0);
            Entry* home = &entries[existingHash & (capacity - 1)];
            if (bucket == home) {
                memcpy_s(freeSlot, sizeof(Entry), entry, sizeof(Entry));
                freeSlot->next = bucket->next;
                bucket->next = freeSlot;
            } else {
                while (home->next != bucket) {
                    home = home->next;
                }
                memcpy_s(freeSlot, sizeof(Entry), bucket, sizeof(Entry));
                home->next = freeSlot;
                memcpy_s(bucket, sizeof(Entry), entry, sizeof(Entry));
                bucket->next = sentinel;
            }
        }
        result = true;
    }
    return result;
}
}   // namespace f4m_140cbb6c0

// @f4 0x140cbb800
// BSTScatterTableBase<BSTScatterTableTraits<BSFixedString const &,float,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<BSFixedString const &>,BSTScatterTableHeapAllocator<BSTScatterTab   bstscattertable.h:1077
namespace f4m_140cbb810 {
struct HashMap_140cbb810
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_7(HashMap_140cbb810* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_4(HashMap_140cbb810* map);

void BSTScatterTableBase_SetAtImpl_8(HashMap_140cbb810* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_7(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_4(map);
}
}   // namespace f4m_140cbb810

// @f4 0x140cbb890
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterMorph::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTS   bstscattertable.h:1077
namespace f4m_140cbb8a0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cbb8a0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140cbb8a0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash(HashMap_140cbb8a0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_9(HashMap_140cbb8a0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash(map);
    }
}
}   // namespace f4m_140cbb8a0

// @f4 0x140cbb920
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAlloc   bstscattertable.h:1077
namespace f4m_140cbb930 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cbb930
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_3(HashMap_140cbb930* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_3(HashMap_140cbb930* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_10(HashMap_140cbb930* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_3(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_3(map);
    }
}
}   // namespace f4m_140cbb930

// @f4 0x140cbb9b0
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,BGSChargenUtils::AxisRemappingData,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BS   bstscattertable.h:1077
namespace f4m_140cbb9c0 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cbb9c0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_8(HashMap_140cbb9c0* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_5(HashMap_140cbb9c0* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_11(HashMap_140cbb9c0* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_8(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_5(map);
    }
}
}   // namespace f4m_140cbb9c0

// @f4 0x140cbba40
// BSTScatterTableBase<BSTScatterTableTraits<unsigned int,enum LooksMenuEvent::EventType,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<unsigned int>,BSTScatterTableHeapAllocator<BSTSca   bstscattertable.h:1077
namespace f4m_140cbba50 {
// A hash map whose entry table sits at +0x20.
struct HashMap_140cbba50
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, uint32_t key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_4(HashMap_140cbba50* map, void* entries, uint32_t hash, const uint32_t* key, void* value, bool* existed);
void BSTScatterTableBase_Rehash_6(HashMap_140cbba50* map);

inline uint32_t CalcHash(const uint32_t& key)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, key, 0);
    return hash;
}

void BSTScatterTableBase_SetAtImpl_12(HashMap_140cbba50* map, const uint32_t* key, void* value)
{
    uint32_t hash = CalcHash(*key);
    bool existed;
    while (!BSTScatterTableKernel_SetAt_4(map, map->entries, hash, key, value, &existed))
    {
        BSTScatterTableBase_Rehash_6(map);
    }
}
}   // namespace f4m_140cbba50

// @f4 0x140cbbad0
// BSTScatterTableBase<BSTScatterTableTraits<BGSCharacterMorph::Group const *,BSTArray<BGSCharacterMorph::Preset,BSTArrayHeapAllocator> *,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<   bstscattertable.h:1077
namespace f4m_140cbbae0 {
struct HashMap_140cbbae0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_5(HashMap_140cbbae0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_7(HashMap_140cbbae0* map);

void BSTScatterTableBase_SetAtImpl_13(HashMap_140cbbae0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_5(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_7(map);
}
}   // namespace f4m_140cbbae0

// @f4 0x140cbbb60
// BSTScatterTableBase<BSTScatterTableTraits<BSTArray<BGSCharacterTint::Template::Entry const *,BSTArrayHeapAllocator> const *,BGSCharacterTint::Template::Group const *,BSTScatterTableDefaultKVStorage,BS   bstscattertable.h:1077
namespace f4m_140cbbb70 {
struct HashMap_140cbbb70
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC_2(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt_6(HashMap_140cbbb70* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash_8(HashMap_140cbbb70* map);

void BSTScatterTableBase_SetAtImpl_14(HashMap_140cbbb70* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC_2(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt_6(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash_8(map);
}
}   // namespace f4m_140cbbb70

// @f4 0x140cbbe80
// BSResource::REntryCache<BSResource::EntryCacheTraits<NiPointer<NiTexture>,BSResource::EntryDBTraits<BSTextureDB::DBTraits,BSResource::EntryDB<BSTextureDB::DBTraits> >::CArgs,BSResource::DAP,64> >::Try   bsresourceentrycache.h:156
namespace f4m_140cbbe90 {
extern "C" __declspec(dllimport) void __stdcall Sleep(unsigned long dwMilliseconds);

union LockVal_140cbbe90 {
    volatile long raw;
};

bool BSResource_REntryCache_TryAcquireWriteOrResetCtrl(LockVal_140cbbe90* lockVal, uint32_t* spinCount) {
    LockVal_140cbbe90 desired;
    desired.raw = static_cast<long>(0x80000000u);
    LockVal_140cbbe90 expected;
    expected.raw = 1;
    bool ok = (_InterlockedCompareExchange(&lockVal->raw, desired.raw, expected.raw) == 1);
    if (!ok) {
        _InterlockedDecrement(&lockVal->raw);
        if (*spinCount < 10000) {
            ++(*spinCount);
            Sleep(0);
        } else {
            Sleep(1);
        }
    } else {
        _mm_mfence();
    }
    return ok;
}
}   // namespace f4m_140cbbe90

// @f4 0x142a9b090
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9b0a0 {
extern unsigned char DAT_1438cd038[];
void destroy_HandleEntries();
int atexit_f(void (*callback)());

// src: REASONED; clears the entry pointers and registers the exit callback.
int init_HandleEntries() {
    struct StaticPointerTableEntry { void* pointer; uint64_t state; };
    const int entryCount = 0x200000;
    int remaining = entryCount - 1;
    auto entry = reinterpret_cast<StaticPointerTableEntry*>(DAT_1438cd038);
    do {
        entry->pointer = nullptr;
        ++entry;
    } while (--remaining >= 0);
    return atexit_f(destroy_HandleEntries);
}
}   // namespace f4m_142a9b0a0

// @f4 0x142a9b0c0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9b0d0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9b0d0

// @f4 0x142a9b0d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9b0e0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9b0e0

// @f4 0x142a9b0e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9b0f0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9b0f0

// @f4 0x142a9b0f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9b100 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9b100

// @f4 0x142a9b100
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9b110 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9b110

// @f4 0x142a9b110
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9b120 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9b120

// @f4 0x142a9b130
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9b140 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9b140

// @f4 0x142a9b150
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9b160 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9b160

// @f4 0x142a9b160
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9b170 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9b170

// @f4 0x142a9b180
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9b190 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9b190

// @f4 0x142a9b1a0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a9b1b0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a9b1b0

// @f4 0x142a9b1c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9b1d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9b1d0

// @f4 0x142a9b1e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9b1f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9b1f0

// @f4 0x142a9b260
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9b270 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6bc64;
extern float DAT_145a6bc68;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6bc64 = fBS2HkScaleSC_f;
	DAT_145a6bc68 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9b270

// @f4 0x142a9b290
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9b2a0 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6bc54;
extern float DAT_145a6bc58;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6bc54 = fHk2BSScaleSC;
	DAT_145a6bc58 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9b2a0

// @f4 0x142bd7540
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd7550 {
struct NiRefObj {
    virtual ~NiRefObj();
    virtual void DeleteThis();
    long refCount;
};

struct NiPtrElem {
    NiRefObj* ptr;
    uint64_t unk08;
};

extern "C" extern NiPtrElem DAT_1458cd038[];

// src: reasoned name (atexit NiPointer array destructor)
void DestroyNiPtrArray_142bd7550() {
    int i = 0x1fffff;
    NiPtrElem* p = DAT_1458cd038;
    for (; i >= 0; --i) {
        --p;
        NiRefObj* obj = p->ptr;
        if (obj && ((_InterlockedExchangeAdd(&obj->refCount, -1) - 1) & 0x3ff) == 0) {
            obj->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd7550

// @f4 0x142bd75a0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd75b0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd75b0

// @f4 0x142bd75b0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd75c0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd75c0

// @f4 0x142bd75c0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd75d0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd75d0

// @f4 0x142bd75d0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd75e0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd75e0
