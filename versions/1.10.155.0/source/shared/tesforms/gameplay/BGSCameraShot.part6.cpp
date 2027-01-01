#include "f4_common.h"
#include "TESForm.h"
#include <stdint.h>
#include <intrin.h>
#include "NiPoint3.h"
#include <cstring>
#include "BSTArray.h"

// @f4 0x1404a2b20
// <lambda_3917b636d00e7b1a4c4f23c1c804481b>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404a2b30 {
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
}   // namespace f4m_1404a2b30

// @f4 0x1404a2b70
// <lambda_4b8419320259b2f2cc53891aa22d910e>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404a2b80 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1458cd0a0;

void BSResource_EntryDBBase_ForceLoadEntry(DispatchSink* sink, Record* record);

bool lambda_4b841932_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1458cd0a0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404a2b80

// @f4 0x1404a5610
// <lambda_26123e6f5254de3fee4aa7690825bfa8>::<lambda_26123e6f5254de3fee4aa7690825bfa8>   aiprocess.h:1380
namespace f4m_1404a5620 {
void* lambda_26123e6f_ctor(void** self, void* value) { *self = value; return self; }
}   // namespace f4m_1404a5620

// @f4 0x1404a5700
// <lambda_347c94d03d6691bafdff100d9e47eb17>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1404a5710 {
extern void* DAT_1438ccfd0;

void BSResource_Streamer_RescheduleEntry_3(void* list, void* item, uint32_t key);

// Passes a non-null item and its key to the global manager's second list; always returns false.
bool lambda_347c94d0_op_call(const uint32_t& key, void* const& item)
{
    if (item) {
        BSResource_Streamer_RescheduleEntry_3(static_cast<char*>(DAT_1438ccfd0) + 0x200, item, key);
    }
    return false;
}
}   // namespace f4m_1404a5710

// @f4 0x1404a5820
// <lambda_91bea0c67d463a19f567b6d2f2d7d2a5>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_1404a5830 {
// Handles a record whose kind field is 0x10000000 or 0x20000000 by passing it to the
// dispatcher's sink, then reports success.

struct Record {
    uint32_t field_00;
    uint32_t field_04;
    uint32_t field_08;
    volatile uint32_t flags;
};

struct DispatchSink {
    uint32_t field_00;
};

struct Dispatcher {
    uint64_t field_00[0x20];
    DispatchSink sink;
};

extern Dispatcher* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(DispatchSink* sink, Record* record);

bool lambda_91bea0c6_op_call(void* unused, Record** recordSlot) {
    Record* record = *recordSlot;
    Dispatcher* dispatcher = DAT_1438ccfd0;
    uint32_t kind = record->flags & 0x70000000;
    if (kind == 0x10000000 || kind == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry_2(&dispatcher->sink, record);
        record->flags;
    }
    return true;
}
}   // namespace f4m_1404a5830

// @f4 0x1404a5870
// <lambda_91bea0c67d463a19f567b6d2f2d7d2a5>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1404a5880 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry_2(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_91bea0c6(ManagedObject* const& object)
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
}   // namespace f4m_1404a5880

// @f4 0x1404a5a90
// IAnimationGraphManagerHolder::ForEachAnimationGraph<RagdollSystemUtils::GetRagdollPoseAABBFunctor>   ianimationgraphmanagerholder.h:98
namespace f4m_1404a5aa0 {
// IAnimationGraphManagerHolder_ForEachAnimationGraph: asks the object for a reference-counted result (its virtual function 4 fills a pointer); when it
// gives one, hands it with a_arg to BSAnimationGraphManager_ForEachAnimationGraph, then drops the reference (deleting the result at zero).
// src: reasoned (the shape of a smart pointer local; name unknown)

class Result_1404a5aa0 {
public:
    virtual ~Result_1404a5aa0();

    volatile long refCount;  // 08
};

void BSAnimationGraphManager_ForEachAnimationGraph(Result_1404a5aa0* a_result, void* a_arg);

class Object_1404a5aa0 {
public:
    virtual void Unk00();
    virtual void Unk01();
    virtual void Unk02();
    virtual void Unk03();
    virtual bool Unk04(Result_1404a5aa0** a_result);  // 20

    void IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg);
};

void Object_1404a5aa0::IAnimationGraphManagerHolder_ForEachAnimationGraph(void* a_arg)
{
    Result_1404a5aa0* result = 0;
    if (Unk04(&result)) {
        BSAnimationGraphManager_ForEachAnimationGraph(result, a_arg);
    }
    Result_1404a5aa0* held = result;
    if (held && _InterlockedDecrement(&held->refCount) == 0) {
        delete held;
    }
}
}   // namespace f4m_1404a5aa0

// @f4 0x1404a5ae0
// ConcreteFormFactory<BGSCameraShot,99>::ConcreteFormFactory<BGSCameraShot,99>   tesform.h:206
namespace f4m_1404a5af0 {
class TESForm;
class BGSCameraShot;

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
ConcreteFormFactory<BGSCameraShot, 99>::ConcreteFormFactory(const char* name)
    : IFormFactory(name)
{
    IFormFactory_RegisterFormFactory(99, this);
}
}   // namespace f4m_1404a5af0

// @f4 0x1404a5e80
// ConcreteFormFactory<BGSCameraShot,99>::~ConcreteFormFactory<BGSCameraShot,99>   tesform.h:207
namespace f4m_1404a5e90 {
class TESForm;
class BGSCameraShot;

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
ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory()
{
    IFormFactory_UnregisterFormFactory(99);
    IFormFactory_dtor(this);
}
}   // namespace f4m_1404a5e90

// @f4 0x1404a6010
// ConcreteFormFactory<BGSCameraShot,99>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a6020 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSCameraShot;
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

ConcreteFormFactory<BGSCameraShot, 99>* ConcreteFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSCameraShot, 99>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a6020
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a6080
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::`scalar deleting destructor'
#pragma push_macro("CONCRETE_FORM_FACTORY_DECLARED")
namespace f4m_1404a6090 {
extern unsigned char DAT_1438cc980[];
extern uint32_t DAT_1438cce00;
extern void MemoryManager_UpdateInitState(void* manager, uint32_t* state);
extern void MemoryManager_Deallocate(void* manager, void* object, bool aligned);
extern void IFormFactory_UnregisterFormFactory(uint8_t formType);
extern void IFormFactory_dtor(void* factory);

class BGSCameraShot;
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

ConcreteFormFactory<BGSCameraShot, 99>* ConcreteObjectFormFactory_scalar_deleting_destructor(ConcreteFormFactory<BGSCameraShot, 99>* object, unsigned int flags)
{
    object->ConcreteFormFactory<BGSCameraShot, 99>::~ConcreteFormFactory();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, false);
    }
    return object;
}
}   // namespace f4m_1404a6090
#pragma pop_macro("CONCRETE_FORM_FACTORY_DECLARED")

// @f4 0x1404a6150
// ConcreteFormFactory<BGSCameraShot,99>::Create   tesform.h:210
namespace f4m_1404a6160 {
class MemoryManager;
class BGSCameraShot;
enum class ENUM_FORM_ID : int;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern BGSCameraShot* BGSCameraShot_ctor(void* storage);

template <class Form, ENUM_FORM_ID FormID>
class ConcreteFormFactory;

template <>
class ConcreteFormFactory<BGSCameraShot, static_cast<ENUM_FORM_ID>(99)> {
public:
    virtual ~ConcreteFormFactory();
    virtual BGSCameraShot* DoCreate();
};

// src: RTTI identifies the factory specialization. The modding community names slot 1 DoCreate.
BGSCameraShot* ConcreteFormFactory<BGSCameraShot, static_cast<ENUM_FORM_ID>(99)>::DoCreate()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t formSize = 0xa8;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, formSize, 0, false);
    if (storage) {
        return BGSCameraShot_ctor(storage);
    }
    return nullptr;
}
}   // namespace f4m_1404a6160

// @f4 0x1404a61f0
// ConcreteFormFactory<BGSCameraShot,99>::GetFormID   tesform.h:219
namespace f4m_1404a6200 {
class IFormFactory;
enum class ENUM_FORM_ID;

// src: BGSCameraShot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
ENUM_FORM_ID GetBGSCameraShotFactoryFormID(const IFormFactory*)
{
    return static_cast<ENUM_FORM_ID>(0x63);
}
}   // namespace f4m_1404a6200

// @f4 0x1404a6200
// ConcreteFormFactory<BGSCameraShot,99>::GetFormName   tesform.h:215
namespace f4m_1404a6210 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteFormFactory_GetFormName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a6210

// @f4 0x1404a6210
// BGSCameraShot::GetKeepLocationSpring   bgscamerashot.h:191
namespace f4m_1404a6220 {
struct Object_1404a6220
{
    uint32_t BGSCameraShot_GetKeepLocationSpring() const;

    uint8_t unk00[0x6C];
    uint32_t unkBits : 6; // 0x6C
    uint32_t flag : 1;    // bit 6
};

// Returns flag bit 6.
uint32_t Object_1404a6220::BGSCameraShot_GetKeepLocationSpring() const
{
    return flag;
}
}   // namespace f4m_1404a6220

// @f4 0x1404a6220
// BGSCameraShot::GetKeepTargetSpring   bgscamerashot.h:193
namespace f4m_1404a6230 {
struct Object_1404a6230
{
    uint32_t BGSCameraShot_GetKeepTargetSpring() const;

    uint8_t unk00[0x6C];
    uint32_t unkBits : 7; // 0x6C
    uint32_t flag : 1;    // bit 7
};

// Returns flag bit 7.
uint32_t Object_1404a6230::BGSCameraShot_GetKeepTargetSpring() const
{
    return flag;
}
}   // namespace f4m_1404a6230

// @f4 0x1404a6230
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::GetObjectCategory   tesform.h:235
namespace f4m_1404a6240 {
class IFormFactory;
enum class OBJECT_CATEGORY_TYPE;

// src: BGSCameraShot factory RTTI and the CommonLibF4 IFormFactory virtual interface.
OBJECT_CATEGORY_TYPE GetBGSCameraShotFactoryObjectCategory(const IFormFactory*)
{
    return static_cast<OBJECT_CATEGORY_TYPE>(0x6);
}
}   // namespace f4m_1404a6240

// @f4 0x1404a6240
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::GetObjectName   tesform.h:233
namespace f4m_1404a6250 {
struct UnkObject {
    uint64_t unk00;
    void* unk08;
};

void* ConcreteObjectFormFactory_GetObjectName(UnkObject* self) {
    return self->unk08;
}
}   // namespace f4m_1404a6250

// @f4 0x1404a6250
// ConcreteObjectFormFactory<BGSCameraShot,99,43,6>::GetObjectType   tesform.h:234
namespace f4m_1404a6260 {
class IFormFactory;
enum class OBJECT_TYPE;

// src: RTTI, BGSCameraShot factory object-type argument. IFormFactory slot 5.
extern "C" OBJECT_TYPE ConcreteObjectFormFactory_GetObjectType(const IFormFactory*)
{
    return static_cast<OBJECT_TYPE>(43);
}
}   // namespace f4m_1404a6260

// @f4 0x1404a6260
// BGSCameraShot::GetPosFollowsTarget   bgscamerashot.h:166
namespace f4m_1404a6270 {
struct Record_1404a6270
{
    unsigned char unk00;
    unsigned char unk01;
    unsigned char unk02;
    unsigned char unk03;
    unsigned char unk04;
    unsigned char unk05;
    unsigned char unk06;
    unsigned char unk07;
    unsigned char unk08;
    unsigned char unk09;
    unsigned char unk0a;
    unsigned char unk0b;
    unsigned char unk0c;
    unsigned char unk0d;
    unsigned char unk0e;
    unsigned char unk0f;
    unsigned char unk10;
    unsigned char unk11;
    unsigned char unk12;
    unsigned char unk13;
    unsigned char unk14;
    unsigned char unk15;
    unsigned char unk16;
    unsigned char unk17;
    unsigned char unk18;
    unsigned char unk19;
    unsigned char unk1a;
    unsigned char unk1b;
    unsigned char unk1c;
    unsigned char unk1d;
    unsigned char unk1e;
    unsigned char unk1f;
    unsigned char unk20;
    unsigned char unk21;
    unsigned char unk22;
    unsigned char unk23;
    unsigned char unk24;
    unsigned char unk25;
    unsigned char unk26;
    unsigned char unk27;
    unsigned char unk28;
    unsigned char unk29;
    unsigned char unk2a;
    unsigned char unk2b;
    unsigned char unk2c;
    unsigned char unk2d;
    unsigned char unk2e;
    unsigned char unk2f;
    unsigned char unk30;
    unsigned char unk31;
    unsigned char unk32;
    unsigned char unk33;
    unsigned char unk34;
    unsigned char unk35;
    unsigned char unk36;
    unsigned char unk37;
    unsigned char unk38;
    unsigned char unk39;
    unsigned char unk3a;
    unsigned char unk3b;
    unsigned char unk3c;
    unsigned char unk3d;
    unsigned char unk3e;
    unsigned char unk3f;
    unsigned char unk40;
    unsigned char unk41;
    unsigned char unk42;
    unsigned char unk43;
    unsigned char unk44;
    unsigned char unk45;
    unsigned char unk46;
    unsigned char unk47;
    unsigned char unk48;
    unsigned char unk49;
    unsigned char unk4a;
    unsigned char unk4b;
    unsigned char unk4c;
    unsigned char unk4d;
    unsigned char unk4e;
    unsigned char unk4f;
    unsigned char unk50;
    unsigned char unk51;
    unsigned char unk52;
    unsigned char unk53;
    unsigned char unk54;
    unsigned char unk55;
    unsigned char unk56;
    unsigned char unk57;
    unsigned char unk58;
    unsigned char unk59;
    unsigned char unk5a;
    unsigned char unk5b;
    unsigned char unk5c;
    unsigned char unk5d;
    unsigned char unk5e;
    unsigned char unk5f;
    unsigned char unk60;
    unsigned char unk61;
    unsigned char unk62;
    unsigned char unk63;
    unsigned char unk64;
    unsigned char unk65;
    unsigned char unk66;
    unsigned char unk67;
    unsigned char unk68;
    unsigned char unk69;
    unsigned char unk6a;
    unsigned char unk6b;
    bool flag : 1;
};
bool BGSCameraShot_GetPosFollowsTarget(const Record_1404a6270* record)
{
    return record->flag;
}
}   // namespace f4m_1404a6270

// @f4 0x1404a6270
// NiTransformData::GetRotAnim   nitransformdata.inl:25
namespace f4m_1404a6280 {
// src: reasoned name
struct Entry {
    char unknown000[0x10];
    uint16_t id;
    char unknown012[6];
    uint32_t count;
    char unknown01c[8];
    uint8_t kind;
    char unknown025[3];
    void* data;

    void* NiTransformData_GetRotAnim(uint32_t* outId, uint32_t* outCount, uint8_t* outKind) const;
};

// Reports the id, count and kind, and returns the data.
void* Entry::NiTransformData_GetRotAnim(uint32_t* outId, uint32_t* outCount, uint8_t* outKind) const
{
    *outId = id;
    *outCount = count;
    *outKind = kind;
    return data;
}
}   // namespace f4m_1404a6280

// @f4 0x1404a6290
// NiTransformInterpolator::GetRotData   nitransforminterpolator.inl:86
namespace f4m_1404a62a0 {
uint64_t NiTransformInterpolator_GetRotData(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint64_t value1 = *reinterpret_cast<const uint64_t*>(arg1 + 0x38);
    if (!(value1 == 0)) {
        const uint16_t value2 = *reinterpret_cast<const uint16_t*>(value1 + 0x10);
        *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value2);
        const uint32_t value4 = *reinterpret_cast<const uint32_t*>(value1 + 0x18);
        *reinterpret_cast<uint32_t*>(arg3) = value4;
        const uint8_t value6 = *reinterpret_cast<const uint8_t*>(value1 + 0x24);
        *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(static_cast<uint32_t>(value6));
        const uint64_t value8 = *reinterpret_cast<const uint64_t*>(value1 + 0x28);
        return value8;
    }
    *reinterpret_cast<uint32_t*>(arg2) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint32_t*>(arg3) = static_cast<uint32_t>(value1);
    *reinterpret_cast<uint8_t*>(arg4) = static_cast<uint8_t>(value1);
    return value1;
}
}   // namespace f4m_1404a62a0

// @f4 0x1404a62c0
// BGSCameraShot::GetRotFollowsTarget   bgscamerashot.h:170
namespace f4m_1404a62d0 {
class Unk4A62D0 {
public:
    unsigned char BGSCameraShot_GetRotFollowsTarget();

    unsigned int unk00;
    unsigned int unk04;
    unsigned int unk08;
    unsigned int unk0C;
    unsigned int unk10;
    unsigned int unk14;
    unsigned int unk18;
    unsigned int unk1C;
    unsigned int unk20;
    unsigned int unk24;
    unsigned int unk28;
    unsigned int unk2C;
    unsigned int unk30;
    unsigned int unk34;
    unsigned int unk38;
    unsigned int unk3C;
    unsigned int unk40;
    unsigned int unk44;
    unsigned int unk48;
    unsigned int unk4C;
    unsigned int unk50;
    unsigned int unk54;
    unsigned int unk58;
    unsigned int unk5C;
    unsigned int unk60;
    unsigned int unk64;
    unsigned int unk68;
    unsigned int unk6C;
};

unsigned char Unk4A62D0::BGSCameraShot_GetRotFollowsTarget()
{
    return (unk6C & 2) != 0;
}
}   // namespace f4m_1404a62d0

// @f4 0x1404a62d0
// BGSCameraShot::GetStartAtTimeZero   bgscamerashot.h:186
namespace f4m_1404a62e0 {
struct Record_1404a62e0
{
    unsigned __int64 unk00;
    unsigned __int64 unk08;
    unsigned __int64 unk10;
    unsigned __int64 unk18;
    unsigned __int64 unk20;
    unsigned __int64 unk28;
    unsigned __int64 unk30;
    unsigned __int64 unk38;
    unsigned __int64 unk40;
    unsigned __int64 unk48;
    unsigned __int64 unk50;
    unsigned __int64 unk58;
    unsigned __int64 unk60;
    unsigned int unk68;
    unsigned int flags;
};
unsigned char BGSCameraShot_GetStartAtTimeZero(const Record_1404a62e0* record)
{
    unsigned char bits = static_cast<unsigned char>(record->flags >> 5);
    return static_cast<unsigned char>(bits & 0x1ULL);
}
}   // namespace f4m_1404a62e0

// @f4 0x1404a62e0
// BGSCameraShot::GetTargetPercentBetweenActors   bgscamerashot.h:203
namespace f4m_1404a62f0 {
float BGSCameraShot_GetTargetPercentBetweenActors(const void* self)
{
    return *reinterpret_cast<const float*>(static_cast<const unsigned char*>(self) + 0x84);
}
}   // namespace f4m_1404a62f0

// @f4 0x1404a62f0
// BSSpring::SpringState<float>::Reset   bsspring.h:50
namespace f4m_1404a6300 {
struct Vector_1404a6300
{
    float x, y, z;
};

// src: reasoned - initializes a three-component vector to the positive Z axis.
void InitializeUnitZ(Vector_1404a6300* value)
{
    value->x = 0.0f;
    value->y = 0.0f;
    value->z = 1.0f;
}
}   // namespace f4m_1404a6300

// @f4 0x1404a6300
// BSSpring::SpringState<NiPoint3>::Reset   bsspring.h:71
namespace f4m_1404a6310 {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

struct Vector3_1404a6310 
{
    float v[3];
};

struct Vector3Pair_1404a6310
{
    Vector3_1404a6310 first;
    Vector3_1404a6310 second;
    float scale;
};

void BSSpring_SpringState_Reset(Vector3Pair_1404a6310* pair)
{
    const float* source[3] = { &NiPoint3_ZERO, &DAT_145c08da4, &DAT_145c08da8 };
    for (int i = 0; i < 3; ++i)
    {
        pair->first.v[i] = *source[i];
    }
    for (int i = 0; i < 3; ++i)
    {
        pair->second.v[i] = *source[i];
    }
    pair->scale = 1.0f;
}
}   // namespace f4m_1404a6310

// @f4 0x1404a67e0
// NiAVObject::SetWorldRotate   niavobject.inl:298
namespace f4m_1404a67f0 {
struct NiPoint4 // src: PDB 1.10.155
{
    float x, y, z, w;
};

struct NiMatrix3 // src: PDB 1.10.155
{
    NiPoint4 m_pEntry[3];
};

struct NiTransform // src: PDB 1.10.155
{
    NiMatrix3 m_Rotate;
};

static inline void setComponents(NiPoint4& dst, float x, float y, float z, float w)
{
    dst.x = x;
    dst.y = y;
    dst.z = z;
    dst.w = w;
}

static inline void setYzw(NiPoint4& dst, float y, float z, float w)
{
    dst.y = y;
    dst.z = z;
    dst.w = w;
}

class NiAVObject // src: PDB 1.10.155
{
public:
    void SetWorldRotate(const NiMatrix3& kRot); // src: PC_PDB_2019 0x1404a67f0

private:
    char pad0[0x70];
    NiTransform m_kWorld;
};

void NiAVObject::SetWorldRotate(const NiMatrix3& kRot)
{
    setComponents(m_kWorld.m_Rotate.m_pEntry[0], kRot.m_pEntry[0].x, kRot.m_pEntry[0].y, kRot.m_pEntry[0].z, kRot.m_pEntry[0].w);
    {
        float x = kRot.m_pEntry[1].x;
        float y = kRot.m_pEntry[1].y;
        float z = kRot.m_pEntry[1].z;
        float w = kRot.m_pEntry[1].w;
        m_kWorld.m_Rotate.m_pEntry[1].x = x;
        setYzw(m_kWorld.m_Rotate.m_pEntry[1], y, z, w);
    }
    {
        float x = kRot.m_pEntry[2].x;
        float y = kRot.m_pEntry[2].y;
        float z = kRot.m_pEntry[2].z;
        float w = kRot.m_pEntry[2].w;
        m_kWorld.m_Rotate.m_pEntry[2].x = x;
        setYzw(m_kWorld.m_Rotate.m_pEntry[2], y, z, w);
    }
}
}   // namespace f4m_1404a67f0

// @f4 0x1404a6870
// NiAVObject::SetWorldTranslate   niavobject.inl:289
namespace f4m_1404a6880 {
// src: REASONED copies the observed fields in order.
void CopyDword0ToA0And4ToA4And8ToA8(uint32_t* dest, const uint32_t* src) {
    dest[40] = src[0];
    dest[41] = src[1];
    dest[42] = src[2];
}
}   // namespace f4m_1404a6880

// @f4 0x1429cf6e0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::EntryD   bsresourcestreamer.h:162
namespace f4m_1429cf6f0 {
void destroy_MaxKeyValue();
void atexit_f(void (*cleanup)());

// Registers the static object's teardown with the engine atexit helper.
void init_MaxKeyValue()
{
    atexit_f(destroy_MaxKeyValue);
}
}   // namespace f4m_1429cf6f0

// @f4 0x1429cf6f0
// `dynamic initializer for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::DBTrai   bsresourcestreamer.h:162
namespace f4m_1429cf700 {
// The dynamic initializer of a static object, written out as the function the compiler generates, because the
// checker binds only placeholders.

void atexit_f(void (*)());
void destroy_MaxKeyValue_2();

void init_MaxKeyValue_2()
{
    atexit_f(destroy_MaxKeyValue_2);
}
}   // namespace f4m_1429cf700

// @f4 0x1429cf780
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_1429cf790 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_1429cf790

// @f4 0x142b6b5e0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSStaticTriShapeDB::CpuBuffer *,BSResource::EntryDBTraits<BSStaticTriShapeDB::DBTraits,BSResource::
namespace f4m_142b6b5f0 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue()
{
}
}   // namespace f4m_142b6b5f0

// @f4 0x142b6b5f0
// `dynamic atexit destructor for 'BSResource::StreamerTraits<BSResource::RHandleType<BSResource::Entry<BSAnimationDBData *,BSResource::EntryDBTraits<BShkbHkxDB::DBTraits,BSResource::EntryDB<BShkbHkxDB::
namespace f4m_142b6b600 {
// Same code as 0x140043a30 (matched). Original name unknown.

void destroy_MaxKeyValue_2()
{
}
}   // namespace f4m_142b6b600
