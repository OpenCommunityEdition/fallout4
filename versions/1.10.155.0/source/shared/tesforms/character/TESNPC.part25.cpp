#include "f4_common.h"
#include "BSTArray.h"
#include <string.h>
#include "BSSimpleList.h"
#include "BSFixedString.h"
#include "NiObject.h"
#include "NiRefObject.h"
#include <float.h>
#include <stdint.h>
#include "NiPoint3.h"
#include <new>
#include <type_traits>
#include <stddef.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include <emmintrin.h>
#include <intrin.h>
#include "BSScrapArray.h"
#include "NiExtraData.h"
#include "BSSpinLock.h"
#include <atomic>
#include <cstdint>
#include "Setting.h"
#include <stdlib.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x1405ae570
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_1405ae580 {
struct MaskResponder14b5 {
    virtual void open();
    virtual void close();
    virtual void sync();
    virtual unsigned char consult(void* arg);   // 0x18
};

struct FlagHolder14b5 {
    unsigned char* flags;            // 0x00
    MaskResponder14b5* consulted;    // 0x08
};

int lambda_b4f61d57_op_call(FlagHolder14b5* self, void* unused, void* arg)
{
    if (arg != NULL) {
        void* a = arg;
        MaskResponder14b5* responder = self->consulted;
        unsigned char* flags = self->flags;
        unsigned char answer = responder->consult(a);
        *flags &= answer;
    }
    return true;
}
}   // namespace f4m_1405ae580

// @f4 0x1405ae5d0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_1405ae5e0 {
struct Item;
struct Unused;
// Tests items.  src: reasoned name
struct Checker {
    virtual void Unknown00();
    virtual void Unknown01();
    virtual void Unknown02();
    virtual void Unknown03();
    virtual bool Check(Item* item) = 0;  // vtable +0x20
};

// A callback's captured state: where the combined answer goes, and the checker.  src: reasoned name
struct CheckAll {
    bool* result;
    Checker* checker;
};

// Folds the checker's answer for the item into the result; always continues.
int lambda_8070c6ed_op_call(CheckAll* state, Unused* unused, Item* item)
{
    if (item)
        *state->result &= state->checker->Check(item);
    return 1;
}
}   // namespace f4m_1405ae5e0

// @f4 0x1405d3780
// BSTArray<BGSCharacterTint::Entry *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_1405d3790 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_1405d3790 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_3(PointerArray_1405d3790* array, uint32_t count)
{
    bool ok = true;
    if (count == 0) {
        if (array->allocator.data) {
            array->base.size = 0;
        }
    } else if (count == array->base.size) {
        ok = true;
    } else if (count > array->allocator.capacity) {
        if (array->allocator.capacity == 0) {
            ok = BSTArrayHeapAllocator_Allocate(&array->allocator, count, 8);
        } else {
            ok = BSTArrayHeapAllocator_Reallocate(&array->allocator, count, array->base.size, 0, 0, 8);
        }
    }
    if (ok) {
        array->base.size = count;
    }
    return ok;
}
}   // namespace f4m_1405d3790

// @f4 0x1429d5f10
// `dynamic initializer for 'TESNPC::fNPCGeneticVariation''   tesnpc.cpp:380
namespace f4m_1429d5f20 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern GameSettingCollection* SettingT_pCollection;

inline void GameSettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting TESNPC_fNPCGeneticVariation;
void SettingDestructor_fNPCGeneticVariation();
int atexit_f(void (*apFunc)());

// src: STRING "fNPCGeneticVariation"
void InitGameSetting_fNPCGeneticVariation()
{
    GameSettingCollection::Register(&TESNPC_fNPCGeneticVariation, 0.5f);
    atexit_f(SettingDestructor_fNPCGeneticVariation);
}
}   // namespace f4m_1429d5f20

// @f4 0x1429d6a80
// `anonymous namespace'::`dynamic initializer for 'sGenderFemale''   tesnpc.cpp:5442
namespace f4m_1429d6a90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437156b0[];
void SettingT_InitCollection();
void destroy_sGenderFemale();
int atexit_f(void (*callback)());

// src: string sGenderFemale; registers the game setting and its exit handler.
int RegisterSGenderFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437156b0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sGenderFemale);
}
}   // namespace f4m_1429d6a90

// @f4 0x1429d6ae0
// `anonymous namespace'::`dynamic initializer for 'sGenderMale''   tesnpc.cpp:5441
namespace f4m_1429d6af0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715698[];
void SettingT_InitCollection();
void destroy_sGenderMale();
int atexit_f(void (*callback)());

// src: string sGenderMale; registers the game setting and its exit handler.
int RegisterSGenderMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715698);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sGenderMale);
}
}   // namespace f4m_1429d6af0

// @f4 0x1429d6b40
// `anonymous namespace'::`dynamic initializer for 'sPronounFemale''   tesnpc.cpp:5418
namespace f4m_1429d6b50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715590[];
void SettingT_InitCollection();
void destroy_sPronounFemale();
int atexit_f(void (*callback)());

// src: string sPronounFemale; registers the game setting and its exit handler.
int RegisterSPronounFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715590);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounFemale);
}
}   // namespace f4m_1429d6b50

// @f4 0x1429d6ba0
// `anonymous namespace'::`dynamic initializer for 'sPronounIntFemale''   tesnpc.cpp:5438
namespace f4m_1429d6bb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715680[];
void SettingT_InitCollection();
void destroy_sPronounIntFemale();
int atexit_f(void (*callback)());

// src: string sPronounIntFemale; registers the game setting and its exit handler.
int RegisterSPronounIntFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715680);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounIntFemale);
}
}   // namespace f4m_1429d6bb0

// @f4 0x1429d6c00
// `anonymous namespace'::`dynamic initializer for 'sPronounIntMale''   tesnpc.cpp:5437
namespace f4m_1429d6c10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715668[];
void SettingT_InitCollection();
void destroy_sPronounIntMale();
int atexit_f(void (*callback)());

// src: string sPronounIntMale; registers the game setting and its exit handler.
int RegisterSPronounIntMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715668);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounIntMale);
}
}   // namespace f4m_1429d6c10

// @f4 0x1429d6c60
// `anonymous namespace'::`dynamic initializer for 'sPronounMale''   tesnpc.cpp:5417
namespace f4m_1429d6c70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715578[];
void SettingT_InitCollection();
void destroy_sPronounMale();
int atexit_f(void (*callback)());

// src: string sPronounMale; registers the game setting and its exit handler.
int RegisterSPronounMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715578);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounMale);
}
}   // namespace f4m_1429d6c70

// @f4 0x1429d6cc0
// `anonymous namespace'::`dynamic initializer for 'sPronounObjFemale''   tesnpc.cpp:5422
namespace f4m_1429d6cd0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437155c0[];
void SettingT_InitCollection();
void destroy_sPronounObjFemale();
int atexit_f(void (*callback)());

// src: string sPronounObjFemale; registers the game setting and its exit handler.
int RegisterSPronounObjFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437155c0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounObjFemale);
}
}   // namespace f4m_1429d6cd0

// @f4 0x1429d6d20
// `anonymous namespace'::`dynamic initializer for 'sPronounObjMale''   tesnpc.cpp:5421
namespace f4m_1429d6d30 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437155a8[];
void SettingT_InitCollection();
void destroy_sPronounObjMale();
int atexit_f(void (*callback)());

// src: string sPronounObjMale; registers the game setting and its exit handler.
int RegisterSPronounObjMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437155a8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounObjMale);
}
}   // namespace f4m_1429d6d30

// @f4 0x1429d6d80
// `anonymous namespace'::`dynamic initializer for 'sPronounPosFemale''   tesnpc.cpp:5426
namespace f4m_1429d6d90 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437155f0[];
void SettingT_InitCollection();
void destroy_sPronounPosFemale();
int atexit_f(void (*callback)());

// src: string sPronounPosFemale; registers the game setting and its exit handler.
int RegisterSPronounPosFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437155f0);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounPosFemale);
}
}   // namespace f4m_1429d6d90

// @f4 0x1429d6de0
// `anonymous namespace'::`dynamic initializer for 'sPronounPosMale''   tesnpc.cpp:5425
namespace f4m_1429d6df0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_1437155d8[];
void SettingT_InitCollection();
void destroy_sPronounPosMale();
int atexit_f(void (*callback)());

// src: string sPronounPosMale; registers the game setting and its exit handler.
int RegisterSPronounPosMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_1437155d8);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounPosMale);
}
}   // namespace f4m_1429d6df0

// @f4 0x1429d6e40
// `anonymous namespace'::`dynamic initializer for 'sPronounPosObjFemale''   tesnpc.cpp:5430
namespace f4m_1429d6e50 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715620[];
void SettingT_InitCollection();
void destroy_sPronounPosObjFemale();
int atexit_f(void (*callback)());

// src: string sPronounPosObjFemale; registers the game setting and its exit handler.
int RegisterSPronounPosObjFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715620);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounPosObjFemale);
}
}   // namespace f4m_1429d6e50

// @f4 0x1429d6ea0
// `anonymous namespace'::`dynamic initializer for 'sPronounPosObjMale''   tesnpc.cpp:5429
namespace f4m_1429d6eb0 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715608[];
void SettingT_InitCollection();
void destroy_sPronounPosObjMale();
int atexit_f(void (*callback)());

// src: string sPronounPosObjMale; registers the game setting and its exit handler.
int RegisterSPronounPosObjMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715608);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounPosObjMale);
}
}   // namespace f4m_1429d6eb0

// @f4 0x1429d6f00
// `anonymous namespace'::`dynamic initializer for 'sPronounRefFemale''   tesnpc.cpp:5434
namespace f4m_1429d6f10 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715650[];
void SettingT_InitCollection();
void destroy_sPronounRefFemale();
int atexit_f(void (*callback)());

// src: string sPronounRefFemale; registers the game setting and its exit handler.
int RegisterSPronounRefFemale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715650);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounRefFemale);
}
}   // namespace f4m_1429d6f10

// @f4 0x1429d6f60
// `anonymous namespace'::`dynamic initializer for 'sPronounRefMale''   tesnpc.cpp:5433
namespace f4m_1429d6f70 {
class GameSettingCollectionForRegistration {
public:
    virtual void Destroy();
    virtual void Register(void* setting);
};

extern __declspec(thread) uint32_t etMemContextS;
extern GameSettingCollectionForRegistration* SettingT_pCollection;
extern unsigned char DAT_143715638[];
void SettingT_InitCollection();
void destroy_sPronounRefMale();
int atexit_f(void (*callback)());

// src: string sPronounRefMale; registers the game setting and its exit handler.
int RegisterSPronounRefMale() {
    const uint32_t previousCategory = etMemContextS;
    etMemContextS = 99;
    SettingT_InitCollection();
    SettingT_pCollection->Register(DAT_143715638);
    etMemContextS = previousCategory;
    return atexit_f(destroy_sPronounRefMale);
}
}   // namespace f4m_1429d6f70

// @f4 0x142b6e560
// `dynamic atexit destructor for 'TESNPC::fNPCGeneticVariation''
namespace f4m_142b6e570 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "fNPCGeneticVariation" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *TESNPC_fNPCGeneticVariation;

void SettingDestructor_fNPCGeneticVariation()
{
    TESNPC_fNPCGeneticVariation = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&TESNPC_fNPCGeneticVariation);

    Setting_dtor(&TESNPC_fNPCGeneticVariation);
}
}   // namespace f4m_142b6e570

// @f4 0x142b6eab0
// `anonymous namespace'::`dynamic atexit destructor for 'sGenderFemale''
namespace f4m_142b6eac0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sGenderFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437156b0;

void SettingDestructor_sGenderFemale()
{
    DAT_1437156b0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437156b0);

    Setting_dtor(&DAT_1437156b0);
}
}   // namespace f4m_142b6eac0

// @f4 0x142b6eaf0
// `anonymous namespace'::`dynamic atexit destructor for 'sGenderMale''
namespace f4m_142b6eb00 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sGenderMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715698;

void SettingDestructor_sGenderMale()
{
    DAT_143715698 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715698);

    Setting_dtor(&DAT_143715698);
}
}   // namespace f4m_142b6eb00

// @f4 0x142b6eb30
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounFemale''
namespace f4m_142b6eb40 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715590;

void SettingDestructor_sPronounFemale()
{
    DAT_143715590 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715590);

    Setting_dtor(&DAT_143715590);
}
}   // namespace f4m_142b6eb40

// @f4 0x142b6eb70
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounIntFemale''
namespace f4m_142b6eb80 {
struct GameSetting
{
    const void* dispatch;
    uint64_t value;
    const char* name;
};

struct SettingRegistry
{
    virtual void Reset();
    virtual void Insert(GameSetting* setting);
    virtual void Remove(GameSetting* setting);
};

extern GameSetting DAT_143715680;
extern SettingRegistry* SettingT_pCollection;
extern const void* DAT_142c4a918[];

void SettingT_InitCollection();
void Setting_dtor(GameSetting* setting);

void destroy_sPronounIntFemale()
{
    DAT_143715680.dispatch = DAT_142c4a918;
    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715680);
    return Setting_dtor(&DAT_143715680);
}
}   // namespace f4m_142b6eb80

// @f4 0x142b6ebb0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounIntMale''
namespace f4m_142b6ebc0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounIntMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715668;

void SettingDestructor_sPronounIntMale()
{
    DAT_143715668 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715668);

    Setting_dtor(&DAT_143715668);
}
}   // namespace f4m_142b6ebc0

// @f4 0x142b6ebf0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounMale''
namespace f4m_142b6ec00 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715578;

void SettingDestructor_sPronounMale()
{
    DAT_143715578 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715578);

    Setting_dtor(&DAT_143715578);
}
}   // namespace f4m_142b6ec00

// @f4 0x142b6ec30
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounObjFemale''
namespace f4m_142b6ec40 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounObjFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155c0;

void SettingDestructor_sPronounObjFemale()
{
    DAT_1437155c0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437155c0);

    Setting_dtor(&DAT_1437155c0);
}
}   // namespace f4m_142b6ec40

// @f4 0x142b6ec70
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounObjMale''
namespace f4m_142b6ec80 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounObjMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155a8;

void SettingDestructor_sPronounObjMale()
{
    DAT_1437155a8 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437155a8);

    Setting_dtor(&DAT_1437155a8);
}
}   // namespace f4m_142b6ec80

// @f4 0x142b6ecb0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounPosFemale''
namespace f4m_142b6ecc0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounPosFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155f0;

void SettingDestructor_sPronounPosFemale()
{
    DAT_1437155f0 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437155f0);

    Setting_dtor(&DAT_1437155f0);
}
}   // namespace f4m_142b6ecc0

// @f4 0x142b6ecf0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounPosMale''
namespace f4m_142b6ed00 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounPosMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_1437155d8;

void SettingDestructor_sPronounPosMale()
{
    DAT_1437155d8 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_1437155d8);

    Setting_dtor(&DAT_1437155d8);
}
}   // namespace f4m_142b6ed00

// @f4 0x142b6ed30
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounPosObjFemale''
namespace f4m_142b6ed40 {
class GameSettingCollection;

// One game setting (value and name).
class Setting
{
public:
    virtual bool IsPrefSetting();

    void* value;       // 0x08
    const char* name;  // 0x10
};

void Setting_dtor(Setting* setting);
void SettingT_InitCollection();

// The collection a setting registers with.
class SettingCollection
{
public:
    virtual ~SettingCollection();
    virtual void AddSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern SettingCollection* SettingT_pCollection;

// A setting that unregisters itself from its collection when destroyed (SettingT<Collection>).
template <class Collection>
class SettingT : public Setting
{
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

extern SettingT<GameSettingCollection> DAT_143715620;

// At-exit destructor of a game setting.
void destroy_sPronounPosObjFemale()
{
    DAT_143715620.SettingT<GameSettingCollection>::~SettingT();
}
}   // namespace f4m_142b6ed40

// @f4 0x142b6ed70
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounPosObjMale''
namespace f4m_142b6ed80 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounPosObjMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715608;

void SettingDestructor_sPronounPosObjMale()
{
    DAT_143715608 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715608);

    Setting_dtor(&DAT_143715608);
}
}   // namespace f4m_142b6ed80

// @f4 0x142b6edb0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounRefFemale''
namespace f4m_142b6edc0 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounRefFemale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715650;

void SettingDestructor_sPronounRefFemale()
{
    DAT_143715650 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715650);

    Setting_dtor(&DAT_143715650);
}
}   // namespace f4m_142b6edc0

// @f4 0x142b6edf0
// `anonymous namespace'::`dynamic atexit destructor for 'sPronounRefMale''
namespace f4m_142b6ee00 {
extern "C" void SettingT_InitCollection();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a918;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection;

// src: STRING "sPronounRefMale" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_143715638;

void SettingDestructor_sPronounRefMale()
{
    DAT_143715638 = &DAT_142c4a918;

    SettingT_InitCollection();
    SettingT_pCollection->Remove(&DAT_143715638);

    Setting_dtor(&DAT_143715638);
}
}   // namespace f4m_142b6ee00
