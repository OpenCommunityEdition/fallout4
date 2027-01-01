#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d07280
// BGSLoadGameSubBuffer::LoadAnimation   bgsloadgamesubbuffer.cpp:32
namespace f4m_140d07290 {
extern "C" void BGSLoadGameBuffer_ctor(void* self);
extern "C" void BGSLoadFormData_ctor(void* self);
extern "C" void BGSLoadGameSubBuffer_CreateLoadFormData(void* self, void* buf, void* arg);
extern "C" void TESObjectREFR_LoadAnimation(void* self, void* buf);
extern "C" void SaveGameWarning(const char* fmt, const char* name, uint32_t id);
extern "C" void BGSLoadGameBuffer_dtor(void* self);
extern "C" uint8_t DAT_142c56c68[];
extern "C" const char DAT_142d38c70[];

struct BGSLoadFormBuffer_140d07290 {
    void* vtable;
    uint8_t unk08[0x48];
};

struct Arg_140d07290 {
    uint8_t unk00[0x14];
    uint32_t unk14;
};

extern "C" void BGSLoadGameSubBuffer_LoadAnimation(void* self, Arg_140d07290* arg)
{
    BGSLoadFormBuffer_140d07290 buf;
    BGSLoadGameBuffer_ctor(&buf);
    BGSLoadFormData_ctor(reinterpret_cast<uint8_t*>(&buf) + 0x28);
    buf.vtable = DAT_142c56c68;
    BGSLoadGameSubBuffer_CreateLoadFormData(self, &buf, arg);
    void** vtbl = *reinterpret_cast<void***>(arg);
    void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x33])(arg);
    if (r != nullptr) {
        TESObjectREFR_LoadAnimation(r, &buf);
    } else {
        void** vtbl2 = *reinterpret_cast<void***>(arg);
        uint32_t id = arg->unk14;
        const char* name = reinterpret_cast<const char*(*)(void*)>(vtbl2[0x3a])(arg);
        SaveGameWarning(DAT_142d38c70, name, id);
    }
    BGSLoadGameBuffer_dtor(&buf);
}
}   // namespace f4m_140d07290

// @f4 0x140d07410
// BGSLoadGameSubBuffer::LoadHavokData   bgsloadgamesubbuffer.cpp:79
namespace f4m_140d07420 {
extern uint8_t DAT_142c56c68;
extern const char DAT_142d38c70;

struct FlagObject_140d07420
{
    uint8_t unk00[0x20];                 
    uint8_t flag;                        
};

struct ExtraList_140d07420;

struct RefObject_140d07420
{
    uint8_t unk00[0xf0];                 
    FlagObject_140d07420* flags;         
    uint8_t unkf8[8];                    
    ExtraList_140d07420* extraData;
};

struct FormObject_140d07420;

struct FormVTable_140d07420
{
    void* unk00[51];                                             
    RefObject_140d07420* (*unk198)(FormObject_140d07420* form);
    void* unk1a0[6];
    const char* (*unk1d0)(FormObject_140d07420* form);
};

struct FormObject_140d07420
{
    FormVTable_140d07420* vptr;  
    uint8_t unk08[0xc];          
    uint32_t formId;             
};

struct SubBuffer_140d07420
{
    uint64_t unk00;
};

struct FormData_140d07420
{
    uint8_t unk00[0x28];
};

struct Object_140d07420
{
    void* vptr;
    uint8_t unk08[0x20];
    FormData_140d07420 data;
};

extern "C" {
void BGSLoadGameBuffer_ctor(void* obj);
void BGSLoadFormData_ctor(void* obj);
void BGSLoadGameBuffer_dtor(void* obj);
void BGSLoadGameSubBuffer_CreateLoadFormData(SubBuffer_140d07420* self, Object_140d07420* lfb, FormObject_140d07420* apForm);
void TESObjectREFR_LoadHavokData(RefObject_140d07420* ref, Object_140d07420* lfb);
void ExtraDataList_SetSavedHavokData(ExtraList_140d07420* extraData, const SubBuffer_140d07420* buffer);
void SaveGameWarning(const char* format, ...);
}

static inline bool FlagsEnabled_140d07420(FlagObject_140d07420* flags)
{
    if (!flags)
        return false;
    uint8_t mask = flags->flag & 1;
    return mask != 0;
}

// src: PC_PDB_2019 0x140d07420
void BGSLoadGameSubBuffer_LoadHavokData(SubBuffer_140d07420* self, FormObject_140d07420* apForm)
{
    Object_140d07420 lfb;
    BGSLoadGameBuffer_ctor(&lfb);
    BGSLoadFormData_ctor(&lfb.data);
    lfb.vptr = &DAT_142c56c68;

    BGSLoadGameSubBuffer_CreateLoadFormData(self, &lfb, apForm);

    RefObject_140d07420* ref = apForm->vptr->unk198(apForm);
    if (ref)
    {
        if (FlagsEnabled_140d07420(ref->flags))
            TESObjectREFR_LoadHavokData(ref, &lfb);
        else
            ExtraDataList_SetSavedHavokData(ref->extraData, self);
    }
    else
    {
        uint32_t formId = apForm->formId;
        const char* name = apForm->vptr->unk1d0(apForm);
        SaveGameWarning(&DAT_142d38c70, name, formId);
    }

    BGSLoadGameBuffer_dtor(&lfb);
}
}   // namespace f4m_140d07420

// @f4 0x140d074e0
// BGSLoadGameSubBuffer::SaveAnimation   bgsloadgamesubbuffer.cpp:129
namespace f4m_140d074f0 {
// src: RTTI (vtable ??_7BGSSaveGameBuffer@@6B@)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();
    char state[0x20];
    void* form;
};

struct Target_140d074f0 { };

struct Form_140d074f0
{
    virtual void v00();
    virtual void v01();
    virtual void v02();
    virtual void v03();
    virtual void v04();
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual Target_140d074f0* GetTarget();
    virtual void w52();
    virtual void w53();
    virtual void w54();
    virtual void w55();
    virtual void w56();
    virtual void w57();
    virtual const char* GetName();
    char pad[0x14 - 8];
    uint32_t formID;
    char pad18[2];
    uint8_t flag;
};

struct Saver_140d074f0
{
    void BGSLoadGameSubBuffer_SaveAnimation(Form_140d074f0* form);
};

void BGSSaveFormBuffer_ctor(void* buffer);
void BGSSaveFormBuffer_SetHeader(void* buffer, uint32_t id, uint32_t mask, uint32_t flag, bool extra);
void TESObjectREFR_SaveAnimation(void* target, void* buffer);
void BGSLoadGameSubBuffer_CopyBuffer(void* self, void* buffer);
bool BGSSaveLoadManager_GetMinorVersion(void* mgr);
void SaveGameWarning(void* log, const char* name, uint32_t id);
extern void* pSaveLoadManager;
extern char DAT_142d38d90;

void Saver_140d074f0::BGSLoadGameSubBuffer_SaveAnimation(Form_140d074f0* form)
{
    Target_140d074f0* target = form->GetTarget();
    if (target)
    {
        char storage[0x30];
        BGSSaveGameBuffer* buffer = (BGSSaveGameBuffer*)storage;
        BGSSaveFormBuffer_ctor(buffer);
        uint8_t flag = form->flag;
        uint32_t id = form->formID;
        bool extra = BGSSaveLoadManager_GetMinorVersion(pSaveLoadManager);
        BGSSaveFormBuffer_SetHeader(buffer, id, 0x10000000, flag, extra);
        buffer->form = form;
        TESObjectREFR_SaveAnimation(target, buffer);
        BGSLoadGameSubBuffer_CopyBuffer(this, buffer);
        buffer->BGSSaveGameBuffer::~BGSSaveGameBuffer();
    }
    else
    {
        uint32_t id = form->formID;
        SaveGameWarning(&DAT_142d38d90, form->GetName(), id);
    }
}
}   // namespace f4m_140d074f0

// @f4 0x140d075c0
// BGSLoadGameSubBuffer::SaveHavokData   bgsloadgamesubbuffer.cpp:148
namespace f4m_140d075d0 {
typedef __int64 (*Callback)(__int64);
extern unsigned char DAT_142d38df0[];
extern unsigned char pSaveLoadManager[];
void TESObjectREFR_SaveHavokData(__int64, __int64);
void SaveGameWarning(__int64, __int64, int);
unsigned char BGSSaveLoadManager_GetMinorVersion(__int64);
void BGSLoadGameSubBuffer_CopyBuffer(__int64, __int64);
void BGSSaveFormBuffer_ctor(__int64);
void BGSSaveFormBuffer_SetHeader(__int64, int, int, int, unsigned char);
void BGSSaveGameBuffer_dtor(__int64);

void BGSLoadGameSubBuffer_SaveHavokData(__int64 value, __int64 obj)
{
    struct Locals {
        __int64 first;
        __int64 second;
        __int64 third;
        __int64 fourth;
        __int64 fifth;
        __int64 sixth;
    } locals;
    __int64 value3;
    unsigned int value4;
    unsigned int value5;
    __int64 value6;
    __int64 ptr;
    unsigned int value7;
    __int64 value2 = ((Callback)*(__int64*)((char*)*(__int64*)obj + 0x198))(obj);
    if (value2 != 0) {
        BGSSaveFormBuffer_ctor((__int64)&locals);
        value3 = *(__int64*)pSaveLoadManager;
        value4 = *(unsigned char*)((char*)obj + 0x1a);
        value5 = *(int*)((char*)obj + 0x14);
        BGSSaveFormBuffer_SetHeader((__int64)&locals, value5, 4, value4, BGSSaveLoadManager_GetMinorVersion(value3));
        value6 = (__int64)&locals;
        locals.sixth = obj;
        TESObjectREFR_SaveHavokData(value2, value6);
        BGSLoadGameSubBuffer_CopyBuffer(value, (__int64)&locals);
        BGSSaveGameBuffer_dtor((__int64)&locals);
    } else {
        ptr = *(__int64*)obj;
        value7 = *(int*)((char*)obj + 0x14);
        SaveGameWarning((__int64)DAT_142d38df0, ((Callback)*(__int64*)((char*)ptr + 0x1d0))(obj), value7);
    }
}
}   // namespace f4m_140d075d0

// @f4 0x140d076a0
// BGSLoadGameSubBuffer::SaveGame   bgsloadgamesubbuffer.cpp:334
namespace f4m_140d076b0 {
struct ByteBufferWriter_140d076b0 {
    void* vtable;
    char* data;
    uint32_t size;
    uint32_t position;
};

uint32_t LoadVariableSizedValueFromBuffer(const char* data, uint32_t* outLength);
void BGSSaveGameBuffer_ExpandBuffer(ByteBufferWriter_140d076b0* buffer, uint32_t newSize);
void BGSSaveGameBuffer_SaveVariableSizedValue(ByteBufferWriter_140d076b0* buffer, uint32_t length);
void BGSSaveGameBuffer_SaveDataToBuffer(ByteBufferWriter_140d076b0* buffer, const char* data, uint32_t length, uint32_t position, uint8_t flag);

void BGSLoadGameSubBuffer_SaveGame(ByteBufferWriter_140d076b0** source, ByteBufferWriter_140d076b0* buffer)
{
    const char* data = (const char*)*source;
    uint32_t length = 0;
    const char* payload = data + 1;
    uint32_t consumed = LoadVariableSizedValueFromBuffer(payload, &length);
    uint8_t tag = (uint8_t)data[0];
    payload += consumed;

    uint32_t newPosition = buffer->position + 1;
    if (newPosition > buffer->size)
        BGSSaveGameBuffer_ExpandBuffer(buffer, newPosition);
    buffer->data[buffer->position] = tag;
    buffer->position = newPosition;

    BGSSaveGameBuffer_SaveVariableSizedValue(buffer, length);

    uint32_t position = buffer->position;
    uint32_t len = length;
    BGSSaveGameBuffer_SaveDataToBuffer(buffer, payload, len, position, 1);
}
}   // namespace f4m_140d076b0

// @f4 0x140d07740
// BGSLoadGameSubBuffer::LoadGame   bgsloadgamesubbuffer.cpp:350
namespace f4m_140d07750 {
extern "C" void BGSLoadGameBuffer_LoadDataEndian(void* self, void* out, uint32_t a, uint32_t b);
extern "C" uint32_t BGSLoadGameBuffer_LoadVariableSizedValue(void* self);
extern "C" int GetVariableSizedValueSize(uint32_t value);
extern "C" void BGSSaveLoadBuffer_AllocateBuffer(void* self, uint32_t count);
extern "C" void SaveVariableSizedValueToBuffer(void* dst, uint32_t value);
extern "C" void* memcpy_f(void* dst, const void* src, size_t count);

struct Cls_140d07750 {
    uint8_t unk00[8];
    uint8_t* data;
    uint8_t unk10[0x14];
    uint32_t unk24;
};

extern "C" void BGSLoadGameSubBuffer_LoadGame(void** out, Cls_140d07750* self)
{
    uint8_t tag;
    BGSLoadGameBuffer_LoadDataEndian(self, &tag, 1, 1);
    uint32_t len = BGSLoadGameBuffer_LoadVariableSizedValue(self);
    if (len != 0) {
        uint32_t sz = static_cast<uint32_t>(GetVariableSizedValueSize(len));
        BGSSaveLoadBuffer_AllocateBuffer(out, len + 1 + sz);
        uint8_t* dst = static_cast<uint8_t*>(*out);
        *dst = tag;
        ++dst;
        SaveVariableSizedValueToBuffer(dst, len);
        memcpy_f(dst + sz, self->data + self->unk24, len);
        self->unk24 += len;
    }
}
}   // namespace f4m_140d07750

// @f4 0x140d07950
// BGSLoadGameSubBuffer::CopyBuffer   bgsloadgamesubbuffer.cpp:165
namespace f4m_140d07960 {
extern __declspec(thread) uint32_t etMemContextS;

int GetPackedUIntSize(unsigned int value);

struct Buffer_FUN_140d07960 {
    uint8_t* data;
};

struct Blob_FUN_140d07960 {
    void* unk00;
    void* bytes;
    uint32_t unk10;
    uint32_t size;
    void* unk18;
    uint8_t type;
};

struct ContextSave {
    explicit ContextSave(uint32_t value) : old(etMemContextS) { etMemContextS = value; }
    void Restore() { etMemContextS = old; }
    uint32_t old;
};

void BGSSaveLoadBuffer_AllocateBuffer(Buffer_FUN_140d07960* buffer, uint32_t size);
void SaveVariableSizedValueToBuffer(uint8_t* dest, uint32_t value);

void BGSLoadGameSubBuffer_CopyBuffer(Buffer_FUN_140d07960* buffer, Blob_FUN_140d07960* blob) {
    ContextSave context(0x58);
    uint32_t size = blob->size;
    if (size) {
        uint32_t packed = GetPackedUIntSize(size);
        BGSSaveLoadBuffer_AllocateBuffer(buffer, size + 1 + packed);
        uint8_t* p = buffer->data;
        *p = blob->type;
        ++p;
        SaveVariableSizedValueToBuffer(p, size);
        memcpy(p + packed, blob->bytes, size);
    }
    context.Restore();
}
}   // namespace f4m_140d07960

// @f4 0x140d07a00
// BGSSaveLoadQueuedSubBufferMap::BGSSaveLoadQueuedSubBufferMap   bgsloadgamesubbuffer.cpp:211
namespace f4m_140d07a10 {
// src: PC_PDB_2019 0x140d07a10 (class layout from the same build; stand-in types are named after the
// field types, their members after offsets)

extern char DAT_14378a198[];

struct BSTHashMap_TESForm_BGSLoadGameSubBuffer_BSTDefau_85e4
{
    uint8_t pad00[0xc];
    uint32_t unk0C;   // 0C
    uint32_t unk10;   // 10
    uint32_t unk14;   // 14
    void* unk18;   // 18
    uint8_t pad20[0x8];
    uint64_t unk28;   // 28
    uint8_t pad30[0xc];
    uint32_t unk3C;   // 3C
    uint32_t unk40;   // 40
    uint32_t unk44;   // 44
    void* unk48;   // 48
    uint8_t pad50[0x8];
    uint64_t unk58;   // 58
    uint8_t pad60[0xc];
    uint32_t unk6C;   // 6C
    uint32_t unk70;   // 70
    uint32_t unk74;   // 74
    void* unk78;   // 78
    uint8_t pad80[0x8];
    uint64_t unk88;   // 88
};

class BGSSaveLoadQueuedSubBufferMap
{
public:
    BGSSaveLoadQueuedSubBufferMap();

    BSTHashMap_TESForm_BGSLoadGameSubBuffer_BSTDefau_85e4 QueuedSubBuffers;   // 00 BSTHashMap<TESForm *,BGSLoadGameSubBuffer,BSTDefaultScatterTable>[144B]
};

BGSSaveLoadQueuedSubBufferMap::BGSSaveLoadQueuedSubBufferMap()
{
    QueuedSubBuffers.unk0C = 0;
    QueuedSubBuffers.unk10 = 0;
    QueuedSubBuffers.unk14 = 0;
    QueuedSubBuffers.unk18 = (void*)DAT_14378a198;
    QueuedSubBuffers.unk28 = 0;
    QueuedSubBuffers.unk3C = 0;
    QueuedSubBuffers.unk40 = 0;
    (&QueuedSubBuffers.unk44)[0] = 0;
    QueuedSubBuffers.unk48 = (void*)DAT_14378a198;
    QueuedSubBuffers.unk58 = 0;
    QueuedSubBuffers.unk6C = 0;
    QueuedSubBuffers.unk70 = 0;
    QueuedSubBuffers.unk74 = 0;
    (&QueuedSubBuffers.unk78)[0] = (void*)DAT_14378a198;
    QueuedSubBuffers.unk88 = 0;
}
}   // namespace f4m_140d07a10

// @f4 0x140d07a50
// BGSSaveLoadQueuedSubBufferMap::~BGSSaveLoadQueuedSubBufferMap   bgsloadgamesubbuffer.cpp:215
namespace f4m_140d07a60 {
class MemoryManager;
void BGSSaveLoadQueuedSubBufferMap_dtor(uint8_t *self);
class MemoryManager {
    friend void BGSSaveLoadQueuedSubBufferMap_dtor(uint8_t *self);
public:
    void Deallocate(void *, bool);
protected:
    static void UpdateInitState(char *, unsigned int *);
};

extern uint8_t DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void BSTScatterTableBase_dtor(uint8_t *);

void BGSSaveLoadQueuedSubBufferMap_dtor(uint8_t *self)
{
    struct { uint8_t *v; } w_v1;
    uint8_t *v2;
    int64_t v3;
    int v4;
    int64_t *v5;

    v2 = self + 0x14;
    v3 = 3;
    do {
        if (*(int64_t *)(v2 + 0x14) != 0) {
            v4 = *(int *)(v2 + -8);
            if (v4 != 0) {
                v5 = (int64_t *)(*(int64_t *)(v2 + 0x14) + 0x10);
                do {
                    v4 = v4 + -1;
                    if (*v5 != 0) {
                        w_v1.v = (uint8_t *)v5[-1];
                        if (DAT_1438cce00 != 2) {
                            MemoryManager::UpdateInitState((char *)(&DAT_1438cc980), (uint32_t *)&DAT_1438cce00);
                        }
                        ((MemoryManager *)((uint8_t *)&DAT_1438cc980))->Deallocate((void *)(w_v1.v), false);
                        *v5 = 0;
                    }
                    v5 = v5 + 3;
                } while (v4 != 0);
            }
        }
        else {
            *(uint32_t *)(v2 + -8) = 0;
        }
        *(uint32_t *)(v2 + -4) = *(uint32_t *)(v2 + -8);
        *(uint32_t *)v2 = *(uint32_t *)(v2 + -8);
        v3 = v3 + -1;
        v2 = v2 + 0x30;
    } while (v3 != 0);
    v4 = 2;
    v2 = self + 0x98;
    do {
        v2 = v2 + -0x30;
        BSTScatterTableBase_dtor ((uint8_t *)v2);
        v4 = v4 + -1;
    } while (v4 >= 0);
    return;
}
}   // namespace f4m_140d07a60

// @f4 0x140d07d20
// BGSSaveLoadQueuedSubBufferMap::ClearQueuedSubBuffer   bgsloadgamesubbuffer.cpp:251
namespace f4m_140d07d30 {
class TESForm;

namespace BSCRC32 {
void GenerateCRC(unsigned int&, unsigned long long, unsigned int);

inline unsigned int HashForm(TESForm* form) {
    unsigned int hash;
    GenerateCRC(hash, reinterpret_cast<unsigned long long>(form), 0);
    return hash;
}
}

extern char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

class MemoryManager {
public:
    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
    void Deallocate(void*, bool);

protected:
    static void UpdateInitState(char*, unsigned int*);
};

class BGSLoadGameSubBuffer {
public:
    char* buffer;
};

struct QueuedSubBufferEntry {
    TESForm* form;
    BGSLoadGameSubBuffer subBuffer;
    QueuedSubBufferEntry* next;
};

struct QueuedSubBufferTable {
    void Remove(QueuedSubBufferEntry* entry, QueuedSubBufferEntry* previous, BGSLoadGameSubBuffer& buffer) {
        QueuedSubBufferEntry* next = entry->next;
        buffer = entry->subBuffer;
        if (next == end) {
            if (previous)
                previous->next = end;
            entry->next = nullptr;
        } else {
            entry->next = nullptr;
            memcpy_s(entry, sizeof(*entry), next, sizeof(*next));
            next->next = nullptr;
        }
        ++freeCount;
    }

    unsigned long long reservedBase;
    unsigned int reserved;
    unsigned int capacity;
    unsigned int freeCount;
    unsigned int freeIndex;
    QueuedSubBufferEntry* end;
    unsigned long long reservedAllocator;
    QueuedSubBufferEntry* entries;
};

class BGSSaveLoadQueuedSubBufferMap {
public:
    void ClearQueuedSubBuffer(TESForm* apForm);

private:
    QueuedSubBufferTable queuedSubBuffers[3];
};

// src: PC_PDB_2019 0x140d07d30
void BGSSaveLoadQueuedSubBufferMap::ClearQueuedSubBuffer(TESForm* apForm) {
    for (size_t index = 0; index < sizeof(queuedSubBuffers) / sizeof(queuedSubBuffers[0]); ++index) {
        QueuedSubBufferTable& table = queuedSubBuffers[index];
        const unsigned int hash = BSCRC32::HashForm(apForm);
        QueuedSubBufferEntry* entries = table.entries;
        if (!entries)
            continue;

        QueuedSubBufferEntry* entry = entries + ((table.capacity - 1) & hash);
        if (!entry->next)
            continue;

        QueuedSubBufferEntry* previous = nullptr;
        do {
            if (entry->form == apForm) {
                BGSLoadGameSubBuffer buffer;
                table.Remove(entry, previous, buffer);
                MemoryManager::GetSingleton().Deallocate(buffer.buffer, false);
                break;
            }
            previous = entry;
            entry = entry->next;
        } while (entry != table.end);
    }
}
}   // namespace f4m_140d07d30

// @f4 0x140d07e40
// BGSSaveLoadQueuedSubBufferMap::LoadQueuedSubBuffers   bgsloadgamesubbuffer.cpp:326
namespace f4m_140d07e50 {
struct PendingEntry {
    void* first;
    void* second;
    void* pending;
};

struct PendingBucket {
    uint64_t unk00;
    uint32_t unk08;
    uint32_t count;
    uint32_t flushed;
    uint32_t total;
    uint64_t unk18;
    uint64_t unk20;
    PendingEntry* entries;
};

struct PendingTable {
    PendingBucket buckets[1];
};

void QueuedSubBufferLoadFunctor_op_call(int32_t* bucket, void* first, void* second);

// Flushes every pending entry in the bucket and resets its counters to the entry count.
void BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(PendingTable* table, int32_t bucket) {
    int32_t key = bucket;
    PendingBucket* slot = &table->buckets[bucket];
    PendingEntry* entry = slot->entries;
    if (entry) {
        for (uint32_t remaining = slot->count; remaining != 0;) {
            --remaining;
            if (entry->pending) {
                QueuedSubBufferLoadFunctor_op_call(&key, entry->first, entry->second);
                entry->pending = 0;
            }
            ++entry;
        }
    } else {
        slot->count = 0;
    }
    slot->flushed = slot->count;
    slot->total = slot->count;
}
}   // namespace f4m_140d07e50

// @f4 0x140d08440
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:962
namespace f4m_140d08450 {
extern char DAT_1438cc980[];          // storage of the MemoryManager singleton
extern unsigned int DAT_1438cce00;    // its init state (2 = ready)

class MemoryManager
{
public:
    static MemoryManager& GetSingleton()
    {
        if (DAT_1438cce00 != 2)
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }

    void Deallocate(void* pMemory, bool bAligned);

protected:
    static void UpdateInitState(char* pBuffer, unsigned int* pFence);
};

inline void __cdecl operator delete[](void* pMemory)
{
    MemoryManager::GetSingleton().Deallocate(pMemory, false);
}

class TESForm;
class BGSLoadGameSubBuffer
{
public:
    char* pBuffer; // name is a guess
};

namespace
{
    struct QueuedSubBufferClearFunctor
    {
        void operator()(TESForm* const&, BGSLoadGameSubBuffer value) const
        {
            operator delete[](value.pBuffer);
        }
    };
}

template <class K, class V> struct BSTScatterTableDefaultKVStorage
{
    K key;
    V value;
};

template <class K, class V, template <class, class> class S>
struct BSTScatterTableEntry : S<K, V>
{
    BSTScatterTableEntry* pNext;
};
template <class K> struct BSTScatterTableDefaultHashPolicy {};
template <class Entry>
struct BSTScatterTableHeapAllocator
{
    void Deallocate(Entry* memory) const
    {
        MemoryManager::GetSingleton().Deallocate(memory, false);
    }
};

template <class K, class V, template <class, class> class S, class Hash, class Alloc, unsigned int N>
struct BSTScatterTableTraits
{
    typedef BSTScatterTableEntry<K, V, S> entry_type;
    typedef Hash hash_policy_type;
    typedef Alloc allocator_type;
};

template <class Traits>
class BSTScatterTableKernel : public Traits, public Traits::hash_policy_type
{
public:
    unsigned int uiSize;                       // +04
    unsigned int uiFree;                       // +08
    unsigned int uiLastFree;                   // +0C
    typename Traits::entry_type* pTerminator;  // +10
};

template <class Traits>
class BSTScatterTableBase : public BSTScatterTableKernel<Traits>, public Traits::allocator_type
{
    typename Traits::entry_type* pTable;      // +20

    template <class Functor> void KillTable(Functor& aFunctor, bool abFreeMemory);
};

// src: PC_PDB_2019 0x140d08450
template <class Traits>
template <class Functor>
void BSTScatterTableBase<Traits>::KillTable(Functor& aFunctor, bool abFreeMemory)
{
    typedef typename Traits::entry_type Entry;
    Entry* entry = pTable;
    if (entry)
    {
        for (unsigned remaining = this->uiSize; remaining--; ++entry)
        {
            if (entry->pNext)
            {
                aFunctor(entry->key, entry->value);
                entry->pNext = 0;
                entry->~Entry();
            }
        }
        if (abFreeMemory)
        {
            this->Deallocate(pTable);
            this->uiSize = 0;
            pTable = 0;
        }
    }
    else
        this->uiSize = 0;
    this->uiFree = this->uiSize;
    this->uiLastFree = this->uiSize;
}

typedef BSTScatterTableEntry<TESForm*, BGSLoadGameSubBuffer, BSTScatterTableDefaultKVStorage> QueuedEntry;
typedef BSTScatterTableTraits<TESForm*, BGSLoadGameSubBuffer, BSTScatterTableDefaultKVStorage,
    BSTScatterTableDefaultHashPolicy<TESForm*>, BSTScatterTableHeapAllocator<QueuedEntry>, 8> QueuedTraits;
template void BSTScatterTableBase<QueuedTraits>::KillTable<QueuedSubBufferClearFunctor>(QueuedSubBufferClearFunctor&, bool);
}   // namespace f4m_140d08450

// @f4 0x140d08a70
// `anonymous namespace'::QueuedSubBufferClearFunctor::operator()   bgsloadgamesubbuffer.cpp:204
namespace f4m_140d08a80 {
extern MemoryManager DAT_1438cc980;  // the memory manager
extern int32_t       DAT_1438cce00;  // its initialisation state (2 = ready)

void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state); // initialise once

// A size or count passed by value (unused here).
struct Count_140d08a80
{
    size_t value;
};

struct Allocator_140d08a80
{
    void QueuedSubBufferClearFunctor_op_call(Count_140d08a80 count, void* block); // free
};

void Allocator_140d08a80::QueuedSubBufferClearFunctor_op_call(Count_140d08a80 count, void* block)
{
    if (DAT_1438cce00 != 2)
    {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    DAT_1438cc980.Deallocate(block, false);
}
}   // namespace f4m_140d08a80

// @f4 0x140d08ab0
// `anonymous namespace'::QueuedSubBufferLoadFunctor::operator()   bgsloadgamesubbuffer.cpp:270
namespace f4m_140d08ac0 {
struct BGSLoadGameSubBuffer
{
    char* pBuffer; // src: PDB 1.10.155
};

struct TESForm
{
    char pad0[0x1a];
    unsigned char cFormType; // +0x1a  // src: PDB 1.10.155
};

struct TESObjectREFR : TESForm
{
    char pad1[0xe5];
    void* spExtraList; // +0x100  // src: PDB 1.10.155
};

typedef TESObjectREFR* (__fastcall *IsReferenceFn)(TESForm* self);

extern "C" void ExtraDataList_SetSavedAnimation(void* extraList, BGSLoadGameSubBuffer* buffer);
extern "C" void ExtraDataList_SetSavedHavokData(void* extraList, BGSLoadGameSubBuffer* buffer);
extern "C" void BGSLoadGameSubBuffer_DeleteBuffer(BGSLoadGameSubBuffer* buffer);
extern "C" void* TESObjectREFR_Get3D(TESObjectREFR* self);
extern "C" void BGSLoadGameSubBuffer_LoadAnimation(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void BGSLoadGameSubBuffer_LoadCharController(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void BGSLoadGameSubBuffer_LoadHavokData(BGSLoadGameSubBuffer* self, TESForm* apForm);
extern "C" void MemoryManager_Deallocate(void* buffer, void* ptr, bool freeMem);
extern "C" void MemoryManager_UpdateInitState(void* buffer, unsigned* fence);

extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

namespace
{
struct QueuedSubBufferLoadFunctor
{
    int eType; // +0  // src: PC_PDB_2019 0x140d08ac0
    void operator()(TESForm* apForm, BGSLoadGameSubBuffer aBuffer) const; // src: PC_PDB_2019 0x140d08ac0
};
}

void QueuedSubBufferLoadFunctor::operator()(TESForm* apForm, BGSLoadGameSubBuffer aBuffer) const
{
    TESObjectREFR* reference = ((IsReferenceFn*)*(void**)apForm)[0x198 / 8](apForm);
    if (reference == nullptr)
        goto loadBuffer;

    bool has3D = TESObjectREFR_Get3D(reference) != nullptr;
    void* form65 = (reference->cFormType == 65) ? (void*)reference : nullptr;
    if (has3D)
        goto loadBuffer;

    switch (eType)
    {
    case 0: // QUEUED_SUB_BUFFER_ANIMATION
        if (form65 != nullptr)
            BGSLoadGameSubBuffer_DeleteBuffer(&aBuffer);
        else
            ExtraDataList_SetSavedAnimation(reference->spExtraList, &aBuffer);
        return;
    case 1: // QUEUED_SUB_BUFFER_CHAR_CONTROLLER
    {
        char* pBuffer = aBuffer.pBuffer;
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, pBuffer, false);
        return;
    }
    case 2: // QUEUED_SUB_BUFFER_HAVOK_DATA
        ExtraDataList_SetSavedHavokData(reference->spExtraList, &aBuffer);
        return;
    default:
        return;
    }

loadBuffer:
    switch (eType)
    {
    case 0:
        BGSLoadGameSubBuffer_LoadAnimation(&aBuffer, apForm);
        return;
    case 1:
        BGSLoadGameSubBuffer_LoadCharController(&aBuffer, apForm);
        return;
    case 2:
        BGSLoadGameSubBuffer_LoadHavokData(&aBuffer, apForm);
        return;
    default:
        return;
    }
}
}   // namespace f4m_140d08ac0

// @f4 0x142a9dad0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a9dae0 {
extern unsigned char BSPointerHandleManager_HandleManagerLock[];
void BSReadWriteLock_ctor(void*);

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a9dae0
