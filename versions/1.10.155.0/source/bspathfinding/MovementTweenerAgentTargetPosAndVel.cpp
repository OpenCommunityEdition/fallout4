#include "f4_common.h"
#include "BSTArray.h"
#include "BSSpinLock.h"
#include <stdint.h>
#include "BSFixedString.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x14254f470
// MovementTweenerAgentTargetPosAndVel::MovementTweenerAgentTargetPosAndVel   movementtweeneragenttargetposandvel.cpp:66
namespace f4m_14254f480 {
// src: PC_PDB_2019 0x14254f480
extern "C" {
extern const float NiPoint3_ZERO;
extern const float DAT_145c08da4;
extern const float DAT_145c08da8;
}

class NiPoint3 {
public:
    float x, y, z;
    NiPoint3() : x(NiPoint3_ZERO), y(DAT_145c08da4), z(DAT_145c08da8) {}
};

class MovementAgent {
public:
    virtual ~MovementAgent();
    char unk08[0x10];
};

class IMovementTweenerAgent {
public:
    virtual ~IMovementTweenerAgent();
};

class IMovementSetCorrectionData {
public:
    virtual ~IMovementSetCorrectionData();
};

class IMovementQueryTweenerState {
public:
    virtual ~IMovementQueryTweenerState();
};

class MovementTweenerAgent : public MovementAgent, public IMovementTweenerAgent, public IMovementSetCorrectionData, public IMovementQueryTweenerState {
public:
    MovementTweenerAgent();
};

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent {
public:
    NiPoint3 p30;
    NiPoint3 p3c;
    unsigned int u48;
    NiPoint3 p4c;
    NiPoint3 p58;
    NiPoint3 p64;
    NiPoint3 p70;
    unsigned int u7c;
    unsigned int u80;
    unsigned int u84;
    char unk88[8];
    unsigned int u90;
    unsigned char b94;
    char unk95[3];
    unsigned long long q98;

    MovementTweenerAgentTargetPosAndVel();
};

// src: PC_PDB_2019 0x14254f480
MovementTweenerAgentTargetPosAndVel::MovementTweenerAgentTargetPosAndVel()
    : u48(0), u7c(0), u80(0), u84(0), u90(0), b94(0), q98(0) {}
}   // namespace f4m_14254f480

// @f4 0x14254f5d0
// MovementTweenerAgentTargetPosAndVel::~MovementTweenerAgentTargetPosAndVel   movementtweeneragenttargetposandvel.cpp:72
namespace f4m_14254f5e0 {
uint64_t IMovementQueryTweenerState_dtor(uint64_t);
uint64_t IMovementSetCorrectionData_dtor(uint64_t);
uint64_t MovementTweenerAgent_dtor(uint64_t);
class DispatchInterface14254f5e0_53 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};
class DispatchInterface14254f5e0_67 {
public:
    virtual void ReservedSlot0() = 0;
    virtual void ReservedSlot1() = 0;
    virtual void ReservedSlot2() = 0;
    virtual void ReservedSlot3() = 0;
    virtual uint64_t Invoke(uint64_t) = 0;
};

extern unsigned char DAT_143035688[];
extern unsigned char DAT_143035700[];
extern unsigned char DAT_143035720[];
extern unsigned char DAT_143035738[];
extern unsigned char IMovementSetCorrectionData_TypeString[];
extern unsigned char IMovementQueryTweenerState_TypeString[];

uint64_t MovementTweenerAgentTargetPosAndVel_dtor(uint64_t arg1)
{
    *reinterpret_cast<uint64_t*>(arg1) = reinterpret_cast<uintptr_t>(DAT_143035688);
    *reinterpret_cast<uint64_t*>(arg1 + 0x18) = reinterpret_cast<uintptr_t>(DAT_143035700);
    *reinterpret_cast<uint64_t*>(arg1 + 0x20) = reinterpret_cast<uintptr_t>(DAT_143035720);
    *reinterpret_cast<uint64_t*>(arg1 + 0x28) = reinterpret_cast<uintptr_t>(DAT_143035738);
    const uint64_t value5 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    if (value5 == 0) {
        const uint64_t callResult1 = IMovementQueryTweenerState_dtor(arg1 + 0x28);
        const uint64_t callResult2 = IMovementSetCorrectionData_dtor(arg1 + 0x20);
        return MovementTweenerAgent_dtor(arg1);
    }
    const uint64_t callResult1 = reinterpret_cast<DispatchInterface14254f5e0_53*>(value5)->Invoke(reinterpret_cast<uintptr_t>(IMovementSetCorrectionData_TypeString));
    const uint64_t value8 = *reinterpret_cast<const uint64_t*>(arg1 + 0x98);
    const uint64_t callResult2 = reinterpret_cast<DispatchInterface14254f5e0_67*>(value8)->Invoke(reinterpret_cast<uintptr_t>(IMovementQueryTweenerState_TypeString));
    *reinterpret_cast<uint64_t*>(arg1 + 0x98) = 0;
    IMovementQueryTweenerState_dtor(arg1 + 0x28);
    IMovementSetCorrectionData_dtor(arg1 + 0x20);
    return MovementTweenerAgent_dtor(arg1);
}
}   // namespace f4m_14254f5e0

// @f4 0x14254f680
// MovementTweenerAgentTargetPosAndVel::Activate   movementtweeneragenttargetposandvel.cpp:79
namespace f4m_14254f690 {
class MovementTweenerAgentTargetPosAndVel;

struct Source_14254f690 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x7C.
void MovementTweenerAgentTargetPosAndVel_Activate(MovementTweenerAgentTargetPosAndVel* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x7C) = (*reinterpret_cast<Source_14254f690**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_14254f690

// @f4 0x14254f6b0
// MovementTweenerAgentTargetPosAndVel::Init   movementtweeneragenttargetposandvel.cpp:92
namespace f4m_14254f6c0 {
extern "C" float NiPoint3_ZERO;
extern "C" float DAT_145c08da4;
extern "C" float DAT_145c08da8;

// src: PDB 1.10.155
struct NiPoint3
{
	float x;
	float y;
	float z;

	void SetToZero()
	{
		x = NiPoint3_ZERO;
		y = DAT_145c08da4;
		z = DAT_145c08da8;
	}
};

// src: PDB 1.10.155
struct MovementTweenerAgentTargetPosAndVelStateData
{
	NiPoint3 PreviousLocation;
	NiPoint3 PreviousEuler;
	float fCurrentTime;
};

// The read stream dispatches through its vtable; the read routine lives at +0x50.
// src: PDB 1.10.155
struct BSPathingStreamRead
{
	virtual void slot00() = 0;
	virtual void slot01() = 0;
	virtual void slot02() = 0;
	virtual void slot03() = 0;
	virtual void slot04() = 0;
	virtual void slot05() = 0;
	virtual void slot06() = 0;
	virtual void slot07() = 0;
	virtual void slot08() = 0;
	virtual void slot09() = 0;
	virtual void DoRead_11(bool* value) = 0;
};

// src: PDB 1.10.155
struct MovementTweenerAgentTargetPosAndVel
{
	unsigned char baseClasses[0x30];
	MovementTweenerAgentTargetPosAndVelStateData State;
	NiPoint3 GoalLocation;
	NiPoint3 EndVelocity;
	NiPoint3 GoalRotation;
	NiPoint3 EndRotSpeed;
	unsigned int MyID;
	float fStartTime;
	float fEndTime;
	float fStartTimeRotate;
	float fEndTimeRotate;
	float fClipTime;
	bool UpdateToFaceTarget;

	void MovementTweenerAgentTargetPosAndVel_Init(BSPathingStreamRead* arInitStream);
};

// MovementTweenerAgentTargetPosAndVel::Init
void MovementTweenerAgentTargetPosAndVel::MovementTweenerAgentTargetPosAndVel_Init(BSPathingStreamRead* arInitStream)
{
	State.fCurrentTime = 0.0f;
	State.PreviousLocation.SetToZero();
	State.PreviousEuler.SetToZero();
	GoalLocation.SetToZero();
	GoalRotation.SetToZero();
	EndVelocity.SetToZero();
	EndRotSpeed.SetToZero();
	fStartTime = 0.0f;
	fEndTime = 0.0f;
	fStartTimeRotate = 0.0f;
	fEndTimeRotate = 0.0f;
	fClipTime = 0.0f;
	arInitStream->DoRead_11(&UpdateToFaceTarget);
}
}   // namespace f4m_14254f6c0

// @f4 0x14254f7d0
// MovementTweenerAgentTargetPosAndVel::RegisterWithController   movementtweeneragenttargetposandvel.cpp:112
namespace f4m_14254f7e0 {
class MovementTweenerAgentTargetPosAndVel;

extern const void* IMovementSetCorrectionData_TypeString;  // an interface id
extern const void* IMovementQueryTweenerState_TypeString;  // an interface id

struct Registry_14254f7e0 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Keeps the registry at +0x98 and asks it
// for its two interfaces, stored at +0x20 and +0x28.
void MovementTweenerAgentTargetPosAndVel_RegisterWithController(MovementTweenerAgentTargetPosAndVel* object, Registry_14254f7e0* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_14254f7e0**>(bytes + 0x98) = registry;
    registry->Find(&IMovementSetCorrectionData_TypeString, bytes + 0x20);
    (*reinterpret_cast<Registry_14254f7e0**>(bytes + 0x98))->Find(&IMovementQueryTweenerState_TypeString, bytes + 0x28);
}
}   // namespace f4m_14254f7e0

// @f4 0x14254f820
// MovementTweenerAgentTargetPosAndVel::UnregisterWithController   movementtweeneragenttargetposandvel.cpp:127
namespace f4m_14254f830 {
// MovementTweenerAgentTargetPosAndVel_UnregisterWithController: MovementTweenerAgentTargetPosAndVel, virtual function slot 10: removes the
// agent's two interfaces from the movement controller and detaches from it.

struct InterfaceID
{
    unsigned char data[0x8];
};

extern InterfaceID IMovementSetCorrectionData_TypeString;
extern InterfaceID IMovementQueryTweenerState_TypeString;

class MovementControllerHost
{
public:
    virtual void Unk_00();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Unk_03();
    virtual void UnregisterInterface(InterfaceID* a_id);
};

class MovementTweenerAgentTargetPosAndVel
{
public:
    void MovementTweenerAgentTargetPosAndVel_UnregisterWithController();

    unsigned char pad00[0x98];
    MovementControllerHost* controller;
};

void MovementTweenerAgentTargetPosAndVel::MovementTweenerAgentTargetPosAndVel_UnregisterWithController()
{
    if (controller) {
        controller->UnregisterInterface(&IMovementSetCorrectionData_TypeString);
        controller->UnregisterInterface(&IMovementQueryTweenerState_TypeString);
        controller = 0;
    }
}
}   // namespace f4m_14254f830

// @f4 0x14254f870
// MovementTweenerAgentTargetPosAndVel::GetAgentType   movementtweeneragenttargetposandvel.cpp:146
namespace f4m_14254f880 {
extern uint32_t DAT_146594f38;  // initialization guard bits
extern BSFixedString typeString_f;

void BSFixedString_ctor(BSFixedString* str, const char* text);
void QClassAgentType_2_destroy_typeString();
int atexit_f(void (*function)());

// src: STRING "Target Pos and Vel" (returns the shared name string, interning it on first use)
BSFixedString* GetTargetPosAndVelName()
{
    if (!(DAT_146594f38 & 1)) {
        DAT_146594f38 |= 1;
        BSFixedString_ctor(&typeString_f, "Target Pos and Vel");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return &typeString_f;
}
}   // namespace f4m_14254f880

// @f4 0x14254f8d0
// MovementTweenerAgentTargetPosAndVel::QClassAgentType   movementtweeneragenttargetposandvel.cpp:154
namespace f4m_14254f8e0 {
extern int DAT_146594f38;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementTweenerAgentTargetPosAndVel_QClassAgentType()
{
    if ((DAT_146594f38 & 1) == 0)
    {
        DAT_146594f38 = DAT_146594f38 | 1;
        BSFixedString_ctor(typeString_f, "Target Pos and Vel");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return typeString_f;
}
}   // namespace f4m_14254f8e0

// @f4 0x14254f930
// MovementTweenerAgentTargetPosAndVel::GetAgentSaveType   movementtweeneragenttargetposandvel.cpp:163
namespace f4m_14254f940 {
// Returns a fixed byte-sized constant.
unsigned char MovementTweenerAgentTargetPosAndVel_GetAgentSaveType() { return 20; }
}   // namespace f4m_14254f940

// @f4 0x14254f940
// MovementTweenerAgentTargetPosAndVel::QClassAgentSaveType   movementtweeneragenttargetposandvel.cpp:171
namespace f4m_14254f950 {
// Returns a fixed byte-sized constant.
unsigned char MovementTweenerAgentTargetPosAndVel_QClassAgentSaveType() { return 20; }
}   // namespace f4m_14254f950

// @f4 0x14254ffa0
// MovementTweenerAgentTargetPosAndVel::SaveGame   movementtweeneragenttargetposandvel.cpp:414
namespace f4m_14254ffb0 {
struct Object;
class Arg1;

struct Object
{
	char pad00[0x30];
	float f30;
	float f34;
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
	char pad7c[0x4];
	float f80;
	float f84;
	float f88;
	float f8c;
	float f90;
	unsigned char u94;
};

class Arg1
{

public:
	virtual void V0();
	virtual void V1(float);
	virtual void V2();
	virtual void V3();
	virtual void V4();
	virtual void V5();
	virtual void V6();
	virtual void V7();
	virtual void V8();
	virtual void V9();
	virtual void V10(unsigned int);
};



void MovementTweenerAgentTargetPosAndVel_SaveGame(Object* apThis, Arg1* apArg1)
{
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
	apArg1->V1(apThis->f80);
	apArg1->V1(apThis->f84);
	apArg1->V1(apThis->f90);
	apArg1->V1(apThis->f48);
	apArg1->V1(apThis->f30);
	apArg1->V1(apThis->f34);
	apArg1->V1(apThis->f38);
	apArg1->V1(apThis->f3c);
	apArg1->V1(apThis->f40);
	apArg1->V1(apThis->f44);
	apArg1->V10(apThis->u94);
	apArg1->V1(apThis->f88);
	apArg1->V1(apThis->f8c);
}
}   // namespace f4m_14254ffb0

// @f4 0x142550130
// MovementTweenerAgentTargetPosAndVel::LoadGame   movementtweeneragenttargetposandvel.cpp:434
namespace f4m_142550140 {
class BSPathingStreamRead
{
public:
    virtual ~BSPathingStreamRead();
    virtual void ReadFloat(float& arValue);
    virtual void ReadUInt64(unsigned __int64& arValue);
    virtual void ReadInt64(__int64& arValue);
    virtual void ReadUInt32(unsigned int& arValue);
    virtual void ReadInt32(int& arValue);
    virtual void ReadUInt16(unsigned short& arValue);
    virtual void ReadInt16(short& arValue);
    virtual void ReadUInt8(unsigned char& arValue);
    virtual void ReadInt8(char& arValue);
    virtual void ReadBool(bool& arValue);
};

inline void LoadPoint(BSPathingStreamRead& arStream, NiPoint3& arPoint)
{
    arStream.ReadFloat(arPoint.x);
    arStream.ReadFloat(arPoint.y);
    arStream.ReadFloat(arPoint.z);
}

class IMovementControllerRegisterInterface;

class MovementTweenerAgent
{
public:
    virtual ~MovementTweenerAgent();

protected:
    unsigned int uiRefCount;
    void* pMovementController;
    void* pMovementAgentData;
};

class IMovementSetCorrectionData
{
public:
    virtual ~IMovementSetCorrectionData();
};

class IMovementQueryTweenerState
{
public:
    virtual ~IMovementQueryTweenerState();
};

class MovementTweenerAgentTargetPosAndVel : public MovementTweenerAgent,
                                            public IMovementSetCorrectionData,
                                            public IMovementQueryTweenerState
{
public:
    struct StateData
    {
        NiPoint3 Location;
        NiPoint3 Rotation;
        float fTime;
    };

    virtual void LoadGame(BSPathingStreamRead& arStream);

    StateData State;
    NiPoint3 GoalLocation;
    NiPoint3 EndVelocity;
    NiPoint3 GoalRotation;
    NiPoint3 EndRotSpeed;
    unsigned int MyID;
    float fStartTime;
    float fEndTime;
    float fStartTimeRotate;
    float fEndTimeRotate;
    float fClipTime;
    bool UpdateToFaceTarget;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

// src: PC_PDB_2019 0x142550140
void MovementTweenerAgentTargetPosAndVel::LoadGame(BSPathingStreamRead& arStream)
{
    LoadPoint(arStream, GoalLocation);
    LoadPoint(arStream, EndVelocity);
    LoadPoint(arStream, GoalRotation);
    LoadPoint(arStream, EndRotSpeed);
    arStream.ReadFloat(fStartTime);
    arStream.ReadFloat(fEndTime);
    arStream.ReadFloat(fClipTime);
    arStream.ReadFloat(State.fTime);
    LoadPoint(arStream, State.Location);
    LoadPoint(arStream, State.Rotation);
    arStream.ReadBool(UpdateToFaceTarget);
    arStream.ReadFloat(fStartTimeRotate);
    arStream.ReadFloat(fEndTimeRotate);
}
}   // namespace f4m_142550140

// @f4 0x1425502c0
// MovementTweenerAgentTargetPosAndVel::SetCorrectionData   movementtweeneragenttargetposandvel.cpp:355
namespace f4m_1425502d0 {
struct Vec3_1425502d0
{
    float x, y, z;
};

struct Params_1425502d0
{
    char pad00[0x0c];
    Vec3_1425502d0 position;        // 0x0c
    char pad18[0x3c - 0x18];
    Vec3_1425502d0 velocity;        // 0x3c
    char pad48[0x54 - 0x48];
    Vec3_1425502d0 target;          // 0x54
    float values[5];                // 0x60
};

struct Agent_1425502d0
{
    char pad00[0x20];
};

void MovementTweenerAgentTargetPosAndVel_SetCorrection(Agent_1425502d0* self, Params_1425502d0* params, Vec3_1425502d0* position,
                   Vec3_1425502d0* velocity, Vec3_1425502d0* target,
                   float a, float b, float c, float d, float e);

struct Tweener_1425502d0
{
    Agent_1425502d0* Agent() { return (Agent_1425502d0*)((char*)this - 0x20); }
    void MovementTweenerAgentTargetPosAndVel_SetCorrectionData(Params_1425502d0* p);
};

void Tweener_1425502d0::MovementTweenerAgentTargetPosAndVel_SetCorrectionData(Params_1425502d0* p)
{
    MovementTweenerAgentTargetPosAndVel_SetCorrection(Agent(), p, &p->position, &p->velocity, &p->target,
                  p->values[0], p->values[1], p->values[2], p->values[3], p->values[4]);
}
}   // namespace f4m_1425502d0

// @f4 0x142550320
// MovementTweenerAgentTargetPosAndVel::GetTweenerActive   movementtweeneragenttargetposandvel.cpp:363
namespace f4m_142550330 {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 1 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Answers whether
// the time at +0x20 lies in the window [+0x58, +0x5C).
bool MovementTweenerAgentTargetPosAndVel_GetTweenerActive(MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float time = fields[0x20 / 4];
    return time >= fields[0x58 / 4] && !(time >= fields[0x5C / 4]);
}
}   // namespace f4m_142550330

// @f4 0x142550340
// MovementTweenerAgentTargetPosAndVel::GetTweenerTimeRemaining   movementtweeneragenttargetposandvel.cpp:370
namespace f4m_142550350 {
class MovementTweenerAgentTargetPosAndVel;

// src: RTTI (slot 2 of MovementTweenerAgentTargetPosAndVel's vtable); the function's name is not known. Returns the time
// left until the end of the window (+0x5C minus +0x20), or 0 when none is left.
float MovementTweenerAgentTargetPosAndVel_GetTweenerTimeRemaining(MovementTweenerAgentTargetPosAndVel* object)
{
    const float* fields = reinterpret_cast<const float*>(object);
    float left = fields[0x5C / 4] - fields[0x20 / 4];
    if (left > 0.0f) {
        return left;
    }
    return 0.0f;
}
}   // namespace f4m_142550350

// @f4 0x142550360
// MovementTweenerAgentTargetPosAndVel::SetCorrection   movementtweeneragenttargetposandvel.cpp:393
namespace f4m_142550370 {
struct Object;
struct Object2;
struct Object3;
struct Object4;
struct Object5;
struct Object6;

struct Object
{
    int m0;
    int m4;
    int m8;
};

struct Object2
{
    uint8_t pad0[0x10];
    Object6* m10;
    uint8_t pad18[0x18];
    unsigned char m30;
    uint8_t pad31[0xb];
    unsigned char m3c;
    uint8_t pad3d[0xf];
    int m4c;
    int m50;
    int m54;
    int m58;
    int m5c;
    int m60;
    int m64;
    int m68;
    int m6c;
    int m70;
    int m74;
    int m78;
    uint8_t pad7c[0x4];
    float m80;
    float m84;
    float m88;
    float m8c;
    float m90;
};

struct Object3
{
    int m0;
    int m4;
    int m8;
};

struct Object4
{
    int m0;
    int m4;
    int m8;
};

struct Object5
{
    int m0;
    int m4;
    int m8;
};

struct Object6
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3(void*, Object3*, Object4*);
    virtual void vf4(void*);
};

void MovementTweenerAgentTargetPosAndVel_SetCorrection(Object2* apArg1, Object* apArg2, Object3* apArg3, Object4* apArg4, Object5* apArg5, float apArg6, float apArg7, float apArg8, float apArg9, float apArg10)
{
    apArg1->m4c = apArg2->m0;
    apArg1->m50 = apArg2->m4;
    apArg1->m54 = apArg2->m8;
    apArg1->m64 = apArg3->m0;
    apArg1->m68 = apArg3->m4;
    apArg1->m6c = apArg3->m8;
    apArg1->m58 = apArg4->m0;
    apArg1->m5c = apArg4->m4;
    apArg1->m60 = apArg4->m8;
    apArg1->m70 = apArg5->m0;
    apArg1->m74 = apArg5->m4;
    (&apArg1->m78)[0] = apArg5->m8;
    Object6* value2 = apArg1->m10;
    apArg1->m80 = apArg6;
    apArg1->m84 = apArg7;
    apArg1->m88 = apArg8;
    apArg1->m8c = apArg9;
    apArg1->m90 = apArg10;
    value2->vf3(&apArg1->m30, apArg3, apArg4);
    apArg1->m10->vf4(&apArg1->m3c);
}
}   // namespace f4m_142550370

// @f4 0x142550430
// MovementTweenerAgentTargetPosAndVel::GetCorrectionLocations   movementtweeneragenttargetposandvel.cpp:325
namespace f4m_142550440 {
extern "C" {
extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern char  IMovementQueryAnimDeltas_TypeString;
}

struct __declspec(align(16)) NiPoint3A : NiPoint3 {
    NiPoint3A() {}
    NiPoint3A(float ax, float ay, float az) { x = ax; y = ay; z = az; }
};

static inline NiPoint3A operator-(NiPoint3A a, const NiPoint3A& b)
{
    *reinterpret_cast<__m128*>(&a) =
        _mm_sub_ps(*reinterpret_cast<const __m128*>(&a),
                   *reinterpret_cast<const __m128*>(&b));
    return a;
}

class IMovementControllerRegisterInterface {
public:
    virtual ~IMovementControllerRegisterInterface() {}
    virtual void* vf1() = 0;
    virtual void* vf2() = 0;
    virtual void* GetController(const char* a) = 0;   // +0x18
};

class IAnimDeltaInterface {
public:
    virtual ~IAnimDeltaInterface() {}
    virtual void vf1() = 0;
    virtual void GetAnimDeltas(float time, NiPoint3A& outDelta, NiPoint3A& outRotDelta) = 0;  // +0x10
};

class IMovementQueryInterface {
public:
    virtual ~IMovementQueryInterface() {}
    virtual void vf1() = 0;
    virtual void vf2() = 0;
    virtual void GetCurrentLocation(NiPoint3A& out) = 0;  // +0x18
    virtual void GetCurrentEuler(NiPoint3A& out) = 0;     // +0x20
};

class MovementTweenerAgent {
public:
    virtual ~MovementTweenerAgent() {}
    uint64_t field08;
    IMovementQueryInterface* pQuery;
    uint64_t field18;
};

class IMovementSetCorrectionData {
public:
    virtual ~IMovementSetCorrectionData() {}
};

class IMovementQueryTweenerState {
public:
    virtual ~IMovementQueryTweenerState() {}
};

struct StateData {
    uint32_t f0;
    uint32_t f4;
    uint32_t f8;
    uint32_t f12;
    uint32_t f16;
    uint32_t f20;
    float f24;
};

class MovementTweenerAgentTargetPosAndVel
    : public MovementTweenerAgent
    , public IMovementSetCorrectionData
    , public IMovementQueryTweenerState
{
public:
    StateData State;                                   // +0x30
    NiPoint3 GoalLocation;                             // +0x4C
    NiPoint3 EndVelocity;                              // +0x58
    NiPoint3 GoalRotation;                             // +0x64
    NiPoint3 EndRotSpeed;                              // +0x70
    uint32_t MyID;                                     // +0x7C
    float fStartTime;                                  // +0x80
    float fEndTime;                                    // +0x84
    float fStartTimeRotate;                            // +0x88
    float fEndTimeRotate;                              // +0x8C
    float fClipTime;                                   // +0x90
    bool UpdateToFaceTarget;                           // +0x94
    IMovementControllerRegisterInterface* pRegisterInterface;  // +0x98

    // src: PC_PDB_2019 0x142550440
    void GetCorrectionLocations(NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal);
};

void MovementTweenerAgentTargetPosAndVel::GetCorrectionLocations(
    NiPoint3A& arOutDeltaToGoal, NiPoint3A& arOutDeltaRotToGoal)
{
    NiPoint3A remainingAnimDelta(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);
    NiPoint3A remainingAnimRotDelta(NiPoint3_ZERO, DAT_145c08da4, DAT_145c08da8);

    IMovementControllerRegisterInterface* const reg = pRegisterInterface;
    if (reg) {
        void* const controller = reg->GetController(&IMovementQueryAnimDeltas_TypeString);
        if (controller) {
            static_cast<IAnimDeltaInterface*>(controller)->GetAnimDeltas(
                fClipTime - State.f24, remainingAnimDelta, remainingAnimRotDelta);
        }
    }

    NiPoint3A currentLocation;
    pQuery->GetCurrentLocation(currentLocation);

    arOutDeltaToGoal.x = GoalLocation.x;
    arOutDeltaToGoal.y = GoalLocation.y;
    arOutDeltaToGoal.z = GoalLocation.z;
    arOutDeltaToGoal = arOutDeltaToGoal - currentLocation;
    arOutDeltaToGoal = arOutDeltaToGoal - remainingAnimDelta;

    NiPoint3A currentEuler;
    pQuery->GetCurrentEuler(currentEuler);

    arOutDeltaRotToGoal.x = GoalRotation.x;
    arOutDeltaRotToGoal.y = GoalRotation.y;
    arOutDeltaRotToGoal.z = GoalRotation.z;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - currentEuler;
    arOutDeltaRotToGoal = arOutDeltaRotToGoal - remainingAnimRotDelta;
}
}   // namespace f4m_142550440

// @f4 0x142550550
// AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel,BSTCreateFactoryManager<BSFix   bstcreatefactory.h:124
namespace f4m_142550560 {
// vftables (src: RTTI): AutoRegisterFactory<BSTDerivedCreator<ZeroPitchHandler, IHandlerFunctor<Actor, BSFixedString>>,
// BSTCreateFactoryManager<...>> and AutoRegisterCreator<ZeroPitchHandler, BSTCreateFactoryManager<...>>.
extern const void* const DAT_143035778[];
extern const void* const DAT_143035798[];

struct FixedString142550560 {
    const char* data;
};

struct FactoryManager142550560 {
    void* vftable;       // 00
    char factories[1];   // 08 (map name -> creator)
};
// BSTCreateFactoryManager singleton.
FactoryManager142550560* BSTSingletonImplicit_QInstance();
// Register a creator under a name.
void BSTScatterTableBase_SetAtImpl(void* factories, const FixedString142550560& name, void* const& creator);

// Stand-in for AutoRegisterCreator<ZeroPitchHandler, ...>.
struct AutoRegisterCreator142550560 {
    const void* const* vftable;

    AutoRegisterCreator142550560* AutoRegisterCreator_ctor(const FixedString142550560& name);
};

// src: RTTI - AutoRegisterCreator<ZeroPitchHandler, ...> constructor: register this creator under `name`.
AutoRegisterCreator142550560* AutoRegisterCreator142550560::AutoRegisterCreator_ctor(const FixedString142550560& name)
{
    vftable = DAT_143035778;
    void* self = this;
    BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance()->factories, name, self);
    vftable = DAT_143035798;
    return this;
}
}   // namespace f4m_142550560

// @f4 0x1425505a0
// AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementTweene   bstfactory.h:205
namespace f4m_1425505b0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementTweenerAgentTargetPosAndVel;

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
AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_1425505b0

// @f4 0x1425505f0
// AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>::AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>   movementagent.h:166
namespace f4m_142550600 {
// src: RTTI - vtables of AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>,
// BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>> and AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>
extern void* DAT_143035778;
extern void* DAT_1430357b8;

struct FactoryBase {
    void* field_00;
    void* field_08;
};

// Auto-registering movement-agent creator: only the vtable pointer is touched here.
struct AutoRegisterMovementAgentCreator {
    void* vtable;
};

FactoryBase* BSTSingletonImplicit_QInstance(AutoRegisterMovementAgentCreator* object);
void BSTScatterTableBase_SetAtImpl(void* subobject, void* manager, AutoRegisterMovementAgentCreator** owner);
void MovementAgent_RegisterSaveType(bool flag, void* manager);

// Constructs the creator for MovementTweenerAgentTargetPosAndVel: registers it with the factory manager
// under the factory vtable, then switches to the creator's own vtable and finishes the registration.
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator_ctor(AutoRegisterMovementAgentCreator* object, void* manager, bool flag)
{
    object->vtable = &DAT_143035778;
    AutoRegisterMovementAgentCreator* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_1430357b8;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_142550600

// @f4 0x142550730
// AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142550740 {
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
//   AutoRegisterCreator<MovementTweenerAgentTargetPosAndVel, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142550740

// @f4 0x142550780
// AutoRegisterFactory<BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142550790 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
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
}   // namespace f4m_142550790

// @f4 0x1425507d0
// AutoRegisterMovementAgentCreator<MovementTweenerAgentTargetPosAndVel>::`scalar deleting destructor'
namespace f4m_1425507e0 {
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int32_t DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int32_t* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* storage, bool aligned);

struct MovementAgentCreatorDispatch;
extern const MovementAgentCreatorDispatch DAT_142c69048;

struct MovementAgentCreator {
    const MovementAgentCreatorDispatch* dispatch;
};

MovementAgentCreator* AutoRegisterMovementAgentCreator_scalar_deleting_destructor(MovementAgentCreator* creator, uint32_t deleteFlags)
{
    creator->dispatch = &DAT_142c69048;
    if (deleteFlags & 1) {
        if (DAT_1438cce00 != 2)
            MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
        MemoryManager_Deallocate(&DAT_1438cc980, creator, false);
    }
    return creator;
}
}   // namespace f4m_1425507e0

// @f4 0x142550820
// BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel,MovementAgent>::`scalar deleting destructor'
namespace f4m_142550830 {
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
//   BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementTweenerAgentTargetPosAndVel_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142550830

// @f4 0x142550870
// MovementTweenerAgentTargetPosAndVel::`scalar deleting destructor'
namespace f4m_142550880 {
extern int DAT_1438cce00;
extern unsigned char DAT_1438cc980[];
void MemoryManager_Deallocate(void*, void*, int);
void MemoryManager_UpdateInitState(void*, void*);
void MovementTweenerAgentTargetPosAndVel_dtor(void*, int);

void* MovementTweenerAgentTargetPosAndVel_scalar_deleting_destructor(void* apArg1, int apArg2)
{
    MovementTweenerAgentTargetPosAndVel_dtor(apArg1, apArg2);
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
}   // namespace f4m_142550880

// @f4 0x1425508d0
// BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_1425508e0 {
class MemoryManager {
public:
    void MemoryManager_Deallocate(void* block, bool aligned);  // MemoryManager::Deallocate (public modding-community name)
};

void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementTweenerAgentTargetPosAndVel;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementTweenerAgentTargetPosAndVel_ctor(void* memory);  // MovementTweenerAgentTargetPosAndVel's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementTweenerAgentTargetPosAndVel on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0xa0, 0, false);
    if (memory) {
        return MovementTweenerAgentTargetPosAndVel_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_1425508e0

// @f4 0x142550920
// BSTDerivedCreator<MovementTweenerAgentTargetPosAndVel,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142550930 {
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
}   // namespace f4m_142550930
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142550940
// MovementTweenerAgentTargetPosAndVel::StateData::Init   movementtweeneragenttargetposandvel.h:121
namespace f4m_142550950 {
struct Object;

struct Object
{
	float f0;
	float f4;
	float f8;
	float fc;
	float f10;
	float f14;
	unsigned int u18;
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;

void MovementTweenerAgentTargetPosAndVel_StateData_Init(Object* apThis)
{
	apThis->u18 = 0;
	apThis->f0 = NiPoint3_ZERO;
	apThis->f4 = DAT_145c08da4;
	apThis->f8 = DAT_145c08da8;
	apThis->fc = NiPoint3_ZERO;
	float v0 = DAT_145c08da4;
	apThis->f10 = v0;
	apThis->f14 = DAT_145c08da8;
}
}   // namespace f4m_142550950

// @f4 0x142b3f230
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3f240 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3f240

// @f4 0x142b3f250
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3f260 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3f260

// @f4 0x142b3f390
// `anonymous namespace'::`dynamic initializer for 'bContinueTweeningAfterTweenerEndS''   movementtweeneragenttargetposandvel.cpp:49
namespace f4m_142b3f3a0 {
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
extern Setting DAT_1438ac070;   // INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bContinueTweeningAfterTweenerEndS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bContinueTweeingAfterTweenerEnd:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bContinueTweeingAfterTweenerEnd:Pathfinding" (the key of the setting at DAT_1438ac070)
void InitINISetting_bContinueTweeingAfterTweenerEnd_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438ac070);
    etMemContextS = uiSaved;
    atexit_f(destroy_bContinueTweeningAfterTweenerEndS);
}
}   // namespace f4m_142b3f3a0

// @f4 0x142b3f3f0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3f400 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3f400

// @f4 0x142b3f410
// `anonymous namespace'::`dynamic initializer for 'fMaxTweeningRotSpeedSC''   movementtweeneragenttargetposandvel.cpp:47
namespace f4m_142b3f420 {
extern float TWOPI;
extern float fMaxTweeningRotSpeedSC_f;

void init_fMaxTweeningRotSpeedSC()
{
    fMaxTweeningRotSpeedSC_f = TWOPI;
}
}   // namespace f4m_142b3f420

// @f4 0x142b3f430
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3f440 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3f440

// @f4 0x142b3f450
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3f460 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3f460

// @f4 0x142c03c50
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementTweenerAgentTargetPosAndVel''
namespace f4m_142c03c60 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594f28;

void destroy_autoRegisterMovementTweenerAgentTargetPosAndVel()
{
    DAT_146594f28 = &DAT_142c69048;
}
}   // namespace f4m_142c03c60

// @f4 0x142c03c60
// `anonymous namespace'::`dynamic atexit destructor for 'bContinueTweeningAfterTweenerEndS''
namespace f4m_142c03c70 {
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
extern void* DAT_1438ac070;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bContinueTweeingAfterTweenerEnd:Pathfinding" (the key of the setting at DAT_1438ac070)
void DestroyINISetting_bContinueTweeingAfterTweenerEnd_Pathfinding()
{
	DAT_1438ac070 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ac070));
	Setting_dtor(&DAT_1438ac070);
}
}   // namespace f4m_142c03c70

// @f4 0x142c03ca0
// `MovementTweenerAgentTargetPosAndVel::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03cb0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03cb0
