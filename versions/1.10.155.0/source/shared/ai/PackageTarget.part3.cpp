#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <string.h>
#include <intrin.h>

// @f4 0x140729080
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140729090 {
// Private stand-in (Q5 debt): a two-pointer record.
struct PairB220 {
    void* first;
    void* second;
};

// Initializes the record from the two arguments and returns it.
PairB220* lambda_3763db3e_ctor(PairB220* self, void* first, void* second)
{
    self->first = first;
    self->second = second;
    return self;
}
}   // namespace f4m_140729090

// @f4 0x1407290a0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_1407290b0 {
extern "C" void BSTSmartPointerPrivate_IfHelperDummy();

struct HolderStub
{
    void **current;
    void **slot;

    // src: reasoned name - picks the handler by whether the current entry and the new one are set, and stores the new
    // entry into the slot when the two picks agree.
    bool lambda_3763db3e_op_call(void **item);
};

bool HolderStub::lambda_3763db3e_op_call(void **item)
{
    void *existing = (*this->current == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;
    void *incoming = (*item == 0) ? 0 : (void *)&BSTSmartPointerPrivate_IfHelperDummy;

    if (incoming == existing)
        *this->slot = item;

    return *this->slot == 0;
}
}   // namespace f4m_1407290b0

// @f4 0x1407290e0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::<lambda_3917b636d00e7b1a4c4f23c1c804481b>   bsqueuedresourcecollection.h:216
namespace f4m_1407290f0 {
// Copies the tracked counter into this cell and returns the cell.
unsigned int* lambda_3917b636_ctor(unsigned int* self, const unsigned int* source)
{
    *self = *source;
    return self;
}
}   // namespace f4m_1407290f0

// @f4 0x1407290f0
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140729100 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_3917b636_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1458cd0a0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140729100

// @f4 0x140729140
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140729150 {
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
}   // namespace f4m_140729150

// @f4 0x1407291a0
// <lambda_e7474d26048379f95e4e5abc2590d2f0>::operator()   aiprocess.h:1380
namespace f4m_1407291b0 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_e7474d26_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_1407291b0

// @f4 0x1407291d0
// <lambda_dd39800d502a1e38adf0c0c059f610e0>::operator()   aiprocess.h:1395
namespace f4m_1407291e0 {
void BSTArray_Add_2(void *object);

int lambda_dd39800d_op_call(void *object) {
  BSTArray_Add_2(*reinterpret_cast<void **>(object));
  return 1;
}
}   // namespace f4m_1407291e0

// @f4 0x1407291f0
// PackageTarget::PackageTarget   packagetarget.cpp:116
namespace f4m_140729200 {
// src: REASONED initializes the selected object fields to their observed default values.
uint8_t* InitializeFields0And8And10(uint8_t* fields) {
    fields[0] = 0x2;
    *reinterpret_cast<uint32_t*>(fields + 8) = 0;
    *reinterpret_cast<uint32_t*>(fields + 16) = 0;
    return fields;
}
}   // namespace f4m_140729200

// @f4 0x140729210
// PackageTarget::PackageTarget   packagetarget.cpp:139
namespace f4m_140729220 {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_FILE)
struct PACK_TARG_FILE
{
    uint8_t eTargType;  // 00
    uint32_t iFormID;   // 04
    int32_t iValue;     // 08
    float fPadding;     // 0c
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PackageTarget(PACK_TARG_FILE* apPTFile);

    void SetTargType(PACK_TARG_TYPE aeType)
    {
        if (eTargType == aeType)
            return;
        eTargType = (uint8_t)aeType;
        switch (aeType) {
        case 0:
            iRefHandle = 0;
            break;
        case 1:
            pObject = 0;
            break;
        case 2:
            eObjType = (PACKAGE_OBJECT_TYPE)0;
            break;
        case 4:
            uiAliasID = (uint32_t)-1;
            break;
        case 5:
            eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
            break;
        case 6:
            iRefHandle = 0;
            break;
        case 8:
            uiAliasID = 0;
            break;
        }
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729220
PackageTarget::PackageTarget(PACK_TARG_FILE* apPTFile)
{
    SetTargType((PACK_TARG_TYPE)apPTFile->eTargType);
    SetTargValue(apPTFile->iValue);
    switch (eTargType) {
    case 0:
    case 1:
    case 3:
    case 7:
        pObject = (TESForm*)(uintptr_t)apPTFile->iFormID;
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        uiAliasID = apPTFile->iFormID;
        break;
    case 6:
        pObject = 0;
        break;
    }
}
}   // namespace f4m_140729220

// @f4 0x1407292f0
// PackageTarget::PackageTarget   packagetarget.cpp:181
namespace f4m_140729300 {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_FILE_ALT)
struct PACK_TARG_FILE_ALT
{
    uint8_t eTargType;  // 00
    uint32_t iFormID;   // 04
    int32_t iValue;     // 08
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    PackageTarget(PACK_TARG_FILE_ALT* apPTFile);

    void SetTargType(PACK_TARG_TYPE aeType)
    {
        if (eTargType == aeType)
            return;
        eTargType = (uint8_t)aeType;
        switch (aeType) {
        case 0:
            iRefHandle = 0;
            break;
        case 1:
            pObject = 0;
            break;
        case 2:
            eObjType = (PACKAGE_OBJECT_TYPE)0;
            break;
        case 4:
            uiAliasID = (uint32_t)-1;
            break;
        case 5:
            eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
            break;
        case 6:
            iRefHandle = 0;
            break;
        case 8:
            uiAliasID = 0;
            break;
        }
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729300
PackageTarget::PackageTarget(PACK_TARG_FILE_ALT* apPTFile)
{
    SetTargType((PACK_TARG_TYPE)apPTFile->eTargType);
    SetTargValue(apPTFile->iValue);
    switch (eTargType) {
    case 0:
    case 1:
    case 3:
    case 7:
        pObject = (TESForm*)(uintptr_t)apPTFile->iFormID;
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        uiAliasID = apPTFile->iFormID;
        break;
    case 6:
        pObject = 0;
        break;
    }
}
}   // namespace f4m_140729300

// @f4 0x1407293d0
// PackageTarget::~PackageTarget   packagetarget.cpp:219
namespace f4m_1407293e0 {
// Does nothing (an empty override or callback).
void PackageTarget_dtor()
{
}
}   // namespace f4m_1407293e0

// @f4 0x1407293e0
// PackageTarget::GetRef   packagetarget.cpp:228
namespace f4m_1407293f0 {
// A reference handle.
struct T93F0Handle {
    uint32_t value;   // 00
};

// A form as this code reads it: flags at +0x28.
struct T93F0Form {
    char unk00[0x28];   // 00
    uint32_t flags;     // 28
};

// What a target is resolved against: the subject reference and the package data.
struct T93F0Context {
    void* subject;      // 00
    void* package;      // 08
};

extern uint32_t BSUntypedPointerHandle_hNull;  // the invalid handle

T93F0Form* TESObjectREFR_GetLinkedRef(void* subject, void* form);                              // the subject's matching form
T93F0Handle* BSPointerHandleManagerInterface_CreateHandle(T93F0Handle* handle, T93F0Form* form);                  // the handle of a form
T93F0Handle* TESQuest_GetAliasedRef(void* package, T93F0Handle* handle, uint32_t index);    // a package target's handle
T93F0Handle* TESQuest_GetAliasCollectionRef(void* package, T93F0Handle* handle, uint32_t index, uint32_t unk);  // a package target's handle
T93F0Handle* TESObjectREFR_GetHandle(void* reference, T93F0Handle* handle);                 // a reference's handle

// src: reasoned name (a procedure target; the real name is not known yet).
// A target: its kind (0-8) and what it names.
class T93F0Target {
public:
    uint8_t kind;        // 00
    char unk01[0x07];    // 01
    void* data;          // 08
    uint32_t extra;      // 10

    T93F0Handle PackageTarget_GetRef(T93F0Context* context);
};

inline void* T93F0FormOf(const T93F0Target* target)
{
    return target->kind == 3 ? target->data : NULL;
}

// The reference handle the target names in the context: a stored handle (kind 0), the subject's matching form
// (kind 3, invalid when that form has none of the low ten flag bits set), a package target (kinds 4 and 8) or the
// subject (kinds 5 and 6); any other kind gives the invalid handle.
T93F0Handle T93F0Target::PackageTarget_GetRef(T93F0Context* context)
{
    T93F0Handle made;
    T93F0Handle found4;
    T93F0Handle found8;
    T93F0Handle subject5;
    T93F0Handle subject6;
    T93F0Handle handle;
    handle.value = BSUntypedPointerHandle_hNull;
    switch (kind) {
    case 0:
        handle.value = *reinterpret_cast<uint32_t*>(&data);
        return handle;
    case 3: {
        T93F0Form* form = TESObjectREFR_GetLinkedRef(context->subject, T93F0FormOf(this));
        if (form && !(form->flags & 0x3FF)) {
            handle.value = BSUntypedPointerHandle_hNull;
            return handle;
        }
        BSPointerHandleManagerInterface_CreateHandle(&made, form);
        handle = made;
        return handle;
    }
    case 4:
        if (context->package) {
            handle = *TESQuest_GetAliasedRef(context->package, &found4, *reinterpret_cast<uint32_t*>(&data));
            return handle;
        }
        break;
    case 8:
        if (context->package) {
            handle = *TESQuest_GetAliasCollectionRef(context->package, &found8, *reinterpret_cast<uint32_t*>(&data), extra);
            return handle;
        }
        break;
    case 5:
        handle = *TESObjectREFR_GetHandle(context->subject, &subject5);
        break;
    case 6:
        handle = *TESObjectREFR_GetHandle(context->subject, &subject6);
        break;
    }
    return handle;
}
}   // namespace f4m_1407293f0

// @f4 0x140729510
// PackageTarget::GetTargType   packagetarget.cpp:330
namespace f4m_140729520 {
// Stand-in for the object whose byte field at 0x0 is read.
struct UnkObject_140729520 {
    uint8_t unk00;
};

uint8_t PackageTarget_GetTargType(UnkObject_140729520* self)
{
    return self->unk00;
}
}   // namespace f4m_140729520

// @f4 0x140729520
// PackageTarget::GetTargObject   packagetarget.cpp:355
namespace f4m_140729530 {
struct Obj {
    unsigned char m_type;
    char m_pad_0x1[0x7];
    void* m_value;
};

void* PackageTarget_GetTargObject(Obj* self) { return self->m_type == 1 ? self->m_value : 0; }
}   // namespace f4m_140729530

// @f4 0x140729540
// PackageTarget::GetTargObjectType   packagetarget.cpp:370
namespace f4m_140729550 {
// Reasoned: a typed value; the 32-bit payload when the type is 2, else 0.
struct FUN_140729550_Value
{
    uint32_t PackageTarget_GetTargObjectType() const;

    uint8_t  type;  // 0x00
    uint8_t  unk01[7];
    uint32_t value; // 0x08
};

uint32_t FUN_140729550_Value::PackageTarget_GetTargObjectType() const
{
    return type == 2 ? value : 0;
}
}   // namespace f4m_140729550

// @f4 0x140729560
// PackageTarget::GetTargRefAlias   packagetarget.cpp:383
namespace f4m_140729570 {
// Reasoned: a typed value; the 32-bit payload when the type is 4, else -1.
struct FUN_140729570_Value
{
    int32_t PackageTarget_GetTargRefAlias() const;

    uint8_t type;      // 0x00
    uint8_t unk01[7];
    int32_t value;     // 0x08
};

int32_t FUN_140729570_Value::PackageTarget_GetTargRefAlias() const
{
    return type == 4 ? value : -1;
}
}   // namespace f4m_140729570

// @f4 0x140729580
// PackageTarget::GetTargRefCollectionAlias   packagetarget.cpp:392
namespace f4m_140729590 {
// Reasoned: a typed value; the 32-bit payload when the type is 8, else -1.
struct FUN_140729590_Value
{
    int32_t PackageTarget_GetTargRefCollectionAlias() const;

    uint8_t type;      // 0x00
    uint8_t unk01[7];
    int32_t value;     // 0x08
};

int32_t FUN_140729590_Value::PackageTarget_GetTargRefCollectionAlias() const
{
    return type == 8 ? value : -1;
}
}   // namespace f4m_140729590

// @f4 0x1407295a0
// PackageTarget::GetTargInterruptData   packagetarget.cpp:401
namespace f4m_1407295b0 {
// Reasoned: a typed value; the 32-bit payload when the type is 5, else -1.
struct FUN_1407295b0_Value
{
    int32_t PackageTarget_GetTargInterruptData() const;

    uint8_t type;      // 0x00
    uint8_t unk01[7];
    int32_t value;     // 0x08
};

int32_t FUN_1407295b0_Value::PackageTarget_GetTargInterruptData() const
{
    return type == 5 ? value : -1;
}
}   // namespace f4m_1407295b0

// @f4 0x1407295c0
// PackageTarget::GetTargValue   packagetarget.cpp:411
namespace f4m_1407295d0 {
// The object whose value this accessor returns.
struct Holder_1407295d0
{
    uint64_t unk00; // 00
    uint64_t unk08; // 08
    uint32_t value; // 10
};

// Returns the object's value.
uint32_t PackageTarget_GetTargValue(Holder_1407295d0* self)
{
    return self->value;
}
}   // namespace f4m_1407295d0

// @f4 0x1407295d0
// PackageTarget::GetTargLinkedRefKeyword   packagetarget.cpp:417
namespace f4m_1407295e0 {
struct Obj {
    unsigned char m_type;
    char m_pad_0x1[0x7];
    void* m_value;
};

void* PackageTarget_GetTargLinkedRefKeyword(Obj* self) { return self->m_type == 3 ? self->m_value : 0; }
}   // namespace f4m_1407295e0

// @f4 0x1407295f0
// PackageTarget::GetTargKeyword   packagetarget.cpp:423
namespace f4m_140729600 {
struct Obj {
    unsigned char m_type;
    char m_pad_0x1[0x7];
    void* m_value;
};

void* PackageTarget_GetTargKeyword(Obj* self) { return self->m_type == 7 ? self->m_value : 0; }
}   // namespace f4m_140729600

// @f4 0x140729610
// PackageTarget::SetTargType   packagetarget.cpp:432
namespace f4m_140729620 {
class TESForm;

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729620
void PackageTarget::SetTargType(PACK_TARG_TYPE aeType)
{
    if (eTargType == aeType)
        return;
    eTargType = (uint8_t)aeType;
    switch (eTargType) {
    case 0:
        iRefHandle = 0;
        break;
    case 1:
        pObject = 0;
        break;
    case 2:
        eObjType = (PACKAGE_OBJECT_TYPE)0;
        break;
    case 4:
        uiAliasID = (uint32_t)-1;
        break;
    case 5:
        eInterruptTarg = (PACK_INTERRUPT_TARGET)-1;
        break;
    case 6:
        iRefHandle = 0;
        break;
    case 8:
        uiAliasID = 0;
        break;
    }
}
}   // namespace f4m_140729620

// @f4 0x140729690
// PackageTarget::SetTargReference   packagetarget.cpp:474
namespace f4m_1407296a0 {
extern "C" uint32_t BSUntypedPointerHandle_hNull;
extern "C" void BSPointerHandleManagerInterface_CreateHandle(uint32_t* out);

struct Param_1407296a0 {
    uint8_t unk00[0x28];
    uint32_t flags;
};

extern "C" void PackageTarget_SetTargReference(uint8_t* self, Param_1407296a0* param)
{
    uint32_t value;
    if (param != nullptr && (param->flags & 0x3FF) == 0) {
        value = BSUntypedPointerHandle_hNull;
    } else {
        BSPointerHandleManagerInterface_CreateHandle(&value);
    }
    if (*self == 0) {
        *(uint32_t*)(self + 8) = value;
    }
}
}   // namespace f4m_1407296a0

// @f4 0x1407296e0
// PackageTarget::SetTargReference   packagetarget.cpp:479
namespace f4m_1407296f0 {
// Reasoned: a typed value; stores the 32-bit payload only for type 0.
struct FUN_1407296f0_Value
{
    void PackageTarget_SetTargReference_2(const uint32_t& v);

    uint8_t  type;  // 0x00
    uint8_t  unk01[7];
    uint32_t value; // 0x08
};

void FUN_1407296f0_Value::PackageTarget_SetTargReference_2(const uint32_t& v)
{
    if (type == 0)
        value = v;
}
}   // namespace f4m_1407296f0

// @f4 0x140729700
// PackageTarget::SetTargObject   packagetarget.cpp:492
namespace f4m_140729710 {
// Reasoned: a typed value; the setter only stores when the type is 1.
struct FUN_140729710_Value
{
    void PackageTarget_SetTargObject(void* value);

    uint8_t type;  // 0x00
    void*   value; // 0x08
};

void FUN_140729710_Value::PackageTarget_SetTargObject(void* v)
{
    if (type == 1)
        value = v;
}
}   // namespace f4m_140729710

// @f4 0x140729720
// PackageTarget::SetTargObjectType   packagetarget.cpp:505
namespace f4m_140729730 {
// A tagged value: an 8-bit kind at +0x0 and a 32-bit value at +0x8.
struct TaggedValue_140729730
{
	unsigned char m_kind;  // 00
	int unk04;             // 04
	int m_value;           // 08

	void PackageTarget_SetTargObjectType(int a_value);
};

// Stores the value only when the kind is 2.
void TaggedValue_140729730::PackageTarget_SetTargObjectType(int a_value)
{
	if (m_kind == 2)
		m_value = a_value;
}
}   // namespace f4m_140729730

// @f4 0x140729730
// PackageTarget::SetTargRefAlias   packagetarget.cpp:517
namespace f4m_140729740 {
// A tagged value: an 8-bit kind at +0x0 and a 32-bit value at +0x8.
struct TaggedValue_140729740
{
	unsigned char m_kind;  // 00
	int unk04;             // 04
	int m_value;           // 08

	void PackageTarget_SetTargRefAlias(int a_value);
};

// Stores the value only when the kind is 4.
void TaggedValue_140729740::PackageTarget_SetTargRefAlias(int a_value)
{
	if (m_kind == 4)
		m_value = a_value;
}
}   // namespace f4m_140729740

// @f4 0x140729740
// PackageTarget::SetTargRefCollectionAlias   packagetarget.cpp:529
namespace f4m_140729750 {
// Reasoned: a typed value; for type 8 stores two 32-bit parts.
struct FUN_140729750_Value
{
    void PackageTarget_SetTargRefCollectionAlias(uint32_t first, uint32_t second);

    uint8_t  type;    // 0x00
    uint8_t  unk01[7];
    uint32_t first;   // 0x08
    uint32_t unk0C;
    uint32_t second;  // 0x10
};

void FUN_140729750_Value::PackageTarget_SetTargRefCollectionAlias(uint32_t a, uint32_t b)
{
    if (type == 8)
    {
        first = a;
        second = b;
    }
}
}   // namespace f4m_140729750

// @f4 0x140729760
// PackageTarget::SetTargInterruptData   packagetarget.cpp:542
namespace f4m_140729770 {
// A tagged value: an 8-bit kind at +0x0 and a 32-bit value at +0x8.
struct TaggedValue_140729770
{
	unsigned char m_kind;  // 00
	int unk04;             // 04
	int m_value;           // 08

	void PackageTarget_SetTargInterruptData(int a_value);
};

// Stores the value only when the kind is 5.
void TaggedValue_140729770::PackageTarget_SetTargInterruptData(int a_value)
{
	if (m_kind == 5)
		m_value = a_value;
}
}   // namespace f4m_140729770

// @f4 0x140729770
// PackageTarget::SetTargValue   packagetarget.cpp:553
namespace f4m_140729780 {
// Stand-in for the object whose int field at 0x10 is written.
struct UnkObject_140729780 {
    uint64_t unk00;
    uint64_t unk08;
    int unk10;
};

void PackageTarget_SetTargValue(UnkObject_140729780* self, int value)
{
    self->unk10 = value;
}
}   // namespace f4m_140729780

// @f4 0x140729780
// PackageTarget::SetTargLinkedRefKeyword   packagetarget.cpp:560
namespace f4m_140729790 {
// Reasoned: a typed value; the setter only stores when the type is 3.
struct FUN_140729790_Value
{
    void PackageTarget_SetTargLinkedRefKeyword(void* value);

    uint8_t type;  // 0x00
    void*   value; // 0x08
};

void FUN_140729790_Value::PackageTarget_SetTargLinkedRefKeyword(void* v)
{
    if (type == 3)
        value = v;
}
}   // namespace f4m_140729790

// @f4 0x1407297a0
// PackageTarget::SetTargKeyword   packagetarget.cpp:568
namespace f4m_1407297b0 {
// Reasoned: a typed value; the setter only stores when the type is 7.
struct FUN_1407297b0_Value
{
    void PackageTarget_SetTargKeyword(void* value);

    uint8_t type;  // 0x00
    void*   value; // 0x08
};

void FUN_1407297b0_Value::PackageTarget_SetTargKeyword(void* v)
{
    if (type == 7)
        value = v;
}
}   // namespace f4m_1407297b0

// @f4 0x1407297c0
// PackageTarget::Copy   packagetarget.cpp:579
namespace f4m_1407297d0 {
class TESForm;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PACK_TARG_TYPE)
enum PACK_TARG_TYPE
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void Copy(PackageTarget* apCopy);

    void SetTargType(PACK_TARG_TYPE aeType);
    void SetTargReference(BSPointerHandle<TESObjectREFR> ahRef)
    {
        if (eTargType == 0)
            iRefHandle = ahRef.m_handle.m_handle;
    }
    void SetTargObject(TESForm* apObject)
    {
        if (eTargType == 1)
            pObject = apObject;
    }
    void SetTargObjectType(PACKAGE_OBJECT_TYPE aeType)
    {
        if (eTargType == 2)
            eObjType = aeType;
    }
    void SetTargValue(int32_t aiValue) { iValue = aiValue; }
    int32_t GetTargValue() const { return iValue; }

    // src: reasoned name (alias target accessors, types 4 and 8)
    uint32_t GetTargAlias() const { return eTargType == 4 ? uiAliasID : (uint32_t)-1; }
    void SetTargAlias(uint32_t auiAliasID)
    {
        if (eTargType == 4)
            uiAliasID = auiAliasID;
    }
    // src: reasoned name (alias collection target with a count, type 8)
    uint32_t GetTargAliasCollection() const { return eTargType == 8 ? uiAliasID : (uint32_t)-1; }
    void SetTargAliasCollection(uint32_t auiAliasID, int32_t aiCount)
    {
        if (eTargType == 8) {
            uiAliasID = auiAliasID;
            iValue = aiCount;
        }
    }
    // src: reasoned name (interrupt target accessors, type 5)
    PACK_INTERRUPT_TARGET GetTargInterrupt() const { return eTargType == 5 ? eInterruptTarg : (PACK_INTERRUPT_TARGET)-1; }
    void SetTargInterrupt(PACK_INTERRUPT_TARGET aeTarget)
    {
        if (eTargType == 5)
            eInterruptTarg = aeTarget;
    }
    // src: reasoned name (reference-or-object target accessors, type 3)
    TESForm* GetTargRefOrObj() const { return eTargType == 3 ? pRefOrObj : 0; }
    void SetTargRefOrObj(TESForm* apForm)
    {
        if (eTargType == 3)
            pRefOrObj = apForm;
    }
    // src: reasoned name (keyword-style object target accessors, type 7)
    TESForm* GetTargKeywordObject() const { return eTargType == 7 ? pObject : 0; }
    void SetTargKeywordObject(TESForm* apForm)
    {
        if (eTargType == 7)
            pObject = apForm;
    }
    // src: reasoned name (object target accessor, type 1)
    TESForm* GetTargObject() const { return eTargType == 1 ? pObject : 0; }
    PACKAGE_OBJECT_TYPE GetTargObjectType() const { return eTargType == 2 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }

private:
    BSPointerHandle<TESObjectREFR> GetTargReference() const
    {
        if (eTargType == 0) {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            return handle;
        }
        return BSPointerHandle<TESObjectREFR>();
    }

public:
    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x1407297d0
void PackageTarget::Copy(PackageTarget* apCopy)
{
    if (!apCopy)
        return;
    SetTargType((PACK_TARG_TYPE)apCopy->eTargType);
    SetTargReference(apCopy->GetTargReference());
    SetTargObject(apCopy->GetTargObject());
    SetTargObjectType(apCopy->GetTargObjectType());
    SetTargAlias(apCopy->GetTargAlias());
    SetTargAliasCollection(apCopy->GetTargAliasCollection(), apCopy->GetTargValue());
    SetTargValue(apCopy->GetTargValue());
    SetTargInterrupt(apCopy->GetTargInterrupt());
    SetTargRefOrObj(apCopy->GetTargRefOrObj());
    SetTargKeywordObject(apCopy->GetTargKeywordObject());
}
}   // namespace f4m_1407297d0

// @f4 0x1407298b0
// PackageTarget::Compare   packagetarget.cpp:602
namespace f4m_1407298c0 {
class TESForm;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    bool operator==(const BSPointerHandle& other) const { return m_handle.m_handle == other.m_handle.m_handle; }
    bool operator!=(const BSPointerHandle& other) const { return m_handle.m_handle != other.m_handle.m_handle; }

    Handle m_handle;
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    bool Compare(PackageTarget* apCompare);

    PACKAGE_OBJECT_TYPE GetTargObjectType() const { return eTargType == 2 ? eObjType : (PACKAGE_OBJECT_TYPE)0; }

private:
    BSPointerHandle<TESObjectREFR> GetTargReference() const
    {
        if (eTargType == 0) {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            return handle;
        }
        return BSPointerHandle<TESObjectREFR>();
    }

public:

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x1407298c0
bool PackageTarget::Compare(PackageTarget* apCompare)
{
    if (!apCompare)
        return true;
    if (eTargType != apCompare->eTargType)
        return true;
    if (GetTargReference() != apCompare->GetTargReference())
        return true;
    if ((eTargType == 1 ? pObject : 0) != (apCompare->eTargType == 1 ? apCompare->pObject : 0))
        return true;
    if (GetTargObjectType() != apCompare->GetTargObjectType())
        return true;
    if ((eTargType == 4 ? uiAliasID : (uint32_t)-1) != (apCompare->eTargType == 4 ? apCompare->uiAliasID : (uint32_t)-1))
        return true;
    if ((eTargType == 8 ? uiAliasID : (uint32_t)-1) != (apCompare->eTargType == 8 ? apCompare->uiAliasID : (uint32_t)-1))
        return true;
    if (iValue != apCompare->iValue)
        return true;
    if ((eTargType == 3 ? pRefOrObj : 0) != (apCompare->eTargType == 3 ? apCompare->pRefOrObj : 0))
        return true;
    if ((eTargType == 7 ? pObject : 0) != (apCompare->eTargType == 7 ? apCompare->pObject : 0))
        return true;
    return false;
}
}   // namespace f4m_1407298c0

// @f4 0x1407299f0
// PackageTarget::InitItem   packagetarget.cpp:696
namespace f4m_140729a00 {
class TESFile;
class TESObjectREFR;

// src: reasoned name (the invalid handle value a default handle copies)
extern uint32_t BSUntypedPointerHandle_hNull;

// src: symbol map (TESForm)
class TESForm
{
public:
    virtual ~TESForm();
    virtual void vf01();
    virtual void vf02();
    virtual void vf03();
    virtual void vf04();
    virtual void vf05();
    virtual void vf06();
    virtual void vf07();
    virtual void vf08();
    virtual void vf09();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void vf30();
    virtual void vf31();
    virtual void vf32();
    virtual void vf33();
    virtual void vf34();
    virtual void vf35();
    virtual void vf36();
    virtual void vf37();
    virtual void vf38();
    virtual void vf39();
    virtual void vf40();
    virtual void vf41();
    virtual void vf42();
    virtual void vf43();
    virtual void vf44();
    virtual void vf45();
    virtual void vf46();
    virtual void vf47();
    virtual void vf48();
    virtual void vf49();
    virtual void vf50();
    virtual void vf51();
    virtual void vf52();
    virtual void vf53();
    virtual void vf54();
    virtual void vf55();
    virtual void vf56();
    // src: reasoned name (slot 57, called on the owner when a target form is missing)
    virtual void MarkMissingForm();

    static TESForm* GetFormByNumericID(uint32_t formID);
    static void AddCompileIndex(uint32_t& formID, TESFile* file);
    TESFile* GetFile(int32_t index);

    uint8_t pad08[0x1a - 0x08];
    uint8_t formType;       // 1a
    uint8_t pad1b[0x20 - 0x1b];
};



// src: symbol map (BSHandleRefObject)
class BSHandleRefObject
{
public:
    virtual ~BSHandleRefObject();

    bool IsHandleValid() const { return (m_uiRefCount & 0x3ff) != 0; }

    uint32_t m_uiRefCount;      // 08
};

// src: RTTI (TESObjectREFR)
class TESObjectREFR : public TESForm, public BSHandleRefObject
{
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = BSUntypedPointerHandle_hNull; }
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}
    explicit BSPointerHandle(T* apPointer);

    Handle m_handle;
};

class HandleManager;

// src: symbol map (BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>)
template <class T, class Manager>
class BSPointerHandleManagerInterface
{
public:
    static BSPointerHandle<T> CreateHandle(T* apPointer);
};

template <class T, class Handle>
inline BSPointerHandle<T, Handle>::BSPointerHandle(T* apPointer)
{
    if (!apPointer || apPointer->IsHandleValid()) {
        BSPointerHandle<T, Handle> handle = BSPointerHandleManagerInterface<T, HandleManager>::CreateHandle(apPointer);
        m_handle = handle.m_handle;
    } else {
        m_handle.m_handle = BSUntypedPointerHandle_hNull;
    }
}

// src: symbol map (TESPackage)
class TESPackage : public TESForm
{
public:
    // src: callee placeholder (TESPackage member at 0x140718fa0)
    void TESPackage_QInterruptOverrideType();
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void InitItem(TESForm* apOwner);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729a00
void PackageTarget::InitItem(TESForm* apOwner)
{
    switch (eTargType) {
    case 0:
        {
            uint32_t uitempint = iRefHandle;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            TESObjectREFR* ref = dynamic_cast<TESObjectREFR*>(TESForm::GetFormByNumericID(uitempint));
            if (!ref) {
                if (apOwner)
                    apOwner->MarkMissingForm();
            } else {
                // the game creates the reference's handle once here as well; the result is not used
                BSPointerHandle<TESObjectREFR> check(ref);
            }
            BSPointerHandle<TESObjectREFR> handle(ref);
            iRefHandle = handle.m_handle.m_handle;
        }
        break;
    case 1:
        {
            uint32_t uitempint = iRefHandle;
            TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
            pObject = TESForm::GetFormByNumericID(uitempint);
            if (!pObject && apOwner)
                apOwner->MarkMissingForm();
        }
        break;
    case 3:
    case 7:
        if (iRefHandle) {
            uint32_t uitempint = iRefHandle;
            if (apOwner) {
                TESForm::AddCompileIndex(uitempint, apOwner->GetFile(-1));
                pObject = TESForm::GetFormByNumericID(uitempint);
            }
        }
        break;
    case 5:
        if (apOwner->formType == 0x52)
            static_cast<TESPackage*>(apOwner)->TESPackage_QInterruptOverrideType();
        break;
    }
}
}   // namespace f4m_140729a00

// @f4 0x140729fd0
// PackageTarget::SaveGame   packagetarget.cpp:2075
namespace f4m_140729fe0 {
class TESForm;
class TESObjectREFR;

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() {}
    BSPointerHandle(const BSPointerHandle& other) : m_handle(other.m_handle) {}

    Handle m_handle;
};

// src: PC_PDB_2019 (BGSSaveGameBuffer)
class BGSSaveGameBuffer
{
public:
    virtual ~BGSSaveGameBuffer();

    void SaveFormID(const TESForm* form, uint32_t flags);
    template <class T, class Handle>
    void SaveFormID(BSPointerHandle<T, Handle> handle, uint32_t flags);
    void SaveVariableSizedValue(uint32_t value);
    void SaveDataEndian(const void* data, uint32_t size, uint32_t elementSize, uint32_t flags);

    // writes count copies of value; values wider than 16 bytes go through SaveDataEndian
    template <class T>
    __forceinline void Write(const T& value, uint32_t count = 1)
    {
        for (uint32_t i = 0; i < count; ++i) {
            if (sizeof(T) > 16) {
                SaveDataEndian(&value, sizeof(T), sizeof(T), 0);
            } else {
                WriteValue(value);
            }
        }
    }

    // copies one value into the buffer
    template <class T>
    void WriteValue(T value)
    {
        const uint32_t size = m_size + sizeof(T);
        if (size > m_capacity)
            ExpandBuffer(size);
        *(T*)(m_buffer + m_size) = value;
        m_size = size;
    }

protected:
    void ExpandBuffer(uint32_t size);

public:
    char* m_buffer;         // 08
    uint32_t m_capacity;    // 10
    uint32_t m_size;        // 14
};


// src: PC_PDB_2019 (BGSSaveFormBuffer)
class BGSSaveFormBuffer : public BGSSaveGameBuffer
{
public:
    uint8_t Header[0x10];   // 18
    TESForm* pForm;         // 28
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void SaveGame(BGSSaveFormBuffer* apSaveGameBuffer);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x140729fe0
void PackageTarget::SaveGame(BGSSaveFormBuffer* apSaveGameBuffer)
{
    apSaveGameBuffer->Write(eTargType);
    apSaveGameBuffer->Write(iValue);
    switch (eTargType) {
    case 0:
        {
            BSPointerHandle<TESObjectREFR> handle;
            handle.m_handle.m_handle = iRefHandle;
            apSaveGameBuffer->SaveFormID(handle, 0);
        }
        break;
    case 1:
    case 3:
    case 7:
        apSaveGameBuffer->SaveFormID(pObject, 0);
        break;
    case 4:
    case 8:
        apSaveGameBuffer->Write(uiAliasID);
        break;
    case 2:
    case 5:
        apSaveGameBuffer->SaveDataEndian(&eObjType, 4, 4, 0);
        break;
    }
}
}   // namespace f4m_140729fe0

// @f4 0x14072a100
// PackageTarget::LoadGame   packagetarget.cpp:2106
namespace f4m_14072a110 {
class TESObjectREFR;

// src: symbol map (TESForm)
class TESForm
{
public:
    static TESForm* GetFormByNumericID(uint32_t formID);
};

// src: symbol map (BSUntypedPointerHandle<21, 5>)
template <int IndexBits, int AgeBits>
class BSUntypedPointerHandle
{
public:
    uint32_t m_handle;
};

// src: symbol map (BSPointerHandle<T, BSUntypedPointerHandle<21, 5> >)
template <class T, class Handle = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle
{
public:
    BSPointerHandle() { m_handle.m_handle = 0; }
    Handle m_handle;
};

// src: symbol map (BGSLoadGameBuffer)
class BGSLoadGameBuffer
{
public:
    void LoadDataEndian(void* data, uint32_t size, uint32_t elementSize);
    bool LoadFormID(uint32_t& formID);
    template <class T, class Handle>
    bool LoadFormID(BSPointerHandle<T, Handle>& handle);

    uint8_t pad00[0x28];
};

// src: PC_PDB_2019 (BGSLoadFormBuffer)
class BGSLoadFormBuffer : public BGSLoadGameBuffer
{
public:
    uint8_t pad28[0x50 - 0x28];
};

// src: PC_PDB_2019 (PACKAGE_OBJECT_TYPE)
enum PACKAGE_OBJECT_TYPE
{
};

// src: PC_PDB_2019 (PACK_INTERRUPT_TARGET)
enum PACK_INTERRUPT_TARGET
{
};

// src: PC_PDB_2019 (PackageTarget)
class PackageTarget
{
public:
    void LoadGame(BGSLoadFormBuffer* apLoadGameBuffer);

    uint8_t eTargType;      // 00
    union {
        uint32_t iRefHandle;
        TESForm* pObject;
        TESForm* pRefOrObj;
        PACKAGE_OBJECT_TYPE eObjType;
        uint32_t uiAliasID;
        PACK_INTERRUPT_TARGET eInterruptTarg;
    };                      // 08
    int32_t iValue;         // 10
};

// src: PC_PDB_2019 0x14072a110
void PackageTarget::LoadGame(BGSLoadFormBuffer* apLoadGameBuffer)
{
    apLoadGameBuffer->LoadDataEndian(&eTargType, 1, 1);
    apLoadGameBuffer->LoadDataEndian(&iValue, 4, 4);
    switch (eTargType) {
    case 0:
        {
            BSPointerHandle<TESObjectREFR> href;
            apLoadGameBuffer->LoadFormID(href);
            iRefHandle = href.m_handle.m_handle;
        }
        break;
    case 1:
    case 3:
    case 7:
        {
            uint32_t formID = 0;
            apLoadGameBuffer->LoadFormID(formID);
            pObject = TESForm::GetFormByNumericID(formID);
        }
        break;
    case 2:
    case 4:
    case 5:
    case 8:
        apLoadGameBuffer->LoadDataEndian(&uiAliasID, 4, 4);
        break;
    }
}
}   // namespace f4m_14072a110

// @f4 0x14072a200
// PackageTarget::GetTargReference   packagetarget.cpp:340
namespace f4m_14072a210 {
// Value supplied when a flagged entry does not carry its own value.
extern int32_t BSUntypedPointerHandle_hNull;

struct FlagValue {
    bool useDefault;
    uint8_t reserved[7];
    int32_t value;
};

// Copies the entry's value (or the shared default) into out and returns out.
int32_t* PackageTarget_GetTargReference(FlagValue* entry, int32_t* out) {
    if (!entry->useDefault) {
        *out = entry->value;
    } else {
        *out = BSUntypedPointerHandle_hNull;
    }
    return out;
}
}   // namespace f4m_14072a210

// @f4 0x14072a220
// <lambda_2c6b63e3435b1d0ac37f6d1da416a293>::operator()   bgsbasealias.h:166
namespace f4m_14072a230 {
// Private stand-in (Q5 debt): object closed through vft slot 6 (0x30).
struct Closable21e {
    virtual void open();
    virtual void close0();
    virtual void sync0();
    virtual void query0();
    virtual void scan0();
    virtual void mark0();
    virtual void close();          // 0x30
};

// Closes the given object when present; the owning cell is untouched.
int lambda_2c6b63e3_op_call(void* self, Closable21e* target)
{
    if (target != NULL) {
        target->close();
    }
    return 1;
}
}   // namespace f4m_14072a230

// @f4 0x14072a250
// <lambda_2c6b63e3435b1d0ac37f6d1da416a293>::<helper_func_cdecl>   bgsbasealias.h:166
namespace f4m_14072a260 {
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
int lambda_2c6b63e3(Closable221* self)
{
    if (self != NULL) {
        self->close();
    }
    return 1;
}
}   // namespace f4m_14072a260

// @f4 0x14072a290
// <lambda_6d415dcef1e3a426487ff3c253468c4a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072a2a0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_6d415dce_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072a2a0

// @f4 0x14072a310
// <lambda_b31169c4ce88bea418239ea224f591a0>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_14072a320 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_b31169c4_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_3(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_14072a320

// @f4 0x14072a3c0
// <lambda_0c7e7b2eab03311d8e76b6035fc75046>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072a3d0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_0c7e7b2e_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_14072a3d0

// @f4 0x14072a3e0
// <lambda_0c7e7b2eab03311d8e76b6035fc75046>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072a3f0 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_0c7e7b2e(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_14072a3f0

// @f4 0x14072a430
// <lambda_46ff964344f6592a2d5c0a1f10c2ad06>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_14072a440 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_46ff9643_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_14072a440

// @f4 0x14072a480
// <lambda_46ff964344f6592a2d5c0a1f10c2ad06>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_14072a490 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_46ff9643(ManagedObject* const& object)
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
}   // namespace f4m_14072a490

// @f4 0x14072a540
// <lambda_e3fd97963809929c9347328f44fc6060>::operator()   aiprocess.h:1441
namespace f4m_14072a550 {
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
int lambda_e3fd9796_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072a550

// @f4 0x14072a580
// <lambda_f7e52a993b67ebe337289c9cc9ba2a70>::operator()   aiprocess.h:1453
namespace f4m_14072a590 {
void BSTArray_Add_2(void* apArg1);

int lambda_f7e52a99_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_14072a590

// @f4 0x14072a5c0
// <lambda_051422f22a0b0ad0923c71a2bf0810dc>::operator()   aiprocess.h:1441
namespace f4m_14072a5d0 {
// The form type byte lives at +0x1a.  src: modding community (TESForm::formType)
struct Form {
    char unknown000[0x1a];
    uint8_t formType;
};

struct Target;

// A callback's captured state: the wanted type and where the result goes.  src: reasoned name
struct TypeMatcher {
    const uint8_t* type;
    Target*** target;
};

void BSTArray_Add_2(Target* target, Form** slot);

// Passes the form to the target when it has the wanted type; always continues.
int lambda_051422f2_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add_2(**matcher->target, slot);
    return 1;
}
}   // namespace f4m_14072a5d0

// @f4 0x142a63440
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''   bspointerhandlemanager.h:615
namespace f4m_142a63450 {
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
}   // namespace f4m_142a63450

// @f4 0x142a63470
// `dynamic initializer for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleManagerLock''   bspointerhandlemanager.h:614
namespace f4m_142a63480 {
void BSReadWriteLock_ctor(void* object);
extern char BSPointerHandleManager_HandleManagerLock;

void init_HandleManagerLock()
{
    BSReadWriteLock_ctor(&BSPointerHandleManager_HandleManagerLock);
}
}   // namespace f4m_142a63480

// @f4 0x142a63480
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142a63490 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142a63490

// @f4 0x142a63490
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResource::Ent   bsresourcestreamer.h:162
namespace f4m_142a634a0 {
void destroy_MaxKeyValue_2();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142a634a0

// @f4 0x142a634a0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142a634b0 {
void destroy_MaxKeyValue_3();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142a634b0

// @f4 0x142a634b0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142a634c0 {
void destroy_MaxKeyValue_4();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142a634c0

// @f4 0x142a634c0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSResource:   bsresourcestreamer.h:162
namespace f4m_142a634d0 {
void destroy_MaxKeyValue_5();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_5()
{
    atexit_f(destroy_MaxKeyValue_5);
}
}   // namespace f4m_142a634d0

// @f4 0x142a634d0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142a634e0 {
void destroy_MaxKeyValue_6();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue_6()
{
    atexit_f(destroy_MaxKeyValue_6);
}
}   // namespace f4m_142a634e0

// @f4 0x142a634e0
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142a634f0 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142a634f0

// @f4 0x142a63500
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142a63510 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142a63510

// @f4 0x142a63520
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a63530 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a63530

// @f4 0x142a63530
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142a63540 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

// Derives one global setting from another at startup.
void bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142a63540

// @f4 0x142a63550
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142a63560 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142a63560

// @f4 0x142a63570
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142a63580 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142a63580

// @f4 0x142a63590
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142a635a0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142a635a0

// @f4 0x142a635b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142a635c0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142a635c0

// @f4 0x142a635d0
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142a635e0 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145a05ce4;
extern float DAT_145a05ce8;

// Fills three global settings from one at startup.
void bhkConvert_init_vBS2HkScaleSC()
{
    vBS2HkScaleSC_f = fBS2HkScaleSC_f;
    DAT_145a05ce4 = fBS2HkScaleSC_f;
    DAT_145a05ce8 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142a635e0

// @f4 0x142a63600
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142a63610 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145a05cd4;
extern float DAT_145a05cd8;

// Fills three global settings from one at startup.
void bhkConvert_init_vHk2BSScaleSC()
{
    vHk2BSScaleSC_f = fHk2BSScaleSC;
    DAT_145a05cd4 = fHk2BSScaleSC;
    DAT_145a05cd8 = fHk2BSScaleSC;
}
}   // namespace f4m_142a63610

// @f4 0x142bbce60
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbce70 {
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
void DestroyNiPtrArray_142bbce70() {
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
}   // namespace f4m_142bbce70

// @f4 0x142bbcec0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142bbced0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142bbced0

// @f4 0x142bbced0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BGSTerrainVisibilityData *,BSResource::EntryDBTraits<BGSTerrainVisibilityDataDB::DBTraits,BSResourc
namespace f4m_142bbcee0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142bbcee0

// @f4 0x142bbcee0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142bbcef0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142bbcef0

// @f4 0x142bbcef0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142bbcf00 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142bbcf00

// @f4 0x142bbcf00
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSTSmartPointer<BSPrecomputedVisibility::CellVisibilityData,BSTSmartPointerIntrusiveRefCount>,BSRes
namespace f4m_142bbcf10 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_5()
{
}
}   // namespace f4m_142bbcf10

// @f4 0x142bbcf10
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142bbcf20 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_6()
{
}
}   // namespace f4m_142bbcf20
