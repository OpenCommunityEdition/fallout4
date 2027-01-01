#include "f4_common.h"
#include "BSTArray.h"
#include <windows.h>
#include <intrin.h>
#include <stdlib.h>
#include <ctype.h>
#include <stdint.h>
#include "BSScrapArray.h"
#include <new>
#include "MemoryManager.h"
#include "Setting.h"
#include "BSSpinLock.h"
#include "BSSimpleList.h"
#include <math.h>

// @f4 0x14082f090
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_14082f0a0 {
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
}   // namespace f4m_14082f0a0

// @f4 0x14082f0f0
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_14082f100 {
class AllTestItem;

// src: reasoned name. The test asked about each item (virtual slot 4).
class AllTestTesterS4 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Test(AllTestItem* item);  // 04 (reasoned name)
};

// src: reasoned name. A visitor that ANDs the tester's answer for every item into a result flag.
struct AllTestVisitorS4 {
    bool* result;           // 00
    AllTestTesterS4* tester;  // 08
};

// src: reasoned name (one instance of a visitor template). ANDs the tester's answer for a non-null item into the
// result and asks for the next item.
uint32_t lambda_8070c6ed_op_call(AllTestVisitorS4* visitor, void* unused, AllTestItem* item)
{
    if (item) {
        *visitor->result &= visitor->tester->Test(item);
    }
    return 1;
}
}   // namespace f4m_14082f100

// @f4 0x14082f130
// BGSAudio::InitSDM   bgsaudio.cpp:392
namespace f4m_14082f140 {
// The thread-local allocation tag at .tls offset 0x9c0.  src: reasoned name
extern "C" __declspec(thread) int32_t etMemContextS;

// The singleton registrar and the "initialised" pointer to it.  src: reasoned name
struct LooseAudioRegistrar {
    void* m_pVtable;   // +0x00
};

extern "C" LooseAudioRegistrar DAT_145a58f90;
extern "C" LooseAudioRegistrar* DAT_145a58f88;

// The registrar vtable.  src: RTTI (LooseAudioRegistrar)
extern "C" char DAT_142d064c8[];

// The four command names and their handlers.  src: reasoned name
extern "C" char DAT_14374c638[];
extern "C" char DAT_14374c650[];
extern "C" char DAT_14374c668[];
extern "C" char DAT_14374c680[];
extern "C" char HandleSidechainAttackChange_f[];
extern "C" char HandleSidechainReleaseChange_f[];
extern "C" void HandleThresholdMinChange();
extern "C" void HandleThresholdMaxChange();

// Saves the thread's allocation tag for the duration of the setup.
// src: reasoned name
struct TagScope {
    int32_t savedTag;
};

// Runs the registrar's one-time setup.  src: traced callee
extern "C" void BSResource_RegisterNameFoundEventSink(LooseAudioRegistrar* pRegistrar);
// Registers one console command.  src: traced callee
extern "C" void SettingHandlerMap_InstallSettingHandler(void* pName, void* pHandler);

// Initialises the loose-audio registrar and registers its commands.
// src: reasoned name
void BGSAudio_InitSDM()
{
    TagScope scope;
    scope.savedTag = etMemContextS;
    etMemContextS = 0x2f;

    if (DAT_145a58f88 == NULL)
    {
        LooseAudioRegistrar* pRegistrar = &DAT_145a58f90;
        DAT_145a58f88 = pRegistrar;
        pRegistrar->m_pVtable = DAT_142d064c8;
        BSResource_RegisterNameFoundEventSink(pRegistrar);
        DAT_145a58f88 = pRegistrar;
    }

    SettingHandlerMap_InstallSettingHandler(DAT_14374c638, HandleSidechainAttackChange_f);
    SettingHandlerMap_InstallSettingHandler(DAT_14374c650, HandleSidechainReleaseChange_f);
    SettingHandlerMap_InstallSettingHandler(DAT_14374c668, (void*)HandleThresholdMinChange);
    SettingHandlerMap_InstallSettingHandler(DAT_14374c680, (void*)HandleThresholdMaxChange);

    etMemContextS = scope.savedTag;
}
}   // namespace f4m_14082f140

// @f4 0x14082f200
// BGSAudio::KillSDM   bgsaudio.cpp:414
namespace f4m_14082f210 {
struct Object;
struct Object2;

struct Object
{
    virtual void* vf0(int);
};

struct Object2
{
    uint8_t pad0[0x8];
    unsigned char m8;
    uint8_t pad9[0x7];
    void* m10;
};

struct Table
{
    uint8_t pad0[0x14];
    uint32_t m14;
    uint32_t m18;
    uint32_t m1c;
    uint8_t pad20[0x10];
    Object2* m30;
};

extern Table fDecibelsPerMillibelC;
extern Object* DAT_145a58f88;
void BSTScatterTableKernel_NoOpFunctor(Object2*, void*);

void BGSAudio_KillSDM()
{
    if (DAT_145a58f88 != 0)
    {
        DAT_145a58f88->vf0(0);
        DAT_145a58f88 = 0;
    }
    Object2* value7 = 0;
    if (fDecibelsPerMillibelC.m30 != 0)
    {
        int value2 = fDecibelsPerMillibelC.m14;
        Object2* cur = fDecibelsPerMillibelC.m30;
        if (fDecibelsPerMillibelC.m14 != 0)
        {
            do
            {
                --value2;
                if ((&cur->m10)[0] != 0)
                {
                    BSTScatterTableKernel_NoOpFunctor(cur, &cur->m8);
                    cur->m10 = 0;
                }
                cur = (Object2*)((uint8_t*)cur + 0x18);
            } while (value2 != 0);
            value7 = cur;
            fDecibelsPerMillibelC.m18 = fDecibelsPerMillibelC.m14;
            fDecibelsPerMillibelC.m1c = fDecibelsPerMillibelC.m14;
        }
        else
        {
            fDecibelsPerMillibelC.m18 = value2;
            fDecibelsPerMillibelC.m1c = value2;
            value7 = cur;
        }
    }
    else
    {
        fDecibelsPerMillibelC.m14 = 0;
        fDecibelsPerMillibelC.m18 = 0;
        fDecibelsPerMillibelC.m1c = 0;
    }
}
}   // namespace f4m_14082f210

// @f4 0x14082f2c0
// BGSAudio::ResolveSoundID   bgsaudio.cpp:431
namespace f4m_14082f2d0 {
void* TESForm_GetFormByNumericID(void* object, void* source);
void* FormToSoundDescriptor_f(void* object, void* source);

void* BGSAudio_ResolveSoundID(void* object, void* source)
{
    void* result = TESForm_GetFormByNumericID(object, source);
    return FormToSoundDescriptor_f(result, source);
}
}   // namespace f4m_14082f2d0

// @f4 0x14082f2f0
// BGSAudio::ResolveSoundName   bgsaudio.cpp:441
namespace f4m_14082f300 {
void FormToSoundDescriptor_f(void*, void*);
void* BGSAudio_FindSoundForm(void*, void*);

void BGSAudio_ResolveSoundName(void* apArg1, void* apArg2)
{
    void* result = BGSAudio_FindSoundForm(apArg1, apArg2);
    FormToSoundDescriptor_f(result, apArg2);
}
}   // namespace f4m_14082f300

// @f4 0x14082f320
// BGSAudio::KeywordListToSoundData   bgsaudio.cpp:454
namespace f4m_14082f330 {
// The block of a BSTArray on the scrap heap: the heap, then the data.  src: RTTI (class key)
class BSScrapArrayAllocator {
public:
    BSScrapArrayAllocator() : scrapHeap(0), data(0), capacity(0) {}

    void* scrapHeap;
    void* data;
    uint32_t capacity;
};

struct ScrapKeyArray;

void BSTArrayBase_ctor(BSTArrayBase* base) throw();  // BSTArrayBase constructor
void BSTArrayBase_dtor(BSTArrayBase* base) throw();  // BSTArrayBase destructor
void BSTArrayBase_InitialReserve(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& allocator, uint32_t capacity,
                   uint32_t itemSize) throw();  // reserve
void BSScrapArrayAllocator_Deallocate(ScrapKeyArray* array) throw();  // frees the allocator's block

// A BSTArray of pointers on the scrap heap.
struct ScrapKeyArray {
    ScrapKeyArray(uint32_t reserve)
    {
        BSTArrayBase_ctor(&base);
        BSTArrayAllocatorFunctor<BSScrapArrayAllocator> functor(&allocator);
        BSTArrayBase_InitialReserve(&base, functor, reserve, sizeof(void*));
    }
    ~ScrapKeyArray()
    {
        if (allocator.data) {
            BSScrapArrayAllocator_Deallocate(this);
            base.size = 0;
        }
        BSTArrayBase_dtor(&base);
    }

    BSScrapArrayAllocator allocator;
    BSTArrayBase base;
};

struct KeyedEntrySource {
    char pad00[0x18];
    uint32_t count;
};

struct KeyedEntryCache;
extern KeyedEntryCache DAT_145a58a20;

void BSTArray_CopyTo(KeyedEntrySource* source, ScrapKeyArray& keys) throw();  // collects the keys
void PrepareKeywordArray(ScrapKeyArray& keys) throw();                             // sorts the keys
void* KeywordStringSearchTree_GetClosestMapping(KeyedEntryCache* cache, ScrapKeyArray& keys) throw();    // finds the entry for the keys

// src: reasoned name (collects and sorts the source's keys, then looks up the matching cached entry)
bool FindCachedEntry(KeyedEntrySource* source, void** result)
{
    ScrapKeyArray keys(source->count);
    BSTArray_CopyTo(source, keys);
    PrepareKeywordArray(keys);
    *result = KeywordStringSearchTree_GetClosestMapping(&DAT_145a58a20, keys);
    return *result != 0;
}
}   // namespace f4m_14082f330

// @f4 0x14082f3f0
// BGSAudio::GetSoundKeywordPriority   bgsaudio.cpp:480
namespace f4m_14082f400 {
extern char DAT_142c4bb83[];

struct NameSource_14082f400 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90();
    virtual void unk98();
    virtual void unka0();
    virtual void unka8();
    virtual void unkb0();
    virtual void unkb8();
    virtual void unkc0();
    virtual void unkc8();
    virtual void unkd0();
    virtual void unkd8();
    virtual void unke0();
    virtual void unke8();
    virtual void unkf0();
    virtual void unkf8();
    virtual void unk100();
    virtual void unk108();
    virtual void unk110();
    virtual void unk118();
    virtual void unk120();
    virtual void unk128();
    virtual void unk130();
    virtual void unk138();
    virtual void unk140();
    virtual void unk148();
    virtual void unk150();
    virtual void unk158();
    virtual void unk160();
    virtual void unk168();
    virtual void unk170();
    virtual void unk178();
    virtual void unk180();
    virtual void unk188();
    virtual void unk190();
    virtual void unk198();
    virtual void unk1a0();
    virtual void unk1a8();
    virtual void unk1b0();
    virtual void unk1b8();
    virtual void unk1c0();
    virtual void unk1c8();
    virtual const char* unk1d0();
};

int BGSAudio_GetSoundKeywordPriority(NameSource_14082f400* source)
{
    const char* name = source->unk1d0();
    const char* cursor = name ? name : DAT_142c4bb83;

    while (!isdigit((unsigned char)*cursor) && *cursor != '\0')
        ++cursor;

    int value = atoi(cursor);
    if (value < 0)
        value = -value;
    return value;
}
}   // namespace f4m_14082f400

// @f4 0x14082f460
// BGSAudio::RegisterAllKeywordMappings   bgsaudio.cpp:500
namespace f4m_14082f470 {
struct KeywordStringSearchNode;

struct KeywordStringSearchTree
{
    BSTArrayHeapAllocator nodes;
    BSTArrayBase nodeCount;
    uint8_t pad18[0x8];
    void* field20;
    uint8_t pad28[0x18];
    void* field40;
};

struct TESForm
{
    uint8_t pad00[0x10];
    uint32_t flags10;
};

struct TESDataHandler
{
    uint8_t pad000[0xe48];
    BSTArrayHeapAllocator formsAllocator;
    BSTArrayBase formsCount;
};

extern KeywordStringSearchTree DAT_145a58a20;
extern TESDataHandler* DAT_1458cf080;

extern "C" void BSTArray_ForEach(KeywordStringSearchTree* tree, void* functor);
extern "C" void KeywordStringSearchTree_Insert(KeywordStringSearchTree* tree, TESForm* form);
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* allocator);

namespace BGSAudio
{
// src: PC_PDB_2019 0x14082f470
void RegisterAllKeywordMappings()
{
    uint8_t functor[1];
    BSTArray_ForEach(&DAT_145a58a20, functor);

    if (DAT_145a58a20.nodes.data != nullptr) {
        BSTArrayHeapAllocator_Deallocate(&DAT_145a58a20.nodes);
        DAT_145a58a20.nodeCount.size = 0;
    }
    DAT_145a58a20.field20 = nullptr;

    TESDataHandler* handler = DAT_1458cf080;
    TESForm** begin = handler->formsCount.size == 0 ? nullptr : static_cast<TESForm**>(handler->formsAllocator.data);
    TESForm** end = handler->formsCount.size == 0 ? nullptr : static_cast<TESForm**>(handler->formsAllocator.data) + handler->formsCount.size;

    for (TESForm** it = begin; it != end; ++it) {
        TESForm* form = *it;
        if (form == nullptr)
            continue;
        uint32_t flags = form->flags10;
        uint32_t bit = flags >> 5;
        if (static_cast<uint8_t>(bit) & 1U)
            continue;
        KeywordStringSearchTree_Insert(&DAT_145a58a20, form);
    }
}
}
}   // namespace f4m_14082f470

// @f4 0x14082f520
// BGSAudio::PlayOneShot   bgsaudio.cpp:564
namespace f4m_14082f530 {
void BSSoundHandle_Play(void*);
uint8_t BSSoundHandle_SetPosition(void*, void*);
void BSSoundHandle_SetObjectToFollow(void*, void*);
void* BSAudioManager_QInstance();
void* BSAudioManager_GetSoundHandle(void*, void*, void*, float, int, __int64);
float BSAudioManager_GetListenerDistance(void*, void*);

void BGSAudio_PlayOneShot(void* apSound, uint32_t aiOtherFlags, void* apPosition, void* apToFollow)
{
    if (apSound == 0) return;

    float distance;
    if (apPosition != 0)
    {
        void* mgr = BSAudioManager_QInstance();
        distance = BSAudioManager_GetListenerDistance(mgr, apPosition);
    }
    else
    {
        distance = 0.0f;
    }

    struct { uint32_t a; uint8_t b; uint8_t c; } soundHand;
    soundHand.a = 0xffffffff;
    soundHand.b = 0;
    soundHand.c = 0;

    aiOtherFlags |= 0x10;

    BSAudioManager_GetSoundHandle((BSAudioManager_QInstance()), &soundHand, (uint8_t*)apSound + 0x20, distance, aiOtherFlags, 0);

    if (apToFollow != 0)
    {
        BSSoundHandle_SetObjectToFollow(&soundHand, apToFollow);
    }
    else if (apPosition != 0)
    {
        BSSoundHandle_SetPosition(&soundHand, apPosition);
    }

    BSSoundHandle_Play(&soundHand);
}
}   // namespace f4m_14082f530

// @f4 0x14082f600
// BGSAudio::PlayOneShot   bgsaudio.cpp:588
namespace f4m_14082f610 {
// BSResource::PrepareName: joins the prefix and the name into the buffer. // src: PDB 1.10.155
extern "C" const char* BSResource_PrepareName(char* apBuffer, int aBufferSize, const char* apName, const char* apPrefix);

// BSResource::ID: file, extension and directory hashes of a path. // src: PDB 1.10.155
struct BSResourceID
{
    unsigned int uiFile;
    unsigned int uiExt;
    unsigned int uiDir;
};

// BSResource::ID::ID(ID* apID, const char* apName): fills the ID, returns `apID`. // src: PDB 1.10.155
extern "C" BSResourceID* BSResource_ID_ctor(BSResourceID* apID, const char* apName);

// BSAudioManager::QInstance: returns the audio manager singleton. // src: PDB 1.10.155
extern "C" void* BSAudioManager_QInstance();

// BSSoundHandle: id, assumed-success flag and state. // src: PDB 1.10.155
struct BSSoundHandle
{
    unsigned int iSoundID;
    bool bAssumeSuccess;
    unsigned char eState;
};

// BSAudioManager::GetSoundHandleByFile: resolves a sound handle by resource ID. // src: PDB 1.10.155
extern "C" void BSAudioManager_GetSoundHandleByFile(void* apManager, BSSoundHandle* apSound, BSResourceID* apID, int aOtherFlags, unsigned char aUnk, const char* apFilename);

// BSSoundHandle::Play: starts playback of the handle. // src: PDB 1.10.155
extern "C" void BSSoundHandle_Play(BSSoundHandle* apSound);

extern const char DAT_142c5fa3c[];  // "sound\\"

// BGSAudio::PlayOneShot // src: PDB 1.10.155
void BGSAudio_PlayOneShot_2(const char* apFilename, unsigned int aiOtherFlags)
{
    BSSoundHandle soundHand;
    soundHand.iSoundID = 0xFFFFFFFF;
    soundHand.bAssumeSuccess = false;
    soundHand.eState = 0;

    // Buffer and the resolved name homed together. // src: PDB 1.10.155
    struct SoundNameContext
    {
        char cBuff[260];
        const char* pName;
    };
    SoundNameContext nameCtx;
    const char* prepared = BSResource_PrepareName(nameCtx.cBuff, 260, apFilename, DAT_142c5fa3c);
    nameCtx.pName = prepared;

    BSResourceID tmpID;
    BSResource_ID_ctor(&tmpID, prepared);

    BSAudioManager_GetSoundHandleByFile(BSAudioManager_QInstance(), &soundHand, &tmpID, aiOtherFlags | 0x10, 0x80, apFilename);
    BSSoundHandle_Play(&soundHand);
}
}   // namespace f4m_14082f610

// @f4 0x14082f6a0
// BGSAudio::GetSoundDescriptor   bgsaudio.cpp:601
namespace f4m_14082f6b0 {
// src: reasoned name. A form as seen here: its flags at +0x10, its type byte at +0x1a and, for a reference, its base
// object at +0x68.
struct ResolvedForm {
    char unk00[0x10];
    uint32_t flags;    // 10
    char unk14[6];
    uint8_t formType;  // 1A
    char unk1B[0x4d];
    void* baseObject;  // 68
};

ResolvedForm* TESForm_GetFormByNumericID();                    // the form asked about
void TESForm_InitItem(ResolvedForm* reference);  // loads the reference's data

// Whether flag bit 3 (data loaded) is set.
inline bool IsLoaded(ResolvedForm* form)
{
    return (form->flags >> 3) & 1;
}

// src: reasoned name (one instance of a template). The object behind the form: a reference's base object (loading the
// reference first when needed), the form itself when it is of type 0x84, otherwise null.
void* BGSAudio_GetSoundDescriptor()
{
    ResolvedForm* form = TESForm_GetFormByNumericID();
    void* result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!IsLoaded(form)) {
                TESForm_InitItem(form);
            }
            return form->baseObject;
        }
        if (form->formType == 0x84) {
            result = form;
        }
    }
    return result;
}
}   // namespace f4m_14082f6b0

// @f4 0x14082f6f0
// BGSAudio::GetSoundDescriptor   bgsaudio.cpp:611
namespace f4m_14082f700 {
// src: reasoned name. A form as seen here: its flags at +0x10, its type byte at +0x1a and, for a reference, its base
// object at +0x68.
struct ResolvedForm {
    char unk00[0x10];
    uint32_t flags;    // 10
    char unk14[6];
    uint8_t formType;  // 1A
    char unk1B[0x4d];
    void* baseObject;  // 68
};

ResolvedForm* BGSAudio_FindSoundForm();                    // the form asked about
void TESForm_InitItem(ResolvedForm* reference);  // loads the reference's data

// Whether flag bit 3 (data loaded) is set.
inline bool IsLoaded(ResolvedForm* form)
{
    return (form->flags >> 3) & 1;
}

// src: reasoned name (one instance of a template). The object behind the form: a reference's base object (loading the
// reference first when needed), the form itself when it is of type 0x84, otherwise null.
void* BGSAudio_GetSoundDescriptor_2()
{
    ResolvedForm* form = BGSAudio_FindSoundForm();
    void* result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!IsLoaded(form)) {
                TESForm_InitItem(form);
            }
            return form->baseObject;
        }
        if (form->formType == 0x84) {
            result = form;
        }
    }
    return result;
}
}   // namespace f4m_14082f700

// @f4 0x14082f740
// BGSAudio::RegisterSoundForm   bgsaudio.cpp:627
namespace f4m_14082f750 {
class TESForm;

namespace BSCRC32 {
enum ForceCaseMode { kNone = 0, kLower = 1 };
unsigned int GenerateCRC(unsigned int& arCRC, const char* __restrict apString, ForceCaseMode aeMode, unsigned int auiSeed);
void GenerateCRC(unsigned int& arCRC, unsigned int auiValue, unsigned int auiSeed);
}

namespace BGSAudio {
void RegisterSoundForm(const char* apName, TESForm* pSound);
}

struct BSTScatterTableDefaultKVStorage;

template <class Key>
struct BSTScatterTableDefaultHashPolicy {};

template <class Key, class Value, class Storage>
struct BSTScatterTableEntry {
    Key key;
    Value value;
    BSTScatterTableEntry* next;
};

template <class Entry>
struct BSTScatterTableHeapAllocator {};

template <class Key, class Value, class Storage, class HashPolicy, class Allocator, unsigned int Shift>
struct BSTScatterTableTraits {
    typedef Key key_type;
    typedef Value mapped_type;
    typedef BSTScatterTableEntry<Key, Value, Storage> entry_type;
};

template <class Traits>
struct BSTScatterTableKernel {
    typedef typename Traits::entry_type entry_type;
    typedef typename Traits::key_type key_type;
    typedef typename Traits::mapped_type mapped_type;

    struct NoOpPreviousValueFunctor {};

    template <class Functor>
    bool SetAt(entry_type* apEntries, unsigned int auiHash, const key_type& aKey, const mapped_type& aValue, Functor& arFunctor);

    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t lastFree;
    entry_type* sentinel;
    uint64_t pad18;
    entry_type* entries;
};

template <class Traits>
struct BSTScatterTableBase : public BSTScatterTableKernel<Traits> {
    typedef typename BSTScatterTableKernel<Traits>::NoOpPreviousValueFunctor NoOpPreviousValueFunctor;

    static unsigned int CalcHash(const typename Traits::key_type& aKey) {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, aKey, 0);
        return uiHash;
    }

    void Insert(const typename Traits::key_type& aKey, const typename Traits::mapped_type& aValue) {
        const unsigned int uiHash = CalcHash(aKey);
        NoOpPreviousValueFunctor functor;
        while (!this->SetAt(this->entries, uiHash, aKey, aValue, functor)) {
            Rehash();
        }
    }

private:
    friend void BGSAudio::RegisterSoundForm(const char* apName, TESForm* pSound);

    void Rehash();
};

typedef BSTScatterTableTraits<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage, BSTScatterTableDefaultHashPolicy<unsigned int>,
                              BSTScatterTableHeapAllocator<BSTScatterTableEntry<unsigned int, TESForm*, BSTScatterTableDefaultKVStorage> >, 8>
    SoundFormTraits;

extern BSTScatterTableBase<SoundFormTraits> DAT_14374c610; // sound forms by name CRC

namespace BGSAudio {

// src: PC_PDB_2019 0x14082f750
void RegisterSoundForm(const char* apName, TESForm* pSound) {
    if (apName) {
        unsigned int uiKey = 0;
        if (pSound) {
            BSCRC32::GenerateCRC(uiKey, apName, BSCRC32::kLower, 0);
            DAT_14374c610.Insert(uiKey, pSound);
        }
    }
}

}
}   // namespace f4m_14082f750

// @f4 0x14082f820
// BGSAudio::FindSoundForm   bgsaudio.cpp:640
namespace f4m_14082f830 {
namespace BSCRC32
{
    enum ForceCaseMode { FCM_NONE = 0, FCM_LOWER = 1 };
    unsigned int GenerateCRC(unsigned int& aruiCRC, const char* __restrict apString, ForceCaseMode aeCaseMode, unsigned int auiSeed);
    void GenerateCRC(unsigned int& aruiCRC, unsigned int auiValue, unsigned int auiSeed);
}

class TESForm;

template <class K, class V>
struct BSTScatterTableEntry
{
    K key;
    V value;
    BSTScatterTableEntry* pNext;
};

template <class K, class V>
class BSTHashMap
{
public:
    typedef BSTScatterTableEntry<K, V> entry_type;

    __forceinline const entry_type* Find(const K& akKey) const
    {
        unsigned int uiHash;
        BSCRC32::GenerateCRC(uiHash, akKey, 0);
        if (!pTable) {
            return 0;
        }
        const entry_type* pFound = 0;
        {
            const entry_type* pEntry = &pTable[uiHash & (uiCapacity - 1)];
            if (pEntry && pEntry->pNext) {
                do {
                    if (pEntry->key == akKey) {
                        pFound = pEntry;
                        break;
                    }
                    pEntry = pEntry->pNext;
                } while (pEntry && pEntry != pSentinel);
            }
        }
        return pFound;
    }

    __forceinline bool GetAt(const K& akKey, V& arValue) const
    {
        const entry_type* pEntry = Find(akKey);
        bool bFound = pEntry != 0;
        if (bFound) {
            arValue = pEntry->value;
        }
        return bFound;
    }

    char pad00[0x0c];
    unsigned int uiCapacity;
    unsigned int uiFree;
    unsigned int uiGood;
    entry_type* pSentinel;
    char pad20[0x08];
    entry_type* pTable;
};

extern "C" BSTHashMap<unsigned int, TESForm*> DAT_14374c608;

namespace BGSAudio
{
// src: PC_PDB_2019 0x14082f830
TESForm* FindSoundForm(const char* apName)
{
    unsigned int uiNameCRC = 0;
    TESForm* pResult = 0;
    if (apName) {
        BSCRC32::GenerateCRC(uiNameCRC, apName, BSCRC32::FCM_LOWER, 0);
        TESForm* pForm;
        if (DAT_14374c608.GetAt(uiNameCRC, pForm))
            pResult = pForm;
    }
    return pResult;
}
}
}   // namespace f4m_14082f830

// @f4 0x14082f8d0
// BGSAudio::UpdateSidechainCompression   bgsaudio.cpp:684
namespace f4m_14082f8e0 {
extern "C" __declspec(dllimport) unsigned __int64 __stdcall GetTickCount64();

// The input range of the sidechain level.
extern float DAT_14374c5f0;   // lowest
extern float DAT_14374c5f4;   // highest
// How fast the compression rises and falls, per millisecond.
extern float DAT_145a58a08;
extern float DAT_145a58a0c;
// The current compression (0 to 1) and when it was last updated.
extern float DAT_145a58a10;
extern unsigned __int64 DAT_145a58a18;

// Applies the current compression to the audio.
void UpdateCategoryCompressionLevels_f();

template <class T>
inline T Min(T a, T b) { return a >= b ? b : a; }
template <class T>
inline T Max(T a, T b) { return a > b ? a : b; }

namespace BGSAudio {
void UpdateSidechainCompression(float level);
}

// src: the shared symbol map (name and signature)
void BGSAudio::UpdateSidechainCompression(float level)
{
    const unsigned __int64 now = GetTickCount64();
    const unsigned __int64 elapsed = now - DAT_145a58a18;
    const float target = Min(Max((level - DAT_14374c5f0) / (DAT_14374c5f4 - DAT_14374c5f0), 0.0f), 1.0f);
    const float current = DAT_145a58a10;
    if (target > current) {
        const float value = (float)elapsed * DAT_145a58a08 + current;
        DAT_145a58a10 = !(value >= target) ? value : target;
        UpdateCategoryCompressionLevels_f();
    } else if (!(target >= current)) {
        const float value = current - (float)elapsed * DAT_145a58a0c;
        DAT_145a58a10 = value > 0.0f ? value : 0.0f;
        UpdateCategoryCompressionLevels_f();
    }
    DAT_145a58a18 = now;
}
}   // namespace f4m_14082f8e0

// @f4 0x14082fa20
// BGSAudio::QDefaultCategorySnapshot   bgsaudio.cpp:345
namespace f4m_14082fa30 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58c98;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QDefaultCategorySnapshot()
{
    return DAT_145a58a14 ? DAT_145a58c98 : 0;
}
}   // namespace f4m_14082fa30

// @f4 0x14082fa40
// BGSAudio::SetESMDataReady   bgsaudio.cpp:347
namespace f4m_14082fa50 {
// mov byte ptr [rip -> DAT_145a58a14], cl. // src: reasoned name

extern "C" { extern unsigned char DAT_145a58a14; }

void BGSAudio_SetESMDataReady(char v)
{
    DAT_145a58a14 = v;
}
}   // namespace f4m_14082fa50

// @f4 0x14082fa50
// BGSAudio::QDefaultSpeedOfSound   bgsaudio.cpp:348
namespace f4m_14082fa60 {
extern float DAT_14374c6a0;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QDefaultSpeedOfSound()
{
    return DAT_14374c6a0;
}
}   // namespace f4m_14082fa60

// @f4 0x14082fa60
// BGSAudio::QRadioFuzzyRange   bgsaudio.cpp:349
namespace f4m_14082fa70 {
extern float DAT_14374c6b8;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QRadioFuzzyRange()
{
    return DAT_14374c6b8;
}
}   // namespace f4m_14082fa70

// @f4 0x14082fa70
// BGSAudio::QRadioStaticAttackTimeMS   bgsaudio.cpp:350
namespace f4m_14082fa80 {
extern uint16_t DAT_14374c6d0;

uint32_t BGSAudio_QRadioStaticAttackTimeMS()
{
    return DAT_14374c6d0;
}
}   // namespace f4m_14082fa80

// @f4 0x14082fa80
// BGSAudio::QPipboyRadioMinFrequency   bgsaudio.cpp:351
namespace f4m_14082fa90 {
extern float DAT_14374c6e8;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QPipboyRadioMinFrequency()
{
    return DAT_14374c6e8;
}
}   // namespace f4m_14082fa90

// @f4 0x14082fa90
// BGSAudio::QPipboyRadioMaxFrequency   bgsaudio.cpp:352
namespace f4m_14082faa0 {
extern float DAT_14374c700;  // a float setting or constant

// src: reasoned name (one instance of a value getter). Returns the float.
float BGSAudio_QPipboyRadioMaxFrequency()
{
    return DAT_14374c700;
}
}   // namespace f4m_14082faa0

// @f4 0x14082faa0
// BGSAudio::QRadioStaticSound   bgsaudio.cpp:353
namespace f4m_14082fab0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58a68;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioStaticSound()
{
    return DAT_145a58a14 ? DAT_145a58a68 : 0;
}
}   // namespace f4m_14082fab0

// @f4 0x14082fac0
// BGSAudio::QRadioOnSound   bgsaudio.cpp:354
namespace f4m_14082fad0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58aa0;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioOnSound()
{
    return DAT_145a58a14 ? DAT_145a58aa0 : 0;
}
}   // namespace f4m_14082fad0

// @f4 0x14082fae0
// BGSAudio::QRadioOffSound   bgsaudio.cpp:355
namespace f4m_14082faf0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58ad8;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioOffSound()
{
    return DAT_145a58a14 ? DAT_145a58ad8 : 0;
}
}   // namespace f4m_14082faf0

// @f4 0x14082fb00
// BGSAudio::QDefaultTerminalLoop   bgsaudio.cpp:356
namespace f4m_14082fb10 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58b10;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QDefaultTerminalLoop()
{
    return DAT_145a58a14 ? DAT_145a58b10 : 0;
}
}   // namespace f4m_14082fb10

// @f4 0x14082fb20
// BGSAudio::QPipboyRadioSoundCategory   bgsaudio.cpp:357
namespace f4m_14082fb30 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58b48;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyRadioSoundCategory()
{
    return DAT_145a58a14 ? DAT_145a58b48 : 0;
}
}   // namespace f4m_14082fb30

// @f4 0x14082fb40
// BGSAudio::QWorldRadioSoundCategory   bgsaudio.cpp:358
namespace f4m_14082fb50 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58b80;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QWorldRadioSoundCategory()
{
    return DAT_145a58a14 ? DAT_145a58b80 : 0;
}
}   // namespace f4m_14082fb50

// @f4 0x14082fb60
// BGSAudio::QPlayerVoiceSoundCategory   bgsaudio.cpp:359
namespace f4m_14082fb70 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58bb8;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayerVoiceSoundCategory()
{
    return DAT_145a58a14 ? DAT_145a58bb8 : 0;
}
}   // namespace f4m_14082fb70

// @f4 0x14082fb80
// BGSAudio::QDialogVoiceSoundCategory   bgsaudio.cpp:360
namespace f4m_14082fb90 {
// src: reasoned name. The object the getter reads; its pointer at +0x5d0 is returned.
struct HeldState {
    char unk000[0x5d0];
    void* value;  // 5d0
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5d0 while the state is available, else null.
void* BGSAudio_QDialogVoiceSoundCategory()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082fb90

// @f4 0x14082fbb0
// BGSAudio::QNonDialogVoiceSoundCategory   bgsaudio.cpp:361
namespace f4m_14082fbc0 {
// src: reasoned name. The state object the getter reads; its pointer at +0x5d8 is returned.
struct HeldState5D8 {
    char unk000[0x5d8];
    void* value;  // 5d8
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState5D8* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5d8 while the state is available, else null.
void* BGSAudio_QNonDialogVoiceSoundCategory()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082fbc0

// @f4 0x14082fbe0
// BGSAudio::QFadeFXDuringDialogueSoundCategory   bgsaudio.cpp:362
namespace f4m_14082fbf0 {
// src: reasoned name. The state object the getter reads; its pointer at +0x5e0 is returned.
struct HeldState5E0 {
    char unk000[0x5e0];
    void* value;  // 5e0
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState5E0* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5e0 while the state is available, else null.
void* BGSAudio_QFadeFXDuringDialogueSoundCategory()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082fbf0

// @f4 0x14082fc10
// BGSAudio::QMasterSoundCategory   bgsaudio.cpp:363
namespace f4m_14082fc20 {
// src: reasoned name. The state object the getter reads; its pointer at +0x618 is returned.
struct HeldState618 {
    char unk000[0x618];
    void* value;  // 618
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState618* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x618 while the state is available, else null.
void* BGSAudio_QMasterSoundCategory()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082fc20

// @f4 0x14082fc40
// BGSAudio::QHolotapeSoundCategory   bgsaudio.cpp:364
namespace f4m_14082fc50 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58bf0;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QHolotapeSoundCategory()
{
    return DAT_145a58a14 ? DAT_145a58bf0 : 0;
}
}   // namespace f4m_14082fc50

// @f4 0x14082fc60
// BGSAudio::QPauseDuringLoadingMenuCategory   bgsaudio.cpp:365
namespace f4m_14082fc70 {
// src: reasoned name. The state object the getter reads; its pointer at +0x5f8 is returned.
struct HeldState5F8 {
    char unk000[0x5f8];
    void* value;  // 5f8
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState5F8* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x5f8 while the state is available, else null.
void* BGSAudio_QPauseDuringLoadingMenuCategory()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082fc70

// @f4 0x14082fc90
// BGSAudio::QMusicCategory   bgsaudio.cpp:366
namespace f4m_14082fca0 {
// src: reasoned name. The state object the getter reads; its pointer at +0x600 is returned.
struct HeldState600 {
    char unk000[0x600];
    void* value;  // 600
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState600* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x600 while the state is available, else null.
void* BGSAudio_QMusicCategory()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082fca0

// @f4 0x14082fcc0
// BGSAudio::QMainMenuSoundCategory   bgsaudio.cpp:367
namespace f4m_14082fcd0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58c28;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QMainMenuSoundCategory()
{
    return DAT_145a58a14 ? DAT_145a58c28 : 0;
}
}   // namespace f4m_14082fcd0

// @f4 0x14082fce0
// BGSAudio::QWeatherSoundCategory   bgsaudio.cpp:368
namespace f4m_14082fcf0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58c60;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QWeatherSoundCategory()
{
    return DAT_145a58a14 ? DAT_145a58c60 : 0;
}
}   // namespace f4m_14082fcf0

// @f4 0x14082fd00
// BGSAudio::QRadioMusicTypeOverride   bgsaudio.cpp:369
namespace f4m_14082fd10 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58cd0;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QRadioMusicTypeOverride()
{
    return DAT_145a58a14 ? DAT_145a58cd0 : 0;
}
}   // namespace f4m_14082fd10

// @f4 0x14082fd20
// BGSAudio::QDungeonClearedMusic   bgsaudio.cpp:370
namespace f4m_14082fd30 {
// src: reasoned name. The state object the getter reads; its pointer at +0x70 is returned.
struct HeldState70 {
    char unk000[0x70];
    void* value;  // 70
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState70* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x70 while the state is available, else null.
void* BGSAudio_QDungeonClearedMusic()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082fd30

// @f4 0x14082fd50
// BGSAudio::QBattleMusic   bgsaudio.cpp:371
namespace f4m_14082fd60 {
// src: reasoned name. The state object the getter reads; its pointer at +0x60 is returned.
struct HeldState60 {
    char unk000[0x60];
    void* value;  // 60
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState60* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x60 while the state is available, else null.
void* BGSAudio_QBattleMusic()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082fd60

// @f4 0x14082fd80
// BGSAudio::QDeathMusic   bgsaudio.cpp:372
namespace f4m_14082fd90 {
// src: reasoned name. The state object the getter reads; its pointer at +0x68 is returned.
struct HeldState68 {
    char unk00[0x68];
    void* value;  // 68
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState68* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x68 while the state is available, else null.
void* BGSAudio_QDeathMusic()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082fd90

// @f4 0x14082fdb0
// BGSAudio::QPlayerSoundKeyword   bgsaudio.cpp:373
namespace f4m_14082fdc0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58d08;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayerSoundKeyword()
{
    return DAT_145a58a14 ? DAT_145a58d08 : 0;
}
}   // namespace f4m_14082fdc0

// @f4 0x14082fdd0
// BGSAudio::QPowerArmorHelmetEffect   bgsaudio.cpp:374
namespace f4m_14082fde0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58d40;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPowerArmorHelmetEffect()
{
    return DAT_145a58a14 ? DAT_145a58d40 : 0;
}
}   // namespace f4m_14082fde0

// @f4 0x14082fdf0
// BGSAudio::QPowerArmorHelmetEffectFP   bgsaudio.cpp:375
namespace f4m_14082fe00 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58d78;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPowerArmorHelmetEffectFP()
{
    return DAT_145a58a14 ? DAT_145a58d78 : 0;
}
}   // namespace f4m_14082fe00

// @f4 0x14082fe10
// BGSAudio::QWorldRadioOutputModel   bgsaudio.cpp:376
namespace f4m_14082fe20 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58db0;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QWorldRadioOutputModel()
{
    return DAT_145a58a14 ? DAT_145a58db0 : 0;
}
}   // namespace f4m_14082fe20

// @f4 0x14082fe30
// BGSAudio::QPipboyMusicOutputModel   bgsaudio.cpp:377
namespace f4m_14082fe40 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58de8;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyMusicOutputModel()
{
    return DAT_145a58a14 ? DAT_145a58de8 : 0;
}
}   // namespace f4m_14082fe40

// @f4 0x14082fe50
// BGSAudio::QPipboyVoiceOutputModel   bgsaudio.cpp:378
namespace f4m_14082fe60 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58e20;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyVoiceOutputModel()
{
    return DAT_145a58a14 ? DAT_145a58e20 : 0;
}
}   // namespace f4m_14082fe60

// @f4 0x14082fe70
// BGSAudio::QPipboyHolotapeOutputModel   bgsaudio.cpp:379
namespace f4m_14082fe80 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58e58;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPipboyHolotapeOutputModel()
{
    return DAT_145a58a14 ? DAT_145a58e58 : 0;
}
}   // namespace f4m_14082fe80

// @f4 0x14082fe90
// BGSAudio::QPlayer1stVoiceOutputModel   bgsaudio.cpp:380
namespace f4m_14082fea0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58e90;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer1stVoiceOutputModel()
{
    return DAT_145a58a14 ? DAT_145a58e90 : 0;
}
}   // namespace f4m_14082fea0

// @f4 0x14082feb0
// BGSAudio::QPlayer1stOtherOutputModel   bgsaudio.cpp:381
namespace f4m_14082fec0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58f00;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer1stOtherOutputModel()
{
    return DAT_145a58a14 ? DAT_145a58f00 : 0;
}
}   // namespace f4m_14082fec0

// @f4 0x14082fed0
// BGSAudio::QPlayer3rdVoiceOutputModel   bgsaudio.cpp:382
namespace f4m_14082fee0 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58ec8;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer3rdVoiceOutputModel()
{
    return DAT_145a58a14 ? DAT_145a58ec8 : 0;
}
}   // namespace f4m_14082fee0

// @f4 0x14082fef0
// BGSAudio::QPlayer3rdOtherOutputModel   bgsaudio.cpp:383
namespace f4m_14082ff00 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58f38;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayer3rdOtherOutputModel()
{
    return DAT_145a58a14 ? DAT_145a58f38 : 0;
}
}   // namespace f4m_14082ff00

// @f4 0x14082ff10
// BGSAudio::QUIOutputModel   bgsaudio.cpp:384
namespace f4m_14082ff20 {
// src: reasoned name. The state object the getter reads; its pointer at +0x640 is returned.
struct HeldState640 {
    char unk000[0x640];
    void* value;  // 640
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState640* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x640 while the state is available, else null.
void* BGSAudio_QUIOutputModel()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082ff20

// @f4 0x14082ff40
// BGSAudio::QDefaultReverb   bgsaudio.cpp:385
namespace f4m_14082ff50 {
// src: reasoned name. The state object the getter reads; its pointer at +0x648 is returned.
struct HeldState648 {
    char unk000[0x648];
    void* value;  // 648
};

extern bool DAT_145a58a14;  // whether the state is available

HeldState648* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name. Returns the state's value at +0x648 while the state is available, else null.
void* BGSAudio_QDefaultReverb()
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->value;
    }
    return 0;
}
}   // namespace f4m_14082ff50

// @f4 0x14082ff70
// BGSAudio::QPlayerVoiceHelmetReverb   bgsaudio.cpp:386
namespace f4m_14082ff80 {
struct FlaggedObject;

extern bool DAT_145a58a14;             // whether the object is available
extern FlaggedObject* DAT_145a58f70;  // the object

// src: reasoned name (one instance of a guarded singleton getter). Returns the object while its flag is set,
// else null.
FlaggedObject* BGSAudio_QPlayerVoiceHelmetReverb()
{
    return DAT_145a58a14 ? DAT_145a58f70 : 0;
}
}   // namespace f4m_14082ff80

// @f4 0x140830330
// <lambda_6c0173791519c260e48c027743c47461>::operator()   bgsaudio.cpp:109
namespace f4m_140830340 {
// addr: 0x140830340
// src: reasoned from PC_PDB_2019 0x140830340
// <lambda_6c0173791519c260e48c027743c47461>::operator()(apKeyword), BGSAudio.cpp

extern unsigned char DAT_142c4bb83;

class Keyword_140830340
{
public:
    virtual void slot00(); virtual void slot01(); virtual void slot02(); virtual void slot03(); virtual void slot04(); virtual void slot05();
    virtual void slot06(); virtual void slot07(); virtual void slot08(); virtual void slot09(); virtual void slot10(); virtual void slot11();
    virtual void slot12(); virtual void slot13(); virtual void slot14(); virtual void slot15(); virtual void slot16(); virtual void slot17();
    virtual void slot18(); virtual void slot19(); virtual void slot20(); virtual void slot21(); virtual void slot22(); virtual void slot23();
    virtual void slot24(); virtual void slot25(); virtual void slot26(); virtual void slot27(); virtual void slot28(); virtual void slot29();
    virtual void slot30(); virtual void slot31(); virtual void slot32(); virtual void slot33(); virtual void slot34(); virtual void slot35();
    virtual void slot36(); virtual void slot37(); virtual void slot38(); virtual void slot39(); virtual void slot40(); virtual void slot41();
    virtual void slot42(); virtual void slot43(); virtual void slot44(); virtual void slot45(); virtual void slot46(); virtual void slot47();
    virtual void slot48(); virtual void slot49(); virtual void slot50(); virtual void slot51(); virtual void slot52(); virtual void slot53();
    virtual void slot54(); virtual void slot55(); virtual void slot56(); virtual void slot57();

    virtual const char* GetFullName() const;
};

// BSTTuple<unsigned int, const BGSKeyword*>
struct Tuple_140830340
{
    unsigned int first;
    const Keyword_140830340* second;
};

// BSTArray<BSTTuple<unsigned int, const BGSKeyword*>, BSScrapArrayAllocator>
struct Array_140830340
{
    template <class Pred>
    unsigned int FindIf(const Pred& aPred, unsigned int auiStart = 0) const
    {
        unsigned int index = 0xffffffffu;
        for (unsigned int i = auiStart; i < uiSize; ++i)
        {
            if (index != 0xffffffffu)
                break;
            if (aPred(pData[i]))
                index = i;
        }
        return index;
    }

    void* pAllocator;
    Tuple_140830340* pData;
    unsigned int uiCapacity;
    unsigned int uiPad14;
    unsigned int uiSize;
};

// BSTArray<...>::Add<unsigned int, const BGSKeyword*>(key, value)
unsigned int BSTArray_Add(Array_140830340* apArray, unsigned int aKey, const Keyword_140830340* aValue);

struct KeyMatch_140830340
{
    unsigned int uiKey;

    bool operator()(const Tuple_140830340& aItem) const
    {
        return aItem.first == uiKey;
    }
};

struct Lambda_140830340
{
    Array_140830340* pArray;

    int lambda_6c017379_op_call(const Keyword_140830340* apKeyword) const;
};

int Lambda_140830340::lambda_6c017379_op_call(const Keyword_140830340* apKeyword) const
{
    const char* pName = apKeyword->GetFullName();
    const unsigned char* pDigit = reinterpret_cast<const unsigned char*>(
        pName ? pName : reinterpret_cast<const char*>(&DAT_142c4bb83));

    while (!isdigit(*pDigit) && *pDigit)
        ++pDigit;

    int iValue = atoi(reinterpret_cast<const char*>(pDigit));
    if (iValue < 0)
        iValue = -iValue;
    unsigned int id = iValue;

    KeyMatch_140830340 match = { id };
    unsigned int index = pArray->FindIf(match);
    if (index != 0xffffffffu)
        pArray->pData[index].second = apKeyword;
    else
        BSTArray_Add(pArray, id, apKeyword);
    return 1;
}
}   // namespace f4m_140830340

// @f4 0x140830450
// <lambda_3bd7ec2c35e94914bf7a40ec52a1f5e6>::operator()   bgsaudio.cpp:133
namespace f4m_140830460 {
// A BSTArray of pointer-sized items on a scrap heap (allocator at +0, count at +0x18).
struct ScrapPointerArray : public BSScrapArrayAllocator, public BSTArrayBase {
};

// src: reasoned name. The item handed to the collector; its pointer at +8 is collected.
struct CollectedItem {
    void* unk00;  // 00
    void* value;  // 08
};

// src: reasoned name. A visitor that appends each item's pointer to a scrap array.
struct ScrapCollectVisitor {
    ScrapPointerArray* array;  // 00
};

// src: reasoned name (one instance of a collect visitor template). Appends the item's pointer to the array and
// asks for the next item.
uint32_t lambda_3bd7ec2c_op_call(ScrapCollectVisitor* visitor, CollectedItem* item)
{
    ScrapPointerArray* array = visitor->array;
    uint32_t index = array->AddUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(array), array->capacity,
                                             sizeof(void*));
    if (index != static_cast<uint32_t>(-1)) {
        new (&static_cast<void**>(array->data)[index]) void*(item->value);
    }
    return 1;
}
}   // namespace f4m_140830460

// @f4 0x140830520
// <lambda_e6371a22b559ac6f9c4d84f57f75f151>::operator()   bgsaudio.cpp:170
namespace f4m_140830530 {
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);

inline MemoryManager& GetMemoryManager() {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    return DAT_1438cc980;
}

void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

struct HandleArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

void KeywordStringSearchNode_ClearAllChildren(HandleArray* array);

// Releases the array's entries and frees it; always continues.
uint32_t lambda_e6371a22_op_call(void* unused, HandleArray* array) {
    KeywordStringSearchNode_ClearAllChildren(array);
    if (array) {
        if (array->allocator.data) {
            array->allocator.Deallocate();
            array->base.size = 0;
        }
        BSTArrayBase_dtor(&array->base);
        BSTArrayHeapAllocator_dtor(&array->allocator);
        GetMemoryManager().Deallocate(array, false);
    }
    return 1;
}
}   // namespace f4m_140830530

// @f4 0x1408305d0
// <lambda_29b20eac12319ac50984334e66047ec4>::operator()   bgsaudio.cpp:208
namespace f4m_1408305e0 {
struct Node_1408305e0 {
    void* current;
};

struct State_1408305e0 {
    Node_1408305e0* node;
};

struct Item_1408305e0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    const void* key;
};

struct Registry_1408305e0 {
    Item_1408305e0** items;
    uint64_t unk08;
    uint32_t count;

    uint32_t FindIndex(const void* target) const
    {
        uint32_t found = 0xffffffff;
        for (uint32_t i = 0; i < count && found == 0xffffffff; ++i) {
            if (items[i]->key == target)
                found = i;
        }
        return found;
    }
};

uint32_t KeywordStringSearchNode_AddChild(Registry_1408305e0* registry, const void* target);

int lambda_29b20eac_op_call(State_1408305e0* state, const void* target)
{
    Registry_1408305e0* registry = static_cast<Registry_1408305e0*>(state->node->current);
    uint32_t found = registry->FindIndex(target);
    if (found == 0xffffffff)
        found = KeywordStringSearchNode_AddChild(registry, target);
    Node_1408305e0* node = state->node;
    node->current = static_cast<Registry_1408305e0*>(node->current)->items[found];
    return 1;
}
}   // namespace f4m_1408305e0

// @f4 0x140830670
// <lambda_d00493173e64476b488e61e4405729ad>::operator()   bgsaudio.cpp:235
namespace f4m_140830680 {
struct BGSKeyword;
struct BGSSoundKeywordMapping;

// One node of the keyword search tree.  src: PDB 1.10.155
struct KeywordStringSearchNode
{
    BSTArrayHeapAllocator children;
    BSTArrayBase childrenCount;
    const BGSKeyword* pKey;
    const BGSSoundKeywordMapping* pValue;
};

// The captured state of the closest-mapping search.  src: PDB 1.10.155
struct KeywordLookup
{
    const KeywordStringSearchNode** ppCurrNode;
    const BGSSoundKeywordMapping** ppBestMapping;
};

uint32_t lambda_d0049317_op_call(const KeywordLookup* self, const BGSKeyword* apKeyword)
{
    const KeywordStringSearchNode* node = *self->ppCurrNode;
    uint32_t nonEmpty = node->childrenCount.size > 0;
    if (nonEmpty == 1)
    {
        uint32_t found = (uint32_t)-1;
        for (uint32_t index = 0; index < (*self->ppCurrNode)->childrenCount.size; ++index)
        {
            if (found != (uint32_t)-1)
                break;
            if (((const KeywordStringSearchNode**)node->children.data)[index]->pKey == apKeyword)
                found = index;
        }
        if (found != (uint32_t)-1)
        {
            *self->ppCurrNode = ((const KeywordStringSearchNode**)(*self->ppCurrNode)->children.data)[found];
            const BGSSoundKeywordMapping* mapping = (*self->ppCurrNode)->pValue;
            if (mapping)
                *self->ppBestMapping = mapping;
        }
    }
    return nonEmpty;
}
}   // namespace f4m_140830680

// @f4 0x140830720
// `anonymous namespace'::HandleSidechainAttackChange   bgsaudio.cpp:277
namespace f4m_140830730 {
extern float DAT_145a58a08;   // the change of the compression level per millisecond

// src: reasoned name (the handler installed for the audio setting fSidechainAttackSecs)
void OnSidechainAttackSecsChanged(const Setting& setting)
{
    const float seconds = setting.Float();
    DAT_145a58a08 = 0.001f / (seconds > 10.0f ? 10.0f : (!(seconds >= 0.001f) ? 0.001f : seconds));
}
}   // namespace f4m_140830730

// @f4 0x140830770
// `anonymous namespace'::HandleSidechainReleaseChange   bgsaudio.cpp:279
namespace f4m_140830780 {
extern float DAT_145a58a0c;   // the change of the compression level per millisecond

// src: reasoned name (the handler installed for the audio setting fSidechainReleaseSecs)
void OnSidechainReleaseSecsChanged(const Setting& setting)
{
    const float seconds = setting.Float();
    DAT_145a58a0c = 0.001f / (seconds > 10.0f ? 10.0f : (!(seconds >= 0.001f) ? 0.001f : seconds));
}
}   // namespace f4m_140830780

// @f4 0x140830840
// <lambda_58e8db15617561295ebccdd9044cc938>::operator()   bgsaudio.cpp:503
namespace f4m_140830850 {
uint64_t KeywordStringSearchTree_Insert(uint64_t);

extern unsigned char DAT_145a58a20[];

uint32_t lambda_58e8db15_op_call(uint64_t arg1, uint64_t arg2)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg2 + 0x10);
    if ((static_cast<uint8_t>((value1 >> 5)) & 1) != 0) {
        return 1;
    }
    KeywordStringSearchTree_Insert(reinterpret_cast<uintptr_t>(DAT_145a58a20));
    return 1;
}
}   // namespace f4m_140830850

// @f4 0x140830870
// <lambda_58e8db15617561295ebccdd9044cc938>::<helper_func_cdecl>   bgsaudio.cpp:508
namespace f4m_140830880 {
struct Registry;
struct Entry;

extern Registry DAT_145a58a20;
void KeywordStringSearchTree_Insert(Registry* registry, Entry* entry);

struct Entry {
    void* unk00;
    void* unk08;
    uint32_t flags;

    bool IsSkipped() const { return (flags >> 5) & 1; }
};

// Registers the entry with the global registry unless it is marked as skipped.
int lambda_58e8db15(Entry* entry)
{
    if (!entry->IsSkipped())
        KeywordStringSearchTree_Insert(&DAT_145a58a20, entry);
    return 1;
}
}   // namespace f4m_140830880

// @f4 0x1408308b0
// `anonymous namespace'::UpdateCategoryCompressionLevels   bgsaudio.cpp:658
namespace f4m_1408308c0 {
// src: RTTI and form record layout
class TESForm {
public:
    virtual ~TESForm();
    void* sourceFiles;
    uint32_t formFlags;
    uint32_t formID;
    uint16_t inGameFormFlags;
    uint8_t formType;

    bool IsDeleted() const { return ((formFlags >> 5) & 1) != 0; }
};

// src: RTTI
class TESFullName {
public:
    virtual ~TESFullName();
    const char* fullName;
};

// src: RTTI
class BSISoundCategory {
public:
    virtual ~BSISoundCategory();
};

// src: RTTI and sound category volume accesses
class BGSSoundCategory : public TESForm, public TESFullName, public BSISoundCategory {
public:
    BGSSoundCategory* parentCategory;
    uint32_t categoryFlags;
    float volumeMultiplier;
    const char* menuSliderName;
    float currentVolume;
    float targetVolume;
};

// src: RTTI and shared array base layouts
template <class T>
class BSTArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    class const_iterator {
    public:
        const T* element;

        const T& operator*() const { return *element; }
        const_iterator& operator++()
        {
            ++element;
            return *this;
        }
    };

    const_iterator begin() const
    {
        const_iterator first = { nullptr };
        if (size)
            first.element = static_cast<const T*>(data);
        return first;
    }

    const T* end() const
    {
        const T* last = nullptr;
        if (size)
            last = static_cast<const T*>(data) + size;
        return last;
    }
};

template <class Event>
class BSTEventSink;

struct TESDataHandlerPostBuildFileListEvent;

// src: modding community event source layout
template <class Event>
class BSTEventSource {
    BSSpinLock lock;
    BSTArray<BSTEventSink<Event>*> sinks;
    BSTArray<BSTEventSink<Event>*> pendingRegistrations;
    BSTArray<BSTEventSink<Event>*> pendingRemovals;
    bool notifying;
};

class TESObjectList;

// src: RTTI and form-array indexing
class TESDataHandler : public BSTEventSource<TESDataHandlerPostBuildFileListEvent> {
public:
    bool singletonInitialized;
    TESObjectList* objectList;
    BSTArray<TESForm*> formArrays[0x9B];
};

// src: RTTI factory form ID for BGSSoundCategory
enum { kSoundCategoryFormType = 0x86 };

// src: PC_PDB_2019 0x141acbf50
class BSAudioManager {
public:
    void VolumeChanged();
};

BSAudioManager* BSAudioManager_QInstance();

extern TESDataHandler* DAT_1458cf080; // src: PC_PDB_2019 pinstanceS
extern float DAT_145a58a10;           // src: PC_PDB_2019 fSidechainTransitionPct

namespace {
// src: PC_PDB_2019 0x1408308c0
void UpdateCategoryCompressionLevels()
{
    bool changed = false;
    const auto& categories = DAT_1458cf080->formArrays[kSoundCategoryFormType];
    auto first = categories.begin();
    const auto last = categories.end();
    // Q14: Keep separate iterator and end pointer values.
    for (; first.element != last; ++first) {
        BGSSoundCategory* category = static_cast<BGSSoundCategory*>(*first);
        if (category && !category->IsDeleted()) {
            const float targetVolume = category->targetVolume;
            if (!(targetVolume >= 1.0f)) {
                category->currentVolume = (targetVolume - 1.0f) * DAT_145a58a10 + 1.0f;
                changed = true;
            }
        }
    }

    if (changed)
        BSAudioManager_QInstance()->VolumeChanged();
}
}
}   // namespace f4m_1408308c0

// @f4 0x1408309c0
// <lambda_2e64f91b3bb1aae72b8ec867f856786d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1408309d0 {
class RegistryItem;

// src: reasoned name. A singleton whose table at +0x200 receives registrations.
struct RegistryHost {
    char unk000[0x200];
    char table[1];  // 200
};

// src: reasoned name. A functor carrying the id under which items are registered.
struct RegistryKey {
    uint32_t id;  // 00
};

extern RegistryHost* DAT_1438ccfd8;  // the host singleton

void BSResource_Streamer_RescheduleEntry(void* table, RegistryItem* item, uint32_t id);  // registers item under id

// src: reasoned name (one instance of a registration functor template). Registers a non-null item with the
// host's table under the functor's id; returns false so the caller's walk goes on.
bool lambda_2e64f91b_op_call(const RegistryKey* key, RegistryItem* const& item)
{
    RegistryItem* entry = item;
    if (entry) {
        BSResource_Streamer_RescheduleEntry(DAT_1438ccfd8->table, entry, key->id);
    }
    return false;
}
}   // namespace f4m_1408309d0

// @f4 0x140830a50
// <lambda_6d46f82ea048570f436822ed550808b8>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140830a60 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_6d46f82e_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140830a60

// @f4 0x140830a70
// <lambda_6d46f82ea048570f436822ed550808b8>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140830a80 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_6d46f82e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140830a80

// @f4 0x140830aa0
// ArrayPartitionRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda_4c9e77fa439bd04d844973162c181afa>,BSScrapArrayAllocator>   bstarrayalg.inl:49
namespace f4m_140830ab0 {
// addr: 0x140830ab0
// src: public PC_PDB_2019 0x140830ab0 symbol name
// ArrayPartitionRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda>,BSScrapArrayAllocator>
// The sort functor is inlined: it compares the tuple keys as a signed difference.

namespace BSTArrayInternal
{
    void SwapElements(void* apA, void* apB, void* apTemp, unsigned int auiSize);
}

class BGSKeyword;

struct KeywordTuple_140830ab0
{
    unsigned int first;
    const BGSKeyword* second;
};

struct KeywordTupleArray_140830ab0
{
    void* pAllocator;
    KeywordTuple_140830ab0* pData;
    unsigned int uiCapacity;
    unsigned int uiSize;
};

struct KeywordTupleCompare_140830ab0
{
};

unsigned int ArrayPartitionRecursive_f(KeywordTupleArray_140830ab0& arArray, KeywordTupleCompare_140830ab0& arFunctor, unsigned int aiLowIndex, unsigned int aiHighIndex)
{
    char temp[16];
    unsigned int low = aiLowIndex;
    const KeywordTuple_140830ab0& pivot = arArray.pData[aiLowIndex];
    unsigned int high = aiHighIndex;
    while (low < high) {
        while (low < high && (int)(pivot.first - arArray.pData[high].first) > 0) {
            --high;
        }
        while (low < high && (int)(pivot.first - arArray.pData[low].first) <= 0) {
            ++low;
        }
        if (low < high) {
            BSTArrayInternal::SwapElements(&arArray.pData[low], &arArray.pData[high], temp, sizeof(KeywordTuple_140830ab0));
        }
    }
    BSTArrayInternal::SwapElements(&arArray.pData[aiLowIndex], &arArray.pData[high], temp, sizeof(KeywordTuple_140830ab0));
    return high;
}
}   // namespace f4m_140830ab0

// @f4 0x140830b90
// ArrayQuickSortRecursive<BSTTuple<unsigned int,BGSKeyword const *>,<lambda_4c9e77fa439bd04d844973162c181afa>,BSScrapArrayAllocator>   bstarrayalg.inl:75
namespace f4m_140830ba0 {
// BSTTuple<unsigned int, BGSKeyword const*>: the sort key and the keyword it names.  src: PDB 1.10.155
struct KeywordSortEntry
{
    unsigned int uiKey;
    const void* pKeyword;
};

// BSTArray<BSTTuple<unsigned int, BGSKeyword const*>, BSScrapArrayAllocator>.  src: PDB 1.10.155
struct KeywordArray : BSScrapArrayAllocator, BSTArrayBase
{
};

// The ordering predicate the sort hands down to the partition step.  src: PDB 1.10.155
struct KeywordCompare;

unsigned int ArrayPartitionRecursive_f(KeywordArray* arArray, const KeywordCompare* arFunctor, unsigned int aiLowIndex,
                           unsigned int aiHighIndex);

// Sorts the keyword array in place: partition around a pivot, recurse on the left part, then walk on with the right
// part instead of recursing into it.
void ArrayQuickSortRecursive_f(KeywordArray* arArray, const KeywordCompare* arFunctor, unsigned int aiLowIndex,
                   unsigned int aiHighIndex)
{
    if (aiLowIndex >= aiHighIndex)
        return;

    unsigned int lowIndex = aiLowIndex;
    const KeywordCompare* pCompare = arFunctor;
    unsigned int pivotIndex;

    do
    {
        pivotIndex = ArrayPartitionRecursive_f(arArray, pCompare, lowIndex, aiHighIndex);
        if (pivotIndex != 0)
            ArrayQuickSortRecursive_f(arArray, arFunctor, lowIndex, pivotIndex - 1);
        if (pivotIndex >= arArray->size - 1)
            break;
        pCompare = arFunctor;
        lowIndex = pivotIndex + 1;
    } while (lowIndex < aiHighIndex);
}
}   // namespace f4m_140830ba0

// @f4 0x140830c70
// BSTArray<BGSKeyword const *,BSScrapArrayAllocator>::CopyTo<BGSKeyword const *,BSScrapArrayAllocator>   bstarray.inl:166
namespace f4m_140830c80 {
// BSTArrayAllocatorFunctor<BSScrapArrayAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c49db8[];
extern const void* DAT_142c496c8[];

// The allocator of a BSScrapArray.  src: RTTI (BSScrapArrayAllocator)
struct Unknown140830c80Allocator {
    void* heap;
    void* data;
    uint32_t capacity;
};

// A BSTArrayAllocatorFunctor<BSScrapArrayAllocator>, its vtable set by hand.
struct Unknown140830c80Functor {
    const void* const* vtable;
    Unknown140830c80Allocator* allocator;
};

class Unknown140830c80Array;

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140830c80Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);
void BSTArray_SetSize(Unknown140830c80Array* array, uint32_t count);

// A position in an array.
template <class T>
class Unknown140830c80Iterator {
public:
    explicit Unknown140830c80Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140830c80Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140830c80Iterator& other) const { return item != other.item; }

    T* item;
};

// A BSScrapArray of pointers.
class Unknown140830c80Array {
public:
    void** Data() const { return static_cast<void**>(allocator.data); }

    Unknown140830c80Iterator<void*> begin() const
    {
        void** first = nullptr;
        if (base.size) {
            first = Data();
        }
        return Unknown140830c80Iterator<void*>(first);
    }
    Unknown140830c80Iterator<void*> end() const
    {
        void** last;
        if (base.size == 0) {
            last = nullptr;
        } else {
            last = Data() + base.size;
        }
        return Unknown140830c80Iterator<void*>(last);
    }

    void Push(void* const& item)
    {
        Unknown140830c80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &allocator;
        uint32_t index = base.AddUninitialized(reinterpret_cast<BSTArrayBase::IAllocatorFunctor&>(functor), allocator.capacity, 8);
        functor.vtable = DAT_142c496c8;
        if (index != 0xffffffff) {
            new (&Data()[index]) void*(item);
        }
    }

    bool CopyTo(Unknown140830c80Array& other) const;

    Unknown140830c80Allocator allocator;
    BSTArrayBase base;
};

// Copies this array into the other one, growing the other one when it is shorter.
bool Unknown140830c80Array::CopyTo(Unknown140830c80Array& other) const
{
    if (other.base.size >= base.size) {
        uint32_t i = 0;
        for (auto& item : *this) {
            other.Data()[i++] = item;
        }
        BSTArray_SetSize(&other, base.size);
        return true;
    }
    if (other.allocator.capacity < base.size) {
        Unknown140830c80Functor functor;
        functor.vtable = DAT_142c49db8;
        functor.allocator = &other.allocator;
        if (!BSTArrayBase_SetAllocSize(&other.base, functor, other.allocator.capacity, base.size, 8)) {
            return false;
        }
    }
    uint32_t i = 0;
    uint32_t count = other.base.size;
    for (auto& item : *this) {
        if (i < count) {
            other.Data()[i++] = item;
        } else {
            other.Push(item);
        }
    }
    return true;
}
}   // namespace f4m_140830c80

// @f4 0x140830e50
// `anonymous namespace'::ESMCheck<BGSMusicType>   bgsaudio.cpp:336
namespace f4m_140830e60 {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool DAT_145a58a14;  // whether the state is available

HeldStateSlots* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* ESMCheck_f(int index)
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->slots[index];
    }
    return 0;
}
}   // namespace f4m_140830e60

// @f4 0x140830ea0
// `anonymous namespace'::ESMCheck<BGSReverbParameters>   bgsaudio.cpp:336
namespace f4m_140830eb0 {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool DAT_145a58a14;  // whether the state is available

HeldStateSlots* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* ESMCheck_2(int index)
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->slots[index];
    }
    return 0;
}
}   // namespace f4m_140830eb0

// @f4 0x140830ef0
// `anonymous namespace'::ESMCheck<BGSSoundCategory>   bgsaudio.cpp:336
namespace f4m_140830f00 {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool DAT_145a58a14;  // whether the state is available

HeldStateSlots* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* ESMCheck_3(int index)
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->slots[index];
    }
    return 0;
}
}   // namespace f4m_140830f00

// @f4 0x140830f80
// `anonymous namespace'::ESMCheck<BGSSoundOutput>   bgsaudio.cpp:336
namespace f4m_140830f90 {
// src: reasoned name. The state object the getter reads; it holds a table of pointers at +0x20.
struct HeldStateSlots {
    char unk000[0x20];
    void* slots[1];  // 20  indexed by the caller
};

extern bool DAT_145a58a14;  // whether the state is available

HeldStateSlots* BSTSingletonImplicit_QInstance();  // the state object

// src: reasoned name (one instance of a getter template). Returns the state's slot for the index while the state
// is available, else null.
void* ESMCheck_4(int index)
{
    if (DAT_145a58a14) {
        return BSTSingletonImplicit_QInstance()->slots[index];
    }
    return 0;
}
}   // namespace f4m_140830f90

// @f4 0x140830fb0
// Find<`anonymous namespace'::KeywordStringSearchNode *,<lambda_11003191f7f92b1e3cd2d9975154e7f8>,BSTArrayHeapAllocator,BGSKeyword const *>   bstarrayalg.h:197
namespace f4m_140830fc0 {
struct Entry
{
    uint8_t unknown000[0x18];
    void* key;
};

struct Array
{
    Entry** entries;
    uint8_t unknown008[0x8];
    uint32_t count;
};

struct KeyHolder
{
    void* key;
};

int Find_f(Array* object, KeyHolder* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    for (uint64_t index = startIndex; startIndex < count; ++startIndex, ++index)
    {
        if (result != -1)
            break;
        Entry* entry = object->entries[index];
        if (entry->key == target->key)
            result = (int)startIndex;
    }
    return result;
}
}   // namespace f4m_140830fc0

// @f4 0x140831000
// Find<BSTTuple<unsigned int,BGSKeyword const *>,<lambda_b790ada619436532e4cd23b9b1c9795e>,BSScrapArrayAllocator,unsigned int>   bstarrayalg.h:197
namespace f4m_140831010 {
struct Entry
{
    uint32_t value;
    uint8_t unknown004[0xc];
};

struct SearchValue
{
    uint32_t value;
};

struct Object
{
    uint8_t unknown000[8];
    Entry* entries;
    uint8_t unknown010[8];
    uint32_t count;
};

int Find_2(Object* object, SearchValue* target, uint32_t startIndex)
{
    uint32_t count = object->count;
    int result = -1;
    uint32_t index = startIndex;
    for (; index < count; ++index)
    {
        if (result != -1)
            break;
        if (object->entries[index].value == target->value)
            result = (int)index;
    }
    return result;
}
}   // namespace f4m_140831010

// @f4 0x140831470
// `anonymous namespace'::FormToSoundDescriptor<BSISoundDescriptor const >   bgsaudio.cpp:42
namespace f4m_140831480 {
struct FormHeader {
    bool IsLoaded() const { return ((flags >> 3) & 1) != 0; }

    uint8_t unk00[0x10];
    uint32_t flags;
    uint8_t unk14[6];
    uint8_t formType;
    uint8_t unk1b[5];
};

// The interface a typed form exposes at +0x20.
struct FormInterface {
    uint64_t unk00;
};

struct InterfaceForm : FormHeader, FormInterface {
};

struct OwnerForm : FormHeader {
    uint8_t unk20[0x48];
    InterfaceForm* target;
};

void TESForm_InitItem(FormHeader* form);

// Gets the form's interface (from its target for type 0x12, from itself for type 0x84).
bool FormToSoundDescriptor_f(FormHeader* form, FormInterface** result) {
    *result = 0;
    if (form) {
        if (form->formType == 0x12) {
            if (!form->IsLoaded()) {
                TESForm_InitItem(form);
            }
            *result = static_cast<OwnerForm*>(form)->target;
        } else if (form->formType == 0x84) {
            *result = static_cast<InterfaceForm*>(form);
        }
    }
    return *result != 0;
}
}   // namespace f4m_140831480

// @f4 0x1408314f0
// `anonymous namespace'::FormToSoundDescriptor<BGSSoundDescriptorForm>   bgsaudio.cpp:42
namespace f4m_140831500 {
uint64_t TESForm_InitItem();

bool FormToSoundDescriptor_2(uint64_t arg1, uint64_t arg2)
{
    bool result;
    *reinterpret_cast<uint64_t*>(arg2) = static_cast<uint64_t>(0);
    if (!(arg1 == 0)) {
        const uint8_t value311 = *reinterpret_cast<const uint8_t*>(arg1 + 0x1a);
        if (!(static_cast<uint8_t>(static_cast<uint32_t>(value311)) != 0x12)) {
            const uint32_t value391 = *reinterpret_cast<const uint32_t*>(arg1 + 0x10);
            if (!((static_cast<uint8_t>((value391 >> 3)) & 1) != 0)) {
                TESForm_InitItem();
            }
            const uint64_t value541 = *reinterpret_cast<const uint64_t*>(arg1 + 0x68);
            *reinterpret_cast<uint64_t*>(arg2) = value541;
        } else {
            if (!(static_cast<uint8_t>(static_cast<uint32_t>(value311)) != 0x84)) {
                *reinterpret_cast<uint64_t*>(arg2) = arg1;
            }
        }
    }
    const uint64_t value701 = *reinterpret_cast<const uint64_t*>(arg2);
    result = value701 != static_cast<uint64_t>(0);
    return result;
}
}   // namespace f4m_140831500

// @f4 0x140831550
// QuickSort<BSTTuple<unsigned int,BGSKeyword const *>,<lambda_4c9e77fa439bd04d844973162c181afa>,BSScrapArrayAllocator>   bstarrayalg.inl:99
namespace f4m_140831560 {
struct SortList
{
    uint8_t field_00[0x18];
    uint32_t count;
};

uint32_t ArrayPartitionRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);
void ArrayQuickSortRecursive_f(SortList* list, void* context, uint32_t low, uint32_t high);

// Sorts a counted list by partitioning once and then sorting each side.
void QuickSort_f(SortList* list, void* context)
{
    uint32_t count = list->count;
    if (count > 1)
    {
        uint32_t last = count - 1;
        if (last != 0)
        {
            uint32_t pivot = ArrayPartitionRecursive_f(list, context, 0, last);
            if (pivot != 0)
                ArrayQuickSortRecursive_f(list, context, 0, pivot - 1);
            if (pivot < list->count - 1)
                ArrayQuickSortRecursive_f(list, context, pivot + 1, last);
        }
    }
}
}   // namespace f4m_140831560

// @f4 0x1408315d0
// BSTArray<`anonymous namespace'::KeywordStringSearchNode *,BSTArrayHeapAllocator>::BSTArray<`anonymous namespace'::KeywordStringSearchNode *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_1408315e0 {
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
}   // namespace f4m_1408315e0

// @f4 0x140831690
// `anonymous namespace'::KeywordStringSearchNode::KeywordStringSearchNode   bgsaudio.cpp:147
namespace f4m_1408316a0 {
struct Object;

struct Member10_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x10];
	Member10_Object k10;
	unsigned __int64 u18;
	unsigned __int64 u20;
};

void BSTArrayHeapAllocator_ctor();
void BSTArrayBase_ctor(void*);

Object* KeywordStringSearchNode_ctor(Object* apThis, unsigned __int64 auiArg1)
{
	BSTArrayHeapAllocator_ctor();
	BSTArrayBase_ctor(&apThis->k10);
	apThis->u18 = auiArg1;
	apThis->u20 = 0;
	return apThis;
}
}   // namespace f4m_1408316a0

// @f4 0x1408316d0
// `anonymous namespace'::KeywordStringSearchTree::KeywordStringSearchTree   bgsaudio.cpp:197
namespace f4m_1408316e0 {
// src: reasoned name. The fields this function touches.
struct Record_1408316e0 {
    void* allocator;  // 0
    char unk8[0x8];
    uint32_t base;  // 10
    char unk14[0x4];
    void* first;  // 18
    void* second;  // 20
};

void BSTArrayHeapAllocator_ctor(void* allocator);  // sets the allocator up
void BSTArrayBase_ctor(void* base);  // BSTArrayBase's constructor (empty)

// src: reasoned name. Sets up the array parts, clears the two pointers and returns the record (a constructor, written out).
Record_1408316e0* KeywordStringSearchTree_ctor(Record_1408316e0* record)
{
    BSTArrayHeapAllocator_ctor(&record->allocator);
    BSTArrayBase_ctor(&record->base);
    record->first = 0;
    record->second = 0;
    return record;
}
}   // namespace f4m_1408316e0

// @f4 0x140831700
// `anonymous namespace'::LooseAudioRegistrar::LooseAudioRegistrar   bgsaudio.cpp:71
namespace f4m_140831710 {
extern "C" void* DAT_142d064b0;
extern "C" void* DAT_142d064c8;
extern "C" void* DAT_145a58f88;
extern "C" void BSResource_RegisterNameFoundEventSink(void* self);

struct LooseAudioRegistrar_140831710 {
    void* vtable;
};

extern "C" LooseAudioRegistrar_140831710* LooseAudioRegistrar_ctor(LooseAudioRegistrar_140831710* self)
{
    self->vtable = &DAT_142d064b0;
    void* p = reinterpret_cast<uint8_t*>(self) + 8;
    if (p != nullptr) {
        DAT_145a58f88 = reinterpret_cast<uint8_t*>(p) - 8;
    } else {
        DAT_145a58f88 = nullptr;
    }
    self->vtable = &DAT_142d064c8;
    BSResource_RegisterNameFoundEventSink(self);
    return self;
}
}   // namespace f4m_140831710

// @f4 0x140831750
// BSTArray<`anonymous namespace'::KeywordStringSearchNode *,BSTArrayHeapAllocator>::~BSTArray<`anonymous namespace'::KeywordStringSearchNode *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140831760 {
struct Anonymous_namespace_KeywordStringSearchNode;  // `anonymous_namespace'::KeywordStringSearchNode
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<`anonymous_namespace'::KeywordStringSearchNode*, BSTArrayHeapAllocator>
struct Anonymous_namespace_KeywordStringSearchNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void Anonymous_namespace_KeywordStringSearchNodePtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140831760

// @f4 0x1408317f0
// `anonymous namespace'::KeywordStringSearchNode::~KeywordStringSearchNode
namespace f4m_140831800 {
struct Arr : BSTArrayHeapAllocator { BSTArrayBase base; };
void BSTArrayBase_dtor(BSTArrayBase* base);
void BSTArrayHeapAllocator_dtor(Arr* self);
// Frees the array's block, zeroes its size, and runs the base destructors.
void KeywordStringSearchNode_dtor(Arr* self)
{
    if (self->data) {
        self->Deallocate();
        self->base.size = 0;
    }
    BSTArrayBase_dtor(&self->base);
    BSTArrayHeapAllocator_dtor(self);
}
}   // namespace f4m_140831800

// @f4 0x140831830
// `anonymous namespace'::KeywordStringSearchTree::~KeywordStringSearchTree   bgsaudio.cpp:198
namespace f4m_140831840 {
// Stand-ins for destructors that have no shared declaration yet.
class BSTArrayHeapAllocator_FUN_141b11250 : public BSTArrayHeapAllocator
{
public:
    ~BSTArrayHeapAllocator_FUN_141b11250() throw();
};

struct BSTArrayBase_FUN_141b10fc0 : public BSTArrayBase
{
    ~BSTArrayBase_FUN_141b10fc0() throw();
};

template <class T>
class BSTArray_140831840 : public BSTArrayHeapAllocator_FUN_141b11250, public BSTArrayBase_FUN_141b10fc0
{
public:
    ~BSTArray_140831840() throw()
    {
        if (data)
        {
            Deallocate();
            size = 0;
        }
    }
};

class Holder_140831840
{
public:
    ~Holder_140831840() throw();
    void BSTArray_ForEach(void** out) throw();

    BSTArray_140831840<void*> items;    // 0x00
    void* unknown18;                    // 0x18
    void* cursor;                       // 0x20
};

Holder_140831840::~Holder_140831840() throw()
{
    void* result;
    BSTArray_ForEach(&result);
    if (items.data)
    {
        items.Deallocate();
        items.size = 0;
    }
    cursor = 0;
}
}   // namespace f4m_140831840

// @f4 0x140831890
// `anonymous namespace'::LooseAudioRegistrar::~LooseAudioRegistrar   bgsaudio.cpp:72
namespace f4m_1408318a0 {
struct Object;

struct Object
{
	void** pVtable;
};

extern unsigned __int64 DAT_145a58f88;
extern void* DAT_142d064c8[];
extern void* DAT_142d064b0[];
void BSResource_UnregisterNameFoundEventSink();

void LooseAudioRegistrar_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d064c8;
	BSResource_UnregisterNameFoundEventSink();
	DAT_145a58f88 = 0;
	apThis->pVtable = DAT_142d064b0;
}
}   // namespace f4m_1408318a0

// @f4 0x140831930
// BSTEventSink<BSResource::NameFoundEvent>::`scalar deleting destructor'
namespace f4m_140831940 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142d064b0;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* BSTEventSink_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142d064b0;

    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }

        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }

    return object;
}
}   // namespace f4m_140831940

// @f4 0x140831980
// `anonymous namespace'::KeywordStringSearchNode::`scalar deleting destructor'
namespace f4m_140831990 {
// A heap-allocated BSTArray owned through the global pool.
struct PooledArray140831990 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase count;
};

void BSTArrayBase_dtor(BSTArrayBase* array);
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);
void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: reasoned name (scalar deleting destructor of a pooled array)
PooledArray140831990* DestroyPooledArray(PooledArray140831990* array, uint32_t flags)
{
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->count.size = 0;
    }
    BSTArrayBase_dtor(&array->count);
    BSTArrayHeapAllocator_dtor(&array->allocator);
    if (flags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, array, 0);
    }
    return array;
}
}   // namespace f4m_140831990

// @f4 0x140831a00
// `anonymous namespace'::LooseAudioRegistrar::`scalar deleting destructor'
namespace f4m_140831a10 {
struct Object;

struct Object
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_142d064b0[];
extern unsigned char DAT_142d064c8[];
extern unsigned char DAT_1438cc980[];
extern void* DAT_145a58f88;
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSResource_UnregisterNameFoundEventSink(Object*, int);

void* LooseAudioRegistrar_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_142d064c8;
    BSResource_UnregisterNameFoundEventSink(apArg1, apArg2);
    DAT_145a58f88 = 0;
    apArg1->m0 = DAT_142d064b0;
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
}   // namespace f4m_140831a10

// @f4 0x140831a80
// BSTArray<`anonymous namespace'::KeywordStringSearchNode *,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_140831a90 {
// Array object: the heap block (data and capacity) followed by the element count.
struct PointerArray {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Appends one pointer to the array, growing its block as needed, and returns the index it was stored at.
uint32_t BSTArray_Add_2(PointerArray* array, void* const& item) {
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
}   // namespace f4m_140831a90

// @f4 0x140831be0
// BSTArray<`anonymous namespace'::KeywordStringSearchNode *,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140831bf0 {
// A BSTArray of pointer-sized items on the engine heap (allocator at +0, count at +0x10).
struct PointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
};

// src: reasoned name (BSTArray<T*>::AddUninitialized, one instance of the template). Makes room for one more item
// through the heap allocator's functor and returns its index, or -1.
uint32_t BSTArray_AddUninitialized(PointerArray* array)
{
    uint32_t capacity = array->capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(array);
    return array->AddUninitialized(functor, capacity, sizeof(void*));
}
}   // namespace f4m_140831bf0

// @f4 0x140831c20
// BSTArray<`anonymous namespace'::KeywordStringSearchNode *,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140831c30 {
struct Anonymous_namespace_KeywordStringSearchNode;  // `anonymous_namespace'::KeywordStringSearchNode

// BSTArray<`anonymous_namespace'::KeywordStringSearchNode*, BSTArrayHeapAllocator>
struct Anonymous_namespace_KeywordStringSearchNodePtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void Anonymous_namespace_KeywordStringSearchNodePtrArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140831c30

// @f4 0x140831c50
// `anonymous namespace'::KeywordStringSearchNode::ClearAllChildren   bgsaudio.cpp:168
namespace f4m_140831c60 {
// src: reasoned name. A heap array of items with a cursor after it.
struct ClearedHeapArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
    char unk14[0xc];
    void* cursor;                     // 20
};

// src: reasoned name. What the item destructor is told (an empty functor).
struct DestroyItemsTag {
    char unk;
};

void BSTArray_ForEach(ClearedHeapArray* array, DestroyItemsTag* tag);  // destroys the items

// src: reasoned name (BSTArray<T>::clear with the block freed, one instance of the template). Destroys the items and
// frees the block, emptying the array.
void KeywordStringSearchNode_ClearAllChildren(ClearedHeapArray* array)
{
    DestroyItemsTag tag;
    BSTArray_ForEach(array, &tag);
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
}
}   // namespace f4m_140831c60

// @f4 0x140831c80
// `anonymous namespace'::KeywordStringSearchTree::ClearAllData   bgsaudio.cpp:224
namespace f4m_140831c90 {
// src: reasoned name. A heap array of items with a cursor after it.
struct ClearedHeapArray {
    BSTArrayHeapAllocator allocator;  // 00
    BSTArrayBase base;                // 10
    char unk14[0xc];
    void* cursor;                     // 20
};

// src: reasoned name. What the item destructor is told (an empty functor).
struct DestroyItemsTag {
    char unk;
};

void BSTArray_ForEach(ClearedHeapArray* array, DestroyItemsTag* tag);  // destroys the items

// src: reasoned name (one instance of a template). Destroys the items, frees the block (emptying the array) and clears
// the cursor.
void KeywordStringSearchTree_ClearAllData(ClearedHeapArray* array)
{
    DestroyItemsTag tag;
    BSTArray_ForEach(array, &tag);
    if (array->allocator.data) {
        array->allocator.Deallocate();
        array->base.size = 0;
    }
    array->cursor = 0;
}
}   // namespace f4m_140831c90

// @f4 0x140831cc0
// BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::LooseAudioRegistrar>::Create   bstsingleton.h:217
namespace f4m_140831cd0 {
// src: PC_PDB_2019 0x140831cd0 (declaration types; members are read and written at byte offsets)

extern uint64_t DAT_145a58f88;
extern uint8_t DAT_142d064c8[];
extern uint8_t DAT_145a58f90[];
void BSResource_RegisterNameFoundEventSink(uint8_t*);

uint64_t BSTSingletonSDMOpStaticBuffer_Create()
{
    DAT_145a58f88 = (uint64_t)DAT_145a58f90;
    *(uint64_t*)DAT_145a58f90 = (uint64_t)DAT_142d064c8;
    BSResource_RegisterNameFoundEventSink(DAT_145a58f90);
    return (uint64_t)DAT_145a58f90;
}
}   // namespace f4m_140831cd0

// @f4 0x140831d10
// BSTArray<`anonymous namespace'::KeywordStringSearchNode *,BSTArrayHeapAllocator>::DestructItems   bstarray.inl:1452
namespace f4m_140831d20 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_140831d20

// @f4 0x140831d20
// `anonymous namespace'::KeywordStringSearchNode::FindChild   bgsaudio.cpp:151
namespace f4m_140831d30 {
struct Entry_140831d30
{
    uint8_t unk00[0x18];
    void*   key; // 0x18
};

// A BSTArray of entry pointers.
struct Array_140831d30
{
    int32_t KeywordStringSearchNode_FindChild(void* key) const;

    Entry_140831d30** data;     // 0x00
    uint32_t           capacity; // 0x08
    uint32_t           pad0C;
    uint32_t           size;     // 0x10
};

int32_t Array_140831d30::KeywordStringSearchNode_FindChild(void* key) const
{
    int32_t index = -1;
    for (uint32_t i = 0; i < size; ++i)
    {
        if (index != -1)
        {
            break;
        }
        if (data[i]->key == key)
        {
            index = i;
        }
    }
    return index;
}
}   // namespace f4m_140831d30

// @f4 0x140831d70
// `anonymous namespace'::KeywordStringSearchTree::GetClosestMapping   bgsaudio.cpp:231
namespace f4m_140831d80 {
class BGSKeyword;
class BGSSoundKeywordMapping;

// src: PC_PDB_2019 BSTArray::begin and BSTArray::end signatures.
template <class T>
class BSTArrayConstIterator {
public:
    explicit BSTArrayConstIterator(const T* item) : item(item) {}

    const T& operator*() const { return *item; }
    bool operator==(const BSTArrayConstIterator& other) const { return item == other.item; }
    bool operator!=(const BSTArrayConstIterator& other) const { return item != other.item; }

    BSTArrayConstIterator& operator++()
    {
        ++item;
        return *this;
    }

private:
    const T* item;
};

// src: PC_PDB_2019 array instantiations and shared allocator and count layouts.
template <class T, class Allocator = BSTArrayHeapAllocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    BSTArrayConstIterator<T> begin() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data));
    }

    BSTArrayConstIterator<T> end() const
    {
        return BSTArrayConstIterator<T>(size == 0 ? nullptr : static_cast<const T*>(this->data) + size);
    }

    const T& operator[](uint32_t index) const
    {
        return static_cast<const T*>(this->data)[index];
    }

};

// src: PC_PDB_2019 scrap array instantiations.
template <class T>
class BSScrapArray : public BSTArray<T, BSScrapArrayAllocator> {};

namespace {

// src: PC_PDB_2019 AddChild and ClearChildFunctor symbols. Fields named for their roles.
struct KeywordStringSearchNode {
    BSTArray<KeywordStringSearchNode*> children;
    const BGSKeyword* keyword;
    const BGSSoundKeywordMapping* mapping;
};

// src: Reasoned name for the keyword traversal that tracks the deepest mapping.
struct ClosestMappingVisitor {
    enum Result {
        kStop,
        kContinue
    };

    const KeywordStringSearchNode* node;
    const BGSSoundKeywordMapping* closest;

    Result operator()(const BGSKeyword* const& keyword)
    {
        const Result result = node->children.size != 0 ? kContinue : kStop;
        if (result == kContinue) {
            const BGSKeyword* searchKeyword = keyword;

            uint32_t match = UINT32_MAX;
            for (uint32_t index = 0; index < node->children.size && match == UINT32_MAX; ++index) {
                if (node->children[index]->keyword == searchKeyword)
                    match = index;
            }

            if (match != UINT32_MAX) {
                node = node->children[match];
                if (node->mapping)
                    closest = node->mapping;
            }
        }
        return result;
    }
};

// src: PC_PDB_2019 0x140831d80
class KeywordStringSearchTree {
public:
    const BGSSoundKeywordMapping* GetClosestMapping(const BSScrapArray<const BGSKeyword*>& arKeywordA) const;

private:
    KeywordStringSearchNode root;
};

// src: PC_PDB_2019 0x140831d80
const BGSSoundKeywordMapping* KeywordStringSearchTree::GetClosestMapping(
    const BSScrapArray<const BGSKeyword*>& arKeywordA) const
{
    ClosestMappingVisitor visitor = { &root, root.mapping };
    auto current = arKeywordA.begin();
    const auto last = arKeywordA.end();
    for (; current != last; ++current) {
        if (visitor(*current) != ClosestMappingVisitor::kContinue)
            break;
    }

    return visitor.closest;
}

}
}   // namespace f4m_140831d80

// @f4 0x140831e40
// BSTSingletonSDM<`anonymous namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer>::InitSDM   bstsingleton.h:184
namespace f4m_140831e50 {
struct LooseAudioRegistrar
{
    const void* const* vtable;
};

extern const void* const DAT_142d064c8[];
extern LooseAudioRegistrar* DAT_145a58f88;
extern LooseAudioRegistrar DAT_145a58f90;

void BSResource_RegisterNameFoundEventSink(LooseAudioRegistrar* registrar);

void BSTSingletonSDM_InitSDM()
{
    if (!DAT_145a58f88)
    {
        LooseAudioRegistrar* registrar = &DAT_145a58f90;
        DAT_145a58f88 = registrar;
        registrar->vtable = DAT_142d064c8;
        BSResource_RegisterNameFoundEventSink(registrar);
        DAT_145a58f88 = registrar;
    }
}
}   // namespace f4m_140831e50

// @f4 0x140831e90
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::LooseAudioRegistrar> > >::InitSDM   bstsingleton.h:101
namespace f4m_140831ea0 {
extern "C" void* DAT_142d064c8;
extern "C" void* DAT_145a58f88;
extern "C" void* DAT_145a58f90;
extern "C" void BSResource_RegisterNameFoundEventSink(void* self);

extern "C" void BSTSingletonSDMBase_InitSDM()
{
    if (DAT_145a58f88 == nullptr) {
        void** obj = &DAT_145a58f90;
        DAT_145a58f88 = obj;
        DAT_145a58f90 = &DAT_142d064c8;
        BSResource_RegisterNameFoundEventSink(obj);
        DAT_145a58f88 = obj;
    }
}
}   // namespace f4m_140831ea0

// @f4 0x140831ee0
// `anonymous namespace'::KeywordStringSearchTree::Insert   bgsaudio.cpp:202
namespace f4m_140831ef0 {
// addr: 0x140831ef0
// src: PC_PDB_2019 0x140831ef0
// src: public symbol name, PC_PDB_2019 0x140831ef0 (KeywordStringSearchTree::Insert)

struct BGSKeyword;
struct BGSSoundKeywordMapping;

extern "C" {
void BGSSoundKeywordMapping_GetSortedKeywordArray(const BGSSoundKeywordMapping* pMapping, void* pArray);
int  KeywordStringSearchNode_AddChild(void* pNode, const BGSKeyword* pKeyword);
void BSTArrayBase_ctor(void* pBase);
void BSTArrayBase_dtor(void* pBase);
void BSScrapArrayAllocator_Deallocate(void* pAllocator);
}

struct KeywordStringSearchTree_140831ef0 {
    KeywordStringSearchTree_140831ef0** children;
    uint64_t childCapacity;
    uint32_t childCount;
    uint32_t pad14;
    const BGSKeyword* keyword;
    const BGSSoundKeywordMapping* mapping;

    uint32_t GetChildIndex_140831ef0(const BGSKeyword* apKeyword)
    {
        uint32_t index = 0xffffffffu;
        const uint32_t count = childCount;
        for (uint32_t i = 0; i < count && index == 0xffffffffu; ++i) {
            if (children[i]->keyword == apKeyword)
                index = i;
        }
        return index;
    }

    void KeywordStringSearchTree_Insert(const BGSSoundKeywordMapping& arMapping);
};

struct SortedKeywordArray_140831ef0 {
    uint64_t allocatorData;
    const BGSKeyword** data;
    uint32_t capacity;
    uint32_t pad14;
    uint32_t size;
};

struct SortedKeywordIterator_140831ef0 {
    const BGSKeyword** ptr;
    const BGSKeyword*& operator*() const { return *ptr; }
    SortedKeywordIterator_140831ef0& operator++() { ++ptr; return *this; }
};

void KeywordStringSearchTree_140831ef0::KeywordStringSearchTree_Insert(const BGSSoundKeywordMapping& arMapping)
{
    SortedKeywordArray_140831ef0 sortedKeywords;
    sortedKeywords.allocatorData = 0;
    sortedKeywords.data = 0;
    sortedKeywords.capacity = 0;
    BSTArrayBase_ctor(&sortedKeywords.size);
    BGSSoundKeywordMapping_GetSortedKeywordArray(&arMapping, &sortedKeywords);

    SortedKeywordIterator_140831ef0 it;
    it.ptr = sortedKeywords.data;
    const BGSKeyword** pEnd = 0;
    it.ptr = (sortedKeywords.size == 0) ? 0 : it.ptr;
    if (sortedKeywords.size)
        pEnd = sortedKeywords.data + sortedKeywords.size;
    KeywordStringSearchTree_140831ef0* pNode = this;
    for (; it.ptr != pEnd; ++it) {
        const BGSKeyword* pKeyword = *it;
        uint32_t index = pNode->GetChildIndex_140831ef0(pKeyword);
        if (index == 0xffffffffu)
            index = static_cast<uint32_t>(KeywordStringSearchNode_AddChild(pNode, pKeyword));
        pNode = pNode->children[index];
    }
    pNode->mapping = &arMapping;
    if (sortedKeywords.data != 0) {
        BSScrapArrayAllocator_Deallocate(&sortedKeywords);
        sortedKeywords.size = 0;
    }
    BSTArrayBase_dtor(&sortedKeywords.size);
}
}   // namespace f4m_140831ef0

// @f4 0x140831ff0
// BSTSingletonSDM<`anonymous namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer>::KillSDM   bstsingleton.h:197
namespace f4m_140832000 {
// `anonymous_namespace'::LooseAudioRegistrar: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_LooseAudioRegistrar {
public:
    virtual ~Anonymous_namespace_LooseAudioRegistrar();
};

extern Anonymous_namespace_LooseAudioRegistrar* g_145a58f88;  // the singleton, constructed in a static buffer

// BSTSingletonSDM<`anonymous_namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer>
struct Anonymous_namespace_LooseAudioRegistrarSingleton {
    // BSTSingletonSDM::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_LooseAudioRegistrarSingleton::KillSDM()
{
    if (g_145a58f88) {
        g_145a58f88->~Anonymous_namespace_LooseAudioRegistrar();
        g_145a58f88 = nullptr;
    }
}
}   // namespace f4m_140832000

// @f4 0x140832020
// BSTSingletonSDMBase<BSTSDMTraits<`anonymous namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer<`anonymous namespace'::LooseAudioRegistrar> > >::KillSDM   bstsingleton.h:128
namespace f4m_140832030 {
// `anonymous_namespace'::LooseAudioRegistrar: the singleton object (destroyed through its virtual destructor).
class Anonymous_namespace_LooseAudioRegistrar {
public:
    virtual ~Anonymous_namespace_LooseAudioRegistrar();
};

extern Anonymous_namespace_LooseAudioRegistrar* g_145a58f88;  // the singleton, constructed in a static buffer

// BSTSingletonSDMBase<BSTSDMTraits<`anonymous_namespace'::LooseAudioRegistrar,BSTSingletonSDMOpStaticBuffer<`anonymous_namespace'::LooseAudioRegistrar>>>
struct Anonymous_namespace_LooseAudioRegistrarSDMBase {
    // BSTSingletonSDMBase::KillSDM  // src: modding community (Buffout 4 PDB)
    static void KillSDM();
};

// Destroys the singleton (its storage is a static buffer, so it is not freed) and forgets it.
void Anonymous_namespace_LooseAudioRegistrarSDMBase::KillSDM()
{
    if (g_145a58f88) {
        g_145a58f88->~Anonymous_namespace_LooseAudioRegistrar();
        g_145a58f88 = nullptr;
    }
}
}   // namespace f4m_140832030

// @f4 0x140832050
// `anonymous namespace'::LooseAudioRegistrar::ProcessEvent   bgsaudio.cpp:78
namespace f4m_140832060 {
extern const char DAT_142d064e0[];

class BSFixedString {
public:
    BSFixedString(const char* apData) throw();
    ~BSFixedString() throw();
    const char* pData;
};

namespace BSResource {
    enum ErrorCode { E_ERROR_NONE = 0 };
    struct ID {
        ID(const char* apName) throw();
        unsigned int uiFile;
        unsigned int uiExt;
        unsigned int uiDir;
    };
    class Location;
    struct NameFoundEvent {
        const char* pNameText;
        const ID& rID;
        Location& rLocation;
    };
    const char* PrepareName(char* apOut, unsigned int auiMaxLen, const char* apName, const char* apPrefix) throw();
    ErrorCode ReplicateAt(const BSFixedString& arName, const ID& arID, bool abReplace, Location* apLocation) throw();
}

enum BSEventNotifyControl { kContinue = 0, kStop = 1 };

template <class T> class BSTEventSource {
public:
    BSSpinLock mLock;
    uint8_t pad[0x50];
};

namespace {
    class LooseAudioRegistrar {
    public:
        virtual BSEventNotifyControl ProcessEvent(const BSResource::NameFoundEvent& arEvent, BSTEventSource<BSResource::NameFoundEvent>*);
    };
}

// src: PC_PDB_2019 0x140832060
BSEventNotifyControl LooseAudioRegistrar::ProcessEvent(
    const BSResource::NameFoundEvent& arEvent,
    BSTEventSource<BSResource::NameFoundEvent>*)
{
    struct Area { char buf[0x104]; const char* saved; char dir[0x100]; } area;
    char pext[256];

    _splitpath_s(arEvent.pNameText, 0, 0, area.dir, sizeof(area.dir), 0, 0, pext, sizeof(pext));

    if (_strnicmp(pext, ".wav", 4) == 0 ||
        _strnicmp(pext, ".xwm", 4) == 0 ||
        _strnicmp(pext, ".fuz", 4) == 0 ||
        _strnicmp(pext, DAT_142d064e0, 2) == 0)
    {
        BSFixedString name(arEvent.pNameText);
        if (_strnicmp(area.dir, "data\\sound\\", 11) == 0) {
            area.saved = BSResource::PrepareName(area.buf, 0x104, arEvent.pNameText, "sound\\");
        } else {
            area.saved = BSResource::PrepareName(area.buf, 0x104, arEvent.pNameText, "music\\");
        }
        BSResource::ReplicateAt(name, BSResource::ID(area.saved), true, 0);

    }

    return kContinue;
}
}   // namespace f4m_140832060

// @f4 0x142a6d140
// `anonymous namespace'::`dynamic initializer for 'DefaultCategorySnapshot''   bgsaudio.cpp:304
namespace f4m_142a6d150 {
extern unsigned char DAT_145a58c78[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_DefaultCategorySnapshot();

void init_DefaultCategorySnapshot()
{
    BGSDefaultObject_ctor(DAT_145a58c78, "DefaultCategorySnapshot_DO", 0x98, "The SoundCategorySnapshot to use when no others are set.");
    atexit_f(destroy_DefaultCategorySnapshot);
}
}   // namespace f4m_142a6d150

// @f4 0x142a6d180
// `anonymous namespace'::`dynamic initializer for 'HolotapeSoundCategory''   bgsaudio.cpp:301
namespace f4m_142a6d190 {
extern unsigned char DAT_145a58bd0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_HolotapeSoundCategory();

void init_HolotapeSoundCategory()
{
    BGSDefaultObject_ctor(DAT_145a58bd0, "HolotapeSoundCategory_DO", 0x86, "The SoundCategory to use for holotape voice sounds.");
    atexit_f(destroy_HolotapeSoundCategory);
}
}   // namespace f4m_142a6d190

// @f4 0x142a6d1c0
// `anonymous namespace'::`dynamic initializer for 'MainMenuSoundCategory''   bgsaudio.cpp:302
namespace f4m_142a6d1d0 {
extern unsigned char DAT_145a58c08[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_MainMenuSoundCategory();

void init_MainMenuSoundCategory()
{
    BGSDefaultObject_ctor(DAT_145a58c08, "MainMenuSoundCategory_DO", 0x86, "The SoundCategory to use for UI SFX in the Main Menu. (Category on the Descriptor used elsewhere.)");
    atexit_f(destroy_MainMenuSoundCategory);
}
}   // namespace f4m_142a6d1d0

// @f4 0x142a6d200
// `anonymous namespace'::`dynamic initializer for 'PipboyHolotapeOutputModel''   bgsaudio.cpp:312
namespace f4m_142a6d210 {
extern unsigned char DAT_145a58e38[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PipboyHolotapeOutputModel();

void init_PipboyHolotapeOutputModel()
{
    BGSDefaultObject_ctor(DAT_145a58e38, "PipboyHolotapeOutputModel_DO", 0x87, "The output model to apply to sounds coming out of the Pipboy holotape player.");
    atexit_f(destroy_PipboyHolotapeOutputModel);
}
}   // namespace f4m_142a6d210

// @f4 0x142a6d240
// `anonymous namespace'::`dynamic initializer for 'PipboyMusicOutputModel''   bgsaudio.cpp:310
namespace f4m_142a6d250 {
extern unsigned char DAT_145a58dc8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PipboyMusicOutputModel();

void init_PipboyMusicOutputModel()
{
    BGSDefaultObject_ctor(DAT_145a58dc8, "PipboyMusicOutputModel_DO", 0x87, "The output model to apply to music coming out of the Pipboy radio.");
    atexit_f(destroy_PipboyMusicOutputModel);
}
}   // namespace f4m_142a6d250

// @f4 0x142a6d280
// `anonymous namespace'::`dynamic initializer for 'PipboyRadioSoundCategory''   bgsaudio.cpp:298
namespace f4m_142a6d290 {
extern unsigned char DAT_145a58b28[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PipboyRadioSoundCategory();

void init_PipboyRadioSoundCategory()
{
    BGSDefaultObject_ctor(DAT_145a58b28, "PipboyRadioCategory_DO", 0x86, "The SoundCategory to use for radio sounds that come from the Pipboy radio.");
    atexit_f(destroy_PipboyRadioSoundCategory);
}
}   // namespace f4m_142a6d290

// @f4 0x142a6d2c0
// `anonymous namespace'::`dynamic initializer for 'PipboyVoiceOutputModel''   bgsaudio.cpp:311
namespace f4m_142a6d2d0 {
extern unsigned char DAT_145a58e00[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PipboyVoiceOutputModel();

void init_PipboyVoiceOutputModel()
{
    BGSDefaultObject_ctor(DAT_145a58e00, "PipboyVoiceOutputModel_DO", 0x87, "The output model to apply to voices coming out of the Pipboy radio.");
    atexit_f(destroy_PipboyVoiceOutputModel);
}
}   // namespace f4m_142a6d2d0

// @f4 0x142a6d300
// `anonymous namespace'::`dynamic initializer for 'Player1stOtherOutputModel''   bgsaudio.cpp:315
namespace f4m_142a6d310 {
extern unsigned char DAT_145a58ee0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Player1stOtherOutputModel();

void init_Player1stOtherOutputModel()
{
    BGSDefaultObject_ctor(DAT_145a58ee0, "Player1stOtherOutputModel_DO", 0x87, "The output model to apply to player-emitted sound effects (footsteps, weapon sounds, etc...) when in 1st person.");
    atexit_f(destroy_Player1stOtherOutputModel);
}
}   // namespace f4m_142a6d310

// @f4 0x142a6d340
// `anonymous namespace'::`dynamic initializer for 'Player1stVoiceOutputModel''   bgsaudio.cpp:313
namespace f4m_142a6d350 {
extern unsigned char DAT_145a58e70[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Player1stVoiceOutputModel();

void init_Player1stVoiceOutputModel()
{
    BGSDefaultObject_ctor(DAT_145a58e70, "Player1stVoiceOutputModel_DO", 0x87, "The output model to apply to the player's voice lines when in 1st person.");
    atexit_f(destroy_Player1stVoiceOutputModel);
}
}   // namespace f4m_142a6d350

// @f4 0x142a6d380
// `anonymous namespace'::`dynamic initializer for 'Player3rdOtherOutputModel''   bgsaudio.cpp:316
namespace f4m_142a6d390 {
extern unsigned char DAT_145a58f18[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Player3rdOtherOutputModel();

void init_Player3rdOtherOutputModel()
{
    BGSDefaultObject_ctor(DAT_145a58f18, "Player3rdOtherOutputModel_DO", 0x87, "The output model to apply to player-emitted sound effects (footsteps, weapon sounds, etc...) when in 3rd person.");
    atexit_f(destroy_Player3rdOtherOutputModel);
}
}   // namespace f4m_142a6d390

// @f4 0x142a6d3c0
// `anonymous namespace'::`dynamic initializer for 'Player3rdVoiceOutputModel''   bgsaudio.cpp:314
namespace f4m_142a6d3d0 {
extern unsigned char DAT_145a58ea8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_Player3rdVoiceOutputModel();

void init_Player3rdVoiceOutputModel()
{
    BGSDefaultObject_ctor(DAT_145a58ea8, "Player3rdVoiceOutputModel_DO", 0x87, "The output model to apply to the player's voice lines when in 3rd person.");
    atexit_f(destroy_Player3rdVoiceOutputModel);
}
}   // namespace f4m_142a6d3d0

// @f4 0x142a6d400
// `anonymous namespace'::`dynamic initializer for 'PlayerSoundKeyword''   bgsaudio.cpp:306
namespace f4m_142a6d410 {
extern unsigned char DAT_145a58ce8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerSoundKeyword();

void init_PlayerSoundKeyword()
{
    BGSDefaultObject_ctor(DAT_145a58ce8, "PlayerSoundKeyword_DO", 4, "The sound-type keyword associated with player-fired weapons (used for determining audio).");
    atexit_f(destroy_PlayerSoundKeyword);
}
}   // namespace f4m_142a6d410

// @f4 0x142a6d440
// `anonymous namespace'::`dynamic initializer for 'PlayerVoiceHelmetReverb''   bgsaudio.cpp:317
namespace f4m_142a6d450 {
extern unsigned char DAT_145a58f50[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PlayerVoiceHelmetReverb();

void init_PlayerVoiceHelmetReverb()
{
    BGSDefaultObject_ctor(DAT_145a58f50, "PlayerVoiceHelmetReverb_DO", 0x8a, "The reverb type to apply to the player's voice when wearing Power Armor in 1st person.");
    atexit_f(destroy_PlayerVoiceHelmetReverb);
}
}   // namespace f4m_142a6d450

// @f4 0x142a6d480
// `anonymous namespace'::`dynamic initializer for 'PlayerVoiceSoundCategory''   bgsaudio.cpp:300
namespace f4m_142a6d490 {
struct DefaultObjectDefinition;

extern DefaultObjectDefinition DAT_145a58b98;
extern const char DAT_142d06838[];
extern void destroy_PlayerVoiceSoundCategory();

void BGSDefaultObject_ctor(DefaultObjectDefinition* definition, const char* key,
                   uint8_t formType, const char* description);
int atexit_f(void (*cleanup)());

int init_PlayerVoiceSoundCategory()
{
    BGSDefaultObject_ctor(&DAT_145a58b98, "PlayerVoiceSoundCategory_DO", 0x86, DAT_142d06838);
    return atexit_f(destroy_PlayerVoiceSoundCategory);
}
}   // namespace f4m_142a6d490

// @f4 0x142a6d4c0
// `anonymous namespace'::`dynamic initializer for 'PowerArmorHelmetEffect''   bgsaudio.cpp:307
namespace f4m_142a6d4d0 {
extern unsigned char DAT_145a58d20[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PowerArmorHelmetEffect();

void init_PowerArmorHelmetEffect()
{
    BGSDefaultObject_ctor(DAT_145a58d20, "PowerArmorHelmetEffect_DO", 0x95, "The audio effect chain to apply to voices coming out of a power armor helmet.");
    atexit_f(destroy_PowerArmorHelmetEffect);
}
}   // namespace f4m_142a6d4d0

// @f4 0x142a6d500
// `anonymous namespace'::`dynamic initializer for 'PowerArmorHelmetEffectFP''   bgsaudio.cpp:308
namespace f4m_142a6d510 {
extern unsigned char DAT_145a58d58[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_PowerArmorHelmetEffectFP();

void init_PowerArmorHelmetEffectFP()
{
    BGSDefaultObject_ctor(DAT_145a58d58, "PowerArmorHelmetEffectFP_DO", 0x95, "The audio effect chain to apply to the player's voice when in 1st person with a PA helmet.");
    atexit_f(destroy_PowerArmorHelmetEffectFP);
}
}   // namespace f4m_142a6d510

// @f4 0x142a6d540
// `anonymous namespace'::`dynamic initializer for 'RadioMusicTypeOverride''   bgsaudio.cpp:305
namespace f4m_142a6d550 {
extern unsigned char DAT_145a58cb0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RadioMusicTypeOverride();

void init_RadioMusicTypeOverride()
{
    BGSDefaultObject_ctor(DAT_145a58cb0, "RadioMusicOverride_DO", 0x71, "The (probably silent) MusicType that is pushed to the Music Stack when the Pipboy radio is enabled.");
    atexit_f(destroy_RadioMusicTypeOverride);
}
}   // namespace f4m_142a6d550

// @f4 0x142a6d580
// `anonymous namespace'::`dynamic initializer for 'RadioOffSound''   bgsaudio.cpp:296
namespace f4m_142a6d590 {
extern unsigned char DAT_145a58ab8[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RadioOffSound();

void init_RadioOffSound()
{
    BGSDefaultObject_ctor(DAT_145a58ab8, "RadioOffSD_DO", 0x84, "The sound to play when turning a radio off.");
    atexit_f(destroy_RadioOffSound);
}
}   // namespace f4m_142a6d590

// @f4 0x142a6d5c0
// `anonymous namespace'::`dynamic initializer for 'RadioOnSound''   bgsaudio.cpp:295
namespace f4m_142a6d5d0 {
extern unsigned char DAT_145a58a80[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RadioOnSound();

void init_RadioOnSound()
{
    BGSDefaultObject_ctor(DAT_145a58a80, "RadioOnSD_DO", 0x84, "The sound to play when turning a radio on.");
    atexit_f(destroy_RadioOnSound);
}
}   // namespace f4m_142a6d5d0

// @f4 0x142a6d600
// `anonymous namespace'::`dynamic initializer for 'RadioStaticSound''   bgsaudio.cpp:294
namespace f4m_142a6d610 {
extern unsigned char DAT_145a58a48[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_RadioStaticSound();

void init_RadioStaticSound()
{
    BGSDefaultObject_ctor(DAT_145a58a48, "RadioStaticSD_DO", 0x84, "The sound to use for radio static.");
    atexit_f(destroy_RadioStaticSound);
}
}   // namespace f4m_142a6d610

// @f4 0x142a6d640
// `anonymous namespace'::`dynamic initializer for 'SKMSearchTree''   bgsaudio.cpp:261
namespace f4m_142a6d650 {
extern unsigned char DAT_145a58a20[];
extern unsigned char DAT_145a58a30[];
extern void* DAT_145a58a38;
extern void* DAT_145a58a40;
void BSTArrayBase_ctor(void*);
void BSTArrayHeapAllocator_ctor(void*);
void atexit_f(void (*)());
void destroy_SKMSearchTree();

void init_SKMSearchTree()
{
    BSTArrayHeapAllocator_ctor(DAT_145a58a20);
    BSTArrayBase_ctor(DAT_145a58a30);
    DAT_145a58a38 = 0;
    DAT_145a58a40 = 0;
    atexit_f(destroy_SKMSearchTree);
}
}   // namespace f4m_142a6d650

// @f4 0x142a6d680
// `anonymous namespace'::`dynamic initializer for 'SoundLookupMap''   bgsaudio.cpp:98
namespace f4m_142a6d690 {
struct MemoryManager;

// One slot of a scatter table: a 16-byte key/value pair and the chain link.
struct ScatterTableEntry {
    uint64_t key;
    uint64_t value;
    ScatterTableEntry* next;
};

// Open-addressed hash table with chained collisions.  src: modding community (BSTScatterTable layout)
struct ScatterTable {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry* sentinel;
    uint64_t unk20;
    ScatterTableEntry* entries;
};

extern ScatterTable DAT_14374c608;
extern MemoryManager DAT_1438cc980;
extern uint32_t DAT_1438cce00;

void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* initState);
void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
int atexit_f(void (*function)());
void destroy_SoundLookupMap();

// Start-up construction of a global scatter table: rounds the initial capacity of 0x1000 up to a power of two,
// allocates the slots, clears their chain links and registers the table's destructor to run at exit.
void init_SoundLookupMap()
{
    uint32_t capacity = 1;
    uint32_t shifts = 31;
    while (capacity < 0x1000 && shifts-- != 0) {
        capacity *= 2;
    }

    DAT_14374c608.capacity = capacity;
    DAT_14374c608.free = capacity;
    DAT_14374c608.good = capacity;

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    ScatterTableEntry* entries =
        static_cast<ScatterTableEntry*>(MemoryManager_Allocate(&DAT_1438cc980, sizeof(ScatterTableEntry) * capacity, 0, false));
    DAT_14374c608.entries = entries;

    if (entries) {
        ScatterTableEntry* entry = entries;
        for (uint32_t remaining = DAT_14374c608.capacity; remaining != 0; --remaining) {
            entry->next = 0;
            ++entry;
        }
    }

    atexit_f(destroy_SoundLookupMap);
}
}   // namespace f4m_142a6d690

// @f4 0x142a6d730
// `anonymous namespace'::`dynamic initializer for 'TerminalLoop''   bgsaudio.cpp:297
namespace f4m_142a6d740 {
extern unsigned char DAT_145a58af0[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_TerminalLoop();

void init_TerminalLoop()
{
    BGSDefaultObject_ctor(DAT_145a58af0, "TerminalLoopSD_DO", 0x84, "The default sound to play for Terminals in the world, if not overridden by the Terminal form's Looping Sound.");
    atexit_f(destroy_TerminalLoop);
}
}   // namespace f4m_142a6d740

// @f4 0x142a6d770
// `anonymous namespace'::`dynamic initializer for 'WeatherSoundCategory''   bgsaudio.cpp:303
namespace f4m_142a6d780 {
extern unsigned char DAT_145a58c40[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WeatherSoundCategory();

void init_WeatherSoundCategory()
{
    BGSDefaultObject_ctor(DAT_145a58c40, "WeatherSoundCategory_DO", 0x86, "The SoundCategory for weather sounds. Acoustic Spaces can attenuate this category if desired.");
    atexit_f(destroy_WeatherSoundCategory);
}
}   // namespace f4m_142a6d780

// @f4 0x142a6d7b0
// `anonymous namespace'::`dynamic initializer for 'WorldRadioOutputModel''   bgsaudio.cpp:309
namespace f4m_142a6d7c0 {
extern unsigned char DAT_145a58d90[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorldRadioOutputModel();

void init_WorldRadioOutputModel()
{
    BGSDefaultObject_ctor(DAT_145a58d90, "WorldRadioOutputModel_DO", 0x87, "The output model to apply to sounds coming out of world radios.");
    atexit_f(destroy_WorldRadioOutputModel);
}
}   // namespace f4m_142a6d7c0

// @f4 0x142a6d7f0
// `anonymous namespace'::`dynamic initializer for 'WorldRadioSoundCategory''   bgsaudio.cpp:299
namespace f4m_142a6d800 {
extern unsigned char DAT_145a58b60[];
void BGSDefaultObject_ctor(void*, const char*, unsigned char, const char*);
void atexit_f(void (*)());
void destroy_WorldRadioSoundCategory();

void init_WorldRadioSoundCategory()
{
    BGSDefaultObject_ctor(DAT_145a58b60, "WorldRadioCategory_DO", 0x86, "The SoundCategory to use for radio sounds that come from radios in the world.");
    atexit_f(destroy_WorldRadioSoundCategory);
}
}   // namespace f4m_142a6d800

// @f4 0x142a6db40
// `anonymous namespace'::`dynamic initializer for 'fSpeedOfSoundDefault''   bgsaudio.cpp:287
namespace f4m_142a6db50 {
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

extern Setting DAT_14374c698;
void DestroyGameSetting_fSpeedOfSoundDefault();
int atexit_f(void (*apFunc)());

// src: STRING "fSpeedOfSoundDefault"
void InitGameSetting_fSpeedOfSoundDefault()
{
    GameSettingCollection::Register(&DAT_14374c698, 10000.0f);
    atexit_f(DestroyGameSetting_fSpeedOfSoundDefault);
}
}   // namespace f4m_142a6db50

// @f4 0x142a6dbb0
// `anonymous namespace'::`dynamic initializer for 'uiRadioStaticAttackTimeMS''   bgsaudio.cpp:289
namespace f4m_142a6dbc0 {
class Setting;

// src: RTTI (GameSettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class GameSettingCollection
{
public:
    virtual ~GameSettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern GameSettingCollection* SettingT_pCollection;   // the GameSettingCollection singleton
extern Setting DAT_14374c6c8;   // GameSetting "uiRadioStaticAttackTimeMS"
void SettingT_InitCollection();   // creates the GameSettingCollection singleton on first use
void destroy_uiRadioStaticAttackTimeMS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the GameSetting "uiRadioStaticAttackTimeMS": registers it with the GameSettingCollection.
// src: STRING "uiRadioStaticAttackTimeMS" (the key of the setting at DAT_14374c6c8)
void InitGameSetting_uiRadioStaticAttackTimeMS()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_14374c6c8);
    etMemContextS = uiSaved;
    atexit_f(destroy_uiRadioStaticAttackTimeMS);
}
}   // namespace f4m_142a6dbc0

// @f4 0x142bc2eb0
// `anonymous namespace'::`dynamic atexit destructor for 'DefaultCategorySnapshot''
namespace f4m_142bc2ec0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58c78;
void BGSDefaultObject_dtor(void *object);

void destroy_DefaultCategorySnapshot() { BGSDefaultObject_dtor(&DAT_145a58c78); }
}   // namespace f4m_142bc2ec0

// @f4 0x142bc2ec0
// `anonymous namespace'::`dynamic atexit destructor for 'HolotapeSoundCategory''
namespace f4m_142bc2ed0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58bd0;
void BGSDefaultObject_dtor(void *object);

void destroy_HolotapeSoundCategory() { BGSDefaultObject_dtor(&DAT_145a58bd0); }
}   // namespace f4m_142bc2ed0

// @f4 0x142bc2ed0
// `anonymous namespace'::`dynamic atexit destructor for 'MainMenuSoundCategory''
namespace f4m_142bc2ee0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58c08;
void BGSDefaultObject_dtor(void *object);

void destroy_MainMenuSoundCategory() { BGSDefaultObject_dtor(&DAT_145a58c08); }
}   // namespace f4m_142bc2ee0

// @f4 0x142bc2ee0
// `anonymous namespace'::`dynamic atexit destructor for 'PipboyHolotapeOutputModel''
namespace f4m_142bc2ef0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58e38;
void BGSDefaultObject_dtor(void *object);

void destroy_PipboyHolotapeOutputModel() { BGSDefaultObject_dtor(&DAT_145a58e38); }
}   // namespace f4m_142bc2ef0

// @f4 0x142bc2ef0
// `anonymous namespace'::`dynamic atexit destructor for 'PipboyMusicOutputModel''
namespace f4m_142bc2f00 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58dc8;
void BGSDefaultObject_dtor(void *object);

void destroy_PipboyMusicOutputModel() { BGSDefaultObject_dtor(&DAT_145a58dc8); }
}   // namespace f4m_142bc2f00

// @f4 0x142bc2f00
// `anonymous namespace'::`dynamic atexit destructor for 'PipboyRadioSoundCategory''
namespace f4m_142bc2f10 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58b28;
void BGSDefaultObject_dtor(void *object);

void destroy_PipboyRadioSoundCategory() { BGSDefaultObject_dtor(&DAT_145a58b28); }
}   // namespace f4m_142bc2f10

// @f4 0x142bc2f10
// `anonymous namespace'::`dynamic atexit destructor for 'PipboyVoiceOutputModel''
namespace f4m_142bc2f20 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58e00;
void BGSDefaultObject_dtor(void *object);

void destroy_PipboyVoiceOutputModel() { BGSDefaultObject_dtor(&DAT_145a58e00); }
}   // namespace f4m_142bc2f20

// @f4 0x142bc2f20
// `anonymous namespace'::`dynamic atexit destructor for 'Player1stOtherOutputModel''
namespace f4m_142bc2f30 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58ee0;
void BGSDefaultObject_dtor(void *object);

void destroy_Player1stOtherOutputModel() { BGSDefaultObject_dtor(&DAT_145a58ee0); }
}   // namespace f4m_142bc2f30

// @f4 0x142bc2f30
// `anonymous namespace'::`dynamic atexit destructor for 'Player1stVoiceOutputModel''
namespace f4m_142bc2f40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58e70;
void BGSDefaultObject_dtor(void *object);

void destroy_Player1stVoiceOutputModel() { BGSDefaultObject_dtor(&DAT_145a58e70); }
}   // namespace f4m_142bc2f40

// @f4 0x142bc2f40
// `anonymous namespace'::`dynamic atexit destructor for 'Player3rdOtherOutputModel''
namespace f4m_142bc2f50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58f18;
void BGSDefaultObject_dtor(void *object);

void destroy_Player3rdOtherOutputModel() { BGSDefaultObject_dtor(&DAT_145a58f18); }
}   // namespace f4m_142bc2f50

// @f4 0x142bc2f50
// `anonymous namespace'::`dynamic atexit destructor for 'Player3rdVoiceOutputModel''
namespace f4m_142bc2f60 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58ea8;
void BGSDefaultObject_dtor(void *object);

void destroy_Player3rdVoiceOutputModel() { BGSDefaultObject_dtor(&DAT_145a58ea8); }
}   // namespace f4m_142bc2f60

// @f4 0x142bc2f60
// `anonymous namespace'::`dynamic atexit destructor for 'PlayerSoundKeyword''
namespace f4m_142bc2f70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58ce8;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerSoundKeyword() { BGSDefaultObject_dtor(&DAT_145a58ce8); }
}   // namespace f4m_142bc2f70

// @f4 0x142bc2f70
// `anonymous namespace'::`dynamic atexit destructor for 'PlayerVoiceHelmetReverb''
namespace f4m_142bc2f80 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58f50;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerVoiceHelmetReverb() { BGSDefaultObject_dtor(&DAT_145a58f50); }
}   // namespace f4m_142bc2f80

// @f4 0x142bc2f80
// `anonymous namespace'::`dynamic atexit destructor for 'PlayerVoiceSoundCategory''
namespace f4m_142bc2f90 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58b98;
void BGSDefaultObject_dtor(void *object);

void destroy_PlayerVoiceSoundCategory_2() { BGSDefaultObject_dtor(&DAT_145a58b98); }
}   // namespace f4m_142bc2f90

// @f4 0x142bc2f90
// `anonymous namespace'::`dynamic atexit destructor for 'PowerArmorHelmetEffect''
namespace f4m_142bc2fa0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58d20;
void BGSDefaultObject_dtor(void *object);

void destroy_PowerArmorHelmetEffect() { BGSDefaultObject_dtor(&DAT_145a58d20); }
}   // namespace f4m_142bc2fa0

// @f4 0x142bc2fa0
// `anonymous namespace'::`dynamic atexit destructor for 'PowerArmorHelmetEffectFP''
namespace f4m_142bc2fb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58d58;
void BGSDefaultObject_dtor(void *object);

void destroy_PowerArmorHelmetEffectFP() { BGSDefaultObject_dtor(&DAT_145a58d58); }
}   // namespace f4m_142bc2fb0

// @f4 0x142bc2fb0
// `anonymous namespace'::`dynamic atexit destructor for 'RadioMusicTypeOverride''
namespace f4m_142bc2fc0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58cb0;
void BGSDefaultObject_dtor(void *object);

void destroy_RadioMusicTypeOverride() { BGSDefaultObject_dtor(&DAT_145a58cb0); }
}   // namespace f4m_142bc2fc0

// @f4 0x142bc2fc0
// `anonymous namespace'::`dynamic atexit destructor for 'RadioOffSound''
namespace f4m_142bc2fd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58ab8;
void BGSDefaultObject_dtor(void *object);

void destroy_RadioOffSound() { BGSDefaultObject_dtor(&DAT_145a58ab8); }
}   // namespace f4m_142bc2fd0

// @f4 0x142bc2fd0
// `anonymous namespace'::`dynamic atexit destructor for 'RadioOnSound''
namespace f4m_142bc2fe0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58a80;
void BGSDefaultObject_dtor(void *object);

void destroy_RadioOnSound() { BGSDefaultObject_dtor(&DAT_145a58a80); }
}   // namespace f4m_142bc2fe0

// @f4 0x142bc2fe0
// `anonymous namespace'::`dynamic atexit destructor for 'RadioStaticSound''
namespace f4m_142bc2ff0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58a48;
void BGSDefaultObject_dtor(void *object);

void destroy_RadioStaticSound() { BGSDefaultObject_dtor(&DAT_145a58a48); }
}   // namespace f4m_142bc2ff0

// @f4 0x142bc2ff0
// `anonymous namespace'::`dynamic atexit destructor for 'SKMSearchTree''
namespace f4m_142bc3000 {
extern void* DAT_145a58a20;
extern uint8_t DAT_145a58a30[];
extern uint8_t DAT_145a58a40[];

struct Fn_142bc3000 { bool value; };
extern "C" void BSTArray_ForEach(void* array, Fn_142bc3000* fn);
extern "C" void BSTArray_DestructItems(void* array, uint32_t index, uint32_t count);
extern "C" void BSTArrayHeapAllocator_Deallocate(void* allocator);
extern "C" void BSTArrayBase_dtor(void* base);
extern "C" void BSTArrayHeapAllocator_dtor(void* allocator);

// src: PC_PDB_2019 0x142bc3000
void destroy_SKMSearchTree()
{
    {
        Fn_142bc3000 fn = Fn_142bc3000();
        BSTArray_ForEach(&DAT_145a58a20, &fn);
    }

    uint64_t data = *(uint64_t*)&DAT_145a58a20;
    uint32_t count = *(uint32_t*)DAT_145a58a30;

    if (data != 0)
    {
        BSTArray_DestructItems(&DAT_145a58a20, 0, count);
        BSTArrayHeapAllocator_Deallocate(&DAT_145a58a20);
        data = *(uint64_t*)&DAT_145a58a20;
        count = 0;
        *(uint32_t*)DAT_145a58a30 = count;
    }

    *(uint64_t*)DAT_145a58a40 = 0;

    if (data != 0)
    {
        BSTArray_DestructItems(&DAT_145a58a20, 0, count);
        BSTArrayHeapAllocator_Deallocate(&DAT_145a58a20);
        *(uint32_t*)DAT_145a58a30 = 0;
    }

    BSTArrayBase_dtor(DAT_145a58a30);
    BSTArrayHeapAllocator_dtor(&DAT_145a58a20);
}
}   // namespace f4m_142bc3000

// @f4 0x142bc30a0
// `anonymous namespace'::`dynamic atexit destructor for 'SoundLookupMap''
namespace f4m_142bc30b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_14374c610;
void BSTScatterTableBase_dtor(void *object);

void destroy_SoundLookupMap() { BSTScatterTableBase_dtor(&DAT_14374c610); }
}   // namespace f4m_142bc30b0

// @f4 0x142bc30b0
// `anonymous namespace'::`dynamic atexit destructor for 'TerminalLoop''
namespace f4m_142bc30c0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58af0;
void BGSDefaultObject_dtor(void *object);

void destroy_TerminalLoop() { BGSDefaultObject_dtor(&DAT_145a58af0); }
}   // namespace f4m_142bc30c0

// @f4 0x142bc30c0
// `anonymous namespace'::`dynamic atexit destructor for 'WeatherSoundCategory''
namespace f4m_142bc30d0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58c40;
void BGSDefaultObject_dtor(void *object);

void destroy_WeatherSoundCategory() { BGSDefaultObject_dtor(&DAT_145a58c40); }
}   // namespace f4m_142bc30d0

// @f4 0x142bc30d0
// `anonymous namespace'::`dynamic atexit destructor for 'WorldRadioOutputModel''
namespace f4m_142bc30e0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58d90;
void BGSDefaultObject_dtor(void *object);

void destroy_WorldRadioOutputModel() { BGSDefaultObject_dtor(&DAT_145a58d90); }
}   // namespace f4m_142bc30e0

// @f4 0x142bc30e0
// `anonymous namespace'::`dynamic atexit destructor for 'WorldRadioSoundCategory''
namespace f4m_142bc30f0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char DAT_145a58b60;
void BGSDefaultObject_dtor(void *object);

void destroy_WorldRadioSoundCategory() { BGSDefaultObject_dtor(&DAT_145a58b60); }
}   // namespace f4m_142bc30f0

// @f4 0x142bc30f0
// `anonymous namespace'::`dynamic atexit destructor for 'fPipboyRadioMaxFrequency''
namespace f4m_142bc3100 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPipboyRadioMaxFrequency".
extern SettingT<GameSettingCollection> DAT_14374c6f8;

// Exit-time destructor of the game setting "fPipboyRadioMaxFrequency".  src: STRING "fPipboyRadioMaxFrequency" (the setting's key)
void DestroyGameSetting_fPipboyRadioMaxFrequency()
{
    DAT_14374c6f8.~SettingT();
}
}   // namespace f4m_142bc3100

// @f4 0x142bc3130
// `anonymous namespace'::`dynamic atexit destructor for 'fPipboyRadioMinFrequency''
namespace f4m_142bc3140 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fPipboyRadioMinFrequency".
extern SettingT<GameSettingCollection> DAT_14374c6e0;

// Exit-time destructor of the game setting "fPipboyRadioMinFrequency".  src: STRING "fPipboyRadioMinFrequency" (the setting's key)
void DestroyGameSetting_fPipboyRadioMinFrequency()
{
    DAT_14374c6e0.~SettingT();
}
}   // namespace f4m_142bc3140

// @f4 0x142bc3170
// `anonymous namespace'::`dynamic atexit destructor for 'fRadioStationFuzzyRange''
namespace f4m_142bc3180 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fRadioStationFuzzyRange".
extern SettingT<GameSettingCollection> DAT_14374c6b0;

// Exit-time destructor of the game setting "fRadioStationFuzzyRange".  src: STRING "fRadioStationFuzzyRange" (the setting's key)
void DestroyGameSetting_fRadioStationFuzzyRange()
{
    DAT_14374c6b0.~SettingT();
}
}   // namespace f4m_142bc3180

// @f4 0x142bc31b0
// `anonymous namespace'::`dynamic atexit destructor for 'fSidechainAttackSecs''
namespace f4m_142bc31c0 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fSidechainAttackSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c638;

void SettingDestructor_fSidechainAttackSecs_Audio()
{
    DAT_14374c638 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_14374c638);

    Setting_dtor(&DAT_14374c638);
}
}   // namespace f4m_142bc31c0

// @f4 0x142bc31f0
// `anonymous namespace'::`dynamic atexit destructor for 'fSidechainReleaseSecs''
namespace f4m_142bc3200 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fSidechainReleaseSecs:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c650;

void SettingDestructor_fSidechainReleaseSecs_Audio()
{
    DAT_14374c650 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_14374c650);

    Setting_dtor(&DAT_14374c650);
}
}   // namespace f4m_142bc3200

// @f4 0x142bc3230
// `anonymous namespace'::`dynamic atexit destructor for 'fSidechainThresholdMaxDB''
namespace f4m_142bc3240 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fSidechainThresholdMaxDB:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c680;

void SettingDestructor_fSidechainThresholdMaxDB_Audio()
{
    DAT_14374c680 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_14374c680);

    Setting_dtor(&DAT_14374c680);
}
}   // namespace f4m_142bc3240

// @f4 0x142bc3270
// `anonymous namespace'::`dynamic atexit destructor for 'fSidechainThresholdMinDB''
namespace f4m_142bc3280 {
extern "C" void SettingT_InitCollection_2();
extern "C" void Setting_dtor(void *setting);
extern "C" char DAT_142c4a930;

struct SettingCollection
{
    virtual void v0();
    virtual void v1();
    virtual void Remove(void *setting);
};
extern "C" SettingCollection *SettingT_pCollection_2;

// src: STRING "fSidechainThresholdMinDB:Audio" - the setting object's key; resets its vptr, removes it from its collection
// and tail-calls the setting destructor.
extern "C" void *DAT_14374c668;

void SettingDestructor_fSidechainThresholdMinDB_Audio()
{
    DAT_14374c668 = &DAT_142c4a930;

    SettingT_InitCollection_2();
    SettingT_pCollection_2->Remove(&DAT_14374c668);

    Setting_dtor(&DAT_14374c668);
}
}   // namespace f4m_142bc3280

// @f4 0x142bc32b0
// `anonymous namespace'::`dynamic atexit destructor for 'fSpeedOfSoundDefault''
namespace f4m_142bc32c0 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "fSpeedOfSoundDefault".
extern SettingT<GameSettingCollection> DAT_14374c698;

// Exit-time destructor of the game setting "fSpeedOfSoundDefault".  src: STRING "fSpeedOfSoundDefault" (the setting's key)
void DestroyGameSetting_fSpeedOfSoundDefault()
{
    DAT_14374c698.~SettingT();
}
}   // namespace f4m_142bc32c0

// @f4 0x142bc32f0
// `anonymous namespace'::`dynamic atexit destructor for 'uiRadioStaticAttackTimeMS''
namespace f4m_142bc3300 {
class Setting;

void SettingT_InitCollection();
void Setting_dtor(Setting* setting);

// The base of every game setting.  src: RTTI
class Setting {
public:
    virtual bool IsPrefSetting();

    void* value;
    const char* name;
};

// The collection game settings register with.  src: RTTI; virtual order: modding community
class GameSettingCollection {
public:
    virtual ~GameSettingCollection();
    virtual void InsertSetting(Setting* setting);
    virtual void RemoveSetting(Setting* setting);
};

extern GameSettingCollection* SettingT_pCollection;

// A setting owned by one collection type.  src: RTTI
template <class Collection>
class SettingT : public Setting {
public:
    virtual ~SettingT()
    {
        SettingT_InitCollection();
        SettingT_pCollection->RemoveSetting(this);
        Setting_dtor(this);
    }
};

// The game setting "uiRadioStaticAttackTimeMS".
extern SettingT<GameSettingCollection> DAT_14374c6c8;

// Exit-time destructor of the game setting "uiRadioStaticAttackTimeMS".  src: STRING "uiRadioStaticAttackTimeMS" (the setting's key)
void DestroyGameSetting_uiRadioStaticAttackTimeMS()
{
    DAT_14374c6c8.~SettingT();
}
}   // namespace f4m_142bc3300
