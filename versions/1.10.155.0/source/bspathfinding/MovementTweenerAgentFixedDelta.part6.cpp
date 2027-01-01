#include "f4_common.h"
#include "BSTArray.h"
#include <new>
#include <intrin.h>
#include <stdint.h>
#include "NiPoint3.h"
#include "MemoryManager.h"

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
