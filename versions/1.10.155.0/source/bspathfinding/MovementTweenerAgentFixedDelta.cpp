#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

// @f4 0x1424f7eb0
// IMovementSetCorrectionData::~IMovementSetCorrectionData   movementtweeneragentfixeddelta.cpp:53
namespace f4m_1424f7ec0 {
struct DispatchObject1424f7ec0 { const void* dispatch; };
extern const char DAT_14302f890[];
void IMovementInterface_dtor(DispatchObject1424f7ec0* self);

void IMovementSetCorrectionData_dtor(DispatchObject1424f7ec0* self)
{
    self->dispatch = DAT_14302f890;
    IMovementInterface_dtor(self);
}
}   // namespace f4m_1424f7ec0

// @f4 0x1424f7ed0
// IMovementQueryTweenerState::~IMovementQueryTweenerState   movementtweeneragentfixeddelta.cpp:58
namespace f4m_1424f7ee0 {
struct DispatchObject1424f7ee0 { const void* dispatch; };
extern const char DAT_14302f8a8[];
void IMovementInterface_dtor(DispatchObject1424f7ee0* self);

void IMovementQueryTweenerState_dtor(DispatchObject1424f7ee0* self)
{
    self->dispatch = DAT_14302f8a8;
    IMovementInterface_dtor(self);
}
}   // namespace f4m_1424f7ee0

// @f4 0x1424f7ef0
// MovementTweenerAgentFixedDelta::MovementTweenerAgentFixedDelta   movementtweeneragentfixeddelta.cpp:76
namespace f4m_1424f7f00 {
extern uint8_t DAT_14302f8c8[];
extern uint8_t DAT_14302f940[];
extern uint8_t DAT_14302f960[];
extern uint8_t DAT_14302f978[];
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern void MovementTweenerAgent_ctor(void);

uint64_t * MovementTweenerAgentFixedDelta_ctor(uint64_t *argument1)
{
  MovementTweenerAgent_ctor();
  *argument1 = reinterpret_cast<uint64_t>(DAT_14302f8c8);
  argument1[3] = reinterpret_cast<uint64_t>(DAT_14302f940);
  argument1[4] = reinterpret_cast<uint64_t>(DAT_14302f960);
  argument1[5] = reinterpret_cast<uint64_t>(DAT_14302f978);
  argument1[6] = 0;
  *(float *)(argument1 + 7) = NiPoint3_ZERO;
  *(float *)((int64_t)argument1 + 0x3c) = DAT_145c08da4;
  *(float *)(argument1 + 8) = DAT_145c08da8;
  *(float *)((int64_t)argument1 + 0x44) = NiPoint3_ZERO;
  *(float *)(argument1 + 9) = DAT_145c08da4;
  *(float *)((int64_t)argument1 + 0x4c) = DAT_145c08da8;
  *(float *)(argument1 + 10) = NiPoint3_ZERO;
  *(float *)((int64_t)argument1 + 0x54) = DAT_145c08da4;
  *(float *)(argument1 + 0xb) = DAT_145c08da8;
  *(float *)((int64_t)argument1 + 0x5c) = NiPoint3_ZERO;
  *(float *)(argument1 + 0xc) = DAT_145c08da4;
  *(float *)((int64_t)argument1 + 100) = DAT_145c08da8;
  *(float *)(argument1 + 0xd) = NiPoint3_ZERO;
  *(float *)((int64_t)argument1 + 0x6c) = DAT_145c08da4;
  *(float *)(argument1 + 0xe) = DAT_145c08da8;
  *(float *)((int64_t)argument1 + 0x74) = NiPoint3_ZERO;
  *(float *)(argument1 + 0xf) = DAT_145c08da4;
  *(float *)((int64_t)argument1 + 0x7c) = DAT_145c08da8;
  argument1[0x10] = 0;
  argument1[0x11] = 0;
  *(uint32_t *)(argument1 + 0x12) = 0;
  argument1[0x13] = 0;
  return argument1;
}
}   // namespace f4m_1424f7f00

// @f4 0x1424f8050
// MovementTweenerAgentFixedDelta::~MovementTweenerAgentFixedDelta   movementtweeneragentfixeddelta.cpp:82
namespace f4m_1424f8060 {
uint64_t IMovementInterface_dtor(uint64_t);
uint64_t MovementTweenerAgent_dtor(uint64_t);
class DispatchInterface1424f8060_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface1424f8060_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_14302f8c8[];
extern unsigned char DAT_14302f940[];
extern unsigned char DAT_14302f960[];
extern unsigned char DAT_14302f978[];
extern unsigned char DAT_14302f8a8[];
extern unsigned char DAT_14302f890[];
extern unsigned char IMovementSetCorrectionData_TypeString[];
extern unsigned char IMovementQueryTweenerState_TypeString[];

uint64_t MovementTweenerAgentFixedDelta_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_14302f8c8);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_14302f940);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_14302f960);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_14302f978);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    if (value5 == 0) {
        *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_14302f8a8);
        const uint64_t callResult1 = IMovementInterface_dtor(arg1 + 0x28);
        *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_14302f890);
        const uint64_t callResult2 = IMovementInterface_dtor(arg1 + 0x20);
        return MovementTweenerAgent_dtor(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface1424f8060_53*>(value5)->Invoke(reinterpret_cast<uintptr_t>(IMovementSetCorrectionData_TypeString));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface1424f8060_67*>(value8)->Invoke(reinterpret_cast<uintptr_t>(IMovementQueryTweenerState_TypeString));
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = 0;
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_14302f8a8);
    IMovementInterface_dtor(arg1 + 0x28);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_14302f890);
    IMovementInterface_dtor(arg1 + 0x20);
    return MovementTweenerAgent_dtor(arg1);
}
}   // namespace f4m_1424f8060

// @f4 0x1424f8110
// MovementTweenerAgentFixedDelta::Activate   movementtweeneragentfixeddelta.cpp:89
namespace f4m_1424f8120 {
class MovementTweenerAgentFixedDelta;

struct Source_1424f8120 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerAgentFixedDelta's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x34.
void MovementTweenerAgentFixedDelta_Activate(MovementTweenerAgentFixedDelta* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x34) = (*reinterpret_cast<Source_1424f8120**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1424f8120

// @f4 0x1424f8140
// MovementTweenerAgentFixedDelta::Init   movementtweeneragentfixeddelta.cpp:102
namespace f4m_1424f8150 {
// A point or vector of three floats.
struct NiPoint3
{
	float x;  // 00
	float y;  // 04
	float z;  // 08

	NiPoint3& operator=(const NiPoint3& a_other)
	{
		x = a_other.x;
		y = a_other.y;
		z = a_other.z;
		return *this;
	}
};

// A global point every vector here is reset to (zero-initialised storage, set elsewhere).
extern NiPoint3 NiPoint3_ZERO;

// The object reset here. Its first 0x30 bytes are not touched by this function.
struct VectorSetOwner
{
	void* unk00;          // 00
	void* unk08;          // 08
	void* unk10;          // 10
	void* unk18;          // 18
	void* unk20;          // 20
	void* unk28;          // 28
	int m_count;          // 30
	int unk34;            // 34
	NiPoint3 m_vector38;  // 38
	NiPoint3 m_vector44;  // 44
	NiPoint3 m_vector50;  // 50
	NiPoint3 m_vector5C;  // 5C
	NiPoint3 m_vector68;  // 68
	NiPoint3 m_vector74;  // 74
	void* m_pointer80;    // 80
	void* m_pointer88;    // 88
	int m_value90;        // 90

	void MovementTweenerAgentFixedDelta_Init();
};

// Clears the count, sets the six vectors to the global point and clears the trailing fields.
void VectorSetOwner::MovementTweenerAgentFixedDelta_Init()
{
	m_count = 0;
	m_vector5C = NiPoint3_ZERO;
	m_vector38 = NiPoint3_ZERO;
	m_vector44 = NiPoint3_ZERO;
	m_vector50 = NiPoint3_ZERO;
	m_vector68 = NiPoint3_ZERO;
	m_vector74 = NiPoint3_ZERO;
	m_pointer80 = 0;
	m_pointer88 = 0;
	m_value90 = 0;
}
}   // namespace f4m_1424f8150

// @f4 0x1424f8250
// MovementTweenerAgentFixedDelta::RegisterWithController   movementtweeneragentfixeddelta.cpp:124
namespace f4m_1424f8260 {
extern "C" void* IMovementSetCorrectionData_TypeString;
extern "C" void* IMovementQueryTweenerState_TypeString;

struct VTable_1424f8260 {
    void* unk00;
    void (*func08)(void*, void*, void*);
};

struct Obj_1424f8260 {
    uint8_t unk00[0x20];
    uint8_t unk20[0x08];
    uint8_t unk28[0x70];
    void* unk98;
};

extern "C" void MovementTweenerAgentFixedDelta_RegisterWithController(Obj_1424f8260* self, void* arg)
{
    self->unk98 = arg;
    VTable_1424f8260* vt = *reinterpret_cast<VTable_1424f8260**>(arg);
    vt->func08(arg, &IMovementSetCorrectionData_TypeString, self->unk20);
    void* p = self->unk98;
    VTable_1424f8260* vt2 = *reinterpret_cast<VTable_1424f8260**>(p);
    vt2->func08(p, &IMovementQueryTweenerState_TypeString, self->unk28);
}
}   // namespace f4m_1424f8260

// @f4 0x1424f82a0
// MovementTweenerAgentFixedDelta::UnregisterWithController   movementtweeneragentfixeddelta.cpp:139
namespace f4m_1424f82b0 {
extern "C" void* IMovementSetCorrectionData_TypeString;
extern "C" void* IMovementQueryTweenerState_TypeString;

struct FUN_1424f82b0_Struct {
    uint8_t unk00[0x98];
    void* unk98;
};

extern "C" void MovementTweenerAgentFixedDelta_UnregisterWithController(FUN_1424f82b0_Struct* self)
{
    void* obj = self->unk98;
    if (obj != nullptr) {
        void** vtable = *reinterpret_cast<void***>(obj);
        typedef void (*VFunc)(void*, void*);
        reinterpret_cast<VFunc>(vtable[4])(obj, &IMovementSetCorrectionData_TypeString);
        void* obj2 = self->unk98;
        void** vtable2 = *reinterpret_cast<void***>(obj2);
        reinterpret_cast<VFunc>(vtable2[4])(obj2, &IMovementQueryTweenerState_TypeString);
        self->unk98 = nullptr;
    }
}
}   // namespace f4m_1424f82b0

// @f4 0x1424f82f0
// MovementTweenerAgentFixedDelta::GetAgentType   movementtweeneragentfixeddelta.cpp:158
namespace f4m_1424f8300 {
extern int DAT_1465947b0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementTweenerAgentFixedDelta_GetAgentType()
{
    if ((DAT_1465947b0 & 1) == 0)
    {
        DAT_1465947b0 = DAT_1465947b0 | 1;
        BSFixedString_ctor(typeString_f, "Fixed Delta");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1424f8300

// @f4 0x1424f8350
// MovementTweenerAgentFixedDelta::QClassAgentType   movementtweeneragentfixeddelta.cpp:166
namespace f4m_1424f8360 {
extern int DAT_1465947b0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementTweenerAgentFixedDelta_QClassAgentType()
{
    if ((DAT_1465947b0 & 1) == 0)
    {
        DAT_1465947b0 = DAT_1465947b0 | 1;
        BSFixedString_ctor(typeString_f, "Fixed Delta");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_1424f8360

// @f4 0x1424f83b0
// MovementTweenerAgentFixedDelta::GetAgentSaveType   movementtweeneragentfixeddelta.cpp:175
namespace f4m_1424f83c0 {
// Returns the agent's fixed delta index.
unsigned char MovementTweenerAgentFixedDelta_GetAgentSaveType()
{
    return 0x13;
}
}   // namespace f4m_1424f83c0

// @f4 0x1424f83c0
// MovementTweenerAgentFixedDelta::QClassAgentSaveType   movementtweeneragentfixeddelta.cpp:183
namespace f4m_1424f83d0 {
// Returns the agent's fixed delta index.
unsigned char MovementTweenerAgentFixedDelta_QClassAgentSaveType()
{
    return 0x13;
}
}   // namespace f4m_1424f83d0

// @f4 0x1424f86b0
// MovementTweenerAgentFixedDelta::SaveGame   movementtweeneragentfixeddelta.cpp:394
namespace f4m_1424f86c0 {
struct Object;
class Arg1;

struct Object
{
	char pad00[0x30];
	float f30;
	char pad34[0x4];
	float f38;
	float f3c;
	float f40;
	float f44;
	float f48;
	float f4c;
	float f50;
	float f54;
	float f58;
	float f5c;
	float f60;
	float f64;
	float f68;
	float f6c;
	float f70;
	float f74;
	float f78;
	float f7c;
	float f80;
	float f84;
	float f88;
	float f8c;
	float f90;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
};



void MovementTweenerAgentFixedDelta_SaveGame(Object* apThis, Arg1* apArg1)
{
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f3c);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f4c);
	apArg1->V1(apThis->f50);
	apArg1->V1(apThis->f54);
	apArg1->V1(apThis->f58);
	apArg1->V1(apThis->f5c);
	apArg1->V1(apThis->f60);
	apArg1->V1(apThis->f64);
	apArg1->V1(apThis->f68);
	apArg1->V1(apThis->f6c);
	apArg1->V1(apThis->f70);
	apArg1->V1(apThis->f74);
	apArg1->V1(apThis->f78);
	apArg1->V1(apThis->f7c);
	apArg1->V1(apThis->f80);
	apArg1->V1(apThis->f84);
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f90);
	apArg1->V1(apThis->f88);
	apArg1->V1(apThis->f8c);
}
}   // namespace f4m_1424f86c0

// @f4 0x1424f8830
// MovementTweenerAgentFixedDelta::LoadGame   movementtweeneragentfixeddelta.cpp:413
namespace f4m_1424f8840 {
// The reading side of a pathing stream.
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool DoRead(float& arValue);  // slot 1
};

namespace BSPathingStream {
    template <class T>
    struct Trait;

    // src: PC_PDB_2019 0x140024da0
    template <>
    struct Trait<float> {
        static bool Read(BSPathingStreamRead& arStream, float& arValue)
        {
            return arStream.DoRead(arValue);
        }
    };

    template <>
    struct Trait<NiPoint3> {
        static bool Read(BSPathingStreamRead& arStream, NiPoint3& arValue)
        {
            Trait<float>::Read(arStream, arValue.x);
            Trait<float>::Read(arStream, arValue.y);
            return Trait<float>::Read(arStream, arValue.z);
        }
    };

    template <class T>
    bool Read(BSPathingStreamRead& arStream, T& arValue)
    {
        return Trait<T>::Read(arStream, arValue);
    }
}

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void LoadGame(BSPathingStreamRead& arStream);
    void* unk08;
    void* unk10;
    void* unk18;
};

class MovementTweenerAgent : public MovementAgent {
};

class IMovementSetCorrectionData {
public:
    virtual ~IMovementSetCorrectionData();
};

class IMovementQueryTweenerState {
public:
    virtual ~IMovementQueryTweenerState();
};

class IMovementControllerRegisterInterface;

class MovementTweenerAgentFixedDelta : public MovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState {
public:
    struct StateData {
        float fCurrentTime;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;                // +0x30
    uint32_t MyID;                  // +0x34
    NiPoint3 NormalizedTranslation; // +0x38
    NiPoint3 StartVelocity;         // +0x44
    NiPoint3 EndVelocity;           // +0x50
    NiPoint3 NormalizedRotation;    // +0x5c
    NiPoint3 StartRotSpeed;         // +0x68
    NiPoint3 EndRotSpeed;           // +0x74
    float fStartTime;               // +0x80
    float fEndTime;                 // +0x84
    float fStartRotateTime;         // +0x88
    float fEndRotateTime;           // +0x8c
    float fClipTime;                // +0x90
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x98
};

// src: PC_PDB_2019 0x1424f8840
void MovementTweenerAgentFixedDelta::LoadGame(BSPathingStreamRead& arStream)
{
    BSPathingStream::Read(arStream, NormalizedTranslation);
    BSPathingStream::Read(arStream, StartVelocity);
    BSPathingStream::Read(arStream, EndVelocity);
    BSPathingStream::Read(arStream, NormalizedRotation);
    BSPathingStream::Read(arStream, StartRotSpeed);
    BSPathingStream::Read(arStream, EndRotSpeed);
    BSPathingStream::Read(arStream, fStartTime);
    BSPathingStream::Read(arStream, fEndTime);
    BSPathingStream::Read(arStream, State.fCurrentTime);
    BSPathingStream::Read(arStream, fClipTime);
    BSPathingStream::Read(arStream, fStartRotateTime);
    BSPathingStream::Read(arStream, fEndRotateTime);
}
}   // namespace f4m_1424f8840

// @f4 0x1424f89b0
// MovementTweenerAgentFixedDelta::SetCorrectionData   movementtweeneragentfixeddelta.cpp:254
namespace f4m_1424f89c0 {
struct MovementCorrectionData
{
    NiPoint3 TargetLocation;
    NiPoint3 TargetRotation;
    NiPoint3 TranslationCorrection;
    NiPoint3 RotationCorrection;
    NiPoint3 StartVelocity;
    NiPoint3 EndVelocity;
    NiPoint3 StartRotSpeed;
    NiPoint3 EndRotSpeed;
    float fCorrectionStartTime;
    float fCorrectionEndTime;
    float fCorrectionStartRotateTime;
    float fCorrectionEndRotateTime;
    float fTotalTime;
};

// MovementTweenerAgentFixedDelta::SetCorrection // src: PDB 1.10.155
extern "C" void MovementTweenerAgentFixedDelta_SetCorrection(
    void* agent,
    const NiPoint3* translationCorrection,
    const NiPoint3* rotationCorrection,
    const NiPoint3* startVelocity,
    const NiPoint3* endVelocity,
    const NiPoint3* startRotSpeed,
    const NiPoint3* endRotSpeed,
    float correctionStartTime,
    float correctionEndTime,
    float correctionStartRotateTime,
    float correctionEndRotateTime,
    float totalTime);

// MovementTweenerAgentFixedDelta::SetCorrectionData // src: PDB 1.10.155
extern "C" void MovementTweenerAgentFixedDelta_SetCorrectionData(void* thisPtr, const MovementCorrectionData* arCorrection)
{
    MovementTweenerAgentFixedDelta_SetCorrection(
        (char*)thisPtr - 32,
        &arCorrection->TranslationCorrection,
        &arCorrection->RotationCorrection,
        &arCorrection->StartVelocity,
        &arCorrection->EndVelocity,
        &arCorrection->StartRotSpeed,
        &arCorrection->EndRotSpeed,
        arCorrection->fCorrectionStartTime,
        arCorrection->fCorrectionEndTime,
        arCorrection->fCorrectionStartRotateTime,
        arCorrection->fCorrectionEndRotateTime,
        arCorrection->fTotalTime);
}
}   // namespace f4m_1424f89c0

// @f4 0x1424f8a70
// MovementTweenerAgentFixedDelta::GetTweenerTimeRemaining   movementtweeneragentfixeddelta.cpp:270
namespace f4m_1424f8a80 {
class MovementTweenerAgentFixedDelta;

// src: RTTI (slot 2 of MovementTweenerAgentFixedDelta's vtable); the function's name is not known. Returns how far the
// later of the two end times (+0x5C, +0x64) lies past the current time (+0x8), or 0 when it does not.
float MovementTweenerAgentFixedDelta_GetTweenerTimeRemaining(MovementTweenerAgentFixedDelta* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float second = fields[0x64 / 4];
    float first = fields[0x5C / 4];
    float end = first > second ? first : second;
    float left = end - fields[2];
    if (left > 0.0f) {
        return left;
    }
    return 0.0f;
}
}   // namespace f4m_1424f8a80

// @f4 0x1424f8e60
// AutoRegisterCreator<MovementTweenerAgentFixedDelta,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementTweenerAgentFixedDelta,BSTCreateFactoryManager<BSFixedString,M   bstcreatefactory.h:124
namespace f4m_1424f8e70 {
class BSFixedString;
class MovementAgent;
class MovementTweenerAgentFixedDelta;

template <class Product, class Base>
struct BSTDerivedCreator {};

template <class Key, class Product, int Buckets>
class BSTCreateFactoryManager
{
public:
    class FactoryMap
    {
    public:
        void BSTScatterTableBase_SetAtImpl(const Key& key, void* const& factory);
    };

    static BSTCreateFactoryManager* BSTSingletonImplicit_QInstance();

    void* vtable;
    FactoryMap factories;
};

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    virtual ~AutoRegisterFactory() {}

    AutoRegisterFactory(const BSFixedString& key)
    {
        void* factory = this;
        Manager::BSTSingletonImplicit_QInstance()->factories.BSTScatterTableBase_SetAtImpl(key, factory);
    }
};

template <class Product, class Manager>
class AutoRegisterCreator : public AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>
{
public:
    AutoRegisterCreator(const BSFixedString& key)
        : AutoRegisterFactory<BSTDerivedCreator<Product, MovementAgent>, Manager>(key)
    {
    }

    AutoRegisterCreator* AutoRegisterCreator_ctor(const BSFixedString& key);
};

typedef AutoRegisterCreator<MovementTweenerAgentFixedDelta,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > FixedDeltaCreator;

template <>
FixedDeltaCreator* FixedDeltaCreator::AutoRegisterCreator_ctor(const BSFixedString& key)
{
    this->AutoRegisterCreator::AutoRegisterCreator(key);
    return this;
}
}   // namespace f4m_1424f8e70

// @f4 0x1424f8eb0
// AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgen   bstfactory.h:205
namespace f4m_1424f8ec0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentFixedDelta;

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
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1424f8ec0

// @f4 0x1424f8f00
// AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>::AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>   movementagent.h:166
namespace f4m_1424f8f10 {
// Vtables stored into the object during construction.
extern void* DAT_14302f9b8;
extern void* DAT_14302f9f8;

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
    object->vtable = &DAT_14302f9b8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_14302f9f8;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_1424f8f10

// @f4 0x1424f9010
// AutoRegisterCreator<MovementTweenerAgentFixedDelta,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1424f9020 {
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
//   AutoRegisterCreator<MovementTweenerAgentFixedDelta, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementTweenerAgentFixedDelta_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_1424f9020

// @f4 0x1424f9060
// AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentFixedDelta,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1424f9070 {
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
}   // namespace f4m_1424f9070

// @f4 0x1424f90b0
// AutoRegisterMovementAgentCreator<MovementTweenerAgentFixedDelta>::`scalar deleting destructor'
namespace f4m_1424f90c0 {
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
}   // namespace f4m_1424f90c0

// @f4 0x1424f9100
// BSTDerivedCreator<MovementTweenerAgentFixedDelta,MovementAgent>::`scalar deleting destructor'
namespace f4m_1424f9110 {
class MovementAgent;

// Interface for factory creators producing objects of type T0.
template <class T0>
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
//   BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementTweenerAgentFixedDelta_MovementAgent_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* object, uint32_t flags)
{
    object->IBSTCreator<MovementAgent>::~IBSTCreator();
    if (flags & 1) {
        if (DAT_1438cce00 != 2) {
            MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
        }
        MemoryManager_Deallocate(DAT_1438cc980, object, 0);
    }
    return object;
}
}   // namespace f4m_1424f9110

// @f4 0x1424f9150
// IMovementQueryTweenerState::`scalar deleting destructor'
namespace f4m_1424f9160 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementQueryTweenerState, vtable slot 0 is its scalar deleting destructor)
class IMovementQueryTweenerState
{
public:
	virtual ~IMovementQueryTweenerState() { IMovementInterface_dtor(this); }

	void* IMovementQueryTweenerState_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementQueryTweenerState::IMovementQueryTweenerState_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementQueryTweenerState::~IMovementQueryTweenerState();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f9160

// @f4 0x1424f91b0
// IMovementSetCorrectionData::`scalar deleting destructor'
namespace f4m_1424f91c0 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

// The base class destructor, called on this object.
void IMovementInterface_dtor(void* object);

// src: RTTI (IMovementSetCorrectionData, vtable slot 0 is its scalar deleting destructor)
class IMovementSetCorrectionData
{
public:
	virtual ~IMovementSetCorrectionData() { IMovementInterface_dtor(this); }

	void* IMovementSetCorrectionData_scalar_deleting_destructor(unsigned int flags);
};

void* IMovementSetCorrectionData::IMovementSetCorrectionData_scalar_deleting_destructor(unsigned int flags)
{
	this->IMovementSetCorrectionData::~IMovementSetCorrectionData();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424f91c0

// @f4 0x1424f9210
// MovementTweenerAgentFixedDelta::`scalar deleting destructor'
namespace f4m_1424f9220 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementTweenerAgentFixedDelta_dtor(void*, int);

void* MovementTweenerAgentFixedDelta_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementTweenerAgentFixedDelta_dtor(apArg1, apArg2);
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
}   // namespace f4m_1424f9220

// @f4 0x1424f9270
// BSTDerivedCreator<MovementTweenerAgentFixedDelta,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1424f9280 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentFixedDelta;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementTweenerAgentFixedDelta_ctor(void* memory);  // MovementTweenerAgentFixedDelta's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerAgentFixedDelta on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementTweenerAgentFixedDelta, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xa0, 0, false);
    if (memory) {
        return MovementTweenerAgentFixedDelta_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_1424f9280

// @f4 0x1424f92c0
// BSTDerivedCreator<MovementTweenerAgentFixedDelta,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_1424f92d0 {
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
}   // namespace f4m_1424f92d0
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x1424f92e0
// MovementTweenerAgentFixedDelta::StateData::Init   movementtweeneragentfixeddelta.h:113
namespace f4m_1424f92f0 {
struct Obj {
    int m_value;
};

void MovementTweenerAgentFixedDelta_StateData_Init(Obj* self) { self->m_value = 0; }
}   // namespace f4m_1424f92f0

// @f4 0x142b3a2d0
// `dynamic initializer for 'IMovementQueryTweenerState::TypeString''   movementtweeneragentfixeddelta.cpp:48
namespace f4m_142b3a2e0 {
class BSFixedString;

extern BSFixedString IMovementQueryTweenerState_TypeString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TypeString();
extern int atexit_f(void (*cleanup)());

void init_TypeString()
{
    BSFixedString_ctor(&IMovementQueryTweenerState_TypeString, "Fixed Delta Query Tweener State");
    atexit_f(destroy_TypeString);
}
}   // namespace f4m_142b3a2e0

// @f4 0x142b3a300
// `dynamic initializer for 'IMovementSetCorrectionData::TypeString''   movementtweeneragentfixeddelta.cpp:47
namespace f4m_142b3a310 {
class BSFixedString;

extern BSFixedString IMovementSetCorrectionData_TypeString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_TypeString_2();
extern int atexit_f(void (*cleanup)());

void init_TypeString_2()
{
    BSFixedString_ctor(&IMovementSetCorrectionData_TypeString, "Fixed Delta Set Correction Data");
    atexit_f(destroy_TypeString_2);
}
}   // namespace f4m_142b3a310

// @f4 0x142b3a330
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3a340 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3a340

// @f4 0x142b3a350
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3a360 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3a360

// @f4 0x142b3a490
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3a4a0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3a4a0

// @f4 0x142b3a4b0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3a4c0 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3a4c0

// @f4 0x142b3a4d0
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3a4e0 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3a4e0

// @f4 0x142c02630
// `dynamic atexit destructor for 'IMovementQueryTweenerState::TypeString''
namespace f4m_142c02640 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementQueryTweenerState_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString() { BSFixedString_dtor(&IMovementQueryTweenerState_TypeString); }
}   // namespace f4m_142c02640

// @f4 0x142c02640
// `dynamic atexit destructor for 'IMovementSetCorrectionData::TypeString''
namespace f4m_142c02650 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementSetCorrectionData_TypeString;
void BSFixedString_dtor(void *object);

void destroy_TypeString_2() { BSFixedString_dtor(&IMovementSetCorrectionData_TypeString); }
}   // namespace f4m_142c02650

// @f4 0x142c02650
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementTweenerAgentFixedDelta''
namespace f4m_142c02660 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594790;

void destroy_autoRegisterMovementTweenerAgentFixedDelta()
{
    DAT_146594790 = &DAT_142c69048;
}
}   // namespace f4m_142c02660

// @f4 0x142c026a0
// `MovementTweenerAgentFixedDelta::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c026b0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c026b0
