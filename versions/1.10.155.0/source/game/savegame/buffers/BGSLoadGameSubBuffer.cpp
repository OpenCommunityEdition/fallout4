#include "f4_common.h"
#include <string.h>
#include "MemoryManager.h"
#include <cstring>
#include "TESObjectREFR.h"
#include <stddef.h>
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"

// @f4 0x140d071b0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d071c0 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d071c0

// @f4 0x140d07200
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d07210 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d07210 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d07210 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d07210* DAT_1458cd0a0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140d07210* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_4b841932_op_call(void* context, Entry140d07210** item)
{
    EntryManager140d07210* manager = DAT_1458cd0a0;
    Entry140d07210* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d07210

// @f4 0x140d07250
// BGSLoadGameSubBuffer::BGSLoadGameSubBuffer   bgsloadgamesubbuffer.cpp:24
namespace f4m_140d07260 {
extern "C" {
void BGSLoadGameSubBuffer_CopyBuffer(void* self);
}

// BGSLoadGameSubBuffer_ctor: clear the head pointer and initialize the object.
void* BGSLoadGameSubBuffer_ctor(void* self)
{
    *(void**)self = nullptr;
    BGSLoadGameSubBuffer_CopyBuffer(self);
    return self;
}
}   // namespace f4m_140d07260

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

// @f4 0x140d07ce0
// BGSSaveLoadQueuedSubBufferMap::LoadAllQueuedSubBuffers   bgsloadgamesubbuffer.cpp:241
namespace f4m_140d07cf0 {
void BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(void*, int);

void BGSSaveLoadQueuedSubBufferMap_LoadAllQueuedSubBuffers(void* apArg1)
{
    BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(apArg1, 0);
    BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(apArg1, 1);
    BGSSaveLoadQueuedSubBufferMap_LoadQueuedSubBuffers(apArg1, 2);
}
}   // namespace f4m_140d07cf0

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

// @f4 0x140d07ee0
// <lambda_d1e87784539b67e85a01ac2c41b50127>::operator()   aiprocess.h:1380
namespace f4m_140d07ef0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d1e87784_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140d07ef0

// @f4 0x140d07f10
// <lambda_117e0635e806be436721e6534fbcec09>::operator()   aiprocess.h:1395
namespace f4m_140d07f20 {
void BSTArray_Add_2(void *object);

int lambda_117e0635_op_call(void *object) {
  BSTArray_Add_2(*reinterpret_cast<void **>(object));
  return 1;
}
}   // namespace f4m_140d07f20

// @f4 0x140d07f40
// <lambda_6440b08ea01f0152f63cbea075212d22>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d07f50 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_6440b08e_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d07f50

// @f4 0x140d07fc0
// <lambda_190d833f943c7d814c13ff2eeefdc271>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140d07fd0 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_190d833f_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140d07fd0

// @f4 0x140d08070
// <lambda_73db1553f15a2fead5dfaad87337cae0>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d08080 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_73db1553_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140d08080

// @f4 0x140d08090
// <lambda_73db1553f15a2fead5dfaad87337cae0>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d080a0 {
extern "C" {
void BSResource_EntryDB_Force(void* global, void* self);
extern void* DAT_1438ccfd8;
}

// lambda_73db1553: forward this object to the global dispatcher.
bool lambda_73db1553(void* self)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, self);
    return true;
}
}   // namespace f4m_140d080a0

// @f4 0x140d080e0
// <lambda_2c846b4e31593521d6796f9dbf55ec93>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140d080f0 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140d080f0 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140d080f0 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140d080f0* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, Entry140d080f0* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_2c846b4e_op_call(void* context, Entry140d080f0** item)
{
    EntryManager140d080f0* manager = DAT_1438ccfd0;
    Entry140d080f0* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry_2(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140d080f0

// @f4 0x140d08130
// <lambda_2c846b4e31593521d6796f9dbf55ec93>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140d08140 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_2c846b4e(ManagedObject* const& object)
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
}   // namespace f4m_140d08140

// @f4 0x140d081b0
// <lambda_0eb4a25bb9d08db7cd70e7ef8367be84>::operator()   aiprocess.h:1441
namespace f4m_140d081c0 {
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
int lambda_0eb4a25b_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140d081c0

// @f4 0x140d081f0
// <lambda_94773b21da471858a710de4a8a01c291>::operator()   aiprocess.h:1453
namespace f4m_140d08200 {
void BSTArray_Add_2(void* apObject);

int lambda_94773b21_op_call(void*** apppObject)
{
	BSTArray_Add_2(**apppObject);
	return 1;
}
}   // namespace f4m_140d08200

// @f4 0x140d08230
// <lambda_6dcb0e417669d0424da85a4d231b4438>::operator()   aiprocess.h:1441
namespace f4m_140d08240 {
struct Form_140d08240
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140d08240
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140d08240** form);

struct Functor_140d08240
{
    const uint8_t* formType;
    Collector_140d08240** collector;

    uint32_t operator()(Form_140d08240** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_6dcb0e41_op_call(Functor_140d08240* self, Form_140d08240** form)
{
    return (*self)(form);
}
}   // namespace f4m_140d08240

// @f4 0x140d082a0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:606
namespace f4m_140d082b0 {
struct ScatterTableEntry140d082b0
{
    uint64_t key;
    uint64_t value;
    ScatterTableEntry140d082b0* next;
};

struct ScatterTable140d082b0
{
    uint32_t pad00;
    uint32_t capacity;
    uint32_t free;
    uint32_t good;
    ScatterTableEntry140d082b0* sentinel;
};

// src: reasoned name (BSTScatterTable remove: finds the key in its bucket chain, hands the value out, unlinks it)
bool ScatterTable_Remove_140d082b0(ScatterTable140d082b0* table, ScatterTableEntry140d082b0* entries, uint32_t hash, const uint64_t* key, uint64_t** value)
{
    bool removed = false;
    if (entries) {
        ScatterTableEntry140d082b0* entry = &entries[hash & (table->capacity - 1)];
        if (entry->next) {
            ScatterTableEntry140d082b0* previous = 0;
            do {
                if (entry->key == *key) {
                    removed = true;
                    **value = entry->value;
                    ScatterTableEntry140d082b0* next = entry->next;
                    if (next == table->sentinel) {
                        if (previous)
                            previous->next = table->sentinel;
                        entry->next = 0;
                    } else {
                        entry->next = 0;
                        memcpy_s(entry, sizeof(*entry), next, sizeof(*entry));
                        next->next = 0;
                    }
                    ++table->free;
                } else {
                    previous = entry;
                    entry = entry->next;
                }
            } while (!removed && entry != table->sentinel);
        }
    }
    return removed;
}
}   // namespace f4m_140d082b0

// @f4 0x140d08380
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:962
namespace f4m_140d08390 {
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
}   // namespace f4m_140d08390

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

// @f4 0x140d08530
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:962
namespace f4m_140d08540 {
// One chained hash-map slot.  src: reasoned name
struct MapEntry_140d08540
{
    void* key;                      // 0x00
    uint64_t value;                 // 0x08
    MapEntry_140d08540* next;       // 0x10
};

// src: reasoned name
struct HashMap_140d08540
{
    uint32_t unk00;
    uint32_t count;                 // 0x04
    uint32_t unk08;                 // 0x08
    uint32_t unk0c;                 // 0x0c
    uint32_t unk10;
    uint32_t unk14;
    uint64_t unk18;
    MapEntry_140d08540* buckets;    // 0x20
};

// The object that receives each entry.  src: reasoned name
struct EntryOwner_140d08540;

extern uint8_t DAT_1438cc980;
extern int DAT_1438cce00;

void QueuedSubBufferLoadFunctor_op_call(EntryOwner_140d08540* owner, void* key, uint64_t value);
void MemoryManager_UpdateInitState(void* global, int* flag);
void MemoryManager_Deallocate(void* global, void* block, bool mode);

// Hands every chained entry to the owner, then frees the bucket block when asked to.
void BSTScatterTableBase_KillTable_2(HashMap_140d08540* map, EntryOwner_140d08540* owner, bool freeBuckets)
{
    MapEntry_140d08540* entry = map->buckets;
    if (entry != 0) {
        uint32_t remaining = map->count;
        if (remaining != 0) {
            do {
                --remaining;
                if (entry->next != 0) {
                    QueuedSubBufferLoadFunctor_op_call(owner, entry->key, entry->value);
                    entry->next = 0;
                }
                ++entry;
            } while (remaining != 0);
        }
        if (freeBuckets) {
            entry = map->buckets;
            if (DAT_1438cce00 != 2)
                MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
            MemoryManager_Deallocate(&DAT_1438cc980, entry, false);
            map->count = 0;
            map->buckets = 0;
        }
    } else {
        map->count = 0;
    }
    map->unk08 = map->count;
    map->unk0c = map->count;
}
}   // namespace f4m_140d08540

// @f4 0x140d085f0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:438
namespace f4m_140d08600 {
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

extern "C" ScatterTableEntry* BSTScatterTableKernel_GetNewEntry(BSTScatterTable* table, ScatterTableEntry* entries);
extern "C" void               BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

struct BSTScatterTable {
    uint32_t           flagsOrReserved;
    uint32_t           capacity;
    uint32_t           freeCount;
    uint32_t           lastFreeIndex;
    ScatterTableEntry* sentinel;

    // BSTScatterTable<uint64_t, uint64_t>::InsertEntry instantiation; exact owner unverified
    bool BSTScatterTableKernel_SetAt(
        ScatterTableEntry* entries,
        uint32_t           hash,
        const uint64_t*    key,
        const uint64_t*    value);
};

bool BSTScatterTable::BSTScatterTableKernel_SetAt(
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
                ScatterTableEntry* freeEntry = BSTScatterTableKernel_GetNewEntry(this, entries);
                if (freeEntry) {
                    uint32_t existingHash;
                    BSCRC32_GenerateCRC(&existingHash, entry->key, 0);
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
}   // namespace f4m_140d08600

// @f4 0x140d08760
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:1058
namespace f4m_140d08770 {
struct ScatterTable {
    uint64_t state;
    uint64_t count;
    uint64_t capacity;
    uint64_t flags;
    void* entries;
};

void BSTScatterTableBase_Rehash(ScatterTable* table);
void BSCRC32_GenerateCRC(uint32_t* hash, uint64_t key, uint32_t mode);
bool BSTScatterTableKernel_SetAt(ScatterTable* table, void* entries, uint32_t hash, const uint64_t* key, uint64_t value, uint64_t extra);

// Inserts a key and value into the table, growing it until the insert succeeds.
void BSTScatterTableBase_SetAtImpl(ScatterTable* table, const uint64_t* key, uint64_t value, uint64_t extra)
{
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(table, table->entries, keyHash, key, value, extra)) {
        BSTScatterTableBase_Rehash(table);
    }
}
}   // namespace f4m_140d08770

// @f4 0x140d08960
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:1024
namespace f4m_140d08970 {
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

void BSTScatterTableKernel_NoOpFunctor(Entry* entry, void** owner);
extern char DAT_1438cc980;
extern uint32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(void* heap, uint32_t* flags);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t flags);

// Releases every entry that still holds data, frees the entry storage and resets the collection.
void BSTScatterTableBase_dtor(Collection* object)
{
    Entry* entry = object->entries;
    if (entry) {
        uint32_t count = object->size;
        while (count-- != 0) {
            if (entry->data) {
                BSTScatterTableKernel_NoOpFunctor(entry, &entry->owner);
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
}   // namespace f4m_140d08970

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

// @f4 0x140d08c20
// BSTScatterTableEntry<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage>::`scalar deleting destructor'
namespace f4m_140d08c30 {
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
}   // namespace f4m_140d08c30

// @f4 0x140d08c80
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage> >::Allocate   bstscattertable.h:1665
namespace f4m_140d08c90 {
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
}   // namespace f4m_140d08c90

// @f4 0x140d08cf0
// BSTScatterTableHeapAllocator<BSTScatterTableEntry<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage> >::Deallocate   bstscattertable.h:1666
namespace f4m_140d08d00 {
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
}   // namespace f4m_140d08d00

// @f4 0x140d08d40
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:236
namespace f4m_140d08d50 {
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
    BSFixedStringIBSTCreatorIProcedureEntry* BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries);
};

// Takes a free entry: walks down from freeIndex (wrapping) to the next entry that is not in use.
BSFixedStringIBSTCreatorIProcedureEntry* BSFixedStringIBSTCreatorIProcedureEntryKernel::BSTScatterTableKernel_GetNewEntry(BSFixedStringIBSTCreatorIProcedureEntry* entries)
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
}   // namespace f4m_140d08d50

// @f4 0x140d08df0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:148
namespace f4m_140d08e00 {
// Does nothing (an empty override or callback).
void BSTScatterTableKernel_NoOpFunctor()
{
}
}   // namespace f4m_140d08e00

// @f4 0x140d08e00
// BSTScatterTableDefaultKVStorage<TESForm *,BGSLoadGameSubBuffer>::QKey   bstscattertable.h:1615
namespace f4m_140d08e10 {
void* BSTScatterTableDefaultKVStorage_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140d08e10

// @f4 0x140d08e10
// BSTScatterTableEntry<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage>::QKey   bstscattertable.h:77
namespace f4m_140d08e20 {
void* BSTScatterTableEntry_QKey(void* value)
{
    return value;
}
}   // namespace f4m_140d08e20

// @f4 0x140d08e20
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:163
namespace f4m_140d08e30 {
extern char DAT_14378a198;

class BGSProcedureRangeExecState
{
public:
    const void* BSTScatterTableKernel_QTerminatorAddr() const;
};

const void* BGSProcedureRangeExecState::BSTScatterTableKernel_QTerminatorAddr() const
{
    return &DAT_14378a198;
}
}   // namespace f4m_140d08e30

// @f4 0x140d08e30
// BSTScatterTableDefaultKVStorage<TESForm *,BGSLoadGameSubBuffer>::QValue   bstscattertable.h:1616
namespace f4m_140d08e40 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableDefaultKVStorage_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d08e40

// @f4 0x140d08e40
// BSTScatterTableEntry<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage>::QValue   bstscattertable.h:78
namespace f4m_140d08e50 {
struct UnkObject {
    uint64_t unk00;
    uint8_t unk08;
};

void* BSTScatterTableEntry_QValue(UnkObject* self) {
    return &self->unk08;
}
}   // namespace f4m_140d08e50

// @f4 0x140d08e50
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:916
namespace f4m_140d08e60 {
// src: modding community
struct MemoryManager;
// src: reasoned
extern "C" void MemoryManager_UpdateInitState(MemoryManager* manager, uint32_t* state);
// src: reasoned
extern "C" void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);
// src: reasoned
extern "C" void MemoryManager_Deallocate(MemoryManager* manager, void* ptr, bool aligned);
// src: reasoned
extern "C" void BSCRC32_GenerateCRC(uint32_t* outHash, uint64_t key, uint32_t seed);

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
extern "C" void BSTScatterTableKernel_SetAt_2(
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
                BSTScatterTableKernel_SetAt_2(this, entries, hash, entry);
            }
            ++entry;
        }
        MemoryManager_Deallocate(MemoryManager::GetSingleton(), oldEntries, false);
    }
}
}   // namespace f4m_140d08e60

// @f4 0x140d08f60
// BSTHashMapBase<BSTHashMapTraits<TESForm *,BGSLoadGameSubBuffer,BSTDefaultScatterTable<TESForm *,BGSLoadGameSubBuffer> > >::RemoveAt   bsthashmap.h:228
namespace f4m_140d08f70 {
// BSTHashMapBase_RemoveAt: hashes a pointer key and inserts (key, value) into the hash table at +0x08.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140d08f70
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
};

struct Owner_140d08f70
{
	void*           vtbl;   // 00
	Table_140d08f70 table;  // 08

	void BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value);
};
void Owner_140d08f70::BSTHashMapBase_RemoveAt(void* const& a_key, void* a_value)
{
	Table_140d08f70* t = &table;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d08f70

// @f4 0x140d08fc0
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:681
namespace f4m_140d08fd0 {
struct Arg;

// An 8-byte value passed by copy.  src: reasoned name
struct Value {
    void* data;
};

void BSTScatterTableKernel_ConditionalRemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, Value* value);

// Forwards the call, passing the fifth argument wrapped in a value by address.
void BSTScatterTableKernel_RemoveAt(Arg* a, Arg* b, Arg* c, Arg* d, void* data)
{
    Value value;
    value.data = data;
    BSTScatterTableKernel_ConditionalRemoveAt(a, b, c, d, &value);
}
}   // namespace f4m_140d08fd0

// @f4 0x140d08ff0
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:1150
namespace f4m_140d09000 {
// BSTScatterTableBase_RemoveAtImpl: hashes a pointer key and inserts (key, value) into this hash table.
// src: reasoned (shape of a BSTHashMap insert; name unknown)

void BSCRC32_GenerateCRC(uint32_t* a_out, void* a_data, uint32_t a_seed);  // hashes a pointer-sized key

struct Table_140d09000
{
	uint64_t unk00;
	uint64_t unk08;
	uint64_t unk10;
	uint64_t unk18;
	void*    entries;  // 20

	void BSTScatterTableKernel_ConditionalRemoveAt(void* a_entries, uint32_t a_hash, void* const& a_key, void* const& a_value);
	void BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value);
};

void Table_140d09000::BSTScatterTableBase_RemoveAtImpl(void* const& a_key, void* a_value)
{
	Table_140d09000* t = this;
	uint32_t hash;
	BSCRC32_GenerateCRC(&hash, a_key, 0);
	void* value = a_value;
	t->BSTScatterTableKernel_ConditionalRemoveAt(t->entries, hash, a_key, value);
}
}   // namespace f4m_140d09000

// @f4 0x140d09050
// BGSSaveGameBuffer::SaveDataToBuffer   bgssavegamebuffer.h:121
namespace f4m_140d09060 {
void BGSSaveGameBuffer_SaveDataToBuffer(char*, void*, void*, uint32_t, uint8_t);

// src: reasoned name (a short straight-line helper written out from its behaviour; its real name is not known yet).
void BGSSaveGameBuffer_SaveDataToBuffer_2(char* arg0, void* arg1, void* arg2, uint8_t arg3)
{
    uint32_t value1 = *reinterpret_cast<uint32_t*>((arg0 + 0x14));
    BGSSaveGameBuffer_SaveDataToBuffer(arg0, arg1, arg2, value1, arg3);
}
}   // namespace f4m_140d09060

// @f4 0x140d09080
// BSTScatterTableKernel<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry   bstscattertable.h:370
namespace f4m_140d09090 {
struct ScatterEntry
{
    uint64_t key;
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
extern void BSCRC32_GenerateCRC(uint32_t* result, uint64_t key, uint32_t seed);

// Inserts a copy of an entry at its hash slot; an entry from another chain sitting there is moved to a free slot.
bool BSTScatterTableKernel_SetAt_2(ScatterTable* table, ScatterEntry* entries, uint32_t hash, const ScatterEntry* source)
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
}   // namespace f4m_140d09090

// @f4 0x140d091d0
// BSTScatterTableBase<BSTScatterTableTraits<TESForm *,BGSLoadGameSubBuffer,BSTScatterTableDefaultKVStorage,BSTScatterTableDefaultHashPolicy<TESForm *>,BSTScatterTableHeapAllocator<BSTScatterTableEntry<T   bstscattertable.h:1077
namespace f4m_140d091e0 {
struct HashMap_140d091e0
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* entries;  // 20
};

void BSCRC32_GenerateCRC(uint32_t* hash, void* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(HashMap_140d091e0* map, void* entries, uint32_t hash, void** key, void** value, bool* result);
void BSTScatterTableBase_Rehash(HashMap_140d091e0* map);

void BSTScatterTableBase_SetAtImpl_2(HashMap_140d091e0* map, void** key, void** value)
{
    bool result;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, *key, 0);
    const uint32_t keyHash = hash;
    while (!BSTScatterTableKernel_SetAt(map, map->entries, keyHash, key, value, &result))
        BSTScatterTableBase_Rehash(map);
}
}   // namespace f4m_140d091e0

// @f4 0x142a9daa0
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a9dab0 {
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
}   // namespace f4m_142a9dab0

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

// @f4 0x142a9dae0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a9daf0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a9daf0

// @f4 0x142a9daf0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a9db00 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a9db00

// @f4 0x142a9db00
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a9db10 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a9db10

// @f4 0x142a9db10
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a9db20 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a9db20

// @f4 0x142a9db20
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a9db30 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142a9db30

// @f4 0x142a9db40
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a9db50 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a9db50

// @f4 0x142a9db60
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a9db70 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a9db70

// @f4 0x142a9db70
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a9db80 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a9db80

// @f4 0x142a9db90
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a9dba0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a9dba0

// @f4 0x142a9dbb0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a9dbc0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a9dbc0

// @f4 0x142a9dbd0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a9dbe0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a9dbe0

// @f4 0x142a9dbf0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a9dc00 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a9dc00

// @f4 0x142a9dc10
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a9dc20 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a737d4;
extern float DAT_145a737d8;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145a737d4 = fBS2HkScaleSC_f;
	DAT_145a737d8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a9dc20

// @f4 0x142a9dc40
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a9dc50 {
struct Vector3
{
    float x;
    float y;
    float z;
};

extern float fHk2BSScaleSC;
extern Vector3 vHk2BSScaleSC_f;

void bhkConvert_init_vHk2BSScaleSC()
{
    const float value = fHk2BSScaleSC;
    vHk2BSScaleSC_f.x = value;
    vHk2BSScaleSC_f.y = value;
    vHk2BSScaleSC_f.z = value;
}
}   // namespace f4m_142a9dc50

// @f4 0x142bd8a50
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bd8a60 {
// A handle-referenced object: the low 10 bits of refCount are the reference count; slot 1 deletes it.
struct HandleRefObject {
    virtual void Slot0();
    virtual void DeleteThis();
    long refCount;  // 08
};

// One entry of the global handle table.
struct HandleEntry {
    HandleRefObject* object;  // 00
    uint64_t data;            // 08
};

// The handle table: 0x200000 entries ending at 0x1458cd038.
extern HandleEntry DAT_1438cd038[0x200000];

// At exit: release every entry of the handle table, last to first.
void destroy_HandleEntries()
{
    int32_t i = 0x200000 - 1;
    HandleEntry* entry = DAT_1438cd038 + 0x200000;
    for (; i >= 0; --i)
    {
        --entry;
        HandleRefObject* object = entry->object;
        if (object != NULL && (_InterlockedDecrement(&object->refCount) & 0x3ff) == 0)
        {
            object->DeleteThis();
        }
    }
}
}   // namespace f4m_142bd8a60

// @f4 0x142bd8ab0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bd8ac0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bd8ac0

// @f4 0x142bd8ac0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bd8ad0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bd8ad0

// @f4 0x142bd8ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bd8ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bd8ae0

// @f4 0x142bd8ae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bd8af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bd8af0
