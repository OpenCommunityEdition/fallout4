#include "f4_common.h"
#include <type_traits>
#include "MemoryManager.h"
#include "BSSimpleList.h"
#include <intrin.h>
#include <stdint.h>
#include "BSHandleRefObject.h"
#include "TESForm.h"
#include "TESObjectREFR.h"
#include "NiPointer.h"
#include "BSTArray.h"

// @f4 0x140f51e30
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f51e40 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f51e40

// @f4 0x140f51e80
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f51e90 {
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
}   // namespace f4m_140f51e90

// @f4 0x140f51ed0
// CustomActorPackageData::CustomActorPackageData   custompackage.cpp:33
namespace f4m_140f51ee0 {
extern void* DAT_142d4a3b8[]; // ??_7CustomActorPackageData@@6B@

struct CustomActorPackageData_Data
{
    void BGSPackageDataList_ctor();                                         // constructor
    void BGSPackageDataList_Copy(const CustomActorPackageData_Data* other); // copies
    uint8_t data[0x18];
};

struct CustomActorPackageData_Source
{
    uint64_t                    unk00;
    CustomActorPackageData_Data data; // 0x08
};

struct CustomActorPackageData_Package;
CustomActorPackageData_Source* TESPackage_GetCustomPackageData(CustomActorPackageData_Package* package); // the package's data

// src: RTTI
class CustomActorPackageData
{
public:
    CustomActorPackageData* CustomActorPackageData_ctor(CustomActorPackageData_Package* package);

    void**                      vtable; // 0x00
    CustomActorPackageData_Data data;   // 0x08
    void*                       unk20;  // 0x20
};

// Constructor: copies the package's data when there is some.
CustomActorPackageData* CustomActorPackageData::CustomActorPackageData_ctor(CustomActorPackageData_Package* package)
{
    vtable = DAT_142d4a3b8;
    data.BGSPackageDataList_ctor();
    unk20 = NULL;
    if (package)
    {
        CustomActorPackageData_Source* source = TESPackage_GetCustomPackageData(package);
        if (source)
            data.BGSPackageDataList_Copy(&source->data);
    }
    return this;
}
}   // namespace f4m_140f51ee0

// @f4 0x140f51f40
// CustomActorPackageData::~CustomActorPackageData   custompackage.cpp:47
namespace f4m_140f51f50 {
struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142d4a3b8[];
void CustomActorPackageData_ClearProcedureExecState(Object* apThis);
void BGSPackageDataList_dtor(void* apThis);
void ActorPackageData_dtor(Object* apThis);

void CustomActorPackageData_dtor(Object* apThis)
{
	apThis->pVtable = DAT_142d4a3b8;
	CustomActorPackageData_ClearProcedureExecState(apThis);
	BGSPackageDataList_dtor(&apThis->k8);
	ActorPackageData_dtor(apThis);
}
}   // namespace f4m_140f51f50

// @f4 0x140f51f80
// CustomActorPackageData::SaveGame   custompackage.cpp:85
namespace f4m_140f51f90 {
struct Buffer;
struct PackageData;
struct ProcState;

struct Buffer
{
    virtual void s0();
    virtual void* s1();
    char* m8;
    unsigned int m10;
    unsigned int m14;
};

struct PackageData
{
    uint8_t pad0[0x8];
    unsigned int m8;
    uint8_t padc[0x2c];
    unsigned short m38;
};

struct ProcState
{
    virtual void s0();
    virtual void s1();
    virtual void s2();
    virtual void s3();
    virtual void s4();
    virtual void* s5();
    virtual void s6(void*, void*);
};

struct VersionSink
{
    volatile unsigned int value;
};

extern unsigned char DAT_142c4bb83[];

unsigned char TESForm_IsCreated(void*);
void BGSPackageDataList_SaveGame(void*, void*, void*);
void BGSPackageDataList_SaveGameAllData(void*, void*);
void* TESPackage_GetCustomPackageData(void*);
void BGSSaveGameBuffer_SaveString(void*, const char*, unsigned int);
void BGSSaveGameBuffer_ExpandBuffer(void*, unsigned int);
void* BSFixedString_QString(void*);

void CustomActorPackageData_SaveGame(char* thisPtr, Buffer* buffer)
{
    void* form = buffer->s1();
    PackageData* pkg = (PackageData*)TESPackage_GetCustomPackageData(form);
    unsigned int uiversion = pkg->m38;
    VersionSink sink;
    sink.value = uiversion;
    unsigned int size = buffer->m14 + 4;
    if (size > buffer->m10)
    {
        BGSSaveGameBuffer_ExpandBuffer(buffer, size);
    }
    unsigned int offset = buffer->m14;
    char* data = buffer->m8;
    *(unsigned int*)(data + offset) = uiversion;
    buffer->m14 = size;
    if (TESForm_IsCreated(form))
    {
        BGSPackageDataList_SaveGameAllData(thisPtr + 8, buffer);
    }
    else
    {
        BGSPackageDataList_SaveGame(thisPtr + 8, buffer, (char*)pkg + 8);
    }
    if (*(void**)(thisPtr + 0x20) != 0)
    {
        void* name = ((ProcState*)*(void**)(thisPtr + 0x20))->s5();
        const char* str = (const char*)BSFixedString_QString(name);
        BGSSaveGameBuffer_SaveString(buffer, str, 0);
        ((ProcState*)*(void**)(thisPtr + 0x20))->s6(buffer, thisPtr);
    }
    else
    {
        BGSSaveGameBuffer_SaveString(buffer, (const char*)DAT_142c4bb83, 0);
    }
}
}   // namespace f4m_140f51f90

// @f4 0x140f52200
// CustomActorPackageData::InitLoadGame   custompackage.cpp:155
namespace f4m_140f52210 {
// CustomActorPackageData::InitLoadGame
// src: PDB 1.10.155

struct LinkedNode_140720520;

struct VTable
{
    void* fn[0x60];
};

struct LinkedNodeValue
{
    VTable* vtable;  // 0x00
};

struct LinkedNode_140720520
{
};

class TESCustomPackageData : public LinkedNode_140720520
{
public:
    void BuildKeepAnEyeOnProcedureTree();
    void BuildWarnToLeaveProcedureTree();
    void BuildWaitForDialogueProcedureTree();
};

struct TESForm
{
    VTable* vtable;        // 0x00
    uint8_t pad_08[0x0C];  // 0x08
    uint32_t formID;       // 0x14
    uint8_t pad_18[0xA8];  // 0x18
    uint32_t type;         // 0xC0

    bool IsCreated() const;
};

class TESPackage : public TESForm
{
public:
    TESCustomPackageData* GetCustomPackageData() const;
};

class IProcedureTreeExecState
{
public:
    VTable* vtable;  // 0x00
};

class BGSProcedureTreeExecStateFactory
{
public:
    static void DestroySafe(IProcedureTreeExecState* state);
};

class CustomActorPackageData
{
public:
    VTable* vtable;                      // 0x00
    uint8_t pad_08[0x18];                // 0x08
    IProcedureTreeExecState* execState;  // 0x20
};

struct InitLoadGameData
{
    TESForm* form;        // 0x00
    TESPackage* package;  // 0x08
};

extern const char DAT_142d4a400[];

void* LinkedNode_GetFinalValue_140720520(LinkedNode_140720520* node);
void SaveGameWarning(const char* fmt, ...);

typedef void (*SetFormFn)(void* object, TESForm* form);
typedef bool (*AcceptStateFn)(void* object, IProcedureTreeExecState* state);
typedef const char* (*GetFormNameFn)(void* object);

void CustomActorPackageData_InitLoadGame(CustomActorPackageData* self, InitLoadGameData* data)
{
    TESPackage* package = data->package;
    TESCustomPackageData* custom = package ? package->GetCustomPackageData() : 0;

    if (package->type == 0x30)
        custom->BuildKeepAnEyeOnProcedureTree();
    else if (package->type == 0x31)
        custom->BuildWarnToLeaveProcedureTree();
    else if (package->type == 0x21)
        custom->BuildWaitForDialogueProcedureTree();

    if (self->execState)
    {
        ((SetFormFn)self->execState->vtable->fn[8])(self->execState, data->form);

        if (!package->IsCreated() && custom && LinkedNode_GetFinalValue_140720520(custom))
        {
            LinkedNodeValue* value = (LinkedNodeValue*)LinkedNode_GetFinalValue_140720520(custom);
            if (!((AcceptStateFn)value->vtable->fn[17])(value, self->execState))
            {
                uint32_t formID = package->formID;
                SaveGameWarning(DAT_142d4a400,
                                ((GetFormNameFn)package->vtable->fn[58])(package), formID);
                BGSProcedureTreeExecStateFactory::DestroySafe(self->execState);
                self->execState = 0;
                ((SetFormFn)self->vtable->fn[8])(self, package);
            }
        }
    }
}
}   // namespace f4m_140f52210

// @f4 0x140f52310
// CustomActorPackageData::ResetPackData   custompackage.cpp:194
namespace f4m_140f52320 {
uint64_t TESPackage_GetCustomPackageData(uint64_t);
uint64_t BGSPackageDataList_Copy(uint64_t, uint64_t);

void CustomActorPackageData_ResetPackData(uint64_t arg1, uint64_t arg2)
{
    if (!(arg2 == 0)) {
        const uint64_t callResult161 = TESPackage_GetCustomPackageData(arg2);
        if (!(callResult161 == 0)) {
            BGSPackageDataList_Copy(arg1 + 0x8, callResult161 + 0x8);
        }
    }
}
}   // namespace f4m_140f52320

// @f4 0x140f52350
// CustomActorPackageData::GetProcedureExecState   custompackage.cpp:53
namespace f4m_140f52360 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void* CustomActorPackageData_GetProcedureExecState(UnkObject* self) {
    return self->unk20;
}
}   // namespace f4m_140f52360

// @f4 0x140f52360
// CustomActorPackageData::SetProcedureExecState   custompackage.cpp:59
namespace f4m_140f52370 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    void* unk20;
};

void CustomActorPackageData_SetProcedureExecState(UnkObject* self, void* value) {
    self->unk20 = value;
}
}   // namespace f4m_140f52370

// @f4 0x140f52370
// CustomActorPackageData::ClearProcedureExecState   custompackage.cpp:64
namespace f4m_140f52380 {
// src: reasoned layout from this function: the package data's object (slot 5 gives its type key)
class CustomPackageObject {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void* v05();
};

// src: reasoned layout from this function: the handler for that type (slot 2 takes the object)
class CustomPackageHandler {
public:
    virtual void v00(); virtual void v01();
    virtual void v02(CustomPackageObject* object);
};

class CustomPackageRegistry;
CustomPackageRegistry* BSTSingletonImplicit_QInstance();                                          // the handler registry
CustomPackageHandler* BSTFactoryManager_GetFactory(CustomPackageRegistry* registry, void* key);  // finds the handler for a key

// src: RTTI (.?AVCustomActorPackageData@@); fields from this function
struct CustomActorPackageDataView {
    uint8_t unk00[0x20];
    CustomPackageObject* object;   // 20
};

// src: RTTI (slot 4 of CustomActorPackageData's vtable); the function's name is not known. Hands the object at
// +0x20 to the registry's handler for its type (slot 5 key), then clears the pointer.
void CustomActorPackageData_ClearProcedureExecState(CustomActorPackageDataView* data)
{
    CustomPackageObject* object = data->object;
    if (object) {
        void* key = object->v05();
        CustomPackageHandler* handler = BSTFactoryManager_GetFactory(BSTSingletonImplicit_QInstance(), key);
        if (handler) {
            handler->v02(object);
        }
    }
    data->object = 0;
}
}   // namespace f4m_140f52380

// @f4 0x140f52400
// <lambda_d08516949f9d64a9d08bc6ff29ab6cc2>::operator()   aiprocess.h:1380
namespace f4m_140f52410 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_d0851694_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_140f52410

// @f4 0x140f52430
// <lambda_82631637d10b16647078ab9995727025>::operator()   aiprocess.h:1395
namespace f4m_140f52440 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_82631637_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_140f52440

// @f4 0x140f52460
// <lambda_9f491239b46742c8f89fc01a21c2f48a>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f52470 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_9f491239_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f52470

// @f4 0x140f524e0
// <lambda_07d9a14d6de341399d6fa2568ca496bb>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140f524f0 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_07d9a14d_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_140f524f0

// @f4 0x140f52570
// <lambda_6d721d2257f2421bcae86aa4f3ef7676>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f52580 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6d721d22_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_140f52580

// @f4 0x140f525c0
// <lambda_6d721d2257f2421bcae86aa4f3ef7676>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f525d0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_6d721d22(ManagedObject* const& object)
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
}   // namespace f4m_140f525d0

// @f4 0x140f52640
// <lambda_c50e543d0b5a178958b4774f77866030>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140f52650 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_c50e543d_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140f52650

// @f4 0x140f52660
// <lambda_c50e543d0b5a178958b4774f77866030>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140f52670 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_c50e543d(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_140f52670

// @f4 0x140f526d0
// <lambda_ba67d8845cf5276f256211199c714a58>::operator()   aiprocess.h:1441
namespace f4m_140f526e0 {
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
int lambda_ba67d884_op_call(TypeMatcher* matcher, Form** slot)
{
    if ((*slot)->formType == *matcher->type)
        BSTArray_Add(*matcher->target, slot);
    return 1;
}
}   // namespace f4m_140f526e0

// @f4 0x140f52710
// <lambda_705d8f51fcf2683a7cc7d3a8ece6f989>::operator()   aiprocess.h:1453
namespace f4m_140f52720 {
void BSTArray_Add_2(void* apArg1);

int lambda_705d8f51_op_call(void* apArg1)
{
    apArg1 = *(void**)*(void**)(apArg1);
    BSTArray_Add_2(apArg1);
    return 1;
}
}   // namespace f4m_140f52720

// @f4 0x140f52750
// <lambda_f1ff24dc546c8d6d50877477e680166b>::operator()   aiprocess.h:1441
namespace f4m_140f52760 {
struct Form_140f52760
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_140f52760
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_140f52760** form);

struct Functor_140f52760
{
    const uint8_t* formType;
    Collector_140f52760** collector;

    uint32_t operator()(Form_140f52760** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_f1ff24dc_op_call(Functor_140f52760* self, Form_140f52760** form)
{
    return (*self)(form);
}
}   // namespace f4m_140f52760

// @f4 0x140f52780
// CustomActorPackageData::`scalar deleting destructor'
namespace f4m_140f52790 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member8
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	Member8 k8;
};
extern void* DAT_142d4a3b8[];
void CustomActorPackageData_ClearProcedureExecState(Object* apThis);
void BGSPackageDataList_dtor(void* apThis);
void ActorPackageData_dtor(Object* apThis);

Object* CustomActorPackageData_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d4a3b8;
	CustomActorPackageData_ClearProcedureExecState(apThis);
	BGSPackageDataList_dtor(&apThis->k8);
	ActorPackageData_dtor(apThis);
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_140f52790

// @f4 0x140f527f0
// CustomActorPackageData::GetPackageType   custompackage.h:53
namespace f4m_140f52800 {
class CustomActorPackageData;

unsigned int CustomActorPackageData_GetPackageType(const CustomActorPackageData*)
{
    return 0x12u;
}
}   // namespace f4m_140f52800

// @f4 0x140f52800
// TESCustomPackageData::QVersion   packagedatacustom.h:89
namespace f4m_140f52810 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    uint64_t unk30;
    uint16_t unk38;
};

unsigned int TESCustomPackageData_QVersion(UnkObject* self) {
    return self->unk38;
}
}   // namespace f4m_140f52810

// @f4 0x142ab1910
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_142ab1920 {
void atexit_f(void (*)());
void destroy_MaxKeyValue();

void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_142ab1920

// @f4 0x142ab1920
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_142ab1930 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_142ab1930

// @f4 0x142ab1930
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimDB::DBT   bsresourcestreamer.h:162
namespace f4m_142ab1940 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_3();

void init_MaxKeyValue_3()
{
    atexit_f(destroy_MaxKeyValue_3);
}
}   // namespace f4m_142ab1940

// @f4 0x142ab1940
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTraits>    bsresourcestreamer.h:162
namespace f4m_142ab1950 {
void atexit_f(void (*)());
void destroy_MaxKeyValue_4();

void init_MaxKeyValue_4()
{
    atexit_f(destroy_MaxKeyValue_4);
}
}   // namespace f4m_142ab1950

// @f4 0x142ab1950
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ab1960 {
extern float DEG_1_f;
extern float DEG_15_f;

// Derives one global setting from another at startup.
void init_DEG_15()
{
    DEG_15_f = DEG_1_f * 15.0f;
}
}   // namespace f4m_142ab1960

// @f4 0x142ab1970
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ab1980 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ab1980

// @f4 0x142ab1990
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ab19a0 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ab19a0

// @f4 0x142ab19a0
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ab19b0 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ab19b0

// @f4 0x142be6620
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142be6630 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142be6630

// @f4 0x142be6630
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142be6640 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142be6640

// @f4 0x142be6640
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<LipSynchAnim *,BSResource::EntryDBTraits<LipSynchAnimDB::DBTraits,BSResource::EntryDB<LipSynchAnimD
namespace f4m_142be6650 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_3()
{
}
}   // namespace f4m_142be6650

// @f4 0x142be6650
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<NiPointer<NiNode>,BSResource::EntryDBTraits<BSModelDB::DBTraits,BSResource::EntryDB<BSModelDB::DBTr
namespace f4m_142be6660 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_4()
{
}
}   // namespace f4m_142be6660
