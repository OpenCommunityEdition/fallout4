#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "BSTArray.h"
#include "MemoryManager.h"
#include <new>

// @f4 0x14252e190
// MovementPathManagerAgentStaticAvoider::MovementPathManagerAgentStaticAvoider   movementpathmanageragentstaticavoider.cpp:82
namespace f4m_14252e1a0 {
struct Object;

struct Member40_Object
{
	char data[0x38];
};

struct Membera8_Object
{
	char data[0x8];
};

struct Object
{
	void** pVtable;
	char pad08[0x10];
	void** pVtable18;
	void** pVtable20;
	void** pVtable28;
	unsigned int u30;
	char pad34[0x4];
	unsigned __int64 u38;
	Member40_Object k40;
	unsigned int u78;
	char pad7c[0x2c];
	Membera8_Object ka8;
	unsigned __int64 ub0;
	unsigned __int64 ub8;
	unsigned int uc0;
};

extern void* DAT_143032348[];
extern void* DAT_1430323c8[];
extern void* DAT_143032408[];
extern void* DAT_143032430[];
void MovementPathManagerAgent_ctor();
void MovementErrorTracker_ctor(void*);
void BSTArrayBase_ctor(void*);

Object* MovementPathManagerAgentStaticAvoider_ctor(Object* apThis)
{
	MovementPathManagerAgent_ctor();
	apThis->pVtable = DAT_143032348;
	apThis->pVtable18 = DAT_1430323c8;
	apThis->pVtable20 = DAT_143032408;
	apThis->u30 = 0;
	apThis->pVtable28 = DAT_143032430;
	apThis->u38 = 0;
	MovementErrorTracker_ctor(&apThis->k40);
	apThis->u78 = 0x80000000;
	BSTArrayBase_ctor(&apThis->ka8);
	apThis->ub0 = 0;
	apThis->ub8 = 0;
	apThis->uc0 = 0;
	return apThis;
}
}   // namespace f4m_14252e1a0

// @f4 0x14252e340
// MovementPathManagerAgentStaticAvoider::GetAgentType   movementpathmanageragentstaticavoider.cpp:102
namespace f4m_14252e350 {
extern int DAT_1465949a0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPathManagerAgentStaticAvoider_GetAgentType()
{
    if ((DAT_1465949a0 & 1) == 0)
    {
        DAT_1465949a0 = DAT_1465949a0 | 1;
        BSFixedString_ctor(typeString_f, "Static Avoider");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14252e350

// @f4 0x14252e3a0
// MovementPathManagerAgentStaticAvoider::QClassAgentType   movementpathmanageragentstaticavoider.cpp:110
namespace f4m_14252e3b0 {
extern int DAT_1465949a0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementPathManagerAgentStaticAvoider_QClassAgentType()
{
    if ((DAT_1465949a0 & 1) == 0)
    {
        DAT_1465949a0 = DAT_1465949a0 | 1;
        BSFixedString_ctor(typeString_f, "Static Avoider");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_14252e3b0

// @f4 0x14252e400
// MovementPathManagerAgentStaticAvoider::GetAgentSaveType   movementpathmanageragentstaticavoider.cpp:119
namespace f4m_14252e410 {
unsigned char MovementPathManagerAgentStaticAvoider_GetAgentSaveType()
{
    return 18;
}
}   // namespace f4m_14252e410

// @f4 0x14252e410
// MovementPathManagerAgentStaticAvoider::QClassAgentSaveType   movementpathmanageragentstaticavoider.cpp:127
namespace f4m_14252e420 {
// Returns a small constant tag.
unsigned char MovementPathManagerAgentStaticAvoider_QClassAgentSaveType()
{
    return 0x12;
}
}   // namespace f4m_14252e420

// @f4 0x14252e420
// MovementPathManagerAgentStaticAvoider::Activate   movementpathmanageragentstaticavoider.cpp:173
namespace f4m_14252e430 {
class MovementPathManagerAgentStaticAvoider;

struct Source_14252e430 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x30.
void MovementPathManagerAgentStaticAvoider_Activate(MovementPathManagerAgentStaticAvoider* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x30) = (*reinterpret_cast<Source_14252e430**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_14252e430

// @f4 0x14252e450
// MovementPathManagerAgentStaticAvoider::Init   movementpathmanageragentstaticavoider.cpp:183
namespace f4m_14252e460 {
class FUN_14252e460_Interface
{
public:
    virtual void Unk00();
    virtual void Run(); // 0x08
};

// Reasoned: forwards to the interface member at 0x28.
struct FUN_14252e460_Owner
{
    void MovementPathManagerAgentStaticAvoider_Init();

    uint8_t           unk00[0x28];
    FUN_14252e460_Interface part; // 0x28
};

void FUN_14252e460_Owner::MovementPathManagerAgentStaticAvoider_Init()
{
    part.Run();
}
}   // namespace f4m_14252e460

// @f4 0x14252e470
// MovementPathManagerAgentStaticAvoider::RegisterWithController   movementpathmanageragentstaticavoider.cpp:135
namespace f4m_14252e480 {
class MovementPathManagerAgentStaticAvoider;

extern const void* IMovementQueryStaticAvoider_TypeString;  // an interface id
extern const void* IMovementSetStaticAvoider_TypeString;  // an interface id

struct Registry_14252e480 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Keeps the
// registry at +0x38 and asks it for its two interfaces, stored at +0x20 and +0x28.
void MovementPathManagerAgentStaticAvoider_RegisterWithController(MovementPathManagerAgentStaticAvoider* object, Registry_14252e480* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_14252e480**>(bytes + 0x38) = registry;
    registry->Find(&IMovementQueryStaticAvoider_TypeString, bytes + 0x20);
    (*reinterpret_cast<Registry_14252e480**>(bytes + 0x38))->Find(&IMovementSetStaticAvoider_TypeString, bytes + 0x28);
}
}   // namespace f4m_14252e480

// @f4 0x14252e4c0
// MovementPathManagerAgentStaticAvoider::UnregisterWithController   movementpathmanageragentstaticavoider.cpp:148
namespace f4m_14252e4d0 {
class MovementPathManagerAgentStaticAvoider;

extern const void* IMovementQueryStaticAvoider_TypeString;  // an interface id
extern const void* IMovementSetStaticAvoider_TypeString;  // an interface id

struct Registry_14252e4d0 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Withdraws
// its two interfaces from the registry kept at +0x38 and forgets the registry.
void MovementPathManagerAgentStaticAvoider_UnregisterWithController(MovementPathManagerAgentStaticAvoider* object)
{
    Registry_14252e4d0*& registry = *reinterpret_cast<Registry_14252e4d0**>(reinterpret_cast<char*>(object) + 0x38);
    if (registry) {
        registry->Remove(&IMovementQueryStaticAvoider_TypeString);
        registry->Remove(&IMovementSetStaticAvoider_TypeString);
        registry = 0;
    }
}
}   // namespace f4m_14252e4d0

// @f4 0x14252e510
// MovementPathManagerAgentStaticAvoider::SetNewPath   movementpathmanageragentstaticavoider.cpp:196
namespace f4m_14252e520 {
struct BSTSmartPointerIntrusiveRefCount {
  template <class T> static void Acquire(T *p) { _InterlockedIncrement(&p->uiRefCount); }
  template <class T> static void Release(T *p) {
    if (_InterlockedDecrement(&p->uiRefCount) == 0)
      delete p;
  }
};
template <class T, class RefCount = BSTSmartPointerIntrusiveRefCount>
class BSTSmartPointer {
public:
  BSTSmartPointer &operator=(const BSTSmartPointer &aRhs) {
    T *pNew = aRhs.pObject;
    T *pOld = pObject;
    if (pNew != pOld) {
      if (pNew)
        RefCount::Acquire(pNew);
      pObject = pNew;
      if (pOld)
        RefCount::Release(pOld);
    }
    return *this;
  }
  T *pObject;
};

class IMovementParameters {
public:
  virtual ~IMovementParameters();
  virtual float GetDefaultSpeed() const;
  virtual float GetAcceleration() const;
  virtual float GetDeceleration() const;
};
class BSPathingRequest {
public:
  virtual ~BSPathingRequest();
  long uiRefCount;
  char requestData[0x100 - 0xc];
  IMovementParameters *pMovementParameters;
};
class BSPathingSolution;

namespace Movement {
struct MaxSpeeds {
  MaxSpeeds() {
    for (int i = 0; i < 7; ++i)
      for (int j = 0; j < 4; ++j)
        speeds[i][j] = 0.0f;
  }
  float speeds[7][4];
};
}
namespace MovementUtils {
float DenormalizeSpeed(float afSpeedC, const Movement::MaxSpeeds &arCurrentMaxSpeedsC, bool abSprintingC);
float DenormalizeAcceleration(float afAcceleration, const Movement::MaxSpeeds &arCurrentMaxSpeeds);
bool EstimateTransitionDistance(float afCurrentSpeed, float afTargetSpeed, float afAcceleration,
                                float afDeceleration, float &arOutDistance, float &arOutTime);
}

class IMovementInterface {
public:
  virtual void v00();
  virtual void v01();
  virtual void v02();
  virtual void v03();
  virtual void v04();
  virtual float GetCurrentSpeed() const;
  virtual void v06();
  virtual void v07();
  virtual void v08();
  virtual void v09();
  virtual void GetMaxSpeeds(Movement::MaxSpeeds &arMaxSpeeds) const;
  virtual void v11();
  virtual void v12();
  virtual void v13();
  virtual void v14();
  virtual void v15();
  virtual void v16();
  virtual float GetScale() const;
};

extern const float DAT_1438a6ef0;
extern const float DAT_1438a6ec0;

class MovementAgent {
public:
  virtual ~MovementAgent();
  long uiRefCount;
  IMovementInterface *pMovementController;
};
class IMovementPathManagerAgent {
public:
  virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const BSTSmartPointer<BSPathingSolution> &aspPath) = 0;
};
class MovementPathManagerAgent : public MovementAgent, public IMovementPathManagerAgent {};
class IMovementQueryStaticAvoider {
public:
  virtual ~IMovementQueryStaticAvoider();
};
class IMovementSetStaticAvoider {
public:
  virtual ~IMovementSetStaticAvoider();
  virtual void UpdateAvoidance();
};
class MovementPathManagerAgentStaticAvoider : public MovementPathManagerAgent,
                                              public IMovementQueryStaticAvoider,
                                              public IMovementSetStaticAvoider {
public:
  unsigned MyID;
  void *pRegisterInterface;
  char ErrorTracker[0x38];
  char AvoidNodes[0x38];
  BSTSmartPointer<BSPathingRequest> spRequest;
  float fErrorDistanceThreshold;
  float fErrorTimeThreshold;
  int eState;
  virtual void SetNewPath(const BSTSmartPointer<BSPathingRequest> &aspRequest,
                          const BSTSmartPointer<BSPathingSolution> &);
};

// src: PC_PDB_2019 0x14252e520
void MovementPathManagerAgentStaticAvoider::SetNewPath(
    const BSTSmartPointer<BSPathingRequest> &aspRequest,
    const BSTSmartPointer<BSPathingSolution> &) {
  spRequest = aspRequest;
  float fScale = pMovementController->GetScale();
  float fMinDistance = DAT_1438a6ef0 * fScale;
  IMovementParameters *pParameters =
      spRequest.pObject ? spRequest.pObject->pMovementParameters : 0;
  Movement::MaxSpeeds maxSpeeds;
  pMovementController->GetMaxSpeeds(maxSpeeds);
  if (pParameters) {
    float fSpeed = MovementUtils::DenormalizeSpeed(pParameters->GetDefaultSpeed(), maxSpeeds, false);
    float fAcceleration = MovementUtils::DenormalizeAcceleration(pParameters->GetAcceleration(), maxSpeeds);
    float fDeceleration = MovementUtils::DenormalizeAcceleration(pParameters->GetDeceleration(), maxSpeeds);
    if (fAcceleration > 0.0f && fDeceleration > 0.0f) {
      MovementUtils::EstimateTransitionDistance(pMovementController->GetCurrentSpeed(), fSpeed,
                                                fAcceleration, fDeceleration,
                                                fErrorDistanceThreshold, fErrorTimeThreshold);
      if (fMinDistance > fErrorDistanceThreshold)
        fErrorDistanceThreshold = fMinDistance;
      if (DAT_1438a6ec0 > fErrorTimeThreshold)
        fErrorTimeThreshold = DAT_1438a6ec0;
      UpdateAvoidance();
      return;
    }
  }
  fErrorDistanceThreshold = fMinDistance;
  fErrorTimeThreshold = DAT_1438a6ec0;
  UpdateAvoidance();
}
}   // namespace f4m_14252e520

// @f4 0x14252eba0
// MovementPathManagerAgentStaticAvoider::ClearPath   movementpathmanageragentstaticavoider.cpp:347
namespace f4m_14252ebb0 {
// src: modding community (a reference-counted object, deleting destructor in slot 0)
struct Object_14252ebb0
{
    virtual void DeleteThis(uint32_t free); // slot 0

    volatile long refCount; // 0x08
};

// src: RTTI
class MovementPathManagerAgentStaticAvoider
{
public:
    void MovementPathManagerAgentStaticAvoider_ClearPath();

    uint8_t           unk00[0x98];
    Object_14252ebb0* path; // 0x98
};

// Virtual slot 6: drops the path.
void MovementPathManagerAgentStaticAvoider::MovementPathManagerAgentStaticAvoider_ClearPath()
{
    Object_14252ebb0* old = path;
    if (old)
    {
        path = NULL;
        if (_InterlockedDecrement(&old->refCount) == 0)
            old->DeleteThis(1);
    }
}
}   // namespace f4m_14252ebb0

// @f4 0x14252ebe0
// MovementPathManagerAgentStaticAvoider::GetErrorTracker   movementpathmanageragentstaticavoider.cpp:483
namespace f4m_14252ebf0 {
struct UnkObject {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint8_t unk20;
};

void* MovementPathManagerAgentStaticAvoider_GetErrorTracker(UnkObject* self) {
    return &self->unk20;
}
}   // namespace f4m_14252ebf0

// @f4 0x14252ebf0
// MovementPathManagerAgentStaticAvoider::GetIsBlocked   movementpathmanageragentstaticavoider.cpp:501
namespace f4m_14252ec00 {
class MovementPathManagerAgentStaticAvoider;

extern const float DAT_1438a6f08;  // a scale factor (0.9)

// src: RTTI (slot 2 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Answers true
// while the value at +0x9C is below +0x3C and the scaled value at +0x48 is below +0x40.
bool MovementPathManagerAgentStaticAvoider_GetIsBlocked(MovementPathManagerAgentStaticAvoider* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    if (fields[0x9C / 4] >= fields[0x3C / 4] || DAT_1438a6f08 * fields[0x48 / 4] >= fields[0x40 / 4]) {
        return false;
    }
    return true;
}
}   // namespace f4m_14252ec00

// @f4 0x14252ec20
// MovementPathManagerAgentStaticAvoider::GetHadTimeToFindErrors   movementpathmanageragentstaticavoider.cpp:356
namespace f4m_14252ec30 {
struct Getter14252ec30 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    void* f30;
    void* f38;
    void* f40;
    void* f48;
    int f50;
    unsigned char value54;
};

unsigned char MovementPathManagerAgentStaticAvoider_GetHadTimeToFindErrors(Getter14252ec30* self) {
    return self->value54;
}
}   // namespace f4m_14252ec30

// @f4 0x14252ec30
// MovementPathManagerAgentStaticAvoider::ResetErrorTracker   movementpathmanageragentstaticavoider.cpp:489
namespace f4m_14252ec40 {
extern const float DAT_1438a6ed8;  // the extra avoidance radius

struct Owner_14252ec40 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void GetPosition(__m128* position);
};

void MovementErrorTracker_Reset(void* avoider, const __m128* position, float radius);

// src: RTTI (slot 1 of MovementPathManagerAgentStaticAvoider's vtable, a base at +0x18); the function's name is not
// known. Restarts the avoidance at the owner's position with the radius (+0x94 plus DAT_1438a6ed8).
void MovementPathManagerAgentStaticAvoider_ResetErrorTracker(char* base)
{
    __m128 position;
    (*reinterpret_cast<Owner_14252ec40**>(base - 0x18))->GetPosition(&position);
    MovementErrorTracker_Reset(base + 0x18, &position, DAT_1438a6ed8 + *reinterpret_cast<float*>(base + 0x94));
    *reinterpret_cast<uint32_t*>(base + 0x98) = 0;
}
}   // namespace f4m_14252ec40

// @f4 0x14252ec80
// MovementPathManagerAgentStaticAvoider::SetTriggerPathFailure   movementpathmanageragentstaticavoider.cpp:511
namespace f4m_14252ec90 {
struct Cls_14252ec90 {
    void* vtable;
    uint8_t unk00[0x90];
    uint32_t unk98;
};

extern "C" void MovementPathManagerAgentStaticAvoider_SetTriggerPathFailure(Cls_14252ec90* self, uint8_t flag)
{
    uint8_t cur = (self->unk98 == 0) ? 1 : 0;
    if (flag != cur) {
        reinterpret_cast<void(*)(Cls_14252ec90*)>(reinterpret_cast<void**>(self->vtable)[1])(self);
        self->unk98 = (flag == 0) ? 1 : 0;
    }
}
}   // namespace f4m_14252ec90

// @f4 0x14252ecd0
// MovementPathManagerAgentStaticAvoider::SaveGame   movementpathmanageragentstaticavoider.cpp:457
namespace f4m_14252ece0 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 a 32-bit value, 12 a
// handle)
class StaticAvoiderSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11();
    virtual void WriteHandle(const void* handle);
};

// src: RTTI (.?AVMovementPathManagerAgentStaticAvoider@@); fields from this function
struct MovementPathManagerAgentStaticAvoiderView {
    uint8_t unk00[0x40];
    uint8_t unk40[0x38];   // 40
    uint8_t unk78[0x38];   // 78
    uint8_t unkB0[8];      // B0 (a handle)
    float unkB8;           // B8
    float unkBC;           // BC
    uint32_t unkC0;        // C0
};

void MovementErrorTracker_Write(void* value, StaticAvoiderSaveStream* stream);   // saves the member at +0x40
void BSPathingStream_Trait_Write(StaticAvoiderSaveStream* stream, void* value);   // saves the member at +0x78

// src: RTTI (slot 11 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Saves the
// members at +0x40 and +0x78, the handle at +0xB0, the floats at +0xB8 and +0xBC and the value at +0xC0.
void MovementPathManagerAgentStaticAvoider_SaveGame(MovementPathManagerAgentStaticAvoiderView* agent, StaticAvoiderSaveStream* stream)
{
    MovementErrorTracker_Write(agent->unk40, stream);
    BSPathingStream_Trait_Write(stream, agent->unk78);
    stream->WriteHandle(agent->unkB0);
    stream->WriteFloat(agent->unkB8);
    stream->WriteFloat(agent->unkBC);
    stream->WriteUInt32(agent->unkC0);
}
}   // namespace f4m_14252ece0

// @f4 0x14252ed50
// MovementPathManagerAgentStaticAvoider::LoadGame   movementpathmanageragentstaticavoider.cpp:471
namespace f4m_14252ed60 {
// src: reasoned layout from this function: the load stream's virtual readers (slot 1 a float, 4 a 32-bit value,
// 13 a handle)
class StaticAvoiderLoadStream {
public:
    virtual void v00();
    virtual void ReadFloat(float* value);
    virtual void v02();
    virtual void v03();
    virtual void ReadUInt32(uint32_t* value);
    virtual void v05();
    virtual void v06();
    virtual void v07();
    virtual void v08();
    virtual void v09();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void ReadHandle(void* handle);
};

// src: RTTI (.?AVMovementPathManagerAgentStaticAvoider@@); fields from this function
struct MovementPathManagerAgentStaticAvoiderLoadView {
    uint8_t unk00[0x40];
    uint8_t unk40[0x38];   // 40
    uint8_t unk78[0x38];   // 78
    uint8_t unkB0[8];      // B0 (a handle)
    float unkB8;           // B8
    float unkBC;           // BC
    uint32_t unkC0;        // C0
};

void MovementErrorTracker_Read(void* value, StaticAvoiderLoadStream* stream);   // loads the member at +0x40
void BSPathingStream_Trait_Read(StaticAvoiderLoadStream* stream, void* value);   // loads the member at +0x78

// src: RTTI (slot 12 of MovementPathManagerAgentStaticAvoider's vtable); the function's name is not known. Loads what
// slot 11 saves: the members at +0x40 and +0x78, the handle at +0xB0, the floats at +0xB8 and +0xBC and the value at
// +0xC0.
void MovementPathManagerAgentStaticAvoider_LoadGame(MovementPathManagerAgentStaticAvoiderLoadView* agent, StaticAvoiderLoadStream* stream)
{
    MovementErrorTracker_Read(agent->unk40, stream);
    BSPathingStream_Trait_Read(stream, agent->unk78);
    stream->ReadHandle(agent->unkB0);
    stream->ReadFloat(&agent->unkB8);
    stream->ReadFloat(&agent->unkBC);
    uint32_t value;
    stream->ReadUInt32(&value);
    agent->unkC0 = value;
}
}   // namespace f4m_14252ed60

// @f4 0x14252ee00
// BSPathingStreamRead::ReadEnum<enum MovementPathManagerAgentStaticAvoider::STATE>   bspathingstream.h:142
namespace f4m_14252ee10 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source14252ee10 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source14252ee10* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_14252ee10

// @f4 0x14252ee40
// AutoRegisterCreator<MovementPathManagerAgentStaticAvoider,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementPathManagerAgentStaticAvoider,BSTCreateFactoryManager<B   bstcreatefactory.h:124
namespace f4m_14252ee50 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentStaticAvoider;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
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
    AutoRegisterFactory(BSFixedString& key);
};

template <>
class AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent > {
public:
    AutoRegisterFactory(BSFixedString& key)
    {
        IBSTCreator<MovementAgent>* creator = this;
        BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
    }
};

// Registers the creator of T with the factory manager when it is constructed.  src: RTTI
template <class T, class Manager>
class AutoRegisterCreator;

template <>
class AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_14252ee50

// @f4 0x14252ee90
// AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementPath   bstfactory.h:205
namespace f4m_14252eea0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementPathManagerAgentStaticAvoider;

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
    bool BSTScatterTableBase_SetAtImpl(BSFixedString& key, IBSTCreator<MovementAgent>*& creator);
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
    AutoRegisterFactory(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
template <>
AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_14252eea0

// @f4 0x14252eee0
// AutoRegisterMovementAgentCreator<MovementPathManagerAgentStaticAvoider>::AutoRegisterMovementAgentCreator<MovementPathManagerAgentStaticAvoider>   movementagent.h:166
namespace f4m_14252eef0 {
// Vtables stored into the object during construction.
extern void* DAT_1430325a0;
extern void* DAT_1430325e0;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering creator: only the vtable pointer is touched here.
struct CreatorObject {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(CreatorObject* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, CreatorObject** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
CreatorObject* AutoRegisterMovementAgentCreator_ctor(CreatorObject* object, void* manager, bool flag)
{
    object->vtable = &DAT_1430325a0;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_1430325e0;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_14252eef0

// @f4 0x14252ef50
// BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> >::BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> >   bstarray.inl:43
namespace f4m_14252ef60 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTArray_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_14252ef60

// @f4 0x14252ef90
// BSTSmallArray<BSPathingAvoidNode,1>::BSTSmallArray<BSPathingAvoidNode,1>   bstsmallarray.inl:129
namespace f4m_14252efa0 {
extern "C" {
    void BSTArrayBase_ctor(void* param);
}

struct TargetObject {
    int32_t unk_field_0;
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint32_t unk_field_6;
};

TargetObject* BSTSmallArray_ctor(TargetObject* self) {
    self->unk_field_0 = static_cast<int32_t>(0x80000000);
    BSTArrayBase_ctor((uint8_t*)self + 0x30);
    return self;
}
}   // namespace f4m_14252efa0

// @f4 0x14252f010
// BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> >::~BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> >   bstarray.inl:155
namespace f4m_14252f020 {
// BSTArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f020 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14252f020 {
    void BSTArray_dtor();

    SmallArrayAllocator_14252f020 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f020::BSTArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_14252f020

// @f4 0x14252f060
// BSTSmallArray<BSPathingAvoidNode,1>::~BSTSmallArray<BSPathingAvoidNode,1>
namespace f4m_14252f070 {
// BSTSmallArray_dtor: the destructor body of a small array: frees its block and zeroes the count if it has one, then destroys the BSTArrayBase part (BSTArrayBase_dtor).
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f070 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

void BSTArrayBase_dtor(BSTArrayBase* a_base);  // BSTArrayBase's destructor

struct SmallArray_14252f070 {
    void BSTSmallArray_dtor();

    SmallArrayAllocator_14252f070 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f070::BSTSmallArray_dtor()
{
    if (allocator.Data()) {
        allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        base.size = 0;
    }
    BSTArrayBase_dtor(&base);
}
}   // namespace f4m_14252f070

// @f4 0x14252f100
// AutoRegisterCreator<MovementPathManagerAgentStaticAvoider,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_14252f110 {
class MovementAgent;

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
//   AutoRegisterCreator<MovementPathManagerAgentStaticAvoider, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementPathManagerAgentStaticAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14252f110

// @f4 0x14252f150
// AutoRegisterFactory<BSTDerivedCreator<MovementPathManagerAgentStaticAvoider,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_14252f160 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterFactory_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14252f160

// @f4 0x14252f1a0
// AutoRegisterMovementAgentCreator<MovementPathManagerAgentStaticAvoider>::`scalar deleting destructor'
namespace f4m_14252f1b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementAgent;

// src: RTTI (IBSTCreator<MovementAgent>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementAgent>::AutoRegisterMovementAgentCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14252f1b0

// @f4 0x14252f1f0
// BSTDerivedCreator<MovementPathManagerAgentStaticAvoider,MovementAgent>::`scalar deleting destructor'
namespace f4m_14252f200 {
class MovementAgent;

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
//   BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementPathManagerAgentStaticAvoider_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
{
    creator->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, creator, 0);
    }
    return creator;
}
}   // namespace f4m_14252f200

// @f4 0x14252f240
// IMovementQueryStaticAvoider::`scalar deleting destructor'
namespace f4m_14252f250 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryStaticAvoider, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryStaticAvoider
{
public:
	virtual ~IMovementQueryStaticAvoider() { IMovementInterface_dtor(this); }

	void* IMovementQueryStaticAvoider_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementQueryStaticAvoider::IMovementQueryStaticAvoider_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementQueryStaticAvoider::~IMovementQueryStaticAvoider();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14252f250

// @f4 0x14252f2a0
// IMovementSetStaticAvoider::`scalar deleting destructor'
namespace f4m_14252f2b0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetStaticAvoider, vtable slot 0 is its scalar deleting destructor)
class IMovementSetStaticAvoider
{
public:
	virtual ~IMovementSetStaticAvoider() { IMovementInterface_dtor(this); }

	void* IMovementSetStaticAvoider_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementSetStaticAvoider::IMovementSetStaticAvoider_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementSetStaticAvoider::~IMovementSetStaticAvoider();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_14252f2b0

// @f4 0x14252f300
// MovementPathManagerAgentStaticAvoider::`scalar deleting destructor'
namespace f4m_14252f310 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementPathManagerAgentStaticAvoider_dtor(void*, int);

void* MovementPathManagerAgentStaticAvoider_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementPathManagerAgentStaticAvoider_dtor(apArg1, apArg2);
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
}   // namespace f4m_14252f310

// @f4 0x14252f360
// BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> >::Add   bstarray.inl:602
namespace f4m_14252f370 {
template <unsigned int N> class BSTSmallArrayHeapAllocator {
public:
    uint32_t capacity;
    union {
        void* heap;
        char local[N];
    };
};

struct NineFloatEntry {
    float values[9];
};

struct NineFloatEntryArray : BSTSmallArrayHeapAllocator<0x24>, BSTArrayBase {
    NineFloatEntry* GetData() {
        return (capacity & 0x80000000) ? reinterpret_cast<NineFloatEntry*>(local) : static_cast<NineFloatEntry*>(heap);
    }

    uint32_t BSTArray_Add(const NineFloatEntry& entry);
};

// Appends a copy of the entry and returns its index.
uint32_t NineFloatEntryArray::BSTArray_Add(const NineFloatEntry& entry) {
    uint32_t currentCapacity = capacity & 0x7FFFFFFF;
    BSTArrayAllocatorFunctor<BSTSmallArrayHeapAllocator<0x24> > functor(this);
    uint32_t index = AddUninitialized(functor, currentCapacity, sizeof(NineFloatEntry));
    new (GetData() + index) NineFloatEntry(entry);
    return index;
}
}   // namespace f4m_14252f370

// @f4 0x14252f410
// BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> >::AddUninitialized   bstarray.inl:731
namespace f4m_14252f420 {
extern const void* const DAT_142e09e08[];

// src: REASONED grows the array using the allocator identified by RTTI and returns the new entry index.
uint32_t AppendInlineEntryOfSize24(uint8_t* fields) {
    uint32_t capacity = *reinterpret_cast<uint32_t*>(fields) & 0x7fffffff;
    const void* callback[] = {DAT_142e09e08, fields};
    return reinterpret_cast<BSTArrayBase*>(fields + 0x30)->AddUninitialized(
        *reinterpret_cast<BSTArrayBase::IAllocatorFunctor*>(callback), capacity, 0x24);
}
}   // namespace f4m_14252f420

// @f4 0x14252f450
// BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> >::Clear   bstarray.inl:1188
namespace f4m_14252f460 {
// BSTArray_Clear: empties a small array that has a block: frees the block when asked, and zeroes the count.
// src: reasoned (the shape of BSTArray with a small-array allocator; BSTArrayBase from the shared header)

// The allocator: bit 31 of its word says the inline buffer is in use; otherwise +0x08 holds the heap block.
struct SmallArrayAllocator_14252f460 {
    void* Data() { return (flags & 0x80000000) ? static_cast<void*>(&local) : heap; }
    void  BSTSmallArrayHeapAllocatorCore_Deallocate();  // frees the block

    uint32_t flags;  // 00
    uint32_t unk04;  // 04
    union {
        void*    heap;   // 08
        uint64_t local;  // 08, the start of the inline buffer
    };
    uint64_t buffer10;  // 10
    uint64_t buffer18;  // 18
    uint64_t buffer20;  // 20
    uint64_t buffer28;  // 28
};

struct SmallArray_14252f460 {
    void BSTArray_Clear(bool a_freeMemory);

    SmallArrayAllocator_14252f460 allocator;  // 00
    BSTArrayBase              base;       // 30
};

void SmallArray_14252f460::BSTArray_Clear(bool a_freeMemory)
{
    if (allocator.Data()) {
        if (a_freeMemory) {
            allocator.BSTSmallArrayHeapAllocatorCore_Deallocate();
        }
        base.size = 0;
    }
}
}   // namespace f4m_14252f460

// @f4 0x14252f4a0
// BSTDerivedCreator<MovementPathManagerAgentStaticAvoider,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_14252f4b0 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementPathManagerAgentStaticAvoider;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementPathManagerAgentStaticAvoider_ctor(void* memory);  // MovementPathManagerAgentStaticAvoider's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementPathManagerAgentStaticAvoider on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementPathManagerAgentStaticAvoider, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xc8, 0, false);
    if (memory) {
        return MovementPathManagerAgentStaticAvoider_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_14252f4b0

// @f4 0x14252f4f0
// BSTDerivedCreator<MovementPathManagerAgentStaticAvoider,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_14252f500 {
// src: BSTDerivedCreator RTTI identifies the product's base interface.

#ifndef MovementAgent_DESTRUCTOR_DECLARED
#define MovementAgent_DESTRUCTOR_DECLARED
class MovementAgent {
public:
    virtual ~MovementAgent();
};
#endif

void BSTDerivedCreator_Destroy(void*, MovementAgent* product)
{
    delete product;
}
}   // namespace f4m_14252f500
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x14252f510
// BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> >::DestructItems   bstarray.inl:1452
namespace f4m_14252f520 {
// Does nothing (an empty override or callback).
void BSTArray_DestructItems()
{
}
}   // namespace f4m_14252f520

// @f4 0x14252f520
// MovementErrorTracker::QBuffering   movementerror.h:66
namespace f4m_14252f530 {
struct Getter14252f530 {
    void* f00;
    void* f08;
    void* f10;
    void* f18;
    void* f20;
    void* f28;
    int f30;
    unsigned char value34;
};

unsigned char MovementErrorTracker_QBuffering(Getter14252f530* self) {
    return self->value34;
}
}   // namespace f4m_14252f530

// @f4 0x14252f530
// MovementErrorTracker::QError   movementerror.h:212
namespace f4m_14252f540 {
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float MovementErrorTracker_QError(Obj* self) { return self->m_value; }
}   // namespace f4m_14252f540

// @f4 0x14252f540
// MovementErrorTracker::QPredictedDisplacement   movementerror.h:233
namespace f4m_14252f550 {
struct Obj {
    char m_pad[0x28];
    float m_value;
};

float MovementErrorTracker_QPredictedDisplacement(Obj* self) { return self->m_value; }
}   // namespace f4m_14252f550

// @f4 0x14252f550
// BSPathingStream::Trait<BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> > >::Read   bspathingstreamhelper.h:239
namespace f4m_14252f560 {
struct RecordReader
{
    virtual void Reset();
    virtual void ReadFloat(float* value);
    virtual void ReadFlags(uint32_t* value);
    virtual void ReadIndex(uint32_t* value);
    virtual void ReadCount(uint32_t* count);
};

struct Sample
{
    float values[9];
};

struct SampleBuffer
{
    uint32_t storageFlags;
    union
    {
        Sample* heap;
        Sample inlineSamples[1];
    };

    Sample* Data()
    {
        return (storageFlags & 0x80000000) ? inlineSamples : heap;
    }

    Sample& operator[](uint32_t index)
    {
        return Data()[index];
    }
};

bool BSTArray_SetSize(SampleBuffer* samples, uint32_t count);
void BSPathingAvoidNode_Read(Sample* sample, RecordReader* reader);

bool BSPathingStream_Trait_Read(RecordReader* reader, SampleBuffer* samples)
{
    uint32_t count;
    reader->ReadCount(&count);
    BSTArray_SetSize(samples, count);
    for (uint32_t index = 0; index < count; ++index)
        BSPathingAvoidNode_Read(&(*samples)[index], reader);
    return true;
}
}   // namespace f4m_14252f560

// @f4 0x14252f5f0
// BSPathingStream::Trait<BSPathingAvoidNode>::Read   bspathingstream.h:69
namespace f4m_14252f600 {
void BSPathingAvoidNode_Read(void *value, void *object);

bool BSPathingStream_Trait_Read_2(void *object, void *value) {
  BSPathingAvoidNode_Read(value, object);
  return true;
}
}   // namespace f4m_14252f600

// @f4 0x14252f610
// BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> >::SetSize   bstarray.inl:380
namespace f4m_14252f620 {
struct BSPathingAvoidNode;  // BSPathingAvoidNode

// The part of a small-buffer array block that does not depend on the buffer size.  src: modding community (Buffout 4 PDB)
class BSTSmallArrayHeapAllocatorCore {
public:
    // BSTSmallArrayHeapAllocatorCore::Allocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Allocate(uint32_t count, uint32_t itemSize, uint32_t localSize);
    // BSTSmallArrayHeapAllocatorCore::Reallocate  // src: modding community (Buffout 4 PDB)
    bool BSTSmallArrayHeapAllocatorCore_Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize, uint32_t localSize);
};

// A BSTArray block that keeps up to LocalSize bytes in the object itself.  src: RTTI
template <uint32_t LocalSize>
class BSTSmallArrayHeapAllocator : public BSTSmallArrayHeapAllocatorCore {
public:
    bool Allocate(uint32_t count, uint32_t itemSize) { return BSTSmallArrayHeapAllocatorCore_Allocate(count, itemSize, LocalSize); }
    bool Reallocate(uint32_t minCount, uint32_t frontCount, uint32_t shiftCount, uint32_t backCount, uint32_t itemSize)
    {
        return BSTSmallArrayHeapAllocatorCore_Reallocate(minCount, frontCount, shiftCount, backCount, itemSize, LocalSize);
    }

    // The capacity without the "items are local" flag (the top bit).  src: reasoned
    uint32_t GetCapacity() const { return capacityAndFlag & 0x7FFFFFFF; }
    // The items: the local storage while the flag is set, else the heap block.  src: reasoned
    void* GetData() { return (capacityAndFlag & 0x80000000) ? static_cast<void*>(localData) : heapData; }

    uint32_t capacityAndFlag;
    union {
        void* heapData;
        uint8_t localData[LocalSize];
    };
};

// BSTArray<BSPathingAvoidNode, BSTSmallArrayHeapAllocator<36>>
struct BSPathingAvoidNodeArraySmall36 : BSTSmallArrayHeapAllocator<36>, BSTArrayBase {
    bool SetSize(uint32_t newSize);  // BSTArray::SetSize  // src: modding community (Buffout 4 PDB)
};

// Sets the item count, growing the block when needed (the items need no constructor or destructor); false when
// the block could not grow.
bool BSPathingAvoidNodeArraySmall36::SetSize(uint32_t newSize)
{
    bool result = true;
    if (newSize == 0) {
        if (GetData()) {
            size = 0;
        }
    } else if (newSize == size) {
        result = true;
    } else {
        uint32_t capacity = GetCapacity();
        if (newSize > capacity) {
            if (capacity == 0) {
                result = Allocate(newSize, 36  /* sizeof(BSPathingAvoidNode) */);
            } else {
                result = Reallocate(newSize, size, 0, 0, 36  /* sizeof(BSPathingAvoidNode) */);
            }
        }
    }
    if (result) {
        size = newSize;
    }
    return result;
}
}   // namespace f4m_14252f620

// @f4 0x14252f6c0
// BSPathingStream::Trait<BSTArray<BSPathingAvoidNode,BSTSmallArrayHeapAllocator<36> > >::Write   bspathingstreamhelper.h:226
namespace f4m_14252f6d0 {
struct Element_14252f6d0
{
    char data[0x24];
};

class Stream_14252f6d0
{
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void Reserve(uint32_t count);   // 0x20

    bool BSPathingStream_Trait_Write(void* array);
};

struct SmallArray_14252f6d0
{
    uint32_t capacity : 31;
    uint32_t isLocal : 1;
    uint32_t pad04;
    void* external;             // 0x08 (or inline storage)
    char inlineRest[0x30 - 0x10];
    uint32_t size;              // 0x30

};

void BSPathingAvoidNode_Write(Element_14252f6d0* element, Stream_14252f6d0* stream) throw();

bool Stream_14252f6d0::BSPathingStream_Trait_Write(void* arrayPtr)
{
    SmallArray_14252f6d0* array = (SmallArray_14252f6d0*)arrayPtr;
    uint32_t count = array->size;
    Reserve(count);
    for (uint32_t i = 0; i < count; ++i) {
        void* base = array->isLocal ? (void*)&array->external : array->external;
        BSPathingAvoidNode_Write(&((Element_14252f6d0*)base)[i], this);
    }
    return true;
}
}   // namespace f4m_14252f6d0

// @f4 0x14252f750
// BSPathingStream::Trait<BSPathingAvoidNode>::Write   bspathingstream.h:64
namespace f4m_14252f760 {
// src: reasoned name

void BSPathingAvoidNode_Write(void*, void*);

bool BSPathingStream_Trait_Write_2(char* rcx, char* rdx)
{
    BSPathingAvoidNode_Write(rdx, rcx);
    return 1;
}
}   // namespace f4m_14252f760

// @f4 0x142b3bbe0
// `dynamic initializer for 'IMovementQueryStaticAvoider::TypeString''   movementpathmanageragentstaticavoider.cpp:66
namespace f4m_142b3bbf0 {
class BSFixedString;

extern BSFixedString IMovementQueryStaticAvoider_TypeString;
extern BSFixedString* BSFixedString_ctor(BSFixedString* string, const char* text);
extern int atexit_f(void (*callback)());
extern void destroy_TypeString();

// src: The initializer's string literal supplies the name.
void InitializeIMovementQueryStaticAvoiderFixedString()
{
    BSFixedString_ctor(&IMovementQueryStaticAvoider_TypeString, "IMovementQueryStaticAvoider");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142b3bbf0

// @f4 0x142b3bc10
// `dynamic initializer for 'IMovementSetStaticAvoider::TypeString''   movementpathmanageragentstaticavoider.cpp:58
namespace f4m_142b3bc20 {
class BSFixedString;

extern BSFixedString IMovementSetStaticAvoider_TypeString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TypeString_2();
extern int atexit_f(void (*cleanup)());

void init_TypeString()
{
    BSFixedString_ctor(&IMovementSetStaticAvoider_TypeString, "IMovementSetStaticAvoider");
    atexit_f(destroy_TypeString_2);
}
}   // namespace f4m_142b3bc20

// @f4 0x142b3bc40
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3bc50 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3bc50

// @f4 0x142b3bc60
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3bc70 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3bc70

// @f4 0x142b3bc80
// `dynamic initializer for 'DEG_360''   bscoremath.h:58
namespace f4m_142b3bc90 {
extern float DEG_1_f;
extern float DAT_142c66a6c;
extern float DEG_360_f;

void init_DEG_360()
{
	DEG_360_f = DAT_142c66a6c * DEG_1_f;
}
}   // namespace f4m_142b3bc90

// @f4 0x142b3bdc0
// `anonymous namespace'::`dynamic initializer for 'bStaticAvoidanceTriggerMovementBlockedSC''   movementpathmanageragentstaticavoider.cpp:43
namespace f4m_142b3bdd0 {
class Setting;

// src: RTTI (INISettingCollection, SettingCollection<Setting>); Add is slot 1 after the modding community's CommonLibF4
class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
};

extern __declspec(thread) unsigned int etMemContextS;   // memory context id of the running thread
extern INISettingCollection* SettingT_pCollection;   // the INISettingCollection singleton
extern Setting DAT_1438a6ea0;   // INISetting "bStaticAvoidanceTriggerMovementBlocked:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bStaticAvoidanceTriggerMovementBlockedSC();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bStaticAvoidanceTriggerMovementBlocked:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bStaticAvoidanceTriggerMovementBlocked:Pathfinding" (the key of the setting at DAT_1438a6ea0)
void InitINISetting_bStaticAvoidanceTriggerMovementBlocked_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438a6ea0);
    etMemContextS = uiSaved;
    atexit_f(destroy_bStaticAvoidanceTriggerMovementBlockedSC);
}
}   // namespace f4m_142b3bdd0

// @f4 0x142b3bf70
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3bf80 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3bf80

// @f4 0x142b3bf90
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3bfa0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3bfa0

// @f4 0x142b3bfb0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3bfc0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3bfc0

// @f4 0x142b3c040
// `anonymous namespace'::`dynamic initializer for 'fTotalTimePaddingC''   movementpathmanageragentstaticavoider.cpp:45
namespace f4m_142b3c050 {
class Setting;

extern __declspec(thread) unsigned int etMemContextS;
void SettingT_InitCollection();

class INISettingCollection
{
public:
    virtual ~INISettingCollection();
    virtual void Add(Setting* apSetting);
    static void Register(Setting* apSetting, float afDefault);
};

extern INISettingCollection* SettingT_pCollection;

inline void INISettingCollection::Register(Setting* apSetting, float afDefault)
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(apSetting);
    etMemContextS = uiSaved;
}

extern Setting DAT_1438a6ed0;
void DestroyINISetting_fTotalTimePadding_Pathfinding();
int atexit_f(void (*apFunc)());

// src: STRING "fTotalTimePadding:Pathfinding"
void InitINISetting_fTotalTimePadding_Pathfinding()
{
    INISettingCollection::Register(&DAT_1438a6ed0, 0.5f);
    atexit_f(DestroyINISetting_fTotalTimePadding_Pathfinding);
}
}   // namespace f4m_142b3c050

// @f4 0x142c02e30
// `dynamic atexit destructor for 'IMovementQueryStaticAvoider::TypeString''
namespace f4m_142c02e40 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryStaticAvoider_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementQueryStaticAvoider_TypeString); }
}   // namespace f4m_142c02e40

// @f4 0x142c02e40
// `dynamic atexit destructor for 'IMovementSetStaticAvoider::TypeString''
namespace f4m_142c02e50 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetStaticAvoider_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString_2() { BSFixedString_dtor(&IMovementSetStaticAvoider_TypeString); }
}   // namespace f4m_142c02e50

// @f4 0x142c02e50
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementPathManagerAgentStaticAvoider''
namespace f4m_142c02e60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594980;

void destroy_autoRegisterMovementPathManagerAgentStaticAvoider()
{
    DAT_146594980 = &DAT_142c69048;
}
}   // namespace f4m_142c02e60

// @f4 0x142c02e60
// `anonymous namespace'::`dynamic atexit destructor for 'bStaticAvoidanceTriggerMovementBlockedSC''
namespace f4m_142c02e70 {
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
extern void* DAT_1438a6ea0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bStaticAvoidanceTriggerMovementBlocked:Pathfinding" (the key of the setting at DAT_1438a6ea0)
void DestroyINISetting_bStaticAvoidanceTriggerMovementBlocked_Pathfinding()
{
	DAT_1438a6ea0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6ea0));
	Setting_dtor(&DAT_1438a6ea0);
}
}   // namespace f4m_142c02e70

// @f4 0x142c02ea0
// `anonymous namespace'::`dynamic atexit destructor for 'fAcceptableErrorRatioC''
namespace f4m_142c02eb0 {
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
extern void* DAT_1438a6f00;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fAcceptableErrorRatio:Pathfinding" (the key of the setting at DAT_1438a6f00)
void DestroyINISetting_fAcceptableErrorRatio_Pathfinding()
{
	DAT_1438a6f00 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6f00));
	Setting_dtor(&DAT_1438a6f00);
}
}   // namespace f4m_142c02eb0

// @f4 0x142c02ee0
// `anonymous namespace'::`dynamic atexit destructor for 'fDefaultAvoidNodeCostC''
namespace f4m_142c02ef0 {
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
extern void* DAT_1438a6f18;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultAvoidNodeCost:Pathfinding" (the key of the setting at DAT_1438a6f18)
void DestroyINISetting_fDefaultAvoidNodeCost_Pathfinding()
{
	DAT_1438a6f18 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6f18));
	Setting_dtor(&DAT_1438a6f18);
}
}   // namespace f4m_142c02ef0

// @f4 0x142c02f20
// `anonymous namespace'::`dynamic atexit destructor for 'fDefaultStaticAvoidNodeRadiusSC''
namespace f4m_142c02f30 {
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
extern void* DAT_1438a6f30;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fDefaultStaticAvoidNodeRadius:Pathfinding" (the key of the setting at DAT_1438a6f30)
void DestroyINISetting_fDefaultStaticAvoidNodeRadius_Pathfinding()
{
	DAT_1438a6f30 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6f30));
	Setting_dtor(&DAT_1438a6f30);
}
}   // namespace f4m_142c02f30

// @f4 0x142c02f60
// `anonymous namespace'::`dynamic atexit destructor for 'fTotalDisplacementThresholdRadiusMultC''
namespace f4m_142c02f70 {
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
extern void* DAT_1438a6ee8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fTotalDisplacementThresholdRadiusMult:Pathfinding" (the key of the setting at DAT_1438a6ee8)
void DestroyINISetting_fTotalDisplacementThresholdRadiusMult_Pathfinding()
{
	DAT_1438a6ee8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6ee8));
	Setting_dtor(&DAT_1438a6ee8);
}
}   // namespace f4m_142c02f70

// @f4 0x142c02fa0
// `anonymous namespace'::`dynamic atexit destructor for 'fTotalTimePaddingC''
namespace f4m_142c02fb0 {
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
extern void* DAT_1438a6ed0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fTotalTimePadding:Pathfinding" (the key of the setting at DAT_1438a6ed0)
void DestroyINISetting_fTotalTimePadding_Pathfinding()
{
	DAT_1438a6ed0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6ed0));
	Setting_dtor(&DAT_1438a6ed0);
}
}   // namespace f4m_142c02fb0

// @f4 0x142c02fe0
// `anonymous namespace'::`dynamic atexit destructor for 'fTotalTimeThresholdC''
namespace f4m_142c02ff0 {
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
extern void* DAT_1438a6eb8;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fTotalTimeThreshold:Pathfinding" (the key of the setting at DAT_1438a6eb8)
void DestroyINISetting_fTotalTimeThreshold_Pathfinding()
{
	DAT_1438a6eb8 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438a6eb8));
	Setting_dtor(&DAT_1438a6eb8);
}
}   // namespace f4m_142c02ff0

// @f4 0x142c03020
// `MovementPathManagerAgentStaticAvoider::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03030 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03030
