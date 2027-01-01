#include "f4_common.h"
#include "NiPoint3.h"
#include "BSTArray.h"
#include <stdint.h>
#include <new>
#include "BaseFormComponent.h"
#include "TESForm.h"
#include "IKeywordFormBase.h"
#include <intrin.h>
#include "BSSimpleList.h"
#include <type_traits>
#include "BSTArray_inst.h"
#include "MemoryManager.h"
#include "BSScrapArray.h"
#include "BSSpinLock.h"
#include <string.h>
#include "Setting.h"
#include <atomic>

// @f4 0x140330b50
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140330b60 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_3917b636_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140330b60

// @f4 0x140330ba0
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140330bb0 {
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
}   // namespace f4m_140330bb0

// @f4 0x140330c10
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_140330c20 {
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
}   // namespace f4m_140330c20

// @f4 0x140330c70
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_140330c80 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_140330c80;

class Checker_140330c80 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_140330c80* a_item);  // 20
};

struct Callback_140330c80 {
    bool*              result;   // 00
    Checker_140330c80* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_140330c80* a_item);
};

uint32_t Callback_140330c80::lambda_8070c6ed_op_call(void* a_key, Item_140330c80* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_140330c80

// @f4 0x140330cb0
// GetComponentsARMO   tesobjectarmo.cpp:56
namespace f4m_140330cc0 {
// The list of attach points an item offers for modifications.
class AttachParentArray : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18;
};
}}

class TESBoundObject : public TESForm
{
public:
    uint64_t unk20, unk28;
    BGSMod::Template::Items objectTemplate;   // 0x30
    uint64_t unk50, unk58, unk60;
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESRaceForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    uint64_t unk08, unk10, unk18, unk20, unk28, unk30, unk38, unk40;
    uint64_t unk48, unk50, unk58, unk60, unk68, unk70, unk78, unk80;
    uint64_t unk88, unk90, unk98, unkA0, unkA8, unkB0, unkB8, unkC0;
    uint64_t unkC8, unkD0, unkD8, unkE0, unkE8, unkF0, unkF8, unk100;
};

class BGSEquipType : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    uint64_t unk10, unk18;
};

class TESDescription : public BaseFormComponent
{
public:
    uint64_t unk08, unk10;
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    uint64_t unk08;
};

// The first part of the class: up to the components this function returns.
class TESObjectARMO :
    public TESBoundObject,
    public TESFullName,
    public TESRaceForm,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public TESBipedModelForm,
    public BGSEquipType,
    public BGSBipedObjectForm,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    uint64_t unk250, unk258, unk260, unk268, unk270, unk278, unk280, unk288;
    uint64_t unk290, unk298, unk2A0, unk2A8, unk2B0, unk2B8, unk2C0;
    AttachParentArray attachParents;   // 0x2c8
};

enum COMPONENT_ID
{
    COMPONENT_ID_APPA = 0x41505041,   // the attach parent points
    COMPONENT_ID_OBJT = 0x544a424f,   // the object template
    COMPONENT_ID_CINR = 0x524e4943,   // the instance naming rules
    COMPONENT_ID_CKWD = 0x44574b43,   // the keywords
};

// src: reasoned name (the callback table holds one such function per form type; its sibling for furniture is GetComponentsFURN).
// Returns the component with the given id of a piece of armor, or null.
BaseFormComponent* GetComponentsARMO(TESForm* form, unsigned int componentID)
{
    TESObjectARMO* const item = static_cast<TESObjectARMO*>(form);
    if (componentID == COMPONENT_ID_APPA)
        return &item->attachParents;
    if (componentID == COMPONENT_ID_OBJT)
        return &item->objectTemplate;
    if (componentID == COMPONENT_ID_CINR)
        return static_cast<BGSInstanceNamingRulesForm*>(item);
    if (componentID == COMPONENT_ID_CKWD)
        return static_cast<BGSKeywordForm*>(item);
    return 0;
}
}   // namespace f4m_140330cc0

// @f4 0x140330d50
// TESObjectARMO::InstanceData::~InstanceData   tesobjectarmo.cpp:549
namespace f4m_140330d60 {
extern uint64_t (*DAT_142c7b7b0)();
class DispatchInterface140330d60_1f {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual void ReservedSlot4() = 0;
    virtual void ReservedSlot5() = 0;
    virtual void ReservedSlot6() = 0;
    virtual void ReservedSlot7() = 0;
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140330d60_28 {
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
    virtual uint64_t Invoke() = 0;
};
class DispatchInterface140330d60_31 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual uint64_t Invoke() = 0;
};
uint64_t BGSTypedFormValuePair_Clear(uint64_t);
uint64_t TBO_InstanceData_dtor(uint64_t);

extern unsigned char DAT_142c7b788[];

uint64_t TESObjectARMO_InstanceData_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7b788);
    DAT_142c7b7b0();
    reinterpret_cast<DispatchInterface140330d60_1f*>(arg1)->Invoke();
    reinterpret_cast<DispatchInterface140330d60_28*>(arg1)->Invoke();
    reinterpret_cast<DispatchInterface140330d60_31*>(arg1)->Invoke();
    BGSTypedFormValuePair_Clear(arg1 + 0x30);
    BGSTypedFormValuePair_Clear(arg1 + 0x38);
    return TBO_InstanceData_dtor(arg1);
}
}   // namespace f4m_140330d60

// @f4 0x140330db0
// TESObjectARMO::InstanceData::operator=   tesobjectarmo.cpp:571
namespace f4m_140330dc0 {
// generated by the f4d team's rule-based decompiler (v46), checked and named by kylechoidev

struct Object_140330dc0;
struct Object2_140330dc0;
struct Object3_140330dc0;
struct Object4_140330dc0;
struct Object5_140330dc0;
struct Object6_140330dc0;
struct Object7_140330dc0;
struct Object8_140330dc0;
struct Object9_140330dc0;
struct Object10_140330dc0;

struct Object_140330dc0
{
    uint8_t pad0[0x10];
    Object5_140330dc0* m10; // +0x10
    Object8_140330dc0* m18; // +0x18
    void* m20; // +0x20
    Object3_140330dc0* m28; // +0x28
    void* m30; // +0x30
    void* m38; // +0x38
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    unsigned short m54; // +0x54
    unsigned short m56; // +0x56
};

struct Object2_140330dc0
{
    uint8_t pad0[0x10];
    Object7_140330dc0* m10; // +0x10
    Object9_140330dc0* m18; // +0x18
    Object10_140330dc0* m20; // +0x20
    Object4_140330dc0* m28; // +0x28
    unsigned char m30; // +0x30
    uint8_t pad31[0x7];
    unsigned char m38; // +0x38
    uint8_t pad39[0x7];
    int m40; // +0x40
    uint8_t pad44[0x4];
    int m48; // +0x48
    int m4c; // +0x4c
    int m50; // +0x50
    unsigned short m54; // +0x54
    unsigned short m56; // +0x56
};

struct Object3_140330dc0
{
    uint8_t pad0[0x18];
    int m18; // +0x18
};

struct Object4_140330dc0
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(void*);
};

struct Object5_140330dc0
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
};

struct Object6_140330dc0
{
    uint8_t pad0[0x10];
    unsigned char m10; // +0x10
};

struct Object7_140330dc0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object8_140330dc0
{
    uint8_t pad0[0x10];
    unsigned int m10; // +0x10
};

struct Object9_140330dc0
{
    void* m0; // +0x0
    uint8_t pad8[0x8];
    int m10; // +0x10
};

struct Object10_140330dc0
{
    virtual void* vf0(int);
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6(void*);
};

extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void* BGSBlockBashData_ctor(Object6_140330dc0*);
void* BGSKeywordForm_ctor(Object6_140330dc0*);
void* BGSTypedFormValuePair_Copy(void*, void*);
void* BGSTypedFormValuePair_Clear(void*, void*);
void* BSTArray_CopyTo(void*, void*);
void* BSTArray_CopyTo_2(void*, void*);
Object6_140330dc0* MemoryManager_Allocate(void*, int, int, int);
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* BSTArrayBase_ctor(void*);
void* BSTArrayBase_dtor(void*);
void* BSTArrayHeapAllocator_ctor(Object6_140330dc0*);
void* BSTArrayHeapAllocator_Deallocate(void*);
void* BSTArrayHeapAllocator_dtor(void*);

// TESObjectARMO::InstanceData::operator= in the 2019 PC symbols; placeholder name kept (unspellable name (lambda/anonymous/operator): TESObjectARMO::InstanceData::operator=)
void* TESObjectARMO_InstanceData_op_assign(Object2_140330dc0* apArg1, Object_140330dc0* apArg2)
{
    apArg1->m40 = apArg2->m40;
    apArg1->m48 = apArg2->m48;
    apArg1->m4c = apArg2->m4c;
    apArg1->m54 = apArg2->m54;
    apArg1->m56 = apArg2->m56;
    apArg1->m50 = apArg2->m50;
    if (apArg2->m28 != 0 && apArg2->m28->m18 != 0)
    {
        if (apArg1->m28 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Object6_140330dc0* result2 = (Object6_140330dc0*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x20, 0, 0));
            void* value4;
            if (result2 != 0)
            {
                void* result3 = BGSKeywordForm_ctor(result2);
                value4 = result3;
            }
            else
            {
                value4 = 0;
            }
            apArg1->m28 = (Object4_140330dc0*)value4;
        }
        apArg1->m28->vf6(apArg2->m28);
    }
    else
    {
        if (apArg1->m28 != 0)
        {
            apArg1->m28->vf0(1);
        }
        apArg1->m28 = 0;
    }
    if (apArg2->m10 != 0 && apArg2->m10->m10 > 0)
    {
        if (apArg1->m10 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Object6_140330dc0* result7 = (Object6_140330dc0*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x18, 0, 0));
            Object6_140330dc0* value12;
            if (result7 != 0)
            {
                BSTArrayHeapAllocator_ctor(result7);
                BSTArrayBase_ctor(&result7->m10);
                value12 = result7;
            }
            else
            {
                value12 = 0;
            }
            apArg1->m10 = (Object7_140330dc0*)value12;
        }
        BSTArray_CopyTo_2(apArg2->m10, apArg1->m10);
    }
    else
    {
        void* value21 = apArg1->m10;
        if (apArg1->m10 != 0)
        {
            Object7_140330dc0* value16 = apArg1->m10;
            if (apArg1->m10->m0 != 0)
            {
                Object7_140330dc0* value14 = apArg1->m10;
                BSTArrayHeapAllocator_Deallocate(apArg1->m10);
                value14->m10 = 0;
                value16 = value14;
            }
            BSTArrayBase_dtor(&value16->m10);
            BSTArrayHeapAllocator_dtor(value16);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value16, 0);
            value21 = value16;
        }
        apArg1->m10 = 0;
    }
    if (apArg2->m18 != 0 && apArg2->m18->m10 > 0)
    {
        if (apArg1->m18 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Object6_140330dc0* result17 = (Object6_140330dc0*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x18, 0, 0));
            Object6_140330dc0* value27;
            if (result17 != 0)
            {
                BSTArrayHeapAllocator_ctor(result17);
                BSTArrayBase_ctor(&result17->m10);
                value27 = result17;
            }
            else
            {
                value27 = 0;
            }
            apArg1->m18 = (Object9_140330dc0*)value27;
        }
        BSTArray_CopyTo(apArg2->m18, apArg1->m18);
    }
    else
    {
        void* value36 = apArg1->m18;
        if (apArg1->m18 != 0)
        {
            Object9_140330dc0* value31 = apArg1->m18;
            if (apArg1->m18->m0 != 0)
            {
                Object9_140330dc0* value29 = apArg1->m18;
                BSTArrayHeapAllocator_Deallocate(apArg1->m18);
                value29->m10 = 0;
                value31 = value29;
            }
            BSTArrayBase_dtor(&value31->m10);
            BSTArrayHeapAllocator_dtor(value31);
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            MemoryManager_Deallocate(DAT_1438cc980, value31, 0);
            value36 = value31;
        }
        apArg1->m18 = 0;
    }
    if (apArg2->m20 != 0)
    {
        void* value41 = 0;
        if (apArg1->m20 == 0)
        {
            if (DAT_1438cce00 != 2)
            {
                MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
            }
            Object6_140330dc0* result27 = (Object6_140330dc0*)(MemoryManager_Allocate(DAT_1438cc980, 0 + 0x18, 0, 0));
            void* value40 = 0;
            if (result27 != 0)
            {
                void* result28 = BGSBlockBashData_ctor(result27);
                value40 = result28;
            }
            apArg1->m20 = (Object10_140330dc0*)value40;
            value41 = value40;
        }
        apArg1->m20->vf6(apArg2->m20);
    }
    else
    {
        if (apArg1->m20 != 0)
        {
            apArg1->m20->vf0(1);
        }
        apArg1->m20 = 0;
    }
    if (apArg2->m30 != 0)
    {
        BGSTypedFormValuePair_Copy(&apArg1->m30, apArg2->m30);
    }
    else
    {
        BGSTypedFormValuePair_Clear(&apArg1->m30, apArg2->m30);
    }
    if (apArg2->m38 != 0)
    {
        BGSTypedFormValuePair_Copy(&apArg1->m38, apArg2->m38);
        return apArg1;
    }
    BGSTypedFormValuePair_Clear(&apArg1->m38, apArg2->m38);
    return apArg1;
}
}   // namespace f4m_140330dc0

// @f4 0x140331100
// TESObjectARMO::InstanceData::Clear   tesobjectarmo.cpp:555
namespace f4m_140331110 {
extern "C" void BGSTypedFormValuePair_Clear(void* p);

struct VT140331110 {
    void* s0; void* s1; void (*s2)(void* self); void* s3;
    void* s4; void (*s5)(void* self); void* s6; void* s7;
    void (*s8)(void* self); void* s9; void* s10;
    void (*s11)(void* self);
};

struct Self140331110 {
    VT140331110* vt;
    void* f08; void* f10; void* f18; void* f20; void* f28;
    void* f30; void* f38;
};

void TESObjectARMO_InstanceData_Clear(Self140331110* self)
{
    self->vt->s5(self);
    self->vt->s8(self);
    self->vt->s11(self);
    self->vt->s2(self);
    BGSTypedFormValuePair_Clear(&self->f30);
    BGSTypedFormValuePair_Clear(&self->f38);
}
}   // namespace f4m_140331110

// @f4 0x140331150
// TESObjectARMO::InstanceData::Load   tesobjectarmo.cpp:672
namespace f4m_140331160 {
// The stream the serialized bytes are read from.  src: reasoned name
struct Stream
{
    uint8_t  pad000[0x2b0];
    uint16_t field2b0;   // +0x2b0
};

// The object receiving the eight bytes.  The first four are shared with other
// threads and are read through volatile accesses.  src: reasoned name
struct Object
{
    uint8_t pad000[0x50];
    uint8_t field50;   // +0x50
    uint8_t field51;   // +0x51
    uint8_t field52;   // +0x52
    uint8_t field53;   // +0x53
    volatile uint8_t field54;   // +0x54
    volatile uint8_t field55;   // +0x55
    volatile uint8_t field56;   // +0x56
    volatile uint8_t field57;   // +0x57
};

// The local read buffer, its cursor and a trailing word.  src: reasoned name
struct Reader
{
    uint8_t  buffer[0x58];   // +0x00
    uint8_t* cursor;         // +0x58
    uint16_t field;          // +0x60
};

extern "C" void TESFile_GetChunkData(Stream* stream, uint8_t* buffer, uint32_t size);

// Reads the serialized bytes into the object.  src: reasoned name
void TESObjectARMO_InstanceData_Load(Object* self, Stream* stream)
{
    Reader reader;
    reader.field = 0;
    reader.cursor = reader.buffer;
    TESFile_GetChunkData(stream, reader.buffer, 0x58);

    self->field54 = *reader.cursor++;
    self->field55 = *reader.cursor++;
    self->field56 = *reader.cursor++;
    self->field57 = *reader.cursor++;

    if (stream->field2b0 >= 0x63)
    {
        self->field50 = *reader.cursor++;
        self->field51 = *reader.cursor++;
        self->field52 = *reader.cursor++;
        self->field53 = *reader.cursor++;
    }
}
}   // namespace f4m_140331160

// @f4 0x140331220
// TESObjectARMO::InstanceData::GetKeywordData   tesobjectarmo.cpp:693
namespace f4m_140331230 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

void* TESObjectARMO_InstanceData_GetKeywordData(UnkObject* self) {
    return self->unk28;
}
}   // namespace f4m_140331230

// @f4 0x140331230
// TESObjectARMO::InstanceData::CreateKeywordData   tesobjectarmo.cpp:699
namespace f4m_140331240 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, bool flag);
extern "C" void* BGSKeywordForm_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140331240_Struct {
    void* vtable;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    void* unk28;
};

extern "C" void TESObjectARMO_InstanceData_CreateKeywordData(FUN_140331240_Struct* self)
{
    void** vtbl = reinterpret_cast<void**>(self->vtable);
    typedef void (*VFunc)(void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[2]);
    func(self);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x20, 0, false);
    if (mem != nullptr) {
        self->unk28 = BGSKeywordForm_ctor(mem);
    } else {
        self->unk28 = nullptr;
    }
}
}   // namespace f4m_140331240

// @f4 0x1403312a0
// TESObjectARMO::InstanceData::DeleteKeywordData   tesobjectarmo.cpp:706
namespace f4m_1403312b0 {
struct RefObject_1403312b0 {
    virtual void unk00(int flags) = 0;
};

struct Container_1403312b0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    RefObject_1403312b0* ref;
};

void TESObjectARMO_InstanceData_DeleteKeywordData(Container_1403312b0* container) {
    if (container->ref)
        container->ref->unk00(1);
    container->ref = 0;
}
}   // namespace f4m_1403312b0

// @f4 0x1403312d0
// TESObjectARMO::InstanceData::GetBlockBashData   tesobjectarmo.cpp:714
namespace f4m_1403312e0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* TESObjectARMO_InstanceData_GetBlockBashData(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_1403312e0

// @f4 0x1403312e0
// TESObjectARMO::InstanceData::CreateBlockBashData   tesobjectarmo.cpp:720
namespace f4m_1403312f0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void* BGSBlockBashData_ctor(void* ptr);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1403312f0 {
    void* vtable;
    uint8_t unk08[0x18];
    void* ptr20;
};

extern "C" void TESObjectARMO_InstanceData_CreateBlockBashData(Cls_1403312f0* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*Fn28)(Cls_1403312f0*);
    reinterpret_cast<Fn28>(vtbl[5])(self);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
    if (mem != nullptr) {
        self->ptr20 = BGSBlockBashData_ctor(mem);
    } else {
        self->ptr20 = nullptr;
    }
}
}   // namespace f4m_1403312f0

// @f4 0x140331350
// TESObjectARMO::InstanceData::DeleteBlockBashData   tesobjectarmo.cpp:727
namespace f4m_140331360 {
class ArmorInstanceExtra {
public:
  virtual ~ArmorInstanceExtra();
};
// src: RTTI for TESObjectARMO::InstanceData, reasoned owned extra-data cleanup.
void ClearArmorInstanceExtra(void *instance) {
  ArmorInstanceExtra **extra = reinterpret_cast<ArmorInstanceExtra **>(
      static_cast<uint8_t *>(instance) + 0x20);
  if (*extra)
    delete *extra;
  *extra = 0;
}
}   // namespace f4m_140331360

// @f4 0x140331380
// TESObjectARMO::InstanceData::GetEnchantmentArray   tesobjectarmo.cpp:735
namespace f4m_140331390 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* TESObjectARMO_InstanceData_GetEnchantmentArray(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140331390

// @f4 0x140331390
// TESObjectARMO::InstanceData::CreateEnchantmentArray   tesobjectarmo.cpp:741
namespace f4m_1403313a0 {
extern "C" void* MemoryManager_Allocate(void* self, uint64_t size, uint32_t align, uint8_t flag);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct FUN_1403313a0_Struct {
    void* vtable;
    uint64_t unk08;
    void* unk10;
};

extern "C" void TESObjectARMO_InstanceData_CreateEnchantmentArray(FUN_1403313a0_Struct* self)
{
    void** vtbl = *reinterpret_cast<void***>(self);
    typedef void (*VFunc)(void*);
    VFunc func = reinterpret_cast<VFunc>(vtbl[8]);
    func(self);

    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->unk10 = mem;
    } else {
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_1403313a0

// @f4 0x140331420
// TESObjectARMO::InstanceData::DeleteEnchantmentArray   tesobjectarmo.cpp:748
namespace f4m_140331430 {
extern "C" void BSTArrayHeapAllocator_Deallocate(BSTArrayHeapAllocator* self);
extern "C" void BSTArrayBase_dtor(void* self);
extern "C" void BSTArrayHeapAllocator_dtor(void* self);
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void MemoryManager_Deallocate(void* self, void* ptr, bool flag);
extern "C" uint32_t DAT_1438cce00;
extern "C" uint8_t DAT_1438cc980;

struct FUN_140331430_Struct {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

struct FUN_140331430_Alloc {
    void* data;
    uint32_t capacity;
    uint32_t pad0c;
    uint32_t unk10;
};

extern "C" void TESObjectARMO_InstanceData_DeleteEnchantmentArray(FUN_140331430_Struct* self)
{
    FUN_140331430_Alloc* alloc = reinterpret_cast<FUN_140331430_Alloc*>(self->unk10);
    if (alloc != nullptr) {
        if (alloc->data != nullptr) {
            BSTArrayHeapAllocator_Deallocate(reinterpret_cast<BSTArrayHeapAllocator*>(alloc));
            alloc->unk10 = 0;
        }
        BSTArrayBase_dtor(reinterpret_cast<uint8_t*>(alloc) + 0x10);
        BSTArrayHeapAllocator_dtor(alloc);
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(&DAT_1438cc980, alloc, false);
        self->unk10 = nullptr;
    } else {
        self->unk10 = nullptr;
    }
}
}   // namespace f4m_140331430

// @f4 0x1403314c0
// TESObjectARMO::InstanceData::GetMaterialSwapArray   tesobjectarmo.cpp:756
namespace f4m_1403314d0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    void* unk18;
};

void* TESObjectARMO_InstanceData_GetMaterialSwapArray(UnkObject* self) {
    return self->unk18;
}
}   // namespace f4m_1403314d0

// @f4 0x1403314d0
// TESObjectARMO::InstanceData::CreateMaterialSwapArray   tesobjectarmo.cpp:762
namespace f4m_1403314e0 {
extern "C" void MemoryManager_UpdateInitState(void* a, void* b);
extern "C" void* MemoryManager_Allocate(void* self, uint32_t size, uint32_t a, uint32_t b);
extern "C" void BSTArrayHeapAllocator_ctor(void* self);
extern "C" void BSTArrayBase_ctor(void* self);
extern "C" uint32_t DAT_1438cce00;
extern "C" void* DAT_1438cc980;

struct Cls_1403314e0 {
    void* vtable;
    uint8_t unk08[0x10];
    void* ptr18;
};

extern "C" void TESObjectARMO_InstanceData_CreateMaterialSwapArray(Cls_1403314e0* self)
{
    void** vt = *reinterpret_cast<void***>(self);
    typedef void (*Fn)(Cls_1403314e0*);
    reinterpret_cast<Fn>(vt[0x58 / 8])(self);
    if (DAT_1438cce00 != 2U) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* mem = MemoryManager_Allocate(&DAT_1438cc980, 0x18, 0, 0);
    if (mem != nullptr) {
        BSTArrayHeapAllocator_ctor(mem);
        BSTArrayBase_ctor(reinterpret_cast<uint8_t*>(mem) + 0x10);
        self->ptr18 = mem;
    } else {
        self->ptr18 = nullptr;
    }
}
}   // namespace f4m_1403314e0

// @f4 0x140331560
// TESObjectARMO::InstanceData::DeleteMaterialSwapArray   tesobjectarmo.cpp:769
namespace f4m_140331570 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_dtor(void*);

class BSTPointerArray : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
};

struct Holder {
    uint8_t pad0[0x18];
    BSTPointerArray* array;
};

void TESObjectARMO_InstanceData_DeleteMaterialSwapArray(Holder* obj)
{
    BSTPointerArray* arr = obj->array;
    if (arr != nullptr)
    {
        if (arr->data != nullptr)
        {
            arr->Deallocate();
            arr->size = 0;
        }
        BSTArrayBase_dtor((uint8_t*)arr + 0x10);
        BSTArrayHeapAllocator_dtor(arr);
        if (DAT_1438cce00 != 2)
        {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, arr, 0);
        obj->array = nullptr;
    }
    else
    {
        obj->array = nullptr;
    }
}
}   // namespace f4m_140331570

// @f4 0x140331600
// TESObjectARMO::InstanceData::GetWeight   tesobjectarmo.cpp:777
namespace f4m_140331610 {
// Owner of a float at 0x40; the class is not identified yet.
class Unknown140331610 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    float unk40;

    float TESObjectARMO_InstanceData_GetWeight() const;
};

// Returns the float stored at 0x40.
float Unknown140331610::TESObjectARMO_InstanceData_GetWeight() const
{
    return unk40;
}
}   // namespace f4m_140331610

// @f4 0x140331610
// TESObjectARMO::InstanceData::GetValue   tesobjectarmo.cpp:784
namespace f4m_140331620 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140331620 {
    uint8_t unknown0[72];
    int value;
};

// Reads the value through argument 1.
int TESObjectARMO_InstanceData_GetValue(Owner_140331620* p) { return p->value; }
}   // namespace f4m_140331620

// @f4 0x140331620
// TESObjectARMO::InstanceData::GetHealth   tesobjectarmo.cpp:791
namespace f4m_140331630 {
// Stand-in for the pointed-to type until include/ defines it.
struct Owner_140331630 {
    uint8_t unknown0[76];
    int value;
};

// Reads the value through argument 1.
int TESObjectARMO_InstanceData_GetHealth(Owner_140331630* p) { return p->value; }
}   // namespace f4m_140331630

// @f4 0x140331630
// TESObjectARMO::InstanceData::GetColorRemappingIndex   tesobjectarmo.cpp:798
namespace f4m_140331640 {
// Owner of a float at 0x44; the class is not identified yet.
class Unknown140331640 {
public:
    void* unk00;
    void* unk08;
    void* unk10;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    int unk40;
    float unk44;

    float TESObjectARMO_InstanceData_GetColorRemappingIndex() const;
};

// Returns the float stored at 0x44.
float Unknown140331640::TESObjectARMO_InstanceData_GetColorRemappingIndex() const
{
    return unk44;
}
}   // namespace f4m_140331640

// @f4 0x140331640
// TESObjectARMO::CreateInstanceData   tesobjectarmo.cpp:806
namespace f4m_140331650 {
extern unsigned int DAT_1438cce00;
extern char DAT_1438cc980[];

class MemoryManager {
protected:
    static void UpdateInitState(char* apBuffer, unsigned int* apInitFence);
public:
    void* Allocate(size_t aSize, unsigned int aAlignment, bool abAligned);

    static MemoryManager& GetSingleton() {
        if (DAT_1438cce00 != 2) {
            UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        return *reinterpret_cast<MemoryManager*>(DAT_1438cc980);
    }
};

struct BSIntrusiveRefCounted {
    uint32_t uiRefCount;
    BSIntrusiveRefCounted() : uiRefCount(0) {}
};

class TBO_InstanceData : public BSIntrusiveRefCounted {
public:
    virtual ~TBO_InstanceData();
};

class TESObjectARMO {
public:
    struct InstanceData : public TBO_InstanceData {
        void* pEnchantments;
        void* pMaterialSwaps;
        void* pBlockMaterial;
        void* pKeywords;
        void* pDamageTypes;
        void* pActorValues;
        float fWeight;
        float fMaxHealth;
        uint32_t uiValue;
        uint32_t uiHealth;
        uint32_t uiArmorRating;
        uint32_t uiColorRemappingIndex;

        InstanceData()
            : pEnchantments(0)
            , pMaterialSwaps(0)
            , pBlockMaterial(0)
            , pKeywords(0)
            , pDamageTypes(0)
            , pActorValues(0)
            , fWeight(0.0f)
            , fMaxHealth(3.402823466e+38f)
            , uiValue(0)
            , uiHealth(0)
            , uiArmorRating(0)
            , uiColorRemappingIndex(0)
        {}

        const InstanceData& operator=(const InstanceData& arRhs);

        static void* operator new(size_t aSize) {
            return MemoryManager::GetSingleton().Allocate(aSize, 0, false);
        }
    };

    virtual TBO_InstanceData* CreateInstanceData(const TBO_InstanceData* apCopyFrom) const;

    uint8_t pad008[0x248];
    InstanceData data;
};

// src: PC_PDB_2019 0x140331650
TBO_InstanceData* TESObjectARMO::CreateInstanceData(const TBO_InstanceData* apCopyFrom) const {
    InstanceData* pNewData = new InstanceData();
    if (apCopyFrom) {
        *pNewData = *static_cast<const InstanceData*>(apCopyFrom);
    } else {
        *pNewData = data;
    }
    return pNewData;
}
}   // namespace f4m_140331650

// @f4 0x140331940
// TESObjectARMO::~TESObjectARMO   tesobjectarmo.cpp:89
namespace f4m_140331950 {
// TESObjectARMO::~TESObjectARMO  // src: PDB 1.10.155
// Restores each base subobject's vftable, releases owned arrays, then destroys the bases in reverse order.

extern void BGSAttachParentArray_dtor(void* self);   // BGSAttachParentArray::~BGSAttachParentArray
extern void BGSBipedObjectForm_dtor(void* self);   // BGSBipedObjectForm::~BGSBipedObjectForm
extern void BGSDestructibleObjectForm_dtor(void* self);   // BGSDestructibleObjectForm::~BGSDestructibleObjectForm
extern void BGSKeywordForm_dtor(void* self);   // BGSKeywordForm::~BGSKeywordForm
extern void BGSPickupPutdownSounds_dtor(void* self);   // BGSPickupPutdownSounds::~BGSPickupPutdownSounds
extern void TESBipedModelForm_dtor(void* self);   // TESBipedModelForm::~TESBipedModelForm
extern void BGSTypedFormValuePair_Clear(void* self);   // BGSTypedFormValuePair::Clear
extern void TBO_InstanceData_dtor(void* self);   // TBO_InstanceData::~TBO_InstanceData
extern void TESBoundObject_dtor(void* self);   // TESBoundObject::~TESBoundObject
extern void TESObjectARMO_ClearData(void* self);   // TESObjectARMO::ClearData
extern void BSTArrayBase_dtor(void* self);   // BSTArrayBase::~BSTArrayBase
extern void BSTArrayHeapAllocator_dtor(void* self);   // BSTArrayHeapAllocator::~BSTArrayHeapAllocator
extern void BSFixedStringCS_dtor(void* self);   // BSFixedStringCS::~BSFixedStringCS

extern const unsigned __int64 DAT_142c7b7b0; // InstanceData::DeleteBlockBashData
extern const unsigned char DAT_142c7b788[];  // InstanceData vftable
extern const unsigned char DAT_142c7b828[];  // TESBoundObject vftable
extern const unsigned char DAT_142c4bf38[];  // BaseFormComponent vftable
extern const unsigned char DAT_142c7bb68[];  // TESFullName vftable
extern const unsigned char DAT_142c7bbb8[];  // TESRaceForm vftable
extern const unsigned char DAT_142c7bc08[];  // TESEnchantableForm vftable
extern const unsigned char DAT_142c7bc58[];  // BGSDestructibleObjectForm vftable
extern const unsigned char DAT_142c7bc98[];  // BGSPickupPutdownSounds vftable
extern const unsigned char DAT_142c7bcd8[];  // TESBipedModelForm vftable
extern const unsigned char DAT_142c7bd18[];  // BGSEquipType vftable
extern const unsigned char DAT_142c7bd68[];  // BGSBipedObjectForm vftable
extern const unsigned char DAT_142c7bdb8[];  // BGSBlockBashData vftable
extern const unsigned char DAT_142c7bdf8[];  // BGSKeywordForm::BaseFormComponent vftable
extern const unsigned char DAT_142c7be40[];  // BGSKeywordForm::IKeywordFormBase vftable
extern const unsigned char DAT_142c7be68[];  // TESDescription vftable
extern const unsigned char DAT_142c7bea8[];  // BGSInstanceNamingRulesForm vftable

struct VftHolder {
    void* vftable;
};

struct BSFixedStringData {
    void* data;
};

struct InstanceData {
    void* vftable;               // 0x00
    char pad008[0x28];           // 0x08
    void* pDamageTypesA;         // 0x30
    void* pActorValuesA;         // 0x38
    char pad040[0x18];           // 0x40
};

struct TESObjectARMO {
    VftHolder boundObject;            // 0x000
    char pad008[0x60];                // 0x008
    VftHolder fullName;               // 0x068
    BSFixedStringData fullNameString; // 0x070
    VftHolder raceForm;               // 0x078
    char pad080[0x8];                 // 0x080
    VftHolder enchantableForm;        // 0x088
    char pad090[0x10];                // 0x090
    VftHolder destructibleForm;       // 0x0a0
    char pad0a8[0x8];                 // 0x0a8
    VftHolder pickupPutdown;          // 0x0b0
    char pad0b8[0x10];                // 0x0b8
    VftHolder bipedModel;             // 0x0c8
    char pad0d0[0x100];               // 0x0d0
    VftHolder equipType;              // 0x1d0
    char pad1d8[0x8];                 // 0x1d8
    VftHolder bipedObject;            // 0x1e0
    char pad1e8[0x8];                 // 0x1e8
    VftHolder blockBash;              // 0x1f0
    char pad1f8[0x10];                // 0x1f8
    VftHolder keywordForm;            // 0x208
    VftHolder keywordBase;            // 0x210
    char pad218[0x10];                // 0x218
    VftHolder description;            // 0x228
    char pad230[0x10];                // 0x230
    VftHolder instanceNaming;         // 0x240
    char pad248[0x8];                 // 0x248
    InstanceData instanceData;        // 0x250
    BSTArrayHeapAllocator modelArray; // 0x2a8
    BSTArrayBase modelArrayBase;      // 0x2b8
    char pad2c0[0x8];                 // 0x2c0
    VftHolder attachParents;          // 0x2c8
};

void TESObjectARMO_dtor(TESObjectARMO* self)
{
    self->boundObject.vftable = (void*)DAT_142c7b828;
    self->fullName.vftable = (void*)DAT_142c7bb68;
    self->raceForm.vftable = (void*)DAT_142c7bbb8;
    self->enchantableForm.vftable = (void*)DAT_142c7bc08;
    self->destructibleForm.vftable = (void*)DAT_142c7bc58;
    self->pickupPutdown.vftable = (void*)DAT_142c7bc98;
    self->bipedModel.vftable = (void*)DAT_142c7bcd8;
    self->equipType.vftable = (void*)DAT_142c7bd18;
    self->bipedObject.vftable = (void*)DAT_142c7bd68;
    self->blockBash.vftable = (void*)DAT_142c7bdb8;
    self->keywordForm.vftable = (void*)DAT_142c7bdf8;
    self->keywordBase.vftable = (void*)DAT_142c7be40;
    self->description.vftable = (void*)DAT_142c7be68;
    self->instanceNaming.vftable = (void*)DAT_142c7bea8;

    TESObjectARMO_ClearData(self);
    BGSAttachParentArray_dtor(&self->attachParents);

    if (self->modelArray.data != nullptr) {
        self->modelArray.Deallocate();
        self->modelArrayBase.size = 0;
    }
    BSTArrayBase_dtor(&self->modelArrayBase);
    BSTArrayHeapAllocator_dtor(&self->modelArray);

    InstanceData* data = &self->instanceData;
    data->vftable = (void*)DAT_142c7b788;
    ((void(*)(InstanceData*))DAT_142c7b7b0)(data);
    ((void(*)(InstanceData*))((void**)data->vftable)[8])(data);
    ((void(*)(InstanceData*))((void**)data->vftable)[11])(data);
    ((void(*)(InstanceData*))((void**)data->vftable)[2])(data);
    BGSTypedFormValuePair_Clear(&data->pDamageTypesA);
    BGSTypedFormValuePair_Clear(&data->pActorValuesA);
    TBO_InstanceData_dtor(data);

    self->instanceNaming.vftable = (void*)DAT_142c4bf38;
    self->description.vftable = (void*)DAT_142c4bf38;
    BGSKeywordForm_dtor(&self->keywordForm);
    self->blockBash.vftable = (void*)DAT_142c4bf38;
    BGSBipedObjectForm_dtor(&self->bipedObject);
    self->equipType.vftable = (void*)DAT_142c4bf38;
    TESBipedModelForm_dtor(&self->bipedModel);
    BGSPickupPutdownSounds_dtor(&self->pickupPutdown);
    BGSDestructibleObjectForm_dtor(&self->destructibleForm);
    self->enchantableForm.vftable = (void*)DAT_142c4bf38;
    self->raceForm.vftable = (void*)DAT_142c4bf38;
    BSFixedStringCS_dtor(&self->fullNameString);
    self->fullName.vftable = (void*)DAT_142c4bf38;

    return TESBoundObject_dtor(self);
}
}   // namespace f4m_140331950

// @f4 0x140331b60
// TESObjectARMO::InitializeData   tesobjectarmo.cpp:96
namespace f4m_140331b70 {
// src: reasoned name unknown; kept as the placeholder.
// Resets an object's embedded armor instance data to a fresh default one, keeping the object's own reference.

struct BSIntrusiveRefCounted
{
    BSIntrusiveRefCounted() : refCount(0) {}

    long refCount;
};

class TBO_InstanceData : public BSIntrusiveRefCounted
{
public:
    virtual ~TBO_InstanceData();
};

class TESObjectARMO
{
public:
    class InstanceData : public TBO_InstanceData
    {
    public:
        InstanceData()
            : unk10(0), unk18(0), unk20(0), unk28(0), unk30(0), unk38(0), unk40(0), unk44(3.402823466e+38F),
              unk48(0), unk4c(0), unk50(0), unk54(0)
        {
        }
        virtual ~InstanceData();

        void* unk10;
        void* unk18;
        void* unk20;
        void* unk28;
        void* unk30;
        void* unk38;
        uint32_t unk40;
        float unk44;
        uint32_t unk48;
        uint32_t unk4c;
        uint32_t unk50;
        uint32_t unk54;
    };
};

struct Owner140331b70
{
    uint8_t unk000[0x98];
    uint16_t unk098;
    uint8_t unk09a[0x250 - 0x9a];
    TESObjectARMO::InstanceData instanceData;
    uint8_t unk2a8[0x2c0 - 0x2a8];
    void* unk2c0;

    void TESObjectARMO_InitializeData();
};

void Owner140331b70::TESObjectARMO_InitializeData()
{
    if (instanceData.refCount)
        _InterlockedDecrement(&instanceData.refCount);
    instanceData.~InstanceData();
    new (&instanceData) TESObjectARMO::InstanceData();
    _InterlockedIncrement(&instanceData.refCount);
    unk2c0 = 0;
    unk098 = 0;
}
}   // namespace f4m_140331b70

// @f4 0x140331c00
// TESObjectARMO::ClearData   tesobjectarmo.cpp:114
namespace f4m_140331c10 {
extern "C" void BGSTypedFormValuePair_Clear(void* self);

struct Cls_140331c10 {
    uint8_t unk00[0x250];
    void* vtable;
    long refCount;
};

extern "C" void TESObjectARMO_ClearData(Cls_140331c10* self)
{
    void** obj = &self->vtable;
    void** vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[5])(obj);
    vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[8])(obj);
    vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[0xb])(obj);
    vtbl = reinterpret_cast<void**>(*obj);
    reinterpret_cast<void(*)(void*)>(vtbl[2])(obj);
    BGSTypedFormValuePair_Clear(reinterpret_cast<uint8_t*>(obj) + 0x30);
    BGSTypedFormValuePair_Clear(reinterpret_cast<uint8_t*>(obj) + 0x38);
    if (self->refCount != 0) {
        _InterlockedDecrement(&self->refCount);
    }
}
}   // namespace f4m_140331c10

// @f4 0x140332600
// TESObjectARMO::Copy   tesobjectarmo.cpp:296
namespace f4m_140332610 {
uint64_t TESForm_CopyAllComponents();
uint64_t TESObjectARMO_CopyHelper(uint64_t, uint64_t);

void TESObjectARMO_Copy(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint8_t value151 = *reinterpret_cast<const uint8_t*>(arg2 + 0x1a);
        if (!(value151 != 0x1d)) {
            TESForm_CopyAllComponents();
            TESObjectARMO_CopyHelper(arg1, arg2);
            const uint64_t value431 = *reinterpret_cast<const uint64_t*>(arg2 + 0x2c0);
            *reinterpret_cast<uint64_t*>(arg1 + 0x2c0) = value431;
        }
    }
}
}   // namespace f4m_140332610

// @f4 0x140332730
// TESObjectARMO::CopyFromTemplate   tesobjectarmo.cpp:362
namespace f4m_140332740 {
class TESForm;

class BaseFormComponent
{
public:
    virtual ~BaseFormComponent();
    virtual uint32_t GetFormComponentType() const;
    virtual void InitializeDataComponent();
    virtual void ClearDataComponent();
    virtual void InitComponent();
    virtual void CopyComponent(BaseFormComponent* component);
    virtual void CopyComponent(BaseFormComponent* component, TESForm* owner);
};

namespace BGSMod { namespace Template {
class Items : public BaseFormComponent
{
public:
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};
} }

class TESForm : public BaseFormComponent
{
public:
    virtual void Unk07();
    virtual void Unk08();
    virtual void Unk09();
    virtual void Unk0A();
    virtual void Unk0B();
    virtual void Unk0C();
    virtual void Unk0D();
    virtual void Unk0E();
    virtual void Unk0F();
    virtual void Unk10();
    virtual void Unk11();
    virtual void Unk12();
    virtual void Unk13();
    virtual void Unk14();
    virtual void Unk15();
    virtual void Unk16();
    virtual void Unk17();
    virtual void Unk18();
    virtual void Unk19();
    virtual void Unk1A();
    virtual void Unk1B();
    virtual void Unk1C();
    virtual void Unk1D();
    virtual void Unk1E();
    virtual void Unk1F();
    virtual void Unk20();
    virtual void Unk21();
    virtual void Unk22();
    virtual void Unk23();
    virtual void Unk24();
    virtual void Unk25();
    virtual void Unk26();
    virtual void Unk27();
    virtual void Unk28();
    virtual void Unk29();
    virtual void Unk2A();
    virtual void Unk2B();
    virtual void Unk2C();
    virtual void Unk2D();
    virtual void Unk2E();
    virtual void Unk2F();
    virtual void Unk30();
    virtual void Unk31();
    virtual void Unk32();
    virtual void Unk33();
    virtual void Unk34();
    virtual void Unk35();
    virtual void Unk36();
    virtual void Unk37();
    virtual void Unk38();
    virtual void Unk39();
    virtual void Unk3A();
    virtual void Unk3B();
    virtual void Unk3C();
    virtual void Unk3D();
    virtual void Unk3E();
    virtual void Unk3F();
    virtual void Unk40();
    virtual void Unk41();
    virtual void Unk42();
    virtual void Unk43();
    virtual BGSMod::Template::Items* Unk44();

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

class TESObject : public TESForm
{
};

class TESBoundObject : public TESObject
{
public:
    uint64_t unk20;                         // 20
    uint64_t unk28;                         // 28
    BGSMod::Template::Items templateItems;  // 30
    uint64_t unk50;                         // 50
    uint64_t unk58;                         // 58
    uint64_t unk60;                         // 60
};

class TESFullName : public BaseFormComponent
{
public:
    uint64_t unk08;  // 08
};

class TESRaceForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class TESEnchantableForm : public BaseFormComponent
{
public:
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class BGSDestructibleObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class BGSPickupPutdownSounds : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class TESBipedModelForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    struct ModelData
    {
        uint64_t unk00;  // 00
        uint64_t unk08;  // 08
        uint64_t unk10;  // 10
        uint64_t unk18;  // 18
        uint64_t unk20;  // 20
        uint64_t unk28;  // 28
        uint64_t unk30;  // 30
        uint64_t unk38;  // 38
    };

    ModelData unk08;  // 08
    ModelData unk48;  // 48
    ModelData unk88;  // 88
    ModelData unkC8;  // C8
};

class BGSEquipType : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class BGSBipedObjectForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class BGSBlockBashData : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class IKeywordFormBase
{
public:
    virtual ~IKeywordFormBase();
};

class BGSKeywordForm : public BaseFormComponent, public IKeywordFormBase
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
};

class TESDescription : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
};

class BGSInstanceNamingRulesForm : public BaseFormComponent
{
public:
    virtual void CopyComponent(BaseFormComponent* component);

    uint64_t unk08;  // 08
};

class TESObjectARMO :
    public TESBoundObject,
    public TESFullName,
    public TESRaceForm,
    public TESEnchantableForm,
    public BGSDestructibleObjectForm,
    public BGSPickupPutdownSounds,
    public TESBipedModelForm,
    public BGSEquipType,
    public BGSBipedObjectForm,
    public BGSBlockBashData,
    public BGSKeywordForm,
    public TESDescription,
    public BGSInstanceNamingRulesForm
{
public:
    void CopyFromTemplate();
    void CopyHelper(TESObjectARMO* source);

    uint64_t unk250;                // 250
    uint64_t unk258;                // 258
    uint64_t unk260;                // 260
    uint64_t unk268;                // 268
    uint64_t unk270;                // 270
    uint64_t unk278;                // 278
    uint64_t unk280;                // 280
    uint64_t unk288;                // 288
    uint64_t unk290;                // 290
    uint64_t unk298;                // 298
    uint64_t unk2A0;                // 2A0
    uint64_t unk2A8;                // 2A8
    uint64_t unk2B0;                // 2B0
    uint64_t unk2B8;                // 2B8
    TESObjectARMO* armorTemplate;   // 2C0
};

// Copies every component and the object template from the template armor, if this armor has one.
// src: PC_PDB_2019 0x140332740
void TESObjectARMO::CopyFromTemplate()
{
    if (armorTemplate) {
        TESRaceForm::CopyComponent(static_cast<TESRaceForm*>(armorTemplate));
        BGSDestructibleObjectForm::CopyComponent(static_cast<BGSDestructibleObjectForm*>(armorTemplate));
        BGSPickupPutdownSounds::CopyComponent(static_cast<BGSPickupPutdownSounds*>(armorTemplate));
        TESBipedModelForm::CopyComponent(static_cast<TESBipedModelForm*>(armorTemplate));
        BGSEquipType::CopyComponent(static_cast<BGSEquipType*>(armorTemplate));
        BGSBipedObjectForm::CopyComponent(static_cast<BGSBipedObjectForm*>(armorTemplate));
        BGSBlockBashData::CopyComponent(static_cast<BGSBlockBashData*>(armorTemplate));
        BGSKeywordForm::CopyComponent(static_cast<BGSKeywordForm*>(armorTemplate));
        TESDescription::CopyComponent(static_cast<TESDescription*>(armorTemplate));
        BGSInstanceNamingRulesForm::CopyComponent(static_cast<BGSInstanceNamingRulesForm*>(armorTemplate));
        templateItems.CopyComponent(armorTemplate->Unk44(), this);
        CopyHelper(armorTemplate);
    }
}
}   // namespace f4m_140332740

// @f4 0x1403328f0
// TESObjectARMO::InitItemImpl   tesobjectarmo.cpp:123
namespace f4m_140332900 {
// src: symbol map (TESFile)
class TESFile;

// The base of every form.  src: RTTI (TESForm), modding community (flags at 0x10, form id at 0x14)
class TESForm {
public:
    virtual ~TESForm();

    // src: symbol map (TESForm::GetFile)
    TESFile* GetFile(int index);
    // src: symbol map (TESForm::AddCompileIndex)
    static void AddCompileIndex(uint32_t& formID, TESFile* file);

    bool IsInitialized() const { return (formFlags >> 3) & 1; }

    uint64_t unk08;
    uint32_t formFlags;
    uint32_t formID;
};

TESForm* TESForm_GetFormByNumericID(uint32_t formID);
void TESForm_InitItem(TESForm* form);
void TESForm_SetInitialized(TESForm* form, bool value);

// src: RTTI (TESObjectARMA)
class TESObjectARMA : public TESForm {
};

// One armor addon of an armor.
struct Unknown140332900Addon {
    uint64_t unk00;
    TESObjectARMA* addon;
};

inline uint32_t Unknown140332900Min(uint32_t a, uint32_t b)
{
    return b < a ? b : a;
}

// A list of armor addons.
struct Unknown140332900AddonList {
    Unknown140332900Addon* Data() { return static_cast<Unknown140332900Addon*>(allocator.data); }

    void RemoveFast(uint32_t index)
    {
        uint32_t count = Unknown140332900Min(1u, base.size - index - 1);
        base.MoveItems(allocator.data, index, base.size - count, count, sizeof(Unknown140332900Addon));
        --base.size;
    }

    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// A component of the armor.
struct Unknown140332900Component {
    uint64_t unk00;
};

void BGSTypedFormValuePair_InitItem(Unknown140332900Component* component, TESForm* form);

// src: RTTI (TESObjectARMO)
class TESObjectARMO : public TESForm {
public:
    void TESObjectARMO_CopyFromTemplate();
    void TESObjectARMO_InitItemImpl();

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
    uint64_t unk70;
    uint64_t unk78;
    uint64_t unk80;
    uint64_t unk88;
    uint64_t unk90;
    uint64_t unk98;
    uint64_t unkA0;
    uint64_t unkA8;
    uint64_t unkB0;
    uint64_t unkB8;
    uint64_t unkC0;
    uint64_t unkC8;
    uint64_t unkD0;
    uint64_t unkD8;
    uint64_t unkE0;
    uint64_t unkE8;
    uint64_t unkF0;
    uint64_t unkF8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1A0;
    uint64_t unk1A8;
    uint64_t unk1B0;
    uint64_t unk1B8;
    uint64_t unk1C0;
    uint64_t unk1C8;
    uint64_t unk1D0;
    uint64_t unk1D8;
    uint64_t unk1E0;
    uint64_t unk1E8;
    uint64_t unk1F0;
    uint64_t unk1F8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    Unknown140332900Component unk280;
    Unknown140332900Component unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2A0;
    Unknown140332900AddonList addons;
    TESObjectARMO* templateArmor;
};

// Resolves the template armor and the armor addons from their form ids, dropping addons that do not resolve.
void TESObjectARMO::TESObjectARMO_InitItemImpl()
{
    if (!IsInitialized()) {
        BGSTypedFormValuePair_InitItem(&unk280, this);
        BGSTypedFormValuePair_InitItem(&unk288, this);
        if (templateArmor) {
            uint32_t id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(templateArmor));
            if (id) {
                AddCompileIndex(id, GetFile(-1));
                templateArmor = dynamic_cast<TESObjectARMO*>(TESForm_GetFormByNumericID(id));
            }
        }
        if (templateArmor) {
            if (!templateArmor->IsInitialized()) {
                TESForm_InitItem(templateArmor);
            }
            TESObjectARMO_CopyFromTemplate();
        } else {
            for (uint32_t i = 0; i < addons.base.size; ++i) {
                uint32_t id = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(addons.Data()[i].addon));
                AddCompileIndex(id, GetFile(-1));
                TESObjectARMA* addon = dynamic_cast<TESObjectARMA*>(TESForm_GetFormByNumericID(id));
                if (addon) {
                    addons.Data()[i].addon = addon;
                } else {
                    addons.RemoveFast(i);
                    --i;
                }
            }
        }
        TESForm_SetInitialized(this, true);
    }
}
}   // namespace f4m_140332900

// @f4 0x140332ab0
// TESObjectARMO::AddToBiped   tesobjectarmo.cpp:390
namespace f4m_140332ac0 {
struct Object_140332ac0;
struct Inner_140332ac0;
struct Owner_140332ac0;

bool TESObjectARMA_UseModel(Object_140332ac0* object, void* context);
void TESObjectARMA_AddToBiped(Object_140332ac0* object, Owner_140332ac0* owner, void* extra, uint32_t flags);

struct Entry_140332ac0 {
    uint16_t code;
    Object_140332ac0* object;
};

struct Table_140332ac0 {
    Entry_140332ac0* items;
    uint64_t unk08;
    uint32_t count;
};

struct Inner_140332ac0 {
    uint64_t unk000;
    uint64_t unk008;
    uint64_t unk010;
    uint64_t unk018;
    uint64_t unk020;
    uint64_t unk028;
    uint64_t unk030;
    uint64_t unk038;
    uint64_t unk040;
    uint64_t unk048;
    uint64_t unk050;
    uint64_t unk058;
    uint64_t unk060;
    uint64_t unk068;
    uint64_t unk070;
    uint64_t unk078;
    uint64_t unk080;
    uint64_t unk088;
    uint64_t unk090;
    uint64_t unk098;
    uint64_t unk0a0;
    uint64_t unk0a8;
    uint64_t unk0b0;
    uint64_t unk0b8;
    uint64_t unk0c0;
    uint64_t unk0c8;
    uint64_t unk0d0;
    uint64_t unk0d8;
    uint64_t unk0e0;
    uint64_t unk0e8;
    uint64_t unk0f0;
    uint64_t unk0f8;
    uint64_t unk100;
    uint64_t unk108;
    uint64_t unk110;
    uint64_t unk118;
    uint64_t unk120;
    uint64_t unk128;
    uint64_t unk130;
    uint64_t unk138;
    uint64_t unk140;
    uint64_t unk148;
    uint64_t unk150;
    uint64_t unk158;
    uint64_t unk160;
    uint64_t unk168;
    uint64_t unk170;
    uint64_t unk178;
    uint64_t unk180;
    uint64_t unk188;
    uint64_t unk190;
    uint64_t unk198;
    uint64_t unk1a0;
    uint64_t unk1a8;
    uint64_t unk1b0;
    uint64_t unk1b8;
    uint64_t unk1c0;
    uint64_t unk1c8;
    uint64_t unk1d0;
    uint64_t unk1d8;
    uint64_t unk1e0;
    uint64_t unk1e8;
    uint64_t unk1f0;
    uint64_t unk1f8;
    uint64_t unk200;
    uint64_t unk208;
    uint64_t unk210;
    uint64_t unk218;
    uint64_t unk220;
    uint64_t unk228;
    uint64_t unk230;
    uint64_t unk238;
    uint64_t unk240;
    uint64_t unk248;
    uint64_t unk250;
    uint64_t unk258;
    uint64_t unk260;
    uint64_t unk268;
    uint64_t unk270;
    uint64_t unk278;
    uint64_t unk280;
    uint64_t unk288;
    uint64_t unk290;
    uint64_t unk298;
    uint64_t unk2a0;
    Table_140332ac0 table;
};

struct EntryView_140332ac0 {
    const Entry_140332ac0* pItems;
    EntryView_140332ac0(const Table_140332ac0& arTable) : pItems(arTable.items) {}
    const Entry_140332ac0& operator[](uint32_t auiIndex) const { return pItems[auiIndex]; }
};

struct Owner_140332ac0 {
    Inner_140332ac0* inner;
};

void TESObjectARMO_AddToBiped(Owner_140332ac0* owner, void* context, void* extra, uint32_t flags, uint16_t target)
{
    Table_140332ac0* table = &owner->inner->table;
    uint16_t maxCode = 0;

    for (uint32_t i = 0; i < table->count; ++i)
    {
        const EntryView_140332ac0& kEntries = EntryView_140332ac0(owner->inner->table);
        Object_140332ac0* object = kEntries[i].object;
        if (object && TESObjectARMA_UseModel(object, context))
        {
            uint16_t code = table->items[i].code;
            if (code <= target && code > maxCode)
                maxCode = code;
            if (code == 0 || code == target)
                TESObjectARMA_AddToBiped(table->items[i].object, owner, extra, flags);
        }
    }

    if (maxCode == 0 || maxCode == target)
        return;

    for (uint32_t i = 0; i < table->count; ++i)
    {
        const EntryView_140332ac0& kEntries = EntryView_140332ac0(owner->inner->table);
        Object_140332ac0* object = kEntries[i].object;
        if (object && TESObjectARMA_UseModel(object, context) && table->items[i].code == maxCode)
            TESObjectARMA_AddToBiped(table->items[i].object, owner, extra, flags);
    }
}
}   // namespace f4m_140332ac0

// @f4 0x140332bf0
// TESObjectARMO::BuildDefaultModelList   tesobjectarmo.cpp:430
namespace f4m_140332c00 {
enum SEX
{
    SEX_MALE = 0,
    SEX_FEMALE = 1,
    SEX_NONE = -1
};

class EnchantmentItem;
class BGSMaterialSwap;
class BGSBlockBashData;
class BGSKeywordForm;

class TESObjectARMA
{
public:
    const char* GetBipedModel(SEX aeSex);
};

class TESObjectARMO : public TESForm
{
public:
    struct ArmorAddon
    {
        uint16_t usIndex;

        TESObjectARMA* pArmorAddon;
    };

    TESObjectARMA* GetAddon(uint32_t index) const
    {
        return static_cast<ArmorAddon*>(ModelArray.data)[index].pArmorAddon;
    }

    void TESObjectARMO_BuildDefaultModelList(BSSimpleList<char const*>& arList, SEX aeSex);

    // The base component sizes and offsets are known. Their internals are
    // unused by the model lookup and are represented as opaque subobjects.
    struct BoundData
    {
        int16_t minimum[3];
        int16_t maximum[3];
    };
    BoundData bounds;
    std::aligned_storage<32, 8>::type objectTemplate;
    std::aligned_storage<16, 8>::type previewTransform;
    std::aligned_storage<8, 8>::type soundTagComponent;
    std::aligned_storage<16, 8>::type fullName;
    std::aligned_storage<16, 8>::type raceForm;
    std::aligned_storage<24, 8>::type enchantableForm;
    std::aligned_storage<16, 8>::type destructibleObject;
    std::aligned_storage<24, 8>::type pickupPutdownSounds;
    std::aligned_storage<264, 8>::type bipedModelForm;
    std::aligned_storage<16, 8>::type equipType;
    std::aligned_storage<16, 8>::type bipedObjectForm;
    std::aligned_storage<24, 8>::type blockBashData;
    std::aligned_storage<32, 8>::type keywordForm;
    std::aligned_storage<24, 8>::type description;
    std::aligned_storage<16, 8>::type instanceNamingRules;

    struct InstanceData
    {
        std::aligned_storage<16, 8>::type instanceBase;
        BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>* enchantments;
        BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>* materialSwaps;
        BGSBlockBashData* blockBashData;
        BGSKeywordForm* keywords;
        void* damageTypes;
        void* actorValues;
        float weight;
        float colorRemappingIndex;
        uint32_t value;
        uint32_t health;
        uint32_t staggerRating;
        uint16_t rating;
        uint16_t index;
    };
    InstanceData data;
    BSTArray<ArmorAddon, BSTArrayHeapAllocator> ModelArray;
    TESObjectARMO* armorTemplate;
    std::aligned_storage<24, 8>::type attachParents;
};

static_assert(offsetof(TESObjectARMO, ModelArray) == 0x2a8, "Armor model array offset");

static_assert(sizeof(TESObjectARMO) == 0x2e0, "Armor object size");

struct ModelListNode : public BSSimpleList<const char*>
{
    static void* operator new(size_t size)
    {
        return MemoryManager::Instance().Allocate(size, 0, false);
    }

    explicit ModelListNode(const char* item)
    {
        m_item = item;
        m_pkNext = nullptr;
    }
};

__forceinline void AddModelToList(BSSimpleList<const char*>& arList, const char* apModel)
{
    if (!apModel)
        return;

    if (arList.m_item)
    {
        ModelListNode* pNode = new ModelListNode(arList.m_item);
        pNode->m_pkNext = arList.m_pkNext;
        arList.m_pkNext = pNode;
        arList.m_item = apModel;
    }
    else
    {
        arList.m_item = apModel;
    }
}

// Build the default armor model list for one sex or for both.
void TESObjectARMO::TESObjectARMO_BuildDefaultModelList(BSSimpleList<const char*>& arList, SEX aeSex)
{
    for (uint32_t i = 0; i < ModelArray.size; ++i)
    {
        if (aeSex != SEX_NONE)
        {
            AddModelToList(arList, GetAddon(i)->GetBipedModel(aeSex));
        }
        else
        {
            AddModelToList(arList, GetAddon(i)->GetBipedModel(SEX_MALE));
            AddModelToList(arList, GetAddon(i)->GetBipedModel(SEX_FEMALE));
        }
    }
}
}   // namespace f4m_140332c00

// @f4 0x140332da0
// TESObjectARMO::UseArmor   tesobjectarmo.cpp:464
namespace f4m_140332db0 {
struct ChildEntry_140332db0 {
    uint64_t unk00;
    void* item;
};

struct ChildList_140332db0 {
    uint8_t unk00[0x2a8];
    ChildEntry_140332db0* entries;
    uint8_t unk2b0[0x8];
    uint32_t count;
};

bool TESObjectARMA_UseModel(void* item, void* arg);

bool TESObjectARMO_UseArmor(ChildList_140332db0* list, void* arg)
{
    bool found = false;
    for (uint32_t i = 0; i < list->count && !found; ++i) {
        void* item = list->entries[i].item;
        if (item != 0 && TESObjectARMA_UseModel(item, arg)) {
            found = true;
        } else {
            found = false;
        }
    }
    return found;
}
}   // namespace f4m_140332db0

// @f4 0x140332e10
// TESObjectARMO::UseModel   tesobjectarmo.cpp:478
namespace f4m_140332e20 {
struct ArmorInstanceEntry {
  void *key;
  void *instance;
};
extern bool TESObjectARMA_UseModel(void *instance, void *context);
// src: reasoned — tests an indexed armor instance using the supplied context.
bool TestIndexedArmorInstance(const void *armor, void *context,
                              uint32_t index) {
  ArmorInstanceEntry *entries = *reinterpret_cast<ArmorInstanceEntry *const *>(
      static_cast<const uint8_t *>(armor) + 0x2A8);
  void *instance = entries[index].instance;
  return instance && TESObjectARMA_UseModel(instance, context);
}
}   // namespace f4m_140332e20

// @f4 0x140332e50
// TESObjectARMO::GetShield   tesobjectarmo.cpp:486
namespace f4m_140332e60 {
struct Base {
    virtual void a0();
    virtual void a1();
    virtual void a2();
    virtual void a3();
    virtual void a4();
    virtual void a5();
    virtual void a6();
    virtual void target();
};
struct Obj {
    char m_pad_0[0x1e0];
    Base m_base;
};

void TESObjectARMO_GetShield(Obj* self) { self->m_base.target(); }
}   // namespace f4m_140332e60

// @f4 0x140332e70
// TESObjectARMO::GetDefaultKeyword   tesobjectarmo.cpp:493
namespace f4m_140332e80 {
// TESObjectARMO_GetDefaultKeyword: the pointer at +0x758 of the object BSTSingletonImplicit_QInstance returns.
// src: reasoned (name unknown)
struct Inner_140332e80 {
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
    uint64_t unk510;  // 510
    uint64_t unk518;  // 518
    uint64_t unk520;  // 520
    uint64_t unk528;  // 528
    uint64_t unk530;  // 530
    uint64_t unk538;  // 538
    uint64_t unk540;  // 540
    uint64_t unk548;  // 548
    uint64_t unk550;  // 550
    uint64_t unk558;  // 558
    uint64_t unk560;  // 560
    uint64_t unk568;  // 568
    uint64_t unk570;  // 570
    uint64_t unk578;  // 578
    uint64_t unk580;  // 580
    uint64_t unk588;  // 588
    uint64_t unk590;  // 590
    uint64_t unk598;  // 598
    uint64_t unk5A0;  // 5A0
    uint64_t unk5A8;  // 5A8
    uint64_t unk5B0;  // 5B0
    uint64_t unk5B8;  // 5B8
    uint64_t unk5C0;  // 5C0
    uint64_t unk5C8;  // 5C8
    uint64_t unk5D0;  // 5D0
    uint64_t unk5D8;  // 5D8
    uint64_t unk5E0;  // 5E0
    uint64_t unk5E8;  // 5E8
    uint64_t unk5F0;  // 5F0
    uint64_t unk5F8;  // 5F8
    uint64_t unk600;  // 600
    uint64_t unk608;  // 608
    uint64_t unk610;  // 610
    uint64_t unk618;  // 618
    uint64_t unk620;  // 620
    uint64_t unk628;  // 628
    uint64_t unk630;  // 630
    uint64_t unk638;  // 638
    uint64_t unk640;  // 640
    uint64_t unk648;  // 648
    uint64_t unk650;  // 650
    uint64_t unk658;  // 658
    uint64_t unk660;  // 660
    uint64_t unk668;  // 668
    uint64_t unk670;  // 670
    uint64_t unk678;  // 678
    uint64_t unk680;  // 680
    uint64_t unk688;  // 688
    uint64_t unk690;  // 690
    uint64_t unk698;  // 698
    uint64_t unk6A0;  // 6A0
    uint64_t unk6A8;  // 6A8
    uint64_t unk6B0;  // 6B0
    uint64_t unk6B8;  // 6B8
    uint64_t unk6C0;  // 6C0
    uint64_t unk6C8;  // 6C8
    uint64_t unk6D0;  // 6D0
    uint64_t unk6D8;  // 6D8
    uint64_t unk6E0;  // 6E0
    uint64_t unk6E8;  // 6E8
    uint64_t unk6F0;  // 6F0
    uint64_t unk6F8;  // 6F8
    uint64_t unk700;  // 700
    uint64_t unk708;  // 708
    uint64_t unk710;  // 710
    uint64_t unk718;  // 718
    uint64_t unk720;  // 720
    uint64_t unk728;  // 728
    uint64_t unk730;  // 730
    uint64_t unk738;  // 738
    uint64_t unk740;  // 740
    uint64_t unk748;  // 748
    uint64_t unk750;  // 750
    void*    value;  // 758
};

Inner_140332e80* BSTSingletonImplicit_QInstance();

void* TESObjectARMO_GetDefaultKeyword()
{
    return BSTSingletonImplicit_QInstance()->value;
}
}   // namespace f4m_140332e80

// @f4 0x140332e90
// TESObjectARMO::Protects   tesobjectarmo.cpp:821
namespace f4m_140332ea0 {
class ActorValueInfo
{
public:
    char pad00[0x170];
    int eAVType;            // 0x170
};

class TESRace
{
public:
    char pad00[0x4d8];
    const ActorValueInfo* pSlotAVs[32];     // 0x4d8
};

class BGSBipedObjectForm
{
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual bool HasPartOf(uint32_t aiSlot) const;
    char pad08[0x10 - 8];
};

class TESObjectARMO
{
public:
    char pad00[0x80];
    TESRace* pRace;                         // 0x80
    char pad88[0x1e0 - 0x88];
    BGSBipedObjectForm bipedObjectData;     // 0x1e0
    bool Protects(const ActorValueInfo& arCondition, bool abOnly) const;
};

// src: PC_PDB_2019 0x140332ea0
bool TESObjectARMO::Protects(const ActorValueInfo& arCondition, bool abOnly) const
{
    bool bFound = false;
    bool bOther = false;
    TESRace* pRaceForm = pRace;
    if (pRaceForm && arCondition.eAVType == 5)
    {
        for (int i = 0; i < 32u; ++i)
        {
            if (!abOnly)
            {
                if (bFound)
                    break;
            }
            else if (bOther)
                break;
            if (bipedObjectData.HasPartOf(i) && i < 32 && pRaceForm->pSlotAVs[i])
            {
                if (pRaceForm->pSlotAVs[i] == &arCondition)
                {
                    bFound = true;
                }
                else
                {
                    bFound = false;
                    bOther = true;
                }
            }
        }
    }
    return bFound;
}
}   // namespace f4m_140332ea0

// @f4 0x140332f60
// TESObjectARMO::GetDesirability   tesobjectarmo.cpp:502
namespace f4m_140332f70 {
// src: RTTI for TESObjectARMO and public TESForm virtual slot 73,
// GetDesirability.
float GetArmorDesirability(const void *armor, void *instance,
                           const void *user) {
  if (user && *(static_cast<const uint8_t *>(user) + 0x1A) == 65) {
    typedef float (*GetDesirability)(const void *, void *, const void *);
    GetDesirability *methods = *static_cast<GetDesirability *const *>(user);
    return methods[73](user, instance, armor);
  }
  return static_cast<float>(*reinterpret_cast<const uint16_t *>(
      static_cast<const uint8_t *>(armor) + 0x2A4));
}
}   // namespace f4m_140332f70

// @f4 0x140332fa0
// `anonymous namespace'::ModKeywords   tesobjectarmobridge.cxx:44
namespace f4m_140332fb0 {
void BGSKeywordForm_ModKeywords();

void ModKeywords_f(void)
{
    BGSKeywordForm_ModKeywords();
    return;
}
}   // namespace f4m_140332fb0

// @f4 0x140332fb0
// `anonymous namespace'::ModDamageTypes   tesobjectarmobridge.cxx:54
namespace f4m_140332fc0 {
extern "C" void BGSTypedFormValuePair_ModValues(void* self, void* a, void* b, void* c, uint8_t d);

struct Cls_140332fc0 {
    uint8_t unk00[0x30];
};

extern "C" void ModDamageTypes_f(Cls_140332fc0* self, void* a, void* b, uint8_t c)
{
    void** vtbl = *reinterpret_cast<void***>(b);
    typedef void* (__fastcall *Fn)(void*);
    void* result = reinterpret_cast<Fn>(vtbl[0x2b8 / 8])(b);
    void* r9 = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(result) + 0x30);
    BGSTypedFormValuePair_ModValues(reinterpret_cast<uint8_t*>(self) + 0x30, a, b, r9, c);
}
}   // namespace f4m_140332fc0

// @f4 0x140333010
// `anonymous namespace'::GetDamageTypes   tesobjectarmobridge.cxx:60
namespace f4m_140333020 {
struct FUN_140333020_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    void*    value; // 0x08
};

// Reasoned: reports the object at 0x30 as a kind-3 result.
struct FUN_140333020_Object
{
    bool GetDamageTypes_f(FUN_140333020_Result* result) const;

    uint8_t unk00[0x30];
    void*   value; // 0x30
};

bool FUN_140333020_Object::GetDamageTypes_f(FUN_140333020_Result* result) const
{
    void* v = value;
    result->kind = 3;
    result->value = v;
    return true;
}
}   // namespace f4m_140333020

// @f4 0x140333030
// `anonymous namespace'::ModActorValues   tesobjectarmobridge.cxx:71
namespace f4m_140333040 {
class Arg2;
struct Object;
struct Result0;

class Arg2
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
	virtual void V13();
	virtual void V14();
	virtual void V15();
	virtual void V16();
	virtual void V17();
	virtual void V18();
	virtual void V19();
	virtual void V20();
	virtual void V21();
	virtual void V22();
	virtual void V23();
	virtual void V24();
	virtual void V25();
	virtual void V26();
	virtual void V27();
	virtual void V28();
	virtual void V29();
	virtual void V30();
	virtual void V31();
	virtual void V32();
	virtual void V33();
	virtual void V34();
	virtual void V35();
	virtual void V36();
	virtual void V37();
	virtual void V38();
	virtual void V39();
	virtual void V40();
	virtual void V41();
	virtual void V42();
	virtual void V43();
	virtual void V44();
	virtual void V45();
	virtual void V46();
	virtual void V47();
	virtual void V48();
	virtual void V49();
	virtual void V50();
	virtual void V51();
	virtual void V52();
	virtual void V53();
	virtual void V54();
	virtual void V55();
	virtual void V56();
	virtual void V57();
	virtual void V58();
	virtual void V59();
	virtual void V60();
	virtual void V61();
	virtual void V62();
	virtual void V63();
	virtual void V64();
	virtual void V65();
	virtual void V66();
	virtual void V67();
	virtual void V68();
	virtual void V69();
	virtual void V70();
	virtual void V71();
	virtual void V72();
	virtual void V73();
	virtual void V74();
	virtual void V75();
	virtual void V76();
	virtual void V77();
	virtual void V78();
	virtual void V79();
	virtual void V80();
	virtual void V81();
	virtual void V82();
	virtual void V83();
	virtual void V84();
	virtual void V85();
	virtual void V86();
	virtual Result0* V87();
};

struct Member38_Object
{
	char data[0x8];
};

struct Object
{
	char pad00[0x38];
	Member38_Object k38;
};

struct Result0
{
	char pad00[0x38];
	unsigned __int64 u38;
};

void BGSTypedFormValuePair_ModValues(void*, unsigned __int64, Arg2*, unsigned __int64, unsigned char);

void ModActorValues_f(Object* apThis, unsigned __int64 auiArg1, Arg2* apArg2, unsigned char auiArg3)
{
	Result0* r0 = apArg2->V87();
	BGSTypedFormValuePair_ModValues(&apThis->k38, auiArg1, apArg2, r0->u38, (unsigned char)((unsigned char)auiArg3));
}
}   // namespace f4m_140333040

// @f4 0x140333090
// `anonymous namespace'::GetActorValues   tesobjectarmobridge.cxx:80
namespace f4m_1403330a0 {
struct FUN_1403330a0_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    void*    value; // 0x08
};

// Reasoned: reports the object at 0x38 as a kind-3 result.
struct FUN_1403330a0_Object
{
    bool GetActorValues_f(FUN_1403330a0_Result* result) const;

    uint8_t unk00[0x38];
    void*   value; // 0x38
};

bool FUN_1403330a0_Object::GetActorValues_f(FUN_1403330a0_Result* result) const
{
    void* v = value;
    result->kind = 3;
    result->value = v;
    return true;
}
}   // namespace f4m_1403330a0

// @f4 0x1403330b0
// `anonymous namespace'::ModEnchantments   tesobjectarmobridge.cxx:91
namespace f4m_1403330c0 {
void EnchantmentItem_ModEnchantments();

void ModEnchantments_f(void)
{
    EnchantmentItem_ModEnchantments();
    return;
}
}   // namespace f4m_1403330c0

// @f4 0x1403330c0
// `anonymous namespace'::ModMaterialSwaps   tesobjectarmobridge.cxx:101
namespace f4m_1403330d0 {
void BGSMaterialSwap_ModMaterialSwaps();

void ModMaterialSwaps_f(void)
{
    BGSMaterialSwap_ModMaterialSwaps();
    return;
}
}   // namespace f4m_1403330d0

// @f4 0x1403330d0
// `anonymous namespace'::ModBlockBashImpactData   tesobjectarmobridge.cxx:111
namespace f4m_1403330e0 {
void BGSBlockBashData_ModBlockBashImpactData();

void ModBlockBashImpactData_f(void)
{
    BGSBlockBashData_ModBlockBashImpactData();
    return;
}
}   // namespace f4m_1403330e0

// @f4 0x1403330e0
// `anonymous namespace'::ModBlockBashMaterial   tesobjectarmobridge.cxx:121
namespace f4m_1403330f0 {
void BGSBlockBashData_ModBlockBashMaterial();

void ModBlockBashMaterial_f(void)
{
    BGSBlockBashData_ModBlockBashMaterial();
    return;
}
}   // namespace f4m_1403330f0

// @f4 0x1403330f0
// ModfWeight   tesobjectarmobridge.cxx:136
namespace f4m_140333100 {
extern "C" float Property_Mod_StepValue(void* a, float b, float c, uint8_t d);

struct Cls_140333100 {
    uint8_t unk00[0x40];
    float unk40;
};

extern "C" void ModfWeight_f(Cls_140333100* self, void* a, void* b, uint8_t c)
{
    float xmm2;
    if (b != nullptr) {
        void** vtbl = *reinterpret_cast<void***>(b);
        void* r = reinterpret_cast<void*(*)(void*)>(vtbl[0x2b8 / 8])(b);
        if (r != nullptr) {
            void** vtbl2 = *reinterpret_cast<void***>(b);
            void* r2 = reinterpret_cast<void*(*)(void*)>(vtbl2[0x2b8 / 8])(b);
            xmm2 = *reinterpret_cast<float*>(reinterpret_cast<uint8_t*>(r2) + 0x40);
        } else {
            xmm2 = 0.0f;
        }
    } else {
        xmm2 = 0.0f;
    }
    float xmm1 = self->unk40;
    float result = Property_Mod_StepValue(a, xmm1, xmm2, c);
    self->unk40 = result;
}
}   // namespace f4m_140333100

// @f4 0x140333170
// GetfWeight   tesobjectarmobridge.cxx:136
namespace f4m_140333180 {
struct FUN_140333180_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x40 as a kind-0 result.
struct FUN_140333180_Object
{
    bool GetfWeight_f(FUN_140333180_Result* result) const;

    uint8_t unk00[0x40];
    float   value; // 0x40
};

bool FUN_140333180_Object::GetfWeight_f(FUN_140333180_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}
}   // namespace f4m_140333180

// @f4 0x140333190
// ModuiValue   tesobjectarmobridge.cxx:137
namespace f4m_1403331a0 {
struct LinkedHandleOwner {
    uint8_t unknown00[0x48];
    uint32_t handle;
};

class LinkedHandleSource
{
public:
    virtual void Unknown000();
    virtual void Unknown001();
    virtual void Unknown002();
    virtual void Unknown003();
    virtual void Unknown004();
    virtual void Unknown005();
    virtual void Unknown006();
    virtual void Unknown007();
    virtual void Unknown008();
    virtual void Unknown009();
    virtual void Unknown010();
    virtual void Unknown011();
    virtual void Unknown012();
    virtual void Unknown013();
    virtual void Unknown014();
    virtual void Unknown015();
    virtual void Unknown016();
    virtual void Unknown017();
    virtual void Unknown018();
    virtual void Unknown019();
    virtual void Unknown020();
    virtual void Unknown021();
    virtual void Unknown022();
    virtual void Unknown023();
    virtual void Unknown024();
    virtual void Unknown025();
    virtual void Unknown026();
    virtual void Unknown027();
    virtual void Unknown028();
    virtual void Unknown029();
    virtual void Unknown030();
    virtual void Unknown031();
    virtual void Unknown032();
    virtual void Unknown033();
    virtual void Unknown034();
    virtual void Unknown035();
    virtual void Unknown036();
    virtual void Unknown037();
    virtual void Unknown038();
    virtual void Unknown039();
    virtual void Unknown040();
    virtual void Unknown041();
    virtual void Unknown042();
    virtual void Unknown043();
    virtual void Unknown044();
    virtual void Unknown045();
    virtual void Unknown046();
    virtual void Unknown047();
    virtual void Unknown048();
    virtual void Unknown049();
    virtual void Unknown050();
    virtual void Unknown051();
    virtual void Unknown052();
    virtual void Unknown053();
    virtual void Unknown054();
    virtual void Unknown055();
    virtual void Unknown056();
    virtual void Unknown057();
    virtual void Unknown058();
    virtual void Unknown059();
    virtual void Unknown060();
    virtual void Unknown061();
    virtual void Unknown062();
    virtual void Unknown063();
    virtual void Unknown064();
    virtual void Unknown065();
    virtual void Unknown066();
    virtual void Unknown067();
    virtual void Unknown068();
    virtual void Unknown069();
    virtual void Unknown070();
    virtual void Unknown071();
    virtual void Unknown072();
    virtual void Unknown073();
    virtual void Unknown074();
    virtual void Unknown075();
    virtual void Unknown076();
    virtual void Unknown077();
    virtual void Unknown078();
    virtual void Unknown079();
    virtual void Unknown080();
    virtual void Unknown081();
    virtual void Unknown082();
    virtual void Unknown083();
    virtual void Unknown084();
    virtual void Unknown085();
    virtual void Unknown086();
    virtual LinkedHandleOwner* GetLinkedOwner();  // slot 87
};

uint32_t Property_Mod_StepValue_2(void* table, uint32_t oldHandle, uint32_t newHandle, bool flag);

// src: reasoned name (replaces the owner's handle with the one the source links to, or none)
void UpdateLinkedHandle(LinkedHandleOwner* owner, void* table, LinkedHandleSource* source, bool flag)
{
    uint32_t newHandle = source && source->GetLinkedOwner() ? source->GetLinkedOwner()->handle : 0;
    owner->handle = Property_Mod_StepValue_2(table, owner->handle, newHandle, flag);
}
}   // namespace f4m_1403331a0

// @f4 0x140333210
// GetuiValue   tesobjectarmobridge.cxx:137
namespace f4m_140333220 {
struct FUN_140333220_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports the value at 0x48 as a kind-1 result.
struct FUN_140333220_Object
{
    bool GetuiValue_f(FUN_140333220_Result* result) const;

    uint8_t  unk00[0x48];
    uint32_t value; // 0x48
};

bool FUN_140333220_Object::GetuiValue_f(FUN_140333220_Result* result) const
{
    uint32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}
}   // namespace f4m_140333220

// @f4 0x140333230
// ModuiHealth   tesobjectarmobridge.cxx:138
namespace f4m_140333240 {
struct ValueData
{
    uint64_t unknown00;
    uint64_t unknown08;
    uint64_t unknown10;
    uint64_t unknown18;
    uint64_t unknown20;
    uint64_t unknown28;
    uint64_t unknown30;
    uint64_t unknown38;
    uint64_t unknown40;
    uint32_t unknown48;
    int32_t value;
};

struct ValueSource
{
    typedef ValueData* (*GetData)(ValueSource*);
    GetData* virtualFunctions;

    ValueData* GetValueData() { return virtualFunctions[87](this); }
};

struct ValueModifier;
int32_t Property_Mod_StepValue_2(const ValueModifier* modifier, int32_t value, int32_t sourceValue,
    uint8_t rank);

void ModuiHealth_f(ValueData* target, const ValueModifier* modifier, ValueSource* source,
    uint8_t rank)
{
    int32_t sourceValue = source && source->GetValueData() ? source->GetValueData()->value : 0;
    target->value = Property_Mod_StepValue_2(modifier, target->value, sourceValue, rank);
}
}   // namespace f4m_140333240

// @f4 0x1403332b0
// GetuiHealth   tesobjectarmobridge.cxx:138
namespace f4m_1403332c0 {
struct FUN_1403332c0_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    uint32_t value; // 0x08
};

// Reasoned: reports the value at 0x4c as a kind-1 result.
struct FUN_1403332c0_Object
{
    bool GetuiHealth_f(FUN_1403332c0_Result* result) const;

    uint8_t  unk00[0x4c];
    uint32_t value; // 0x4c
};

bool FUN_1403332c0_Object::GetuiHealth_f(FUN_1403332c0_Result* result) const
{
    uint32_t v = value;
    result->kind = 1;
    result->value = v;
    return true;
}
}   // namespace f4m_1403332c0

// @f4 0x1403332d0
// ModusRating   tesobjectarmobridge.cxx:139
namespace f4m_1403332e0 {
struct Data_1403332e0
{
    char pad00[0x54];
    uint16_t value;                 // 0x54
};

class Source_1403332e0
{
public:
    virtual void Unk000();
    virtual void Unk008();
    virtual void Unk010();
    virtual void Unk018();
    virtual void Unk020();
    virtual void Unk028();
    virtual void Unk030();
    virtual void Unk038();
    virtual void Unk040();
    virtual void Unk048();
    virtual void Unk050();
    virtual void Unk058();
    virtual void Unk060();
    virtual void Unk068();
    virtual void Unk070();
    virtual void Unk078();
    virtual void Unk080();
    virtual void Unk088();
    virtual void Unk090();
    virtual void Unk098();
    virtual void Unk0a0();
    virtual void Unk0a8();
    virtual void Unk0b0();
    virtual void Unk0b8();
    virtual void Unk0c0();
    virtual void Unk0c8();
    virtual void Unk0d0();
    virtual void Unk0d8();
    virtual void Unk0e0();
    virtual void Unk0e8();
    virtual void Unk0f0();
    virtual void Unk0f8();
    virtual void Unk100();
    virtual void Unk108();
    virtual void Unk110();
    virtual void Unk118();
    virtual void Unk120();
    virtual void Unk128();
    virtual void Unk130();
    virtual void Unk138();
    virtual void Unk140();
    virtual void Unk148();
    virtual void Unk150();
    virtual void Unk158();
    virtual void Unk160();
    virtual void Unk168();
    virtual void Unk170();
    virtual void Unk178();
    virtual void Unk180();
    virtual void Unk188();
    virtual void Unk190();
    virtual void Unk198();
    virtual void Unk1a0();
    virtual void Unk1a8();
    virtual void Unk1b0();
    virtual void Unk1b8();
    virtual void Unk1c0();
    virtual void Unk1c8();
    virtual void Unk1d0();
    virtual void Unk1d8();
    virtual void Unk1e0();
    virtual void Unk1e8();
    virtual void Unk1f0();
    virtual void Unk1f8();
    virtual void Unk200();
    virtual void Unk208();
    virtual void Unk210();
    virtual void Unk218();
    virtual void Unk220();
    virtual void Unk228();
    virtual void Unk230();
    virtual void Unk238();
    virtual void Unk240();
    virtual void Unk248();
    virtual void Unk250();
    virtual void Unk258();
    virtual void Unk260();
    virtual void Unk268();
    virtual void Unk270();
    virtual void Unk278();
    virtual void Unk280();
    virtual void Unk288();
    virtual void Unk290();
    virtual void Unk298();
    virtual void Unk2a0();
    virtual void Unk2a8();
    virtual void Unk2b0();
    virtual Data_1403332e0* GetData();      // 0x2b8
};

uint16_t Property_Mod_StepValue_2(void* a, uint32_t current, uint32_t other, uint32_t flag);

struct Holder_1403332e0
{
    char pad00[0x54];
    uint16_t value;                 // 0x54

    void ModusRating_f(void* a, Source_1403332e0* source, uint8_t flag);
};

void Holder_1403332e0::ModusRating_f(void* a, Source_1403332e0* source, uint8_t flag)
{
    uint16_t other;
    if (source && source->GetData())
        other = source->GetData()->value;
    else
        other = 0;
    value = Property_Mod_StepValue_2(a, value, other, flag);
}
}   // namespace f4m_1403332e0

// @f4 0x140333350
// GetusRating   tesobjectarmobridge.cxx:139
namespace f4m_140333360 {
struct TargetStruct
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct SourceStruct
{
    uint8_t unk00[0x54];
    uint16_t unk54;
};

extern "C" uint8_t GetusRating_f(SourceStruct* self, TargetStruct* out)
{
    uint16_t val = self->unk54;

    out->unk00 = 1;
    out->unk08 = val;

    return 1;
}
}   // namespace f4m_140333360

// @f4 0x140333370
// ModusIndex   tesobjectarmobridge.cxx:140
namespace f4m_140333380 {
typedef uint64_t (*StoredCallback1)(uint64_t);
typedef uint64_t (*StoredCallback2)(uint64_t);
uint64_t Property_Mod_StepValue_2(uint64_t, uint64_t, uint64_t, uint64_t);

void ModusIndex_f(int64_t argument1,uint64_t argument2,int64_t *argument3,uint8_t argument4)

{
  uint16_t value1;
  int64_t value2;
  
  if (argument3 != (int64_t *)0x0) {
    value2 = (*reinterpret_cast<const StoredCallback1*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
    if (value2 != 0) {
      value2 = (*reinterpret_cast<const StoredCallback2*>((*argument3 + 0x2b8)))((uint64_t)(argument3));
      value1 = *(uint16_t *)(value2 + 0x56);
      goto finish;
    }
  }
  value1 = 0;
finish:
  value1 = (uint16_t)(Property_Mod_StepValue_2((uint64_t)(argument2),(uint64_t)(*(uint16_t *)(argument1 + 0x56)),(uint64_t)(value1),(uint64_t)(argument4)));
  *(uint16_t *)(argument1 + 0x56) = value1;
  return;
}
}   // namespace f4m_140333380

// @f4 0x1403333f0
// GetusIndex   tesobjectarmobridge.cxx:140
namespace f4m_140333400 {
struct TargetData
{
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
};

struct SourceData
{
    uint8_t unk00[0x56];
    uint16_t unk56;
};

extern "C" uint8_t GetusIndex_f(SourceData* self, TargetData* out)
{
    uint16_t val = self->unk56;

    out->unk00 = 1;
    out->unk08 = val;

    return 1;
}
}   // namespace f4m_140333400

// @f4 0x140333410
// ModfColorRemappingIndex   tesobjectarmobridge.cxx:141
namespace f4m_140333420 {
// Blends one float property of the owner with the same property of the render source's loaded data.
struct LoadedData {
    char unk00[0x44];
    float alpha;               // 0x44
};

// Virtual interface of the render source: only the getter at vtable offset 0x2b8 is used here.
struct RenderSource {
    virtual void unk000();
    virtual void unk008();
    virtual void unk010();
    virtual void unk018();
    virtual void unk020();
    virtual void unk028();
    virtual void unk030();
    virtual void unk038();
    virtual void unk040();
    virtual void unk048();
    virtual void unk050();
    virtual void unk058();
    virtual void unk060();
    virtual void unk068();
    virtual void unk070();
    virtual void unk078();
    virtual void unk080();
    virtual void unk088();
    virtual void unk090();
    virtual void unk098();
    virtual void unk0a0();
    virtual void unk0a8();
    virtual void unk0b0();
    virtual void unk0b8();
    virtual void unk0c0();
    virtual void unk0c8();
    virtual void unk0d0();
    virtual void unk0d8();
    virtual void unk0e0();
    virtual void unk0e8();
    virtual void unk0f0();
    virtual void unk0f8();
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
    virtual void unk1d0();
    virtual void unk1d8();
    virtual void unk1e0();
    virtual void unk1e8();
    virtual void unk1f0();
    virtual void unk1f8();
    virtual void unk200();
    virtual void unk208();
    virtual void unk210();
    virtual void unk218();
    virtual void unk220();
    virtual void unk228();
    virtual void unk230();
    virtual void unk238();
    virtual void unk240();
    virtual void unk248();
    virtual void unk250();
    virtual void unk258();
    virtual void unk260();
    virtual void unk268();
    virtual void unk270();
    virtual void unk278();
    virtual void unk280();
    virtual void unk288();
    virtual void unk290();
    virtual void unk298();
    virtual void unk2a0();
    virtual void unk2a8();
    virtual void unk2b0();
    virtual LoadedData* getData();
};

struct AlphaTarget {
    char unk00[0x44];
    float alpha;               // 0x44

    void ModfColorRemappingIndex_f(void* target, RenderSource* source, bool clamp);
};

float Property_Mod_StepValue(void* target, float current, float limit, bool clamp);

void AlphaTarget::ModfColorRemappingIndex_f(void* target, RenderSource* source, bool clamp)
{
    this->alpha = Property_Mod_StepValue(target, this->alpha,
                                (source != 0 && source->getData() != 0) ? source->getData()->alpha : 0.0f,
                                clamp);
}
}   // namespace f4m_140333420

// @f4 0x140333490
// GetfColorRemappingIndex   tesobjectarmobridge.cxx:141
namespace f4m_1403334a0 {
struct FUN_1403334a0_Result
{
    uint32_t kind;  // 0x00
    uint32_t unk04;
    float    value; // 0x08
};

// Reasoned: reports the float at 0x44 as a kind-0 result.
struct FUN_1403334a0_Object
{
    bool GetfColorRemappingIndex_f(FUN_1403334a0_Result* result) const;

    uint8_t unk00[0x44];
    float   value; // 0x44
};

bool FUN_1403334a0_Object::GetfColorRemappingIndex_f(FUN_1403334a0_Result* result) const
{
    float v = value;
    result->kind = 0;
    result->value = v;
    return true;
}
}   // namespace f4m_1403334a0

// @f4 0x1403334b0
// <lambda_34395131cc1e3f21200cfd457b607910>::<lambda_34395131cc1e3f21200cfd457b607910>   bsqueuedresourcecollection.h:216
namespace f4m_1403334c0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_34395131_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1403334c0

// @f4 0x1403334c0
// <lambda_34395131cc1e3f21200cfd457b607910>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403334d0 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_2(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_34395131_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_2(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403334d0

// @f4 0x140333540
// <lambda_c08968f6719be8b7e3e000efeb785346>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140333550 {
extern void* DAT_1438ccfd8;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c08968f6_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd8) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_140333550

// @f4 0x1403335c0
// <lambda_c7627856a033fe9f338ca21047a055ca>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1403335d0 {
extern void* DAT_1458cd0a0;

void BSResource_Streamer_RescheduleEntry(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_c7627856_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry(static_cast<char*>(DAT_1458cd0a0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1403335d0

// @f4 0x140333650
// <lambda_cf880af0e7033164783bae708d48d143>::operator()   bgsmod_bridge.h:107
namespace f4m_140333660 {
struct ObjectTarget
{
    void* unknown000;
};

struct Object
{
    ObjectTarget* unknown000;
    ObjectTarget* unknown008;
};

struct Source
{
    uint8_t unknown000[0xc2];
    uint8_t unknown0c2;
};

struct Indexed
{
    uint8_t unknown000[8];
    uint32_t index;
};

typedef void (*DispatchHandler)(void*, Indexed*, void*, void*);

struct HandlerEntry
{
    DispatchHandler handler;
    uint8_t unknown008[0x28];
};

extern HandlerEntry Property_Bridge_PropertyA[];

int lambda_cf880af0_op_call(Object* object, Source* source, Indexed* indexed, void* context)
{
    if (source == NULL || source->unknown0c2 == 0 || source->unknown0c2 == 0x1d)
    {
        uint32_t selector = indexed->index & 0x7ff;
        if (selector < 0xe)
        {
            DispatchHandler handler = Property_Bridge_PropertyA[selector].handler;
            if (handler != NULL)
            {
                handler(object->unknown000->unknown000, indexed, object->unknown008->unknown000, context);
            }
        }
    }
    return 1;
}
}   // namespace f4m_140333660

// @f4 0x1403336e0
// <lambda_ba64cfdf97ce954f6ab0d2969892edd4>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403336f0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ba64cfdf_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_1403336f0

// @f4 0x140333730
// <lambda_ba64cfdf97ce954f6ab0d2969892edd4>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140333740 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_ba64cfdf(ManagedObject* const& object)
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
}   // namespace f4m_140333740

// @f4 0x1403337b0
// <lambda_8a4aac9bf1f6b00d897b671c446a1049>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1403337c0 {
extern void* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* context, void* entry);

bool lambda_8a4aac9b_op_call(void*, void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1403337c0

// @f4 0x1403337d0
// <lambda_8a4aac9bf1f6b00d897b671c446a1049>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1403337e0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_8a4aac9b(void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1403337e0

// @f4 0x140333820
// <lambda_174d3e1428f5b5ce7ceb1a215478a52a>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140333830 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_174d3e14_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140333830

// @f4 0x140333870
// <lambda_174d3e1428f5b5ce7ceb1a215478a52a>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140333880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_174d3e14(ManagedObject* const& object)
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
}   // namespace f4m_140333880

// @f4 0x140333900
// <lambda_f58185c54a5fd6d63b1c3ed375cbd035>::operator()   bgsobjectinstanceextra.h:212
namespace f4m_140333910 {
struct ConditionEntry {
    uint64_t unk00;
    uint32_t flags;
};

struct TESForm {
    uint8_t unk00[0xc2];
    uint8_t subType;
};

typedef void (*ConditionHandler)(void* first, ConditionEntry* entry, void* second, uint8_t flag);

struct HandlerInfo {
    ConditionHandler handler;
    uint8_t unk08[0x28];
};

extern HandlerInfo Property_Bridge_PropertyA[];

struct HandlerArgs {
    void** first;
    void** second;
};

struct ConditionVisitor {
    int32_t* mode;
    bool* sawFirst;
    bool* sawSecond;
    HandlerArgs* args;
    TESForm** form;
    uint8_t* flag;
};

// Records which group the entry is in and runs its handler when it matches the mode.
uint32_t lambda_f58185c5_op_call(ConditionVisitor* visitor, ConditionEntry* entry) {
    if (*visitor->mode != 3) {
        uint32_t group = (entry->flags >> 11) & 3;
        if (group == 1) {
            *visitor->sawFirst = true;
        } else if (group == 2) {
            *visitor->sawSecond = true;
        }
    }
    int32_t mode = *visitor->mode;
    if (mode == 3 || static_cast<int32_t>((entry->flags >> 11) & 3) == mode) {
        uint8_t flag = *visitor->flag;
        TESForm* form = *visitor->form;
        HandlerArgs* args = visitor->args;
        if (!form || form->subType == 0 || form->subType == 0x1d) {
            uint32_t index = entry->flags & 0x7ff;
            if (index < 14) {
                ConditionHandler handler = Property_Bridge_PropertyA[index].handler;
                if (handler) {
                    handler(*args->first, entry, *args->second, flag);
                }
            }
        }
    }
    return 1;
}
}   // namespace f4m_140333910

// @f4 0x1403339d0
// <lambda_60d6435bcf2788754c0729abed6e77b1>::operator()   bgsobjectinstanceextra.h:237
namespace f4m_1403339e0 {
namespace BSContainer { enum ForEachResult { Stop, Continue, SkipChildren }; }
namespace BGSMod { namespace Attachment {
    class Mod {
    public:
        char QPriority() const { return reinterpret_cast<const char*>(this)[0xc5]; }
    };
} }

template<class T>
class BSScrapArray : protected BSScrapArrayAllocator, public BSTArrayBase {
public:
    const T& operator[](unsigned int i) const { return static_cast<const T*>(data)[i]; }
    bool Insert(unsigned int i, const T& item) {
        if (!InsertUninitialized(BSTArrayAllocatorFunctor<BSScrapArrayAllocator>(this), data, QAllocSize(), i, sizeof(T)))
            return false;
        new (static_cast<T*>(data) + i) T(item);
        return true;
    }
};

// src: PC_PDB_2019 0x1403339e0 (TESObjectARMO priority-collecting lambda)
struct ArmorModPriorityCollector {
    BSScrapArray<char>& priorities;
    BSContainer::ForEachResult operator()(const BGSMod::Attachment::Mod& mod, unsigned int) const;
};

BSContainer::ForEachResult ArmorModPriorityCollector::operator()(const BGSMod::Attachment::Mod& mod, unsigned int) const
{
    const char priority = mod.QPriority();
    unsigned int i = 0;
    while (i < priorities.size) {
        char existing = priorities[i];
        if (existing == priority)
            i = UINT32_MAX;
        else if (existing > priority)
            break;
        else
            ++i;
    }
    if (i != UINT32_MAX)
        priorities.Insert(i, priority);
    return BSContainer::Continue;
}
}   // namespace f4m_1403339e0

// @f4 0x140333aa0
// <lambda_f59740d4440f79f1a9ac80d8c65fc323>::operator()   bgsobjectinstanceextra.h:289
namespace f4m_140333ab0 {
extern "C" void BGSMod_Container_ForEachPropertyMod(void* self, void* param);

struct FUN_140333ab0_Struct
{
    uint8_t* unk00;
    uint8_t* unk08;
    void** unk10;
    uint8_t* unk18;
    void* unk20;
};

extern "C" int32_t lambda_f59740d4_op_call(FUN_140333ab0_Struct* self, uint8_t* param_rdx, void* param_r8, uint8_t param_r9b)
{
    if (*self->unk00 != 0)
    {
        uint8_t val = *self->unk08;
        if (param_rdx[0xc5] != val)
        {
            return 1;
        }
    }

    *self->unk10 = param_rdx;
    *self->unk18 = param_r9b;
    BGSMod_Container_ForEachPropertyMod(param_rdx + 0x88, self->unk20);
    *self->unk10 = nullptr;
    *self->unk18 = 1;
    return 1;
}
}   // namespace f4m_140333ab0

// @f4 0x140333b90
// <lambda_42a667ecb4625883dc48531ed4bb6aef>::operator()   bgsobjectinstanceextra.h:190
namespace f4m_140333ba0 {
struct WorkItem;

// Pointers to the fields a worker writes its progress into.
struct WorkState
{
    bool* inUse;            // 0x00
    uint8_t* ownerId;       // 0x08
    WorkItem** current;     // 0x10
    uint8_t* state;         // 0x18
    void* context;          // 0x20
};

// The caller's view of the worker that owns the state.
struct WorkerContext
{
    bool* active;           // 0x00
    WorkState* state;       // 0x08
};

// The part of a work item that is handed to the worker.
struct WorkSection
{
    uint8_t unknown[0x3D];
};

struct WorkItem
{
    uint8_t unknown00[0x10];
    uint32_t flags;         // 0x10
    uint8_t unknown14[0x74];
    WorkSection section;    // 0x88
    uint8_t ownerId;        // 0xC5
};

// The request that describes the work to perform.
struct WorkRequest
{
    uint8_t unknown0[5];
    uint8_t priority;       // 0x05
    bool skip;              // 0x06
};

extern void BGSMod_Container_ForEachPropertyMod(WorkSection* section, void* context);

int lambda_42a667ec_op_call(WorkerContext* context, WorkItem* item, WorkRequest* request)
{
    if (request->skip)
        return 1;

    if (*context->active)
    {
        const bool selected = ((item->flags >> 7) & 1) != 0;
        if (selected)
            return 1;
    }

    uint8_t priority = request->priority;
    WorkState* state = context->state;
    if (*state->inUse && item->ownerId != *state->ownerId)
        return 1;

    *state->current = item;
    *state->state = priority;
    BGSMod_Container_ForEachPropertyMod(&item->section, state->context);
    *state->current = 0;
    *state->state = 1;
    return 1;
}
}   // namespace f4m_140333ba0

// @f4 0x140333c30
// <lambda_aed367fd64e06bf9b0d49122b8315e87>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140333c40 {
// addr: 0x140333c40
// src: reasoned

struct TESForm_140333c40
{
    void* vtable;
    uint8_t unk08[8];
    uint32_t flags;
    uint32_t formID;

    bool IsFlagged() const { return (flags >> 7) & 1; }
};

TESForm_140333c40* BGSObjectInstanceExtra_GetModFromID(uint32_t formID);

struct Entry_140333c40
{
    uint32_t formID;
    uint8_t unk04;
    uint8_t unk05;
    uint8_t unk06;
};

struct Target_140333c40
{
    int lambda_60d6435b_op_call(TESForm_140333c40* form, uint8_t value);
};

struct VisitContext_140333c40
{
    bool* skipFlagged;
    Target_140333c40* target;

    int Visit(TESForm_140333c40* form, const Entry_140333c40* entry)
    {
        int result = 1;
        if (!entry->unk06 && (!*skipFlagged || !form->IsFlagged()))
            result = target->lambda_60d6435b_op_call(form, entry->unk04);
        return result;
    }
};

struct EntryVisitor_140333c40
{
    VisitContext_140333c40* context;

    int lambda_aed367fd_op_call(const Entry_140333c40* entry);
};

int EntryVisitor_140333c40::lambda_aed367fd_op_call(const Entry_140333c40* entry)
{
    int result = 1;
    TESForm_140333c40* form = BGSObjectInstanceExtra_GetModFromID(entry->formID);
    if (form)
        result = context->Visit(form, entry);
    return result;
}
}   // namespace f4m_140333c40

// @f4 0x140333cb0
// <lambda_714ba34b24674ea7f8bc55fd0d4f9c5b>::operator()   bgsobjectinstanceextra.h:164
namespace f4m_140333cc0 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t value);
int lambda_42a667ec_op_call(void* object, void* found, uint32_t* source);

int lambda_714ba34b_op_call(void** object, uint32_t* source)
{
    void* found = BGSObjectInstanceExtra_GetModFromID(*source);
    if (found != NULL)
        return lambda_42a667ec_op_call(*object, found, source);
    return 1;
}
}   // namespace f4m_140333cc0

// @f4 0x140333d80
// BGSMod::Property::Mod::Apply<unsigned short>   bgsmod_property.h:176
namespace f4m_140333d90 {
extern "C" int Property_Mod_StepValue_2(void* object, uint32_t value, uint32_t other, bool flag);

// src: reasoned name — recomputes a 16-bit coordinate from the object grid state.
void Property_Mod_Apply(void* object, uint16_t* value, uint16_t* other, bool flag)
{
    *value = (uint16_t)Property_Mod_StepValue_2(object, *value, *other, flag);
}
}   // namespace f4m_140333d90

// @f4 0x140333da0
// BGSMod::Property::Mod::Apply<int>   bgsmod_property.h:176
namespace f4m_140333db0 {
struct Arg2;
struct Arg1;

struct Arg2
{
	unsigned int u0;
};

struct Arg1
{
	unsigned int u0;
};

unsigned int Property_Mod_StepValue_2(unsigned __int64, unsigned int, unsigned int);

void Property_Mod_Apply_2(unsigned __int64 auiArg0, Arg1* apArg1, Arg2* apArg2)
{
	unsigned int r0 = Property_Mod_StepValue_2(auiArg0, apArg1->u0, apArg2->u0);
	unsigned __int64 v0 = r0;
	apArg1->u0 = (unsigned int)v0;
}
}   // namespace f4m_140333db0

// @f4 0x140333dc0
// BGSMod::Property::Mod::Apply<float>   bgsmod_property.h:176
namespace f4m_140333dd0 {
float Property_Mod_StepValue(uint64_t, float, float);

float Property_Mod_Apply_3(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    const float value1 = *reinterpret_cast<const float*>(arg3);
    const float value2 = *reinterpret_cast<const float*>(arg2);
    const float callResult1 = Property_Mod_StepValue(arg1, value2, value1);
    *reinterpret_cast<float*>(arg2) = callResult1;
    return callResult1;
}
}   // namespace f4m_140333dd0

// @f4 0x140333e40
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::CopyTo<BGSMaterialSwap *,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140333e50 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140333e50Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140333e50Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140333e50Iterator {
public:
    explicit Unknown140333e50Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140333e50Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140333e50Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140333e50Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140333e50Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140333e50Item* T;

    Unknown140333e50Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140333e50Iterator<const T>(first);
    }
    Unknown140333e50Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140333e50Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140333e50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140333e50Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_SetSize(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo(const Unknown140333e50Array* source, Unknown140333e50Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_SetSize(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140333e50

// @f4 0x140333fd0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::CopyTo<EnchantmentItem *,BSTArrayHeapAllocator>   bstarray.inl:166
namespace f4m_140333fe0 {
// BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> and BSTArrayBase::IAllocatorFunctor vtables.  src: RTTI
extern const void* DAT_142c4a948[];
extern const void* DAT_142c496c8[];

// A BSTArrayAllocatorFunctor<BSTArrayHeapAllocator>, its vtable set by hand.
struct Unknown140333fe0Functor {
    const void* const* vtable;
    BSTArrayHeapAllocator* allocator;
};

bool BSTArrayBase_SetAllocSize(BSTArrayBase* base, Unknown140333fe0Functor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// A position in a BSTArray.
template <class T>
class Unknown140333fe0Iterator {
public:
    explicit Unknown140333fe0Iterator(T* item) : item(item) {}
    T*& Get() { return item; }
    T& operator*() const { return *item; }
    Unknown140333fe0Iterator& operator++()
    {
        ++Get();
        return *this;
    }
    bool operator!=(const Unknown140333fe0Iterator& other) const { return item != other.item; }

    T* item;
};

class Unknown140333fe0Item;

// A BSTArray of pointers on the heap allocator.
class Unknown140333fe0Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    typedef Unknown140333fe0Item* T;

    Unknown140333fe0Iterator<const T> begin() const
    {
        const T* first = nullptr;
        if (size) {
            first = static_cast<const T*>(data);
        }
        return Unknown140333fe0Iterator<const T>(first);
    }
    Unknown140333fe0Iterator<const T> end() const
    {
        const T* last;
        if (size == 0) {
            last = nullptr;
        } else {
            last = static_cast<const T*>(data) + size;
        }
        return Unknown140333fe0Iterator<const T>(last);
    }

    T* Data() const { return static_cast<T*>(data); }

    void Add(const T& item)
    {
        Unknown140333fe0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        uint32_t index = AddUninitialized(reinterpret_cast<IAllocatorFunctor&>(functor), capacity, sizeof(T));
        functor.vtable = DAT_142c496c8;
        if (index != (uint32_t)-1) {
            T* slot = Data() + index;
            if (slot) {
                *slot = item;
            }
        }
    }

    bool Reserve(uint32_t count)
    {
        Unknown140333fe0Functor functor;
        functor.vtable = DAT_142c4a948;
        functor.allocator = this;
        return BSTArrayBase_SetAllocSize(this, functor, capacity, count, sizeof(T));
    }

    void BSTArray_SetSize_2(uint32_t count);
};

// Copies the items of source into target, reusing target's items first and adding the rest; false when target
// cannot be grown.
bool BSTArray_CopyTo_2(const Unknown140333fe0Array* source, Unknown140333fe0Array* target)
{
    bool result = true;
    if (target->size >= source->size) {
        uint32_t i = 0;
        for (auto& item : *source) {
            target->Data()[i++] = item;
        }
        target->BSTArray_SetSize_2(source->size);
    } else if (target->capacity >= source->size || target->Reserve(source->size)) {
        uint32_t i = 0;
        uint32_t count = target->size;
        for (auto& item : *source) {
            if (i < count) {
                target->Data()[i] = item;
                ++i;
            } else {
                target->Add(item);
            }
        }
    } else {
        result = false;
    }
    return result;
}
}   // namespace f4m_140333fe0

// @f4 0x140334160
// BGSObjectInstanceExtra::ForEachAttachmentAndIndex<<lambda_60d6435bcf2788754c0729abed6e77b1> >   bgsobjectinstanceextra.h:175
namespace f4m_140334170 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentAndIndex(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData(object, &holderPtr);
}
}   // namespace f4m_140334170

// @f4 0x140334190
// BGSObjectInstanceExtra::ForEachAttachmentIndexAndRank<<lambda_f59740d4440f79f1a9ac80d8c65fc323> >   bgsobjectinstanceextra.h:188
namespace f4m_1403341a0 {
struct Holder
{
    uint8_t* flagPtr;
    void* unknown008;
};

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, Holder** holder);

void BGSObjectInstanceExtra_ForEachAttachmentIndexAndRank(void* object, void* value, uint8_t flag)
{
    Holder holder;
    holder.flagPtr = &flag;
    holder.unknown008 = value;
    Holder* holderPtr = &holder;
    BGSObjectInstanceExtra_ForEachModIndexData_2(object, &holderPtr);
}
}   // namespace f4m_1403341a0

// @f4 0x1403341c0
// BGSObjectInstanceExtra::ForEachMod<<lambda_42a667ecb4625883dc48531ed4bb6aef> >   bgsobjectinstanceextra.h:162
namespace f4m_1403341d0 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData_2(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData_2(owner, &saved);
}
}   // namespace f4m_1403341d0

// @f4 0x1403341e0
// BGSObjectInstanceExtra::ForEachMod<<lambda_818ab99c6afedbf2f120f4e91501ff4b> >   bgsobjectinstanceextra.h:162
namespace f4m_1403341f0 {
// Second argument points at an 8-byte value the callee reads.
void BGSObjectInstanceExtra_ForEachModIndexData(void* owner, void* value);

void BGSObjectInstanceExtra_ForEachMod_2(void* owner, void* value)
{
    void* saved = value;
    BGSObjectInstanceExtra_ForEachModIndexData(owner, &saved);
}
}   // namespace f4m_1403341f0

// @f4 0x140334200
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_714ba34b24674ea7f8bc55fd0d4f9c5b> >   bgsobjectinstanceextra.h:144
namespace f4m_140334210 {
void* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);

struct RecordTable_140334210 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140334210 {
    uint32_t formId;    
    uint32_t unk04;     
};

struct TableOwner_140334210 {
    void* unk00;          
    void* unk08;          
    void* unk10;          
    RecordTable_140334210* table;   
};

int lambda_42a667ec_op_call(void* context, void* record, TableEntry_140334210* entry);

void BGSObjectInstanceExtra_ForEachModIndexData_2(void* object, void* contextPtr)
{
    TableOwner_140334210* owner = (TableOwner_140334210*)object;
    void** context = (void**)contextPtr;
    RecordTable_140334210* table = owner->table;
    if (table == 0)
        return;

    uint32_t count = 0;
    TableEntry_140334210* entries = 0;
    uint32_t index;

    if (table->payload != 0)
    {
        uint8_t* trailer = table->payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 1; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 0)
                {
                    count = *(uint32_t*)trailer >> 3;
                    entries = (TableEntry_140334210*)(table->payload + offset);
                    count &= 0x1fffff;
                    goto scan;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }
    entries = 0;
    count = 0;

scan:
    for (index = 0; index < count; ++index)
    {
        TableEntry_140334210* entry = &entries[index];
        void* record = BGSObjectInstanceExtra_GetModFromID(entry->formId);
        if (record != 0)
        {
            if (lambda_42a667ec_op_call(*context, record, entry) == 0)
                break;
        }
    }
}
}   // namespace f4m_140334210

// @f4 0x1403342d0
// BGSObjectInstanceExtra::ForEachModIndexData<<lambda_aed367fd64e06bf9b0d49122b8315e87> >   bgsobjectinstanceextra.h:144
namespace f4m_1403342e0 {
struct TESForm
{
    void* methods;
    void* sourceFiles;
    uint32_t flags;

    bool IsExcluded() const { return (static_cast<uint8_t>(flags >> 7) & 1) != 0; }
};

struct SerializedForm
{
    uint32_t id;
    uint8_t kind;
    uint8_t state;
    bool skip;
};

struct BlockHeader
{
    uint32_t length : 24;
    uint32_t kind : 8;
};

struct FormBlock
{
    const uint8_t* bytes;
    uint32_t headerOffset;

    void GetForms(const SerializedForm*& forms, uint32_t& count) const
    {
        if (bytes)
        {
            const BlockHeader* header = reinterpret_cast<const BlockHeader*>(bytes + headerOffset);
            if (header)
            {
                uint32_t dataOffset = 0;
                uint32_t index = 0;
                do
                {
                    if (header->kind == 0)
                    {
                        forms = reinterpret_cast<const SerializedForm*>(bytes + dataOffset);
                        count = header->length / sizeof(SerializedForm);
                        return;
                    }
                    if (header->kind == 0xff)
                        break;
                    dataOffset += header->length;
                    ++header;
                    ++index;
                } while (index < 1);
            }
        }
        forms = 0;
        count = 0;
    }
};

struct FormFilter
{
    const bool* excludeFlagged;
    void* result;
};

struct FormData
{
    void* owner;
    void* storage;
    void* metadata;
    FormBlock* block;
};

TESForm* BGSObjectInstanceExtra_GetModFromID(uint32_t formId);
uint32_t lambda_60d6435b_op_call(void* result, TESForm* form, uint8_t kind);

void BGSObjectInstanceExtra_ForEachModIndexData(const FormData* data, FormFilter* const* filter)
{
    if (data->block)
    {
        const SerializedForm* forms;
        uint32_t count;
        data->block->GetForms(forms, count);
        for (uint32_t index = 0; index < count; ++index)
        {
            const SerializedForm& entry = forms[index];
            TESForm* form = BGSObjectInstanceExtra_GetModFromID(entry.id);
            if (form)
            {
                FormFilter* settings = *filter;
                if (!entry.skip && (!*settings->excludeFlagged || !form->IsExcluded()))
                {
                    if (lambda_60d6435b_op_call(settings->result, form, entry.kind) == 0)
                        break;
                }
            }
        }
    }
}
}   // namespace f4m_1403342e0

// @f4 0x140334870
// BGSMod::Container::ForEachPropertyMod<<lambda_f58185c54a5fd6d63b1c3ed375cbd035> >   bgsmod_container.h:312
namespace f4m_140334880 {
struct RecordTable_140334880 {
    uint8_t* payload;   
    uint32_t length;    
    uint32_t unk0c;     
};

struct TableEntry_140334880 {
    uint64_t unk00;     
    uint64_t unk08;     
};

int lambda_f58185c5_op_call(void* context, TableEntry_140334880* entry);

int BGSMod_Container_ForEachPropertyMod(RecordTable_140334880* table, void* context)
{
    uint32_t count = 0;
    TableEntry_140334880* entries = 0;
    uint32_t index = 0;
    int result;

    uint8_t* payload = table->payload;
    if (payload != 0)
    {
        uint8_t* trailer = payload + table->length;
        if (trailer != 0)
        {
            uint32_t offset = 0;
            for (uint32_t scan = 0; scan < 2; ++scan)
            {
                uint8_t tag = trailer[3];
                if (tag == 1)
                {
                    count = *(uint32_t*)trailer >> 4;
                    entries = (TableEntry_140334880*)(payload + offset);
                    count &= 0xfffff;
                    goto scanLoop;
                }
                if (tag == 0xff)
                    break;
                offset += *(uint32_t*)trailer & 0xffffff;
                trailer += 4;
            }
        }
    }

    entries = 0;
    count = 0;

scanLoop:
    result = 1;
    do
    {
        if (index >= count)
            break;
        result = lambda_f58185c5_op_call(context, &entries[index]);
        ++index;
    } while (result == 1);

    return result;
}
}   // namespace f4m_140334880

// @f4 0x140334960
// TESForm::InitItemTT<TESObjectARMO,TESForm::DefaultFormIDResolver<TESObjectARMO> >   tesform.h:1165
#pragma push_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma push_macro("F4_FORM_REFERENCE_TESObjectARMO_DEFINED")
namespace f4m_140334970 {
class TESFile;
#ifndef F4_FORM_REFERENCE_BASE_DEFINED
#define F4_FORM_REFERENCE_BASE_DEFINED
template <class T>
union FormReference {
    uint32_t id;
    T* form;
};
#endif

#ifndef F4_FORM_REFERENCE_TESObjectARMO_DEFINED
#define F4_FORM_REFERENCE_TESObjectARMO_DEFINED
class TESObjectARMO : public TESForm {};
#endif

extern TESFile* TESForm_GetFile(TESForm* owner, int index);
extern void TESForm_AddCompileIndex(uint32_t& id, TESFile* file);
extern TESForm* TESForm_GetFormByNumericID(uint32_t id);

bool TESForm_InitItemTT(FormReference<TESObjectARMO>& reference, uint32_t& id, TESForm* owner)
{
    bool resolved = true;
    id = reference.id;
    if (id && owner) {
        TESForm_AddCompileIndex(id, TESForm_GetFile(owner, -1));
        TESForm* form = TESForm_GetFormByNumericID(id);
        reference.form = dynamic_cast<TESObjectARMO*>(form);
        resolved = reference.form != 0;
    }
    return resolved;
}
}   // namespace f4m_140334970
#pragma pop_macro("F4_FORM_REFERENCE_BASE_DEFINED")
#pragma pop_macro("F4_FORM_REFERENCE_TESObjectARMO_DEFINED")

// @f4 0x1403349f0
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140334a00 {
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
}   // namespace f4m_140334a00

// @f4 0x140334a10
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140334a20 {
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
}   // namespace f4m_140334a20

// @f4 0x140334a30
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>   bstarray.inl:43
namespace f4m_140334a40 {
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
}   // namespace f4m_140334a40

// @f4 0x140334a80
// ConcreteBoundObjectFormFactory<TESObjectARMO,29,1,1>::ConcreteBoundObjectFormFactory<TESObjectARMO,29,1,1>   tesobject.h:147
namespace f4m_140334a90 {
uint64_t IFormFactory_RegisterFormFactory(uint8_t, uint64_t);

extern unsigned char DAT_142c7c1e8[];
extern unsigned char DAT_142c7c288[];

uint64_t ConcreteBoundObjectFormFactory_ctor(uint64_t arg1, uint64_t arg2, uint64_t arg3)
{
    *reinterpret_cast<uint64_t*>(arg1 + 0x8) = arg2;
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7c1e8);
    IFormFactory_RegisterFormFactory(0x1d, arg1);
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_142c7c288);
    *reinterpret_cast<uint64_t*>(arg1 + 0x10) = arg3;
    return arg1;
}
}   // namespace f4m_140334a90

// @f4 0x140334ad0
// ConcreteFormFactory<TESObjectARMO,29>::ConcreteFormFactory<TESObjectARMO,29>   tesform.h:206
namespace f4m_140334ae0 {
class TESForm;
class TESObjectARMO;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMO, 29>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(29, this);
}
}   // namespace f4m_140334ae0

// @f4 0x140334bc0
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::~BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140334bd0 {
struct BGSMaterialSwap;  // BGSMaterialSwap
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<BGSMaterialSwap*, BSTArrayHeapAllocator>
struct BGSMaterialSwapPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void BGSMaterialSwapPtrArray::BSTArray_dtor()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140334bd0

// @f4 0x140334c00
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::~BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140334c10 {
struct EnchantmentItem;  // EnchantmentItem
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<EnchantmentItem*, BSTArrayHeapAllocator>
struct EnchantmentItemPtrArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_2();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void EnchantmentItemPtrArray::BSTArray_dtor_2()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140334c10

// @f4 0x140334c40
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::~BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>   bstarray.inl:155
namespace f4m_140334c50 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon
// BSTArrayBase::~BSTArrayBase  // src: modding community (Buffout 4 PDB)
void BSTArrayBase_dtor(BSTArrayBase* array);
// BSTArrayHeapAllocator::~BSTArrayHeapAllocator  // src: modding community (Buffout 4 PDB)
void BSTArrayHeapAllocator_dtor(BSTArrayHeapAllocator* allocator);

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_dtor_3();  // BSTArray::~BSTArray  // src: modding community (Buffout 4 PDB)
};

// Destroys the array: frees the block (the items need no destructor), then runs the base destructors.
void TESObjectARMO_ArmorAddonArray::BSTArray_dtor_3()
{
    if (data) {
        Deallocate();
        size = 0;
    }
    BSTArrayBase_dtor(this);
    BSTArrayHeapAllocator_dtor(this);
}
}   // namespace f4m_140334c50

// @f4 0x140334cb0
// ConcreteFormFactory<TESObjectARMO,29>::~ConcreteFormFactory<TESObjectARMO,29>   tesform.h:207
namespace f4m_140334cc0 {
class TESForm;
class TESObjectARMO;

// Makes the forms of one type; the factories are kept in a table by form type.  src: RTTI
class IFormFactory {
public:
    IFormFactory(const char* name)
        : name(name)
    {
    }

    virtual TESForm* Create() = 0;

    // IFormFactory::RegisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_RegisterFormFactory(uint8_t formType, IFormFactory* factory);
    // IFormFactory::UnregisterFormFactory  // src: modding community (Buffout 4 PDB)
    static void IFormFactory_UnregisterFormFactory(uint8_t formType);

    const char* name;
};

// IFormFactory::~IFormFactory  // src: modding community (Buffout 4 PDB)
void IFormFactory_dtor(IFormFactory* factory);

// The factory of the forms of type FormType, which are T objects.  src: RTTI
template <class T, int FormType>
class ConcreteFormFactory : public IFormFactory {
public:
    ConcreteFormFactory(const char* name);
    virtual ~ConcreteFormFactory();
    virtual TESForm* Create();
};

// src: modding community (Buffout 4 PDB)
template <>
ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(29);
    IFormFactory_dtor(this);
}
}   // namespace f4m_140334cc0

// @f4 0x140334d10
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::operator==   bgsmod_bridge.h:326
namespace f4m_140334d20 {
// addr: 0x140334d20
// src: reasoned name — compares a stored name with an optional name, ignoring case.

bool Bridge_Entry_op_equals(const void *object, const char *name) {
  const char *stored = *reinterpret_cast<const char *const *>(
      static_cast<const uint8_t *>(object) + 0x10);
  return (stored && name) ? (_stricmp(stored, name) == 0) : false;
}
}   // namespace f4m_140334d20

// @f4 0x140334db0
// TESForm::DefaultFormIDResolver<TESObjectARMO>::operator()   tesform.h:1147
namespace f4m_140334dc0 {
// src: RTTI
class TESObjectARMO : public TESForm {
};

struct Context;
TESForm* TESForm_GetFormByNumericID(uint32_t formID);

// Looks the form id up and returns it only if it is a TESObjectARMO.
TESObjectARMO* TESForm_DefaultFormIDResolver_op_call(Context* context, const uint32_t* formID)
{
    return dynamic_cast<TESObjectARMO*>(TESForm_GetFormByNumericID(*formID));
}
}   // namespace f4m_140334dc0

// @f4 0x140334de0
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::Entry::operator()   bgsmod_bridge.h:298
namespace f4m_140334df0 {
typedef void (*Callback_140334df0)(void* a, void* b, void* c, bool d);

struct Holder_140334df0 {
    Callback_140334df0 callback;
    void Bridge_Entry_op_call(void* a, void* b, void* c, bool d);
};

void Holder_140334df0::Bridge_Entry_op_call(void* a, void* b, void* c, bool d)
{
    if (callback)
        callback(a, b, c, d);
}
}   // namespace f4m_140334df0

// @f4 0x140334ee0
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140334ef0 {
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
}   // namespace f4m_140334ef0

// @f4 0x140334f60
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::`scalar deleting destructor'
namespace f4m_140334f70 {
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
void* BSTArray_scalar_deleting_destructor_2(ArrayObject* object, uint32_t flags)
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
}   // namespace f4m_140334f70

// @f4 0x140334fe0
// ConcreteBoundObjectFormFactory<TESObjectARMO,29,1,1>::`scalar deleting destructor'
namespace f4m_140334ff0 {
class TESObjectARMO;
struct MemoryManager;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;

void IFormFactory_UnregisterFormFactory(uint8_t formType);
void IFormFactory_dtor(void* factory);
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* memory, bool aligned);

template <class Form, uint8_t FormType>
class ConcreteFormFactory
{
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};

typedef ConcreteFormFactory<TESObjectARMO, 0x1d> ArmorFormFactory;

ArmorFormFactory* ConcreteBoundObjectFormFactory_scalar_deleting_destructor(ArmorFormFactory* factory, unsigned int flags)
{
    factory->ArmorFormFactory::~ArmorFormFactory();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, factory, false);
    }
    return factory;
}
}   // namespace f4m_140334ff0

// @f4 0x140335050
// ConcreteFormFactory<TESObjectARMO,29>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_140335060 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class TESObjectARMO;
#ifndef CONCRETE_FORM_FACTORY_DECLARED
#define CONCRETE_FORM_FACTORY_DECLARED
template<class Form, int FormType>
class ConcreteFormFactory {
public:
    virtual ~ConcreteFormFactory()
    {
        IFormFactory_UnregisterFormFactory(FormType);
        IFormFactory_dtor(this);
    }
};
#endif

ConcreteFormFactory<TESObjectARMO, 29>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<TESObjectARMO, 29>* object, unsigned int flags)
{
    object->ConcreteFormFactory<TESObjectARMO, 29>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_140335060
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1403350c0
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::`scalar deleting destructor'
namespace f4m_1403350d0 {
void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern const void* const DAT_142c7c1e8[];
void IFormFactory_dtor(void* object);
extern unsigned char DAT_1438cc980[];
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(void* allocator, int* initializationState);
void MemoryManager_Deallocate(void* allocator, void* storage, bool aligned);

// src: RTTI ConcreteObjectFormFactoryOfTESObjectARMO; REASONED destroys the object and conditionally releases its storage.
void* DeleteConcreteObjectFormFactoryOfTESObjectARMO(void* object, uint32_t flags) {
    *static_cast<const void* const**>(object) = DAT_142c7c1e8;
    IFormFactory_UnregisterFormFactory(29);
    IFormFactory_dtor(object);
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1403350d0

// @f4 0x140335130
// TESObjectARMO::InstanceData::`scalar deleting destructor'
namespace f4m_140335140 {
extern const unsigned char DAT_142c7b788[];
extern void (*DAT_142c7b7b0)(void* thisPtr);
extern unsigned char DAT_1438cc980[];
extern unsigned DAT_1438cce00;

extern void BGSTypedFormValuePair_Clear(void* pair);                        // BGSTypedFormValuePair::Clear  // src: PDB 1.10.155
extern void TBO_InstanceData_dtor(void* instance);                    // TBO_InstanceData::~TBO_InstanceData  // src: PDB 1.10.155
extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);    // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* block, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

struct BGSTypedFormValuePair  // src: PDB 1.10.155
{
    void* data;
};

// TESObjectARMO::InstanceData  // src: PDB 1.10.155
struct InstanceData
{
    virtual void slot0();
    virtual void slot1();
    virtual void DeleteKeywordData();        // slot 2
    virtual void slot3();
    virtual void slot4();
    virtual void slot5();
    virtual void slot6();
    virtual void slot7();
    virtual void DeleteEnchantmentArray();   // slot 8
    virtual void slot9();
    virtual void slot10();
    virtual void DeleteMaterialSwapArray();  // slot 11

    unsigned char gap[0x28];
    BGSTypedFormValuePair pDamageTypesA;     // 0x30
    BGSTypedFormValuePair pActorValuesA;     // 0x38
};

// TESObjectARMO::InstanceData::`scalar deleting destructor'  // src: PDB 1.10.155
void* TESObjectARMO_InstanceData_scalar_deleting_destructor(InstanceData* self, int flags)
{
    *reinterpret_cast<const void**>(self) = DAT_142c7b788;
    DAT_142c7b7b0(self);
    self->DeleteEnchantmentArray();
    self->DeleteMaterialSwapArray();
    self->DeleteKeywordData();
    BGSTypedFormValuePair_Clear(&self->pDamageTypesA);
    BGSTypedFormValuePair_Clear(&self->pActorValuesA);
    TBO_InstanceData_dtor(self);
    if ((flags & 1) != 0)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, self, false);
    }
    return self;
}
}   // namespace f4m_140335140

// @f4 0x1403351d0
// TESObjectARMO::`scalar deleting destructor'
namespace f4m_1403351e0 {
// Engine globals for the heap hooks and the shared heap state.
extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980;

void TESObjectARMO_dtor(void* object);
void MemoryManager_UpdateInitState(void* allocator, int* state);
void MemoryManager_Deallocate(void* allocator, void* memory, uint32_t flags);

// Deleting destructor: runs the destructor body, then frees the object when bit 0 of flags is set.
void* TESObjectARMO_scalar_deleting_destructor(void* object, uint32_t flags)
{
    TESObjectARMO_dtor(object);
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1403351e0

// @f4 0x140335230
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Add   bstarray.inl:602
namespace f4m_140335240 {
// TESObjectARMO::ArmorAddon
struct TESObjectARMO_ArmorAddon {
    TESObjectARMO_ArmorAddon(const TESObjectARMO_ArmorAddon& other)
    {
        value0 = other.value0;
        value1 = other.value1;
    }

    uint64_t value0;
    uint64_t value1;
};

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t Add(TESObjectARMO_ArmorAddon&& item);  // BSTArray::Add  // src: modding community (Buffout 4 PDB)
};

// Moves item to the end of the array (growing the block when needed); returns its index.
uint32_t TESObjectARMO_ArmorAddonArray::Add(TESObjectARMO_ArmorAddon&& item)
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    uint32_t index = BSTArrayBase::AddUninitialized(allocator, currentCapacity, sizeof(TESObjectARMO_ArmorAddon));
    new (&static_cast<TESObjectARMO_ArmorAddon*>(data)[index]) TESObjectARMO_ArmorAddon(static_cast<TESObjectARMO_ArmorAddon&&>(item));
    return index;
}
}   // namespace f4m_140335240

// @f4 0x140335290
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Add   bstarray.inl:584
namespace f4m_1403352a0 {
// One element of the array: two words.  src: reasoned name
struct PairEntry
{
    void* first;
    void* second;
};

// BSTArray<PairEntry, BSTArrayHeapAllocator>
struct PairEntryArray : BSTArrayHeapAllocator, BSTArrayBase
{
};

// Appends a copy of the element and hands back its index, or -1 when the array could not grow.
uint32_t BSTArray_Add(PairEntryArray* array, const PairEntry& value)
{
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(array);
    const uint32_t index = array->AddUninitialized(allocator, array->capacity, sizeof(value));
    if (index != uint32_t(-1))
        ::new (static_cast<PairEntry*>(array->data) + index) PairEntry(value);
    return index;
}
}   // namespace f4m_1403352a0

// @f4 0x140335300
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::AddUninitialized   bstarray.inl:731
namespace f4m_140335310 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    uint32_t AddUninitialized();  // BSTArray::AddUninitialized  // src: modding community (Buffout 4 PDB)
};

// Makes room for one more item at the end (growing the block when needed); returns its index, or -1.
uint32_t TESObjectARMO_ArmorAddonArray::AddUninitialized()
{
    uint32_t currentCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> allocator(this);
    return BSTArrayBase::AddUninitialized(allocator, currentCapacity, 16  /* sizeof(TESObjectARMO::ArmorAddon) */);
}
}   // namespace f4m_140335310

// @f4 0x140335340
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::ApplyMods   bgsmod_bridge.h:105
namespace f4m_140335350 {
struct Object
{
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
    virtual void unknown068();
    virtual void unknown070();
    virtual void unknown078();
    virtual void unknown080();
    virtual void unknown088();
    virtual void unknown090(void* value);
};

struct ArgList
{
    void* unknown000;
    void* unknown008;
};

extern "C" void BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(void* context, ArgList* args, void* value, bool flag);

void Property_Bridge_ApplyMods(void* owner, Object* object, void* context, void* value)
{
    ArgList args;
    args.unknown000 = &object;
    args.unknown008 = &value;
    BGSObjectInstanceExtra_ForEachObjectModPropertyModAndRank(context, &args, value, true);
    if (object != 0)
        object->unknown090(value);
}
}   // namespace f4m_140335350

// @f4 0x1403353a0
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::ApplyMods   bgsmod_bridge.h:127
namespace f4m_1403353b0 {
class TESBoundObject;

struct TESObjectARMO
{
    struct InstanceData
    {
        virtual void vf00();
        virtual void vf08();
        virtual void vf10();
        virtual void vf18();
        virtual void vf20();
        virtual void vf28();
        virtual void vf30();
        virtual void vf38();
        virtual void vf40();
        virtual void vf48();
        virtual void vf50();
        virtual void vf58();
        virtual void vf60();
        virtual void vf68();
        virtual void vf70();
        virtual void vf78();
        virtual void vf80();
        virtual void vf88();
        virtual void PostApplyMods(TESBoundObject const* apObj);
    };
};

namespace BGSMod {
namespace Property {

class Mod
{
public:
    uint64_t Data;
    unsigned int uiTarget : 11;
    unsigned int eOp : 2;
    unsigned int eType : 3;
    int16_t sStep;
};

struct PropertyEntry
{
    void (*pApplyFn)(TESObjectARMO::InstanceData*, Mod const*, TESBoundObject const*, bool);
    uint64_t pad08[5];
};

template <class T>
class BridgeI
{
public:
    virtual ~BridgeI();
    virtual void ApplyMods(void* apData, Mod const* aModA, TESBoundObject const* apObj, unsigned int auiCount) const;
};

template <class T>
class Bridge : public BridgeI<T>
{
public:
    virtual void ApplyMods(void* apData, Mod const* aModA, TESBoundObject const* apObj, unsigned int auiCount) const;
};

}
}

extern BGSMod::Property::PropertyEntry Property_Bridge_PropertyA[];

// src: PC_PDB_2019 0x1403353b0
void BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::ApplyMods(
    void* apData,
    BGSMod::Property::Mod const* aModA,
    TESBoundObject const* apObj,
    unsigned int auiCount) const
{
    TESObjectARMO::InstanceData* pData = static_cast<TESObjectARMO::InstanceData*>(apData);
    for (unsigned int i = 0; i < auiCount; ++i, ++aModA)
    {
        unsigned int uiTarget = aModA->uiTarget;
        if (uiTarget < 14)
        {
            if (Property_Bridge_PropertyA[uiTarget].pApplyFn)
            {
                Property_Bridge_PropertyA[uiTarget].pApplyFn(pData, aModA, apObj, true);
            }
        }
    }
    if (pData)
    {
        pData->PostApplyMods(apObj);
    }
}
}   // namespace f4m_1403353b0

// @f4 0x140335440
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::Clear   bstarray.inl:1188
namespace f4m_140335450 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void Clear(bool freeMemory);  // BSTArray::Clear  // src: modding community (Buffout 4 PDB)
};

// Empties the array (the items need no destructor); frees the block too when freeMemory is set.
void TESObjectARMO_ArmorAddonArray::Clear(bool freeMemory)
{
    if (data) {
        if (freeMemory) {
            Deallocate();
        }
        size = 0;
    }
}
}   // namespace f4m_140335450

// @f4 0x140335490
// ConcreteFormFactory<TESObjectARMO,29>::Create   tesform.h:210
namespace f4m_1403354a0 {
class MemoryManager;
class TESObjectARMO;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern TESObjectARMO* TESObjectARMO_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<TESObjectARMO, static_cast<ENUM_FORM_ID>(29)> {
public:
    virtual ~ConcreteFormFactory();
    virtual TESObjectARMO* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
TESObjectARMO* ConcreteFormFactory<TESObjectARMO, static_cast<ENUM_FORM_ID>(29)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0x2e0;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return TESObjectARMO_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1403354a0

// @f4 0x140335560
// TESObjectARMO::GetBaseInstanceData   tesobjectarmo.h:193
namespace f4m_140335570 {
struct Obj { char m_pad[1]; };
Obj* TESObjectARMO_GetBaseInstanceData(Obj* self) { return (Obj*)((char*)self + 0x250); }
}   // namespace f4m_140335570

// @f4 0x140335570
// TESObjectARMO::GetCalculatedArmorRating   tesobjectarmo.h:278
namespace f4m_140335580 {
struct FUN_140335580_Item
{
    uint8_t unk00[0x54];
    uint16_t    value; // 0x54
};

// Reasoned: the item's value, or this object's default (0x2a4) without an item.
struct FUN_140335580_Owner
{
    uint16_t TESObjectARMO_GetCalculatedArmorRating(const FUN_140335580_Item* item) const;

    uint8_t unk000[0x2a4];
    uint16_t    defaultValue; // 0x2a4
};

uint16_t FUN_140335580_Owner::TESObjectARMO_GetCalculatedArmorRating(const FUN_140335580_Item* item) const
{
    if (item)
        return item->value;
    return defaultValue;
}
}   // namespace f4m_140335580

// @f4 0x140335590
// TESObjectARMO::GetDescriptionOwnerFile   tesobjectarmo.h:257
namespace f4m_1403355a0 {
// The file that owns an armor's description: the file of its template armor when it has one, else its own
// (the last file that changed it).
// Written after the matched Skyrim SE source of the same virtual (skyrim_decomp, CC0).

class TESFile;

// Private stand-ins until include/ has the types; fields after CommonLibF4 TESBoundObjects.h.
// src: RTTI (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    TESFile* GetFile(int index);   // src: the shared symbol map; -1 is the last file

    unsigned char unknown008[0x18];
};

// src: RTTI (TESObjectARMO)
class TESObjectARMO : public TESForm
{
public:
    TESFile* TESObjectARMO_GetDescriptionOwnerFile();   // GetDescriptionOwnerFile (src: CommonLibF4 TESForms.h, slot 0x18)

    unsigned char unknown020[0x2A0];
    TESObjectARMO* armorTemplate;
};

TESFile* TESObjectARMO::TESObjectARMO_GetDescriptionOwnerFile()
{
    if (armorTemplate)
        return armorTemplate->GetFile(-1);
    return GetFile(-1);
}
}   // namespace f4m_1403355a0

// @f4 0x1403355b0
// ConcreteFormFactory<TESObjectARMO,29>::GetFormID   tesform.h:219
namespace f4m_1403355c0 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetTESObjectARMOFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x1d);
}
}   // namespace f4m_1403355c0

// @f4 0x1403355c0
// ConcreteFormFactory<TESObjectARMO,29>::GetFormName   tesform.h:215
namespace f4m_1403355d0 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1403355d0

// @f4 0x1403355d0
// TESObjectARMO::GetModelArray   tesobjectarmo.h:262
namespace f4m_1403355e0 {
// src: RTTI (TESObjectARMO); its armor-addon array (TESObjectARMO_ArmorAddonArray) sits at +0x2a8
class TESObjectARMO
{
public:
    // src: reasoned name (returns the armor-addon array member).
    BSTArrayBase* GetArmorAddons();

    char unknown[0x2a8];
    BSTArrayBase armorAddons;  // 2a8
};

BSTArrayBase* TESObjectARMO::GetArmorAddons()
{
    return &armorAddons;
}
}   // namespace f4m_1403355e0

// @f4 0x1403355e0
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::GetObjectCategory   tesform.h:235
namespace f4m_1403355f0 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetTESObjectARMOFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x1);
}
}   // namespace f4m_1403355f0

// @f4 0x1403355f0
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::GetObjectName   tesform.h:233
namespace f4m_140335600 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_140335600

// @f4 0x140335600
// ConcreteObjectFormFactory<TESObjectARMO,29,1,1>::GetObjectType   tesform.h:234
namespace f4m_140335610 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: TESObjectARMO factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_TYPE GetTESObjectARMOFactoryObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(0x1);
}
}   // namespace f4m_140335610

// @f4 0x140335610
// ConcreteBoundObjectFormFactory<TESObjectARMO,29,1,1>::GetPropertyBridge   tesobject.h:149
namespace f4m_140335620 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    void* unk10;
};

void* ConcreteBoundObjectFormFactory_GetPropertyBridge(UnkObject* self) {
    return self->unk10;
}
}   // namespace f4m_140335620

// @f4 0x140335620
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyCount   bgsmod_bridge.h:139
namespace f4m_140335630 {
// Returns the element type of this object.
int Property_Bridge_GetPropertyCount(void* self)
{
    return 0xe;
}
}   // namespace f4m_140335630

// @f4 0x140335630
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyDisplayName   bgsmod_bridge.h:178
namespace f4m_140335640 {
// solved-twin starting_draft (f4decomp maintainers), ported by TW-twin-1 (kylechoidev)

class TESBoundObject;
class TBO_InstanceData;
class TESFurniture {
public:
    class InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData*, const Mod*, TESBoundObject*, unsigned char);
    bool (*get)(const TBO_InstanceData&, Filter::Value&);
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" const PropertyEntry Property_Bridge_PropertyA[];

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName_140335640(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140335640
template <>
const char* Bridge<TESFurniture::InstanceData>::GetPropertyDisplayName_140335640(unsigned int auiIndex) const
{
    const PropertyEntry& property = Property_Bridge_PropertyA[auiIndex];
    const char* text = property.displayName ? property.displayName->uValue.str : nullptr;
    const char* result = text;
    if (text) {
        if (!text[0])
            result = nullptr;
    }
    return result;
}
}
}
}   // namespace f4m_140335640

// @f4 0x140335670
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyDisplayNameGS   bgsmod_bridge.h:194
namespace f4m_140335680 {
extern "C" {
    extern const void* DAT_1436e42d8[];
}

void* Property_Bridge_GetPropertyDisplayNameGS(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e42d8[offset];
}
}   // namespace f4m_140335680

// @f4 0x140335690
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyDisplayScale   bgsmod_bridge.h:206
namespace f4m_1403356a0 {
// What a table entry points to at +0x20: a value with a float at +8.
struct FloatValue_1403356a0
{
	void* unk00;    // 00
	float m_value;  // 08
};

// One entry of the global table (0x30 bytes); GetFloat reads the float value, 1.0 when there is none.
struct TableEntry_1403356a0
{
	void*                 unk00;     // 00
	void*                 unk08;     // 08
	void*                 unk10;     // 10
	void*                 unk18;     // 18
	FloatValue_1403356a0* m_float;   // 20
	void*                 unk28;     // 28

	float GetFloat() const { return m_float ? m_float->m_value : 1.0f; }
};

extern TableEntry_1403356a0 Property_Bridge_PropertyA[];

// The owner of the lookup (its members are not used here).
struct TableReader_1403356a0
{
	float Property_Bridge_GetPropertyDisplayScale(uint32_t a_index) const;
};

// The float of the given table entry, or 1.0 when the entry has none.
float TableReader_1403356a0::Property_Bridge_GetPropertyDisplayScale(uint32_t a_index) const
{
	return Property_Bridge_PropertyA[a_index].GetFloat();
}
}   // namespace f4m_1403356a0

// @f4 0x1403356c0
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyHigherIsBad   bgsmod_bridge.h:218
namespace f4m_1403356d0 {
struct Entry
{
    uint8_t unknown000;
    uint8_t unknown001[0x2F];
};

extern Entry DAT_1436e42e8[];

uint8_t Property_Bridge_GetPropertyHigherIsBad(void* object, uint32_t index)
{
    return DAT_1436e42e8[index].unknown000;
}
}   // namespace f4m_1403356d0

// @f4 0x1403356e0
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyIndex   bgsmod_bridge.h:148
namespace f4m_1403356f0 {
extern uint8_t DAT_1436e42d0[];

uint32_t Property_Bridge_GetPropertyIndex(uint64_t argument1,int64_t argument2)



{

  int value1;

  uint32_t value2;

  int64_t *value3;

  

  value2 = 0;

  value3 = (int64_t *)reinterpret_cast<uintptr_t>(DAT_1436e42d0);

  do {

    if ((*value3 != 0) && (argument2 != 0)) {

      value1 = _stricmp((const char*)(*value3), (const char*)(argument2));

      if (value1 == 0) {

        return value2;

      }

    }

    value2 = value2 + 1;

    value3 = value3 + 6;

  } while (value2 < 0xe);

  return 0xffffffff;

}
}   // namespace f4m_1403356f0

// @f4 0x140335750
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyName   bgsmod_bridge.h:167
namespace f4m_140335760 {
extern "C" {
    extern const void* DAT_1436e42d0[];
}

void* Property_Bridge_GetPropertyName(void* unused_rcx, uint32_t index) {
    uint64_t offset = (uint64_t)index * 3;
    offset <<= 1;
    return (void*)DAT_1436e42d0[offset];
}
}   // namespace f4m_140335760

// @f4 0x140335770
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetPropertyValue   bgsmod_bridge.h:259
namespace f4m_140335780 {
class TESBoundObject;
class TBO_InstanceData;
class TESObjectARMO {
public:
    struct InstanceData;
};

namespace BGSMod {
namespace Filter {
class Value;
}
namespace Property {
class Mod;

struct PropertyEntry {
    void (*apply)(TBO_InstanceData&, const Mod&, const TESBoundObject*, unsigned char);
    typedef bool (*Getter)(const TBO_InstanceData&, Filter::Value&);
    Getter get;
    const char* name;
    const Setting* displayName;
    const Setting* displayScale;
    bool propertyFlag;
};

extern "C" PropertyEntry Property_Bridge_PropertyA[];

template <PropertyEntry::Getter PropertyEntry::*member>
bool ReadProperty(const PropertyEntry& property, const TBO_InstanceData& instance, Filter::Value& value)
{
    bool success = property.*member != nullptr;
    if (success)
        success = (property.*member)(instance, value);
    return success;
}

template <class T>
class Bridge {
public:
    virtual const char* GetPropertyDisplayName(unsigned int auiIndex) const;
    virtual bool GetPropertyValue(unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const;
};

// src: PC_PDB_2019 0x140335780
template <>
bool Bridge<TESObjectARMO::InstanceData>::GetPropertyValue(
    unsigned int auiIndex, const TBO_InstanceData& instance, Filter::Value& value) const
{
    return ReadProperty<&PropertyEntry::get>(Property_Bridge_PropertyA[auiIndex], instance, value);
}
}
}
}   // namespace f4m_140335780

// @f4 0x1403357a0
// BGSMod::Property::Bridge<TESObjectARMO::InstanceData>::GetViewablePropertyName   bgsmod_bridge.h:229
namespace f4m_1403357b0 {
struct FUN_140319dc0_Result
{
    uint8_t unknown000;
};

class FUN_140319dc0_Object
{
public:
    virtual void unknown000() = 0;
    virtual void unknown008() = 0;
    virtual FUN_140319dc0_Result* unknown010() = 0;
};

FUN_140319dc0_Result* Property_Bridge_GetViewablePropertyName(FUN_140319dc0_Object* object)
{
    FUN_140319dc0_Result* result = object->unknown010();
    uint8_t code = result->unknown000;
    if (code == 0x65 || code == 0x70 || code == 0x76)
        return result + 2;
    return result + 1;
}
}   // namespace f4m_1403357b0

// @f4 0x1403357d0
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::MoveItems   bstarray.inl:1478
namespace f4m_1403357e0 {
// src: REASONED moves the requested elements in the array’s allocated storage.
void MoveHeapArrayItemsOfSize10(uint8_t* array, uint32_t dest, uint32_t source, uint32_t count) {
    reinterpret_cast<BSTArrayBase*>(array + 0x10)->MoveItems(reinterpret_cast<BSTArrayHeapAllocator*>(array)->data, dest, source, count, 0x10);
}
}   // namespace f4m_1403357e0

// @f4 0x140335910
// BSTArray<TESObjectARMO::ArmorAddon,BSTArrayHeapAllocator>::RemoveFast   bstarray.inl:1146
namespace f4m_140335920 {
struct TESObjectARMO_ArmorAddon;  // TESObjectARMO::ArmorAddon

// BSTArray<TESObjectARMO::ArmorAddon, BSTArrayHeapAllocator>
struct TESObjectARMO_ArmorAddonArray : BSTArrayHeapAllocator, BSTArrayBase {
    void BSTArray_RemoveFast(uint32_t index, uint32_t count);  // RemoveFast  // src: modding community (Buffout 4 PDB)
};

// Removes count items at index by moving the last items into the gap; the order is not kept.
void TESObjectARMO_ArmorAddonArray::BSTArray_RemoveFast(uint32_t index, uint32_t count)
{
    uint32_t remaining = size - index - count;
    uint32_t moveCount = remaining < count ? remaining : count;
    MoveItems(data, index, size - moveCount, moveCount, 16  /* sizeof(TESObjectARMO::ArmorAddon) */);
    size -= count;
}
}   // namespace f4m_140335920

// @f4 0x1403359b0
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_1403359c0 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_1403359c0

// @f4 0x1403359f0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::SetAllocSize   bstarray.inl:451
namespace f4m_140335a00 {
// An array: the allocator, then the count.  src: modding community (BSTArray layout)
class Array : public BSTArrayHeapAllocator, public BSTArrayBase {
public:
    void BSTArray_SetAllocSize_2(uint32_t count);
};

void BSTArrayBase_SetAllocSize(BSTArrayBase* base, BSTArrayBase::IAllocatorFunctor& functor, uint32_t capacity, uint32_t count, uint32_t itemSize);

// Resizes to the count, growing through the allocator.
void Array::BSTArray_SetAllocSize_2(uint32_t count)
{
    uint32_t oldCapacity = capacity;
    BSTArrayAllocatorFunctor<BSTArrayHeapAllocator> functor(this);
    BSTArrayBase_SetAllocSize(this, functor, oldCapacity, count, 8);
}
}   // namespace f4m_140335a00

// @f4 0x140335a40
// BSTArray<BGSMaterialSwap *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140335a50 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140335a50 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize(PointerArray_140335a50* array, uint32_t count)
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
}   // namespace f4m_140335a50

// @f4 0x140335ad0
// BSTArray<EnchantmentItem *,BSTArrayHeapAllocator>::SetSize   bstarray.inl:380
namespace f4m_140335ae0 {
bool BSTArrayHeapAllocator_Allocate(BSTArrayHeapAllocator* allocator, uint32_t count, uint32_t itemSize);
bool BSTArrayHeapAllocator_Reallocate(BSTArrayHeapAllocator* allocator, uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize);

// A BSTArray of 8-byte elements.
struct PointerArray_140335ae0 {
    BSTArrayHeapAllocator allocator;
    BSTArrayBase base;
};

// Sets the element count, growing the block when needed.
bool BSTArray_SetSize_2(PointerArray_140335ae0* array, uint32_t count)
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
}   // namespace f4m_140335ae0

// @f4 0x1429c5110
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_1429c5120 {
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
}   // namespace f4m_1429c5120

// @f4 0x1429c5140
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_1429c5150 {
extern uint8_t BSPointerHandleManager_HandleManagerLock;
void* BSReadWriteLock_ctor(void*);

void* init_HandleManagerLock(void) {
    return BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_1429c5150

// @f4 0x1429c5150
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429c5160 {
extern uint8_t destroy_MaxKeyValue;
void* atexit_f(void*);

void* init_MaxKeyValue(void) {
    return atexit_f(&destroy_MaxKeyValue);
}
}   // namespace f4m_1429c5160

// @f4 0x1429c5160
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429c5170 {
extern uint8_t destroy_MaxKeyValue_2;
void* atexit_f(void*);

void* init_MaxKeyValue_2(void) {
    return atexit_f(&destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429c5170

// @f4 0x1429c5170
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_1429c5180 {
extern uint8_t destroy_MaxKeyValue_3;
void* atexit_f(void*);

void* init_MaxKeyValue_3(void) {
    return atexit_f(&destroy_MaxKeyValue_3);
}
}   // namespace f4m_1429c5180

// @f4 0x1429c5180
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_1429c5190 {
extern uint8_t destroy_MaxKeyValue_4;
void* atexit_f(void*);

void* init_MaxKeyValue_4(void) {
    return atexit_f(&destroy_MaxKeyValue_4);
}
}   // namespace f4m_1429c5190

// @f4 0x1429c5190
// `anonymous namespace'::`dynamic initializer for 'ARMOregister''   tesobjectarmo.cpp:75
namespace f4m_1429c51a0 {
extern unsigned char DAT_1458e3934[];
void RegisterComponentAccessFunction_ctor(void*, unsigned char, void (*)());
void GetComponentsARMO_f();

void init_ARMOregister()
{
    RegisterComponentAccessFunction_ctor(DAT_1458e3934, 0x1d, GetComponentsARMO_f);
}
}   // namespace f4m_1429c51a0

// @f4 0x1429c51b0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_1429c51c0 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_1429c51c0

// @f4 0x1429c51d0
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_1429c51e0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_1429c51e0

// @f4 0x1429c51f0
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429c5200 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429c5200

// @f4 0x1429c5200
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_1429c5210 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_1429c5210

// @f4 0x1429c54c0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_1429c54d0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_1429c54d0

// @f4 0x1429c54e0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_1429c54f0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_1429c54f0

// @f4 0x1429c5500
// `anonymous namespace'::`dynamic initializer for 'sArmorFactory''   tesobjectarmo.cpp:73
namespace f4m_1429c5510 {
class TESObjectARMO;
extern void IFormFactory_RegisterFormFactory(unsigned char formType, void* factory);
extern void destroy_sArmorFactory();
extern int atexit_f(void (*cleanup)());

template<class Form, int FormType, int Category, int Subcategory>
class ConcreteBoundObjectFormFactory {
public:
    virtual ~ConcreteBoundObjectFormFactory();
};

typedef ConcreteBoundObjectFormFactory<TESObjectARMO, 29, 1, 1> ArmorFactory;
extern ArmorFactory sArmorFactory_f;
extern char ArmorBridgeInstance;
extern void* DAT_1436e42b0;

// src: RTTI identifies the concrete factory for TESObjectARMO.
int InitializeArmorFormFactory() {
    IFormFactory_RegisterFormFactory(29, &sArmorFactory_f);
    new (&sArmorFactory_f) ArmorFactory;
    DAT_1436e42b0 = &ArmorBridgeInstance;
    return atexit_f(destroy_sArmorFactory);
}
}   // namespace f4m_1429c5510

// @f4 0x142b64a70
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142b64a80 {
struct Resource
{
    virtual void Detach() = 0;
    virtual void DeleteThis() = 0;

    long referenceFlags;
};

struct ResourceSlot
{
    Resource* resource;
    uint64_t key;
};

extern ResourceSlot DAT_1438cd038[0x200000];

void destroy_HandleEntries()
{
    int32_t remaining = 0x1fffff;
    ResourceSlot* slot = DAT_1438cd038 + 0x200000;
    do
    {
        Resource* resource = (--slot)->resource;
        if (resource && (_InterlockedDecrement(&resource->referenceFlags) & 0x3ff) == 0)
            resource->DeleteThis();
    } while (--remaining >= 0);
}
}   // namespace f4m_142b64a80

// @f4 0x142b64ad0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b64ae0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142b64ae0

// @f4 0x142b64ae0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b64af0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142b64af0

// @f4 0x142b64af0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142b64b00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_7()
{
}
}   // namespace f4m_142b64b00

// @f4 0x142b64b00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142b64b10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_8()
{
}
}   // namespace f4m_142b64b10
