#include "f4_common.h"
#include "MemoryManager.h"
#include <stdint.h>
#include <intrin.h>
#include "BSTArray.h"
#include <new>

// @f4 0x140792fe0
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::<lambda_3763db3ea44bebb6b5a5ba80abe5d030>   bsmodeldb.h:365
namespace f4m_140792ff0 {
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
}   // namespace f4m_140792ff0

// @f4 0x140793000
// <lambda_3763db3ea44bebb6b5a5ba80abe5d030>::operator()   bsmodeldb.h:365
namespace f4m_140793010 {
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
}   // namespace f4m_140793010

// @f4 0x140793040
// PathingRequestFlyAction::PathingRequestFlyAction   pathingrequestflyaction.cpp:33
namespace f4m_140793050 {
extern const float NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8;

// Stand-in for the PathingRequest base constructor (PathingRequestFly_ctor).
struct Vec3_140793050
{
    Vec3_140793050() throw() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
    float x, y, z;
};

class PathingRequestBase_FUN_140792510
{
public:
    PathingRequestBase_FUN_140792510() throw();
    virtual ~PathingRequestBase_FUN_140792510() throw();

    char pad08[0x160 - 8];
};

// src: RTTI (vtable ??_7PathingRequestFlyAction@@6B@)
class PathingRequestFlyAction : public PathingRequestBase_FUN_140792510
{
public:
    PathingRequestFlyAction() throw();
    virtual ~PathingRequestFlyAction() throw();

    uint64_t actionType;            // 0x160
    Vec3_140793050 direction;       // 0x168
    uint32_t pad174;
    void* field178;
    void* field180;
    void* field188;
    uint8_t flag190;
    uint32_t field194;
};

PathingRequestFlyAction::PathingRequestFlyAction() throw()
    : actionType(0x18a), field178(0), field180(0), field188(0), flag190(0), field194(0)
{
}
}   // namespace f4m_140793050

// @f4 0x1407930d0
// PathingRequestFlyAction::PathingRequestFlyAction   pathingrequestflyaction.cpp:47
namespace f4m_1407930e0 {
struct Object;
struct Arg1;

struct Object
{
	void** pVtable;
	char pad08[0x158];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	unsigned int u16c;
	unsigned int u170;
	char pad174[0x4];
	unsigned __int64 u178;
	unsigned __int64 u180;
	unsigned __int64 u188;
	unsigned char u190;
	char pad191[0x3];
	unsigned int u194;
};

struct Arg1
{
	char pad00[0x160];
	unsigned int u160;
	unsigned int u164;
	unsigned int u168;
	unsigned int u16c;
	unsigned int u170;
	char pad174[0x4];
	unsigned __int64 u178;
	unsigned __int64 u180;
	unsigned __int64 u188;
	unsigned char u190;
	char pad191[0x3];
	unsigned int u194;
};

extern void* DAT_142d00a38[];
void PathingRequestFly_ctor_2();

Object* PathingRequestFlyAction_ctor(Object* apThis, Arg1* apArg1)
{
	PathingRequestFly_ctor_2();
	apThis->pVtable = DAT_142d00a38;
	apThis->u160 = apArg1->u160;
	apThis->u164 = apArg1->u164;
	apThis->u168 = apArg1->u168;
	apThis->u16c = apArg1->u16c;
	apThis->u170 = apArg1->u170;
	apThis->u178 = apArg1->u178;
	apThis->u180 = apArg1->u180;
	apThis->u188 = apArg1->u188;
	apThis->u190 = (unsigned char)apArg1->u190;
	apThis->u194 = apArg1->u194;
	return apThis;
}
}   // namespace f4m_1407930e0

// @f4 0x140793190
// PathingRequestFlyAction::operator=   pathingrequestflyaction.cpp:52
namespace f4m_1407931a0 {
struct Virtual3
{
	virtual void F0();
	virtual void F1();
	virtual void F2(void* apOut);
};

void* PathingRequestFlyAction_op_assign(void* apOut, Virtual3* apObject)
{
	apObject->F2(apOut);
	return apOut;
}
}   // namespace f4m_1407931a0

// @f4 0x1407931c0
// PathingRequestFlyAction::CopyTo   pathingrequestflyaction.cpp:60
namespace f4m_1407931d0 {
uint64_t PathingRequestFly_CopyTo(uint64_t, uint64_t, uint64_t, uint64_t);

uint64_t PathingRequestFlyAction_CopyTo(uint64_t arg1, uint64_t arg2, uint64_t arg3, uint64_t arg4)
{
    const uint32_t value1 = *reinterpret_cast<const uint32_t*>(arg1 + 0x160);
    *reinterpret_cast<uint32_t*>(arg2 + 0x160) = value1;
    const uint32_t value3 = *reinterpret_cast<const uint32_t*>(arg1 + 0x164);
    *reinterpret_cast<uint32_t*>(arg2 + 0x164) = value3;
    const uint32_t value5 = *reinterpret_cast<const uint32_t*>(arg1 + 0x168);
    *reinterpret_cast<uint32_t*>(arg2 + 0x168) = value5;
    const uint32_t value7 = *reinterpret_cast<const uint32_t*>(arg1 + 0x16c);
    *reinterpret_cast<uint32_t*>(arg2 + 0x16c) = value7;
    const uint32_t value9 = *reinterpret_cast<const uint32_t*>(arg1 + 0x170);
    *reinterpret_cast<uint32_t*>(arg2 + 0x170) = value9;
    const uint64_t value11 = *reinterpret_cast<const uint64_t*>(arg1 + 0x178);
    *reinterpret_cast<uint64_t*>(arg2 + 0x178) = value11;
    const uint64_t value13 = *reinterpret_cast<const uint64_t*>(arg1 + 0x180);
    *reinterpret_cast<uint64_t*>(arg2 + 0x180) = value13;
    const uint64_t value15 = *reinterpret_cast<const uint64_t*>(arg1 + 0x188);
    *reinterpret_cast<uint64_t*>(arg2 + 0x188) = value15;
    const uint8_t value17 = *reinterpret_cast<const uint8_t*>(arg1 + 0x190);
    *reinterpret_cast<uint8_t*>(arg2 + 0x190) = static_cast<uint8_t>(static_cast<uint32_t>(value17));
    const uint32_t value19 = *reinterpret_cast<const uint32_t*>(arg1 + 0x194);
    *reinterpret_cast<uint32_t*>(arg2 + 0x194) = value19;
    return PathingRequestFly_CopyTo(arg1, arg2, arg3, arg4);
}
}   // namespace f4m_1407931d0

// @f4 0x140793250
// PathingRequestFlyAction::GetType   pathingrequestflyaction.cpp:75
namespace f4m_140793260 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyAction_GetType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyAction", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_140793260

// @f4 0x140793290
// PathingRequestFlyAction::GetClassType   pathingrequestflyaction.cpp:81
namespace f4m_1407932a0 {
extern int icrc;
void BSCRC32_GenerateCRC(void*, const char*, int, int);

int PathingRequestFlyAction_GetClassType()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyAction", 0, 0);
    }
    return icrc;
}
}   // namespace f4m_1407932a0

// @f4 0x140793470
// PathingRequestFlyAction::Read   pathingrequestflyaction.cpp:136
namespace f4m_140793480 {
class TESObjectREFR;
class TESIdleForm;
extern unsigned BSUntypedPointerHandle_hNull;
template <int Bits, int Age> class BSUntypedPointerHandle {
public:
  unsigned uiHandle;
  BSUntypedPointerHandle() : uiHandle(BSUntypedPointerHandle_hNull) {}
  BSUntypedPointerHandle(const BSUntypedPointerHandle &other)
      : uiHandle(other.uiHandle) {}
};
template <class T, class H = BSUntypedPointerHandle<21, 5> >
class BSPointerHandle : public H {};

class BSHandleRefObject {
public:
  virtual ~BSHandleRefObject();
  long uiRefCount;
};
class HandleManager;
template <class T, class Manager> class BSPointerHandleManagerInterface {
public:
  static BSPointerHandle<T> CreateHandle(T *apObject);
};

class TESForm {
public:
  virtual void FormMethod0();
  virtual void FormMethod1();
  virtual void FormMethod2();
  virtual void FormMethod3();
  virtual void FormMethod4();
  virtual void FormMethod5();
  virtual void FormMethod6();
  virtual void FormMethod7();
  virtual void FormMethod8();
  virtual void FormMethod9();
  virtual void FormMethod10();
  virtual void FormMethod11();
  virtual void FormMethod12();
  virtual void FormMethod13();
  virtual void FormMethod14();
  virtual void FormMethod15();
  virtual void FormMethod16();
  virtual void FormMethod17();
  virtual void FormMethod18();
  virtual void FormMethod19();
  virtual void FormMethod20();
  virtual void FormMethod21();
  virtual void FormMethod22();
  virtual void FormMethod23();
  virtual void FormMethod24();
  virtual void FormMethod25();
  virtual void FormMethod26();
  virtual void FormMethod27();
  virtual void FormMethod28();
  virtual void FormMethod29();
  virtual void FormMethod30();
  virtual void FormMethod31();
  virtual void FormMethod32();
  virtual void FormMethod33();
  virtual void FormMethod34();
  virtual void FormMethod35();
  virtual void FormMethod36();
  virtual void FormMethod37();
  virtual void FormMethod38();
  virtual void FormMethod39();
  virtual void FormMethod40();
  virtual void FormMethod41();
  virtual void FormMethod42();
  virtual void FormMethod43();
  virtual void FormMethod44();
  virtual void FormMethod45();
  virtual void FormMethod46();
  virtual void FormMethod47();
  virtual void FormMethod48();
  virtual void FormMethod49();
  virtual void FormMethod50();
  virtual TESObjectREFR *AsReference();
  void *sourceFiles;
  unsigned int formFlags;
  unsigned int formID;
  unsigned short inGameFormFlags;
  unsigned char formType;
  static TESForm *GetFormByNumericID(unsigned int aiSearchID);
};
class TESObjectREFR : public TESForm, public BSHandleRefObject {};

static inline BSPointerHandle<TESObjectREFR> GetHandle(TESObjectREFR *apObject) {
  if (apObject && !(apObject->uiRefCount & 0x3ff))
    return BSPointerHandle<TESObjectREFR>();
  return BSPointerHandleManagerInterface<TESObjectREFR, HandleManager>::CreateHandle(apObject);
}

class BSPathingStreamRead {
public:
  virtual ~BSPathingStreamRead();
  virtual void ReadFloat(float &) = 0;
  virtual void ReadDouble(double &) = 0;
  virtual void ReadInt(int &) = 0;
  virtual void ReadUnsigned(unsigned &) = 0;
  virtual void ReadShort(short &) = 0;
  virtual void ReadUShort(unsigned short &) = 0;
  virtual void ReadChar(char &) = 0;
  virtual void ReadByte(unsigned char &) = 0;
  virtual void ReadString(void *) = 0;
  virtual void ReadBool(bool &) = 0;
  virtual void ReadLocation(void *) = 0;
  virtual void ReadFormID(unsigned &) = 0;
};
class NiPoint3 {
public:
  float x, y, z;
  void Read(BSPathingStreamRead &arStream) {
    arStream.ReadFloat(x);
    arStream.ReadFloat(y);
    arStream.ReadFloat(z);
  }
};
enum DEFAULT_OBJECT {};

class PathingRequestFly {
public:
  virtual ~PathingRequestFly();
  virtual void Read(BSPathingStreamRead &arStream);
  char pad08[0x160 - 0x08];
};

class PathingRequestFlyAction : public PathingRequestFly {
public:
  virtual void Read(BSPathingStreamRead &arStream);
  DEFAULT_OBJECT eActionType;
  BSPointerHandle<TESObjectREFR> hTarget;
  NiPoint3 TargetLocation;
  const TESIdleForm *pFormEntry;
  const TESIdleForm *pFormAction;
  const TESIdleForm *pFormActionFailed;
  bool bDisableCollisionChecks;
  unsigned int uiTargetCollisionGroup;
};

static inline const TESIdleForm *AsIdle(TESForm *apForm) {
  const TESIdleForm *pIdle = 0;
  if (apForm && apForm->formType == 0x51)
    pIdle = reinterpret_cast<const TESIdleForm *>(apForm);
  return pIdle;
}

// src: PC_PDB_2019 0x140793480
void PathingRequestFlyAction::Read(BSPathingStreamRead &arStream) {
  PathingRequestFly::Read(arStream);
  unsigned uivalue = 0;
  arStream.ReadUnsigned(uivalue);
  eActionType = static_cast<DEFAULT_OBJECT>(uivalue);
  bool bhasTarget = false;
  arStream.ReadBool(bhasTarget);
  if (bhasTarget) {
    unsigned formID;
    arStream.ReadFormID(formID);
    TESForm *pForm = TESForm::GetFormByNumericID(formID);
    hTarget = GetHandle(pForm ? pForm->AsReference() : 0);
  }
  TargetLocation.Read(arStream);
  bool bhasIdle = false;
  arStream.ReadBool(bhasIdle);
  if (bhasIdle) {
    unsigned formID;
    arStream.ReadFormID(formID);
    pFormEntry = AsIdle(TESForm::GetFormByNumericID(formID));
  }
  arStream.ReadBool(bhasIdle);
  if (bhasIdle) {
    unsigned formID;
    arStream.ReadFormID(formID);
    pFormAction = AsIdle(TESForm::GetFormByNumericID(formID));
  }
  arStream.ReadBool(bhasIdle);
  if (bhasIdle) {
    unsigned formID;
    arStream.ReadFormID(formID);
    pFormActionFailed = AsIdle(TESForm::GetFormByNumericID(formID));
  }
  arStream.ReadBool(bDisableCollisionChecks);
  arStream.ReadUnsigned(uiTargetCollisionGroup);
}
}   // namespace f4m_140793480

// @f4 0x140793650
// <lambda_2feccaa07419912ed4dca99b542d297d>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_140793660 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd0;
void BSResource_Streamer_RescheduleEntry(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_2feccaa0_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry(&DAT_1438ccfd0->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_140793660

// @f4 0x1407936d0
// <lambda_ec1ee69e917b39d66de7bd7da323165c>::operator()   bsqueuedresourcecollection.h:216
namespace f4m_1407936e0 {
// Stand-in for the object the global points to: only the subobject at 0x200 is used here.
struct OwnerStandIn {
    char field_0000[0x200];
    char field_0200;
};

extern OwnerStandIn* DAT_1438ccfd8;
void BSResource_Streamer_RescheduleEntry_2(void* queue, uint64_t value, uint32_t key);

// Forwards a non-zero 64-bit value with the 32-bit key of the object to the queue, then returns false.
bool lambda_ec1ee69e_op_call(uint32_t* key, uint64_t* value) {
    if (*value != 0) {
        BSResource_Streamer_RescheduleEntry_2(&DAT_1438ccfd8->field_0200, *value, *key);
    }
    return false;
}
}   // namespace f4m_1407936e0

// @f4 0x140793760
// <lambda_64845043e036f87df3dbe84cd6732193>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140793770 {
// An entry with a 3-bit state in bits 28-30 of its (volatile) flags word.
struct Entry140793770 {
    char pad00[0xc];
    volatile uint32_t flags;  // 0C
};

struct EntryManager140793770 {
    char pad000[0x100];
    char pending[1];  // 100
};

extern EntryManager140793770* DAT_1438ccfd0;
// Queue an entry on the manager's pending list.
void BSResource_EntryDBBase_ForceLoadEntry(void* list, Entry140793770* entry);

// Visitor: queue entries in state 1 or 2; always continue.
bool lambda_64845043_op_call(void* context, Entry140793770** item)
{
    EntryManager140793770* manager = DAT_1438ccfd0;
    Entry140793770* entry = *item;
    uint32_t state = entry->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000)
    {
        BSResource_EntryDBBase_ForceLoadEntry(manager->pending, entry);
        entry->flags;
    }
    return true;
}
}   // namespace f4m_140793770

// @f4 0x1407937b0
// <lambda_64845043e036f87df3dbe84cd6732193>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_1407937c0 {
// An object with a lock-free state word: bits 28-30 hold its state.  src: reasoned name
struct ManagedObject {
    uint64_t unk00;
    uint32_t unk08;
    volatile uint32_t flags;
};

extern void* DAT_1438ccfd0;

void BSResource_EntryDBBase_ForceLoadEntry(void* list, ManagedObject* object);

// Hands the object to the global manager when it is in state 1 or 2; always returns true.
bool lambda_64845043(ManagedObject* const& object)
{
    char* manager = static_cast<char*>(DAT_1438ccfd0);
    ManagedObject* item = object;
    uint32_t state = item->flags & 0x70000000;
    if (state == 0x10000000 || state == 0x20000000) {
        BSResource_EntryDBBase_ForceLoadEntry(manager + 0x100, item);
        item->flags;  // the state word is read once more after the hand-over
    }
    return true;
}
}   // namespace f4m_1407937c0

// @f4 0x140793830
// <lambda_40a0680470aba7788736ff9c2a77ca16>::operator()   bsqueuedresourcecollection.h:251
namespace f4m_140793840 {
// The singleton is BSResource::EntryDB for BSStaticTriShapeDB (src: constructor RTTI).
extern unsigned char* DAT_1438ccfd8;
extern void BSResource_EntryDB_Force(void* database, void** handle);

bool lambda_40a06804_op_call(void*, void** handle)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, handle);
    return true;
}
}   // namespace f4m_140793840

// @f4 0x140793850
// <lambda_40a0680470aba7788736ff9c2a77ca16>::<helper_func_cdecl>   bsqueuedresourcecollection.h:251
namespace f4m_140793860 {
extern void* DAT_1438ccfd8;

void BSResource_EntryDB_Force(void* manager, void* const& item);

// Hands the item to the global manager; always returns true.
bool lambda_40a06804(void* const& item)
{
    BSResource_EntryDB_Force(DAT_1438ccfd8, item);
    return true;
}
}   // namespace f4m_140793860

// @f4 0x140793880
// AutoRegisterCreator<PathingRequestFlyAction,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterCreator<PathingRequestFlyAction,BSTSmartPointerPathingFactoryManager<BSPathingReque   bstcreatefactory.h:124
namespace f4m_140793890 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyAction;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest > {
public:
    AutoRegisterFactory(uint32_t& key)
    {
        IBSTCreator<BSPathingRequest>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<PathingRequestFlyAction, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > > {
public:
    AutoRegisterCreator(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<PathingRequestFlyAction, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterCreator(uint32_t& key)
    : AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >(key)
{
}
}   // namespace f4m_140793890

// @f4 0x1407938d0
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyActi   bstfactory.h:205
namespace f4m_1407938e0 {
class BSPathingRequest;
template <class T0, uint32_t N1>
class BSTSmartPointerPathingFactoryManager;
class PathingRequestFlyAction;

// The interface of a factory that creates objects of type T.  src: RTTI
template <class T>
class IBSTCreator {
public:
    virtual T* Create() = 0;
};

// Creates a Derived as a Base.  src: RTTI
template <class Derived, class Base>
struct BSTDerivedCreator : IBSTCreator<Base> {
    Base* Create();
};

// The creators of the factory manager, by key.
class CreatorMap {
public:
    // BSTScatterTableBase<...>::SetAtImpl  // src: modding community (Buffout 4 PDB)
    bool BSTScatterTableBase_SetAtImpl(uint32_t& key, IBSTCreator<BSPathingRequest>*& creator);
};

// The factory manager: its creators follow the first field.
struct FactoryManager {
    void* vtable;
    CreatorMap creators;
};

// BSTSingletonImplicit<BSTFactoryManager<...>>::QInstance  // src: modding community (Buffout 4 PDB)
FactoryManager* BSTSingletonImplicit_QInstance();

// A creator that registers itself with its factory manager when it is constructed.  src: RTTI
template <class Creator, class Manager>
class AutoRegisterFactory : public Creator {
public:
    AutoRegisterFactory(uint32_t& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest >, BSTSmartPointerPathingFactoryManager<BSPathingRequest, 64 > >::AutoRegisterFactory(uint32_t& key)
{
    IBSTCreator<BSPathingRequest>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1407938e0

// @f4 0x140793920
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyAction,BSPathingRequest,64>::AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyAction,BSPathingRequest,64>   bstpathingfactory.h:127
namespace f4m_140793930 {
extern const uint8_t DAT_142d00aa0;
extern const uint8_t DAT_142d00ae0;

struct Factory {
    const void* vtable;
};

struct FactoryManager {
    uint8_t field_0[0x618];
    void* registry;
};

struct FactoryInstance {
    uint64_t field_0;
    FactoryManager manager;
};

FactoryInstance* BSTSingletonImplicit_QInstance();
void BSCRC32_GenerateCRC_2(uint32_t* result, uint32_t id, int flags);
bool BSTScatterTableKernel_SetAt(FactoryManager* manager, void* registry, uint32_t hash, uint32_t* key,
                   Factory** owner, bool* inserted);
void BSTScatterTableBase_Rehash(FactoryManager* manager);

// Registers the factory with the factory manager, retrying until the registration is accepted.
Factory* AutoRegisterSmartPtrDerivedPathingType_ctor(Factory* factory, uint32_t id)
{
    bool inserted;
    uint32_t hash;
    Factory* owner;

    owner = factory;
    uint32_t key = id;
    factory->vtable = &DAT_142d00aa0;
    FactoryManager* manager = &BSTSingletonImplicit_QInstance()->manager;
    BSCRC32_GenerateCRC_2(&hash, key, 0);
    uint32_t bucket = hash;
    while (!BSTScatterTableKernel_SetAt(manager, manager->registry, bucket, &id, &owner, &inserted)) {
        BSTScatterTableBase_Rehash(manager);
    }
    factory->vtable = &DAT_142d00ae0;
    return factory;
}
}   // namespace f4m_140793930

// @f4 0x140793a40
// AutoRegisterCreator<PathingRequestFlyAction,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140793a50 {
struct MemoryManager;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* allocation, bool aligned);

template <class Request>
struct IBSTCreator
{
    virtual ~IBSTCreator() {}

    IBSTCreator* AutoRegisterCreator_scalar_deleting_destructor(uint32_t flags);
};

template <>
IBSTCreator<BSPathingRequest>* IBSTCreator<BSPathingRequest>::AutoRegisterCreator_scalar_deleting_destructor(uint32_t flags)
{
    this->IBSTCreator::~IBSTCreator();
    if (flags & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, this, false);
    }
    return this;
}
}   // namespace f4m_140793a50

// @f4 0x140793a90
// AutoRegisterFactory<BSTDerivedCreator<PathingRequestFlyAction,BSPathingRequest>,BSTSmartPointerPathingFactoryManager<BSPathingRequest,64> >::`scalar deleting destructor'
namespace f4m_140793aa0 {
// Heap singleton and its initialisation state.
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980;
extern char DAT_142c69d18;

void MemoryManager_UpdateInitState(void* heap, void* state);
void MemoryManager_Deallocate(void* heap, void* memory, uint32_t alignment);

struct PolymorphicObject {
    void* vtable;
};

// Stores the base class vtable, then frees the object when the low flag bit is set.
void* AutoRegisterFactory_scalar_deleting_destructor(PolymorphicObject* object, uint32_t flags)
{
    object->vtable = &DAT_142c69d18;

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
}   // namespace f4m_140793aa0

// @f4 0x140793ae0
// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyAction,BSPathingRequest,64>::`scalar deleting destructor'
namespace f4m_140793af0 {
extern const unsigned char DAT_142c69d18[];
extern unsigned char DAT_1438cc980[];
extern unsigned int DAT_1438cce00;

extern void MemoryManager_UpdateInitState(void* cbuffer, void* initFence);      // MemoryManager::UpdateInitState  // src: PDB 1.10.155
extern void MemoryManager_Deallocate(void* cbuffer, void* ptr, bool zero); // MemoryManager::Deallocate  // src: PDB 1.10.155

// AutoRegisterSmartPtrDerivedPathingType<PathingRequestFlyAction,BSPathingRequest,64>::`scalar deleting destructor'  // src: PDB 1.10.155
void* AutoRegisterSmartPtrDerivedPathingType_scalar_deleting_destructor(void* thisPtr, unsigned int shouldDeallocate)
{
    *reinterpret_cast<const void**>(thisPtr) = DAT_142c69d18;

    if (shouldDeallocate & 1)
    {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(DAT_1438cc980, thisPtr, false);
    }
    return thisPtr;
}
}   // namespace f4m_140793af0

// @f4 0x140793b30
// BSTDerivedCreator<PathingRequestFlyAction,BSPathingRequest>::`scalar deleting destructor'
namespace f4m_140793b40 {
class BSPathingRequest;

// Interface for factory creators producing objects of type T.
template <class T>
class IBSTCreator
{
public:
    virtual ~IBSTCreator() {}
};

void MemoryManager_UpdateInitState(void* pool, int* initState);
void MemoryManager_Deallocate(void* pool, void* block, int flags);

extern int DAT_1438cce00;
extern uint8_t DAT_1438cc980[];

// src: RTTI, vtable slot 0 (the scalar deleting destructor) of
//   BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<BSPathingRequest>* BSTDerivedCreator_PathingRequestFlyAction_ScalarDeletingDestructor(IBSTCreator<BSPathingRequest>* creator, uint32_t flags)
{
    creator->IBSTCreator<BSPathingRequest>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_140793b40

// @f4 0x140793b80
// PathingRequestFlyAction::`scalar deleting destructor'
namespace f4m_140793b90 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void PathingRequest_dtor(void*, int);
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);

void* PathingRequestFlyAction_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    PathingRequest_dtor(apArg1, apArg2);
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
}   // namespace f4m_140793b90

// @f4 0x140793be0
// BSTDerivedCreator<PathingRequestFlyAction,BSPathingRequest>::Create   bstcreatefactory.h:110
namespace f4m_140793bf0 {
class MemoryManager;
class PathingRequestFlyAction;
class BSPathingRequest;

extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
extern void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
extern void* MemoryManager_Allocate(MemoryManager* manager, size_t size, unsigned alignment, bool alignmentRequired);
extern PathingRequestFlyAction* PathingRequestFlyAction_ctor_2(void* storage);

template <class Derived, class Base>
class BSTDerivedCreator;

template <>
class BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest> {
public:
    virtual ~BSTDerivedCreator();
    virtual PathingRequestFlyAction* Create();
};

// src: RTTI identifies the creator and both types. Create is named for the allocation and construction.
PathingRequestFlyAction* BSTDerivedCreator<PathingRequestFlyAction, BSPathingRequest>::Create()
{
    const int initialized = 2;
    if (DAT_1438cce00 != initialized) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }

    const size_t objectSize = 0x198;
    void* storage = MemoryManager_Allocate(&DAT_1438cc980, objectSize, 0, false);
    if (storage) {
        return PathingRequestFlyAction_ctor_2(storage);
    }
    return nullptr;
}
}   // namespace f4m_140793bf0

// @f4 0x140793c30
// BSTDerivedCreator<PathingRequestFlyAction,BSPathingRequest>::Destroy   bstcreatefactory.h:111
#pragma push_macro("BSPathingRequest_DESTRUCTOR_DECLARED")
namespace f4m_140793c40 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef BSPathingRequest_DESTRUCTOR_DECLARED
#define BSPathingRequest_DESTRUCTOR_DECLARED
class BSPathingRequest {
public:
    virtual ~BSPathingRequest();
};
#endif

void BSTDerivedCreator_Destroy(void*, BSPathingRequest* product)
{
    delete product;
}
}   // namespace f4m_140793c40
#pragma pop_macro("BSPathingRequest_DESTRUCTOR_DECLARED")

// @f4 0x140793c50
// PathingRequestFlyAction::QActionFailedIdle   pathingrequestflyaction.h:186
namespace f4m_140793c60 {
struct Obj {
    char m_pad_0x0[0x188];
    void* m_value;
};

void* PathingRequestFlyAction_QActionFailedIdle(Obj* self) { return self->m_value; }
}   // namespace f4m_140793c60

// @f4 0x140793c60
// PathingRequestFlyAction::QActionIdle   pathingrequestflyaction.h:172
namespace f4m_140793c70 {
struct Obj {
    char m_pad_0x0[0x180];
    void* m_value;
};

void* PathingRequestFlyAction_QActionIdle(Obj* self) { return self->m_value; }
}   // namespace f4m_140793c70

// @f4 0x140793c70
// PathingRequestFlyAction::QEntryIdle   pathingrequestflyaction.h:158
namespace f4m_140793c80 {
struct Obj {
    char m_pad_0x0[0x178];
    void* m_value;
};

void* PathingRequestFlyAction_QEntryIdle(Obj* self) { return self->m_value; }
}   // namespace f4m_140793c80

// @f4 0x140793c80
// PathingRequestFlyAction::QTarget   pathingrequestflyaction.h:130
namespace f4m_140793c90 {
struct Obj { char m_pad[1]; };
Obj* PathingRequestFlyAction_QTarget(Obj* self) { return (Obj*)((char*)self + 0x164); }
}   // namespace f4m_140793c90

// @f4 0x142a66240
// SubgraphDataUtils::`dynamic initializer for 'EmptyIdentifierSC''   bssubgraphdatatypes.h:71
namespace f4m_142a66250 {
extern unsigned char EmptyIdentifierSC_f[];
void SubgraphIdentifier_ctor(void* apData, int aiValue);

void SubgraphDataUtils_init_EmptyIdentifierSC()
{
	SubgraphIdentifier_ctor(EmptyIdentifierSC_f, 0);
}
}   // namespace f4m_142a66250

// @f4 0x142a66250
// `anonymous namespace'::`dynamic initializer for 'autoRegisterPathingRequestFlyAction''   pathingrequestflyaction.cpp:21
namespace f4m_142a66260 {
extern int icrc;
extern unsigned char DAT_145a07578[];
void AutoRegisterSmartPtrDerivedPathingType_ctor(void*, int);
void BSCRC32_GenerateCRC(void*, const char*, int, int);
void atexit_f(void (*)());
void destroy_autoRegisterPathingRequestFlyAction();

void init_autoRegisterPathingRequestFlyAction()
{
    if (icrc == 0)
    {
        BSCRC32_GenerateCRC(&icrc, "PathingRequestFlyAction", 0, 0);
    }
    AutoRegisterSmartPtrDerivedPathingType_ctor(DAT_145a07578, icrc);
    atexit_f(destroy_autoRegisterPathingRequestFlyAction);
}
}   // namespace f4m_142a66260

// @f4 0x142bbe430
// `dynamic atexit destructor for 'BSPointerHandleManager<BSUntypedPointerHandle<21,5> >::HandleEntries''
namespace f4m_142bbe440 {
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
void DestroyNiPtrArray_142bbe440() {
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
}   // namespace f4m_142bbe440

// @f4 0x142bbe4b0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterPathingRequestFlyAction''
namespace f4m_142bbe4c0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69d18;
extern void* DAT_145a07578;

void destroy_autoRegisterPathingRequestFlyAction()
{
    DAT_145a07578 = &DAT_142c69d18;
}
}   // namespace f4m_142bbe4c0
