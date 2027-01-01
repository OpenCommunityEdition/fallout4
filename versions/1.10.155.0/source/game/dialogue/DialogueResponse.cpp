#include "f4_common.h"
#include "MemoryManager.h"
#include "BSTArray.h"
#include "TESForm.h"
#include <intrin.h>
#include "NiPoint3.h"
#include "NiRefObject.h"
#include <float.h>
#include <new>

// @f4 0x140ca1af0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca1b00 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca1b00

// @f4 0x140ca1b40
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca1b50 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ca1b50 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ca1b50 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ca1b50* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140ca1b50* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140ca1b50** item)
{
    EntryManager140ca1b50* manager = DAT_1458cd0a0;
    Entry140ca1b50* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ca1b50

// @f4 0x140ca1b90
// DialogueResponse::DialogueResponse   dialogueresponse.cpp:29
namespace f4m_140ca1ba0 {
extern "C" void BSFixedStringCS_ctor(void* self);
extern "C" void BSFixedString_ctor(void* self);

struct Cls_140ca1ba0 {
    uint64_t unk00;
    uint64_t unk08;
    uint16_t unk10;
    uint16_t unk12;
    uint32_t unk14;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint8_t unk38;
    uint8_t unk39;
};

extern "C" Cls_140ca1ba0* DialogueResponse_ctor(Cls_140ca1ba0* self)
{
    BSFixedStringCS_ctor(self);
    self->unk08 = 0;
    self->unk10 = 0;
    BSFixedString_ctor(&self->unk18);
    self->unk20 = 0;
    self->unk28 = 0;
    self->unk30 = 0;
    self->unk39 = 0;
    return self;
}
}   // namespace f4m_140ca1ba0

// @f4 0x140ca1e70
// DialogueResponse::SaveGame   dialogueresponse.cpp:93
namespace f4m_140ca1e80 {
// src: PC_PDB_2019
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSSoundDescriptorForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* apForm, uint32_t auiFlags);
    void SaveString(const char* apString, uint32_t auiFlags);
    void SaveDataEndian(const void* apData, uint32_t auiSize, uint32_t auiElementSize, uint32_t auiFlags);

    // writes count copies of a value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& aValue, uint32_t auiCount = 1)
    {
        for (uint32_t i = 0; i < auiCount; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&aValue, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(aValue);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T aValue)
    {
        const uint32_t uiSize = m_size + sizeof(T);
        if (uiSize > m_capacity)
            ExpandBuffer(uiSize);
        *(T*)(m_buffer + m_size) = aValue;
        m_size = uiSize;
    }

protected:
    void ExpandBuffer(uint32_t auiSize);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};

// src: PC_PDB_2019
class BSFixedString
{
public:
    const char* QString() const;

    void* pString;
};

// src: PC_PDB_2019
class BSFixedStringCS
{
public:
    const char* QString() const;

    void* pString;
};

// src: PC_PDB_2019
class DialogueResponse
{
public:
    void SaveGame(BGSSaveGameBuffer* apSaveGameBuffer);

    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    uint16_t uiPercent;                     // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

// src: PC_PDB_2019 0x140ca1e80
void DialogueResponse::SaveGame(BGSSaveGameBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->SaveString(cText.QString(), 0);
    apSaveGameBuffer->SaveString(strVoice.QString(), 0);
    apSaveGameBuffer->Write(bUseEmotion);
    apSaveGameBuffer->SaveFormID(pSpeakerIdle, 0);
    apSaveGameBuffer->SaveFormID(pListenIdle, 0);
    apSaveGameBuffer->SaveFormID(pVoiceSound, 0);
    apSaveGameBuffer->Write(bSoundLip);
    apSaveGameBuffer->Write(uiPercent);
    apSaveGameBuffer->SaveFormID(pAnimFaceArchType, 0);
    apSaveGameBuffer->Write(bEndonSceneEnd);
}
}   // namespace f4m_140ca1e80

// @f4 0x140ca1fb0
// DialogueResponse::LoadGame   dialogueresponse.cpp:111
namespace f4m_140ca1fc0 {
// src: PC_PDB_2019
class TESForm
{
public:
    virtual ~TESForm();
    static TESForm* GetFormByNumericID(uint32_t auiFormID);
};

// src: PC_PDB_2019
class TESIdleForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSSoundDescriptorForm : public TESForm
{
};

// src: PC_PDB_2019
class BGSKeyword : public TESForm
{
};

// src: PC_PDB_2019
class BGSLoadGameBuffer
{
public:
    char* LoadStringA(char* apString);
    bool LoadFormID(uint32_t& arFormID);
    void LoadDataEndian(void* apData, uint32_t auiSize, uint32_t auiElementSize);
};

// src: symbol map (AssignStringHandle)
void** AssignStringHandle(void** apHandle, const char* apString);

// src: PC_PDB_2019
class BSFixedString
{
public:
    BSFixedString& operator=(const char* apString);

    void* pString;
};

// src: PC_PDB_2019
class BSFixedStringCS
{
public:
    BSFixedStringCS& operator=(const char* apString)
    {
        AssignStringHandle(&pString, apString);
        return *this;
    }

    void* pString;
};

// src: PC_PDB_2019
class DialogueResponse
{
public:
    void LoadGame(BGSLoadGameBuffer* apLoadGameBuffer);

    BSFixedStringCS cText;                  // 00
    BGSKeyword* pAnimFaceArchType;          // 08
    uint16_t uiPercent;                     // 10
    BSFixedString strVoice;                 // 18
    TESIdleForm* pSpeakerIdle;              // 20
    TESIdleForm* pListenIdle;               // 28
    BGSSoundDescriptorForm* pVoiceSound;    // 30
    bool bUseEmotion;                       // 38
    bool bSoundLip;                         // 39
    bool bEndonSceneEnd;                    // 3a
};

// src: PC_PDB_2019 0x140ca1fc0
void DialogueResponse::LoadGame(BGSLoadGameBuffer* apLoadGameBuffer)
{
    char pstring[1000];
    apLoadGameBuffer->LoadStringA(pstring);
    cText = pstring;
    apLoadGameBuffer->LoadStringA(pstring);
    strVoice = pstring;
    apLoadGameBuffer->LoadDataEndian(&bUseEmotion, sizeof(bool), sizeof(bool));
    uint32_t uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pSpeakerIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pListenIdle = dynamic_cast<TESIdleForm*>(TESForm::GetFormByNumericID(uiFormID));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pVoiceSound = dynamic_cast<BGSSoundDescriptorForm*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bSoundLip, sizeof(bool), sizeof(bool));
    apLoadGameBuffer->LoadDataEndian(&uiPercent, sizeof(uint16_t), sizeof(uint16_t));
    uiFormID = 0;
    apLoadGameBuffer->LoadFormID(uiFormID);
    pAnimFaceArchType = dynamic_cast<BGSKeyword*>(TESForm::GetFormByNumericID(uiFormID));
    apLoadGameBuffer->LoadDataEndian(&bEndonSceneEnd, sizeof(bool), sizeof(bool));
}
}   // namespace f4m_140ca1fc0

// @f4 0x140ca2180
// <lambda_d57affb0431daebe906b32526aafe507>::operator()   bgsbasealias.h:166
namespace f4m_140ca2190 {
struct Owner6 {
    virtual void Slot0() = 0;
    virtual void Slot1() = 0;
    virtual void Slot2() = 0;
    virtual void Slot3() = 0;
    virtual void Slot4() = 0;
    virtual void Slot5() = 0;
    virtual void Notify() = 0;
};

// lambda_d57affb0_op_call: notify the optional object, then report success.
int lambda_d57affb0_op_call(void* self, Owner6* obj)
{
    if (obj) obj->Notify();
    return 1;
}
}   // namespace f4m_140ca2190

// @f4 0x140ca21b0
// <lambda_d57affb0431daebe906b32526aafe507>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_140ca21c0 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable221 {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the object when it exists; always reports success.
int lambda_d57affb0(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_140ca21c0

// @f4 0x140ca21f0
// <lambda_d4c65ae5af24c77a6b7a52e9f7cc3d00>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca2200 {
struct Manager140ca2200 {
    char pad000[0x200];
    char handles[8];  // 200
};
extern Manager140ca2200* DAT_1438ccfd8;
// Register (id, object) in the manager's handle table.
void BSResource_Streamer_RescheduleEntry_2(void* handles, void* object, uint32_t id);

// Visitor: register each object under the visitor's id; always continue (returns 0 = keep going).
struct Visitor140ca2200 {
    uint32_t id;

    bool lambda_d4c65ae5_op_call(void* const* object);
};

bool Visitor140ca2200::lambda_d4c65ae5_op_call(void* const* object)
{
    if (*object != NULL)
    {
        BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8->handles, *object, id);
    }
    return false;
}
}   // namespace f4m_140ca2200

// @f4 0x140ca2270
// <lambda_4c85a39dcd37fbacf8f6d55f16c3509c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140ca2280 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_4c85a39d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140ca2280

// @f4 0x140ca2300
// <lambda_5256f2159af5db70b15e84e943608759>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca2310 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_5256f215_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140ca2310

// @f4 0x140ca2320
// <lambda_5256f2159af5db70b15e84e943608759>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca2330 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* apManager, void* apArg);

bool lambda_5256f215(void* apArg)
{
	BSResource_EntryDB_Force(DAT_1438ccfd8, apArg);
	return true;
}
}   // namespace f4m_140ca2330

// @f4 0x140ca2370
// <lambda_0b94f968f577698377572ea4608de1a3>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140ca2380 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140ca2380 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140ca2380 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140ca2380* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140ca2380* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_0b94f968_op_call(void* context, Entry140ca2380** item)
{
    EntryManager140ca2380* manager = DAT_1438ccfd0;
    Entry140ca2380* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140ca2380

// @f4 0x140ca23c0
// <lambda_0b94f968f577698377572ea4608de1a3>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140ca23d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_0b94f968(ManagedObject* const& object)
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
}   // namespace f4m_140ca23d0

// @f4 0x142a9a880
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9a890 {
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
}   // namespace f4m_142a9a890

// @f4 0x142a9a8b0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9a8c0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9a8c0

// @f4 0x142a9a8c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9a8d0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9a8d0

// @f4 0x142a9a8d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9a8e0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9a8e0

// @f4 0x142a9a8e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9a8f0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9a8f0

// @f4 0x142a9a8f0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9a900 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9a900

// @f4 0x142a9a910
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9a920 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9a920

// @f4 0x142a9a930
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9a940 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9a940

// @f4 0x142a9a940
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9a950 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9a950

// @f4 0x142a9a960
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9a970 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9a970

// @f4 0x142a9a980
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9a990 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9a990

// @f4 0x142a9a9a0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9a9b0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9a9b0

// @f4 0x142a9a9c0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9a9d0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a6bb74;
extern float DAT_145a6bb78;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a6bb74 = fBS2HkScaleSC_f;
	DAT_145a6bb78 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9a9d0

// @f4 0x142a9a9f0
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9aa00 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a6bb64;
extern float DAT_145a6bb68;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145a6bb64 = fHk2BSScaleSC;
	DAT_145a6bb68 = fHk2BSScaleSC;
}
}   // namespace f4m_142a9aa00

// @f4 0x142bd7200
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd7210 {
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
void DestroyNiPtrArray_142bd7210() {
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
}   // namespace f4m_142bd7210

// @f4 0x142bd7260
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd7270 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd7270

// @f4 0x142bd7270
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd7280 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd7280

// @f4 0x142bd7280
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd7290 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd7290
