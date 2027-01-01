#include "f4_common.h"
#include <stdint.h>
#include "MemoryManager.h"
#include "TESForm.h"
#include "BSTArray.h"
#include <intrin.h>
#include <type_traits>
#include <xmmintrin.h>
#include "BSHandleRefObject.h"
#include "NiPointer.h"

// @f4 0x141256340
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141256350 {
extern unsigned char* DAT_1458cd0a0;
void BSResource_Streamer_RescheduleEntry(void* apList, void* apObject, unsigned int auiValue);

bool lambda_3917b636_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry(DAT_1458cd0a0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141256350

// @f4 0x141256390
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412563a0 {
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
}   // namespace f4m_1412563a0

// @f4 0x141256400
// <lambda_b4f61d57904c0ffecd01dc78c216c0cd>::operator()   setting.h:704
namespace f4m_141256410 {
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
}   // namespace f4m_141256410

// @f4 0x141256460
// <lambda_8070c6ed09f52be4e953113e631d0082>::operator()   setting.h:728
namespace f4m_141256470 {
// lambda_8070c6ed_op_call: a for-each callback: asks the checker at +0x08 about each item (its virtual function 4) and ANDs the
// answer into the result flag at +0x00. Always asks to continue (returns 1).
// src: reasoned (name unknown)

struct Item_141256470;

class Checker_141256470 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Item_141256470* a_item);  // 20
};

struct Callback_141256470 {
    bool*              result;   // 00
    Checker_141256470* checker;  // 08

    uint32_t lambda_8070c6ed_op_call(void* a_key, Item_141256470* a_item);
};

uint32_t Callback_141256470::lambda_8070c6ed_op_call(void* a_key, Item_141256470* a_item)
{
    if (a_item) {
        *result &= checker->Unk04(a_item);
    }
    return 1;
}
}   // namespace f4m_141256470

// @f4 0x141256520
// VATSCameraState::~VATSCameraState   vatscamerastate.cpp:36
namespace f4m_141256530 {
void CameraCollisionRig_dtor(void* member);
extern char DAT_142d85088[];
extern char DAT_142c5fba8[];

// src: reasoned name (a destructor body written out: stores its own vtable DAT_142d85088, destroys the member at offset 0x28
// with CameraCollisionRig_dtor, then restores the base vtable DAT_142c5fba8).
void VATSCameraState_dtor(void** object)
{
    object[0] = DAT_142d85088;
    CameraCollisionRig_dtor(reinterpret_cast<char*>(object) + 0x28);
    object[0] = DAT_142c5fba8;
}
}   // namespace f4m_141256530

// @f4 0x141256560
// VATSCameraState::Begin   vatscamerastate.cpp:41
namespace f4m_141256570 {
struct CameraContext;
struct CameraTransition {
    char fields[0x20];
};

struct VatsCameraState {
    char base[0x28];
    CameraTransition transition;
    float blend[4];
    float speed;
};

extern CameraContext* pPlayer;
extern void PlayerCharacter_Show1stPerson(CameraContext*, bool);
extern void CameraCollisionRig_Init(CameraTransition*);

void VATSCameraState_Begin(VatsCameraState* state)
{
    PlayerCharacter_Show1stPerson(pPlayer, false);
    CameraCollisionRig_Init(&state->transition);
    for (unsigned i = 0; i < 4; ++i)
        state->blend[i] = 0.0f;
    state->speed = 1.0f;
}
}   // namespace f4m_141256570

// @f4 0x1412565a0
// VATSCameraState::End   vatscamerastate.cpp:50
namespace f4m_1412565b0 {
struct Member28
{
	char data[0x20];
};

struct Object
{
	char pad00[0x28];
	Member28 k28;
	unsigned __int64 u48;
};
void CameraCollisionRig_Destroy(void* apThis);

void VATSCameraState_End(Object* apThis)
{
	CameraCollisionRig_Destroy(&apThis->k28);
	apThis->u48 = 0;
}
}   // namespace f4m_1412565b0

// @f4 0x1412571a0
// VATSCameraState::GetTranslation   vatscamerastate.cpp:209
namespace f4m_1412571b0 {
// src: REASONED copies the observed fields in order.
void CopyDword3CTo0And40To4And44To8(const uint32_t* src, uint32_t* dest) {
    dest[0] = src[15];
    dest[1] = src[16];
    dest[2] = src[17];
}
}   // namespace f4m_1412571b0

// @f4 0x1412571c0
// VATSCameraState::SetCameraRotation   vatscamerastate.cpp:218
namespace f4m_1412571d0 {
struct FUN_1412571d0_Param
{
    uint64_t unk00[6];
};

void VATSCameraState_SetCameraRotation(FUN_1412571d0_Param* self, float val1, float val2, float val3)
{
    float* out = (float*)&self->unk00[6];
    out[0] = val1;
    out[1] = val2;
    out[2] = val3;
}
}   // namespace f4m_1412571d0

// @f4 0x1412571e0
// VATSCameraState::SetCameraTranslation   vatscamerastate.cpp:225
namespace f4m_1412571f0 {
// src: REASONED copies the observed fields in order.
void CopyDword0To3CAnd4To40And8To44(uint32_t* dest, const uint32_t* src) {
    dest[15] = src[0];
    dest[16] = src[1];
    dest[17] = src[2];
}
}   // namespace f4m_1412571f0

// @f4 0x141257200
// <lambda_41e5d599985e22cc15ca0c35546844d7>::<lambda_41e5d599985e22cc15ca0c35546844d7>   aiprocess.h:1380
namespace f4m_141257210 {
void* lambda_41e5d599_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_141257210

// @f4 0x141257210
// <lambda_41e5d599985e22cc15ca0c35546844d7>::operator()   aiprocess.h:1380
namespace f4m_141257220 {
struct Target;
void BSTArray_Add(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_41e5d599_op_call(Target** slot)
{
    BSTArray_Add(*slot);
    return 1;
}
}   // namespace f4m_141257220

// @f4 0x141257240
// <lambda_5e67d8cbf2fd684281d7e915140c4505>::operator()   aiprocess.h:1395
namespace f4m_141257250 {
struct Target;
void BSTArray_Add_2(Target* target);

// Visits the target held by an iterator slot; tells the caller to continue.
int lambda_5e67d8cb_op_call(Target** slot)
{
    BSTArray_Add_2(*slot);
    return 1;
}
}   // namespace f4m_141257250

// @f4 0x141257270
// <lambda_13c7e1dc612f7147538a586e2c6a0318>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141257280 {
extern unsigned char* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* apList, void* apObject, unsigned int auiValue);

bool lambda_13c7e1dc_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_2(DAT_1438ccfd8 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141257280

// @f4 0x1412572f0
// <lambda_a66cfdaf638cf20acbd11822a2cac99f>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_141257300 {
extern unsigned char* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry_3(void* apList, void* apObject, unsigned int auiValue);

bool lambda_a66cfdaf_op_call(unsigned int* apValue, void** appObject)
{
	if (*appObject)
		BSResource_Streamer_RescheduleEntry_3(DAT_1438ccfd0 + 0x200, *appObject, *apValue);
	return false;
}
}   // namespace f4m_141257300

// @f4 0x1412573a0
// <lambda_1b6b3bf3e1aca687e62604cc9fc8e099>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1412573b0 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_1b6b3bf3_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_1412573b0

// @f4 0x1412573c0
// <lambda_1b6b3bf3e1aca687e62604cc9fc8e099>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1412573d0 {
extern void* DAT_1438ccfd8;
void BSResource_EntryDB_Force(void* owner, void* entry);

bool lambda_1b6b3bf3(void* entry)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, entry);
    return true;
}
}   // namespace f4m_1412573d0

// @f4 0x141257410
// <lambda_222f37c0bd5f14ebed4a083d58c819be>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_141257420 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_222f37c0_op_call(void* context, ManagedObject* const& object)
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
}   // namespace f4m_141257420

// @f4 0x141257460
// <lambda_222f37c0bd5f14ebed4a083d58c819be>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_141257470 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_222f37c0(ManagedObject* const& object)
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
}   // namespace f4m_141257470

// @f4 0x1412574e0
// <lambda_05b15e94381db670246b09ff381a33cc>::operator()   aiprocess.h:1441
namespace f4m_1412574f0 {
struct EntryFilter1412574f0 { const uint8_t* acceptedType; void** receiver; };
void BSTArray_Add(void* receiver, const void* const* entry);

int lambda_05b15e94_op_call(const EntryFilter1412574f0* self, const void* const* entry)
{
    const void* incoming = *entry;
    uint8_t expected = *self->acceptedType;
    uint8_t actual = static_cast<const uint8_t*>(incoming)[0x1a];
    if (actual == expected) {
        BSTArray_Add(*self->receiver, entry);
    }
    return 1;
}
}   // namespace f4m_1412574f0

// @f4 0x141257520
// <lambda_9c27e9957ac350796709950b89adcf31>::operator()   aiprocess.h:1453
namespace f4m_141257530 {
struct EntryArray;
struct ArrayEntry;

uint32_t BSTArray_Add_2(EntryArray* array, const ArrayEntry& entry);

struct EntryDestination
{
    EntryArray* array;
};

struct AppendEntryVisitor
{
    EntryDestination* destination;

    int32_t lambda_9c27e995_op_call(const ArrayEntry& entry);
};

int32_t AppendEntryVisitor::lambda_9c27e995_op_call(const ArrayEntry& entry)
{
    BSTArray_Add_2(destination->array, entry);
    return 1;
}
}   // namespace f4m_141257530

// @f4 0x141257560
// <lambda_553c362ccdd206f3cac1c83dfed80839>::operator()   aiprocess.h:1441
namespace f4m_141257570 {
struct Form_141257570
{
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint16_t unk18;
    uint8_t formType;
};

struct Collector_141257570
{
    void* unk00;
};

void BSTArray_Add_2(void* collector, Form_141257570** form);

struct Functor_141257570
{
    const uint8_t* formType;
    Collector_141257570** collector;

    uint32_t operator()(Form_141257570** form) const
    {
        if ((*form)->formType == *formType)
            BSTArray_Add_2((*collector)->unk00, form);
        return 1;
    }
};

uint32_t lambda_553c362c_op_call(Functor_141257570* self, Form_141257570** form)
{
    return (*self)(form);
}
}   // namespace f4m_141257570

// @f4 0x141257590
// VATSCameraState::`scalar deleting destructor'
namespace f4m_1412575a0 {
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* apManager, int* apState);

struct Member28
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x20];
	Member28 k28;
};
extern void* DAT_142d85088[];
void CameraCollisionRig_dtor(void* apThis);
extern void* DAT_142c5fba8[];

Object* VATSCameraState_scalar_deleting_destructor(Object* apThis, unsigned int auiFlags)
{
	apThis->pVtable = DAT_142d85088;
	CameraCollisionRig_dtor(&apThis->k28);
	apThis->pVtable = DAT_142c5fba8;
	if (auiFlags & 1)
	{
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		DAT_1438cc980.Deallocate(apThis, false);
	}
	return apThis;
}
}   // namespace f4m_1412575a0

// @f4 0x142ac6240
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142ac6250 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142ac6250

// @f4 0x142ac6260
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142ac6270 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142ac6270

// @f4 0x142ac6280
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142ac6290 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142ac6290

// @f4 0x142ac6290
// bhkConvert::`dynamic initializer for 'fBS2HkScaleSC''   bhkconvert.h:58
namespace f4m_142ac62a0 {
extern float fHk2BSScaleSC;
extern float fBS2HkScaleSC_f;

float bhkConvert_init_fBS2HkScaleSC()
{
    fBS2HkScaleSC_f = 1.0f / fHk2BSScaleSC;
    return 1.0f / fHk2BSScaleSC;
}
}   // namespace f4m_142ac62a0

// @f4 0x142ac6320
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142ac6330 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142ac6330

// @f4 0x142ac6340
// AnimationSpeedInformationConstants::`dynamic initializer for 'fMaxDirectionAngleDifferenceToDetermineAlignedSC''   animationspeedinformation.h:148
namespace f4m_142ac6350 {
extern float DEG_15_f;
extern float fMaxDirectionAngleDifferenceToDetermineAlignedSC_f;

void AnimationSpeedInformationConstants_init_fMaxDirectionAngleDifferenceToDetermineAlignedSC()
{
    fMaxDirectionAngleDifferenceToDetermineAlignedSC_f = DEG_15_f;
}
}   // namespace f4m_142ac6350

// @f4 0x142ac6360
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142ac6370 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142ac6370

// @f4 0x142ac6380
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142ac6390 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142ac6390

// @f4 0x142ac6410
// bhkConvert::`dynamic initializer for 'vBS2HkScaleSC''   bhkconvert.h:61
namespace f4m_142ac6420 {
extern float fBS2HkScaleSC_f;
extern float vBS2HkScaleSC_f;
extern float DAT_145adb174;
extern float DAT_145adb178;

void bhkConvert_init_vBS2HkScaleSC()
{
	vBS2HkScaleSC_f = fBS2HkScaleSC_f;
	DAT_145adb174 = fBS2HkScaleSC_f;
	DAT_145adb178 = fBS2HkScaleSC_f;
}
}   // namespace f4m_142ac6420

// @f4 0x142ac6440
// bhkConvert::`dynamic initializer for 'vHk2BSScaleSC''   bhkconvert.h:55
namespace f4m_142ac6450 {
extern float fHk2BSScaleSC;
extern float vHk2BSScaleSC_f;
extern float DAT_145adb164;
extern float DAT_145adb168;

void bhkConvert_init_vHk2BSScaleSC()
{
	vHk2BSScaleSC_f = fHk2BSScaleSC;
	DAT_145adb164 = fHk2BSScaleSC;
	DAT_145adb168 = fHk2BSScaleSC;
}
}   // namespace f4m_142ac6450

// @f4 0x142bf0250
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bf0260 {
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
}   // namespace f4m_142bf0260

// @f4 0x142bf02f0
// `dynamic atexit destructor for 'fCameraCasterMinTargetHeight_G''
namespace f4m_142bf0300 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add and Remove are slots 1 and 2
class INISettingCollection
{
public:
	virtual ~INISettingCollection();
	virtual void Add(Setting* apSetting);
	virtual void Remove(Setting* apSetting);
};

extern INISettingCollection* SettingT_pCollection;
extern void* fCameraCasterMinTargetHeight_G_f;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fCameraCasterMinTargetHeight:Camera" (the key of the setting at fCameraCasterMinTargetHeight_G_f)
void DestroyINISetting_fCameraCasterMinTargetHeight_Camera()
{
	fCameraCasterMinTargetHeight_G_f = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&fCameraCasterMinTargetHeight_G_f));
	Setting_dtor(&fCameraCasterMinTargetHeight_G_f);
}
}   // namespace f4m_142bf0300
