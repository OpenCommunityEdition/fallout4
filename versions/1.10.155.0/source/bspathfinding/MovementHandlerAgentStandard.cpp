#include "f4_common.h"
#include "MemoryManager.h"
#include "NiPoint3.h"
#include <intrin.h>
#include <stdint.h>
#include <locale>
#include <new>

// @f4 0x142551290
// MovementHandlerAgentStandard::MovementHandlerAgentStandard   movementhandleragentstandard.cpp:74
namespace f4m_1425512a0 {
// src: PC_PDB_2019 0x1425512a0

// The same point aligned to sixteen bytes, which is how StateData holds them.
struct __declspec(align(16)) NiPoint3A
{
    float x, y, z;
};

class IMovementHandlerAgent
{
public:
    virtual void Unused0();
};

class IMovementTweenerAgent
{
public:
    virtual void Unused0();
};

class MovementAgent
{
public:
    MovementAgent();
    virtual void Unused0();
    virtual void Unused1();

    uint64_t m_uiPad08;   // 0x08
    uint64_t m_uiPad10;   // 0x10
};

class IMovementControllerRegisterInterface;

class MovementHandlerAgentStandard : public MovementAgent,
                                     public IMovementHandlerAgent,
                                     public IMovementTweenerAgent
{
public:
    struct __declspec(align(16)) StateData
    {
        void* m_pData0;         // 0x00
        void* m_pData1;         // 0x08
        NiPoint3A m_kPoint0;    // 0x10
        NiPoint3A m_kPoint1;    // 0x20
        NiPoint3A m_kPoint2;    // 0x30
        int m_iState;           // 0x40
        bool m_bFlag;           // 0x44

        void ClearState()
        {
            m_iState = 0;
            m_bFlag = false;
        }
    };

    MovementHandlerAgentStandard();

    StateData State;                                            // 0x30
    IMovementControllerRegisterInterface* pRegisterInterface;    // 0x80
};

extern const NiPoint3 NiPoint3_ZERO;

MovementHandlerAgentStandard::MovementHandlerAgentStandard()
{
    State.m_pData0 = 0;
    State.m_pData1 = 0;

    State.m_kPoint0.x = NiPoint3_ZERO.x;
    State.m_kPoint0.y = NiPoint3_ZERO.y;
    State.m_kPoint0.z = NiPoint3_ZERO.z;

    State.m_kPoint1.x = NiPoint3_ZERO.x;
    State.m_kPoint1.y = NiPoint3_ZERO.y;
    State.m_kPoint1.z = NiPoint3_ZERO.z;

    State.m_kPoint2.x = NiPoint3_ZERO.x;
    State.m_kPoint2.y = NiPoint3_ZERO.y;
    State.m_kPoint2.z = NiPoint3_ZERO.z;

    State.ClearState();
    pRegisterInterface = 0;
}
}   // namespace f4m_1425512a0

// @f4 0x142551360
// MovementHandlerAgentStandard::~MovementHandlerAgentStandard   movementhandleragentstandard.cpp:80
namespace f4m_142551370 {
extern const void* const DAT_1430359c8[];
extern const void* const DAT_143035a40[];
extern const void* const DAT_143035a68[];

struct PipelineStage
{
    const void* const* dispatch;
};

struct MovementHandlerCore
{
    const void* const* dispatch;
    void* owner;
    uint64_t state;
};

void IPipelineStageInterface_dtor(PipelineStage* stage) throw();
void MovementAgent_dtor(MovementHandlerCore* core) throw();

struct MovementHandlerAgentStandard : MovementHandlerCore
{
    PipelineStage updateStage;
    PipelineStage outputStage;

    void MovementHandlerAgentStandard_dtor();
};

void MovementHandlerAgentStandard::MovementHandlerAgentStandard_dtor()
{
    dispatch = DAT_1430359c8;
    updateStage.dispatch = DAT_143035a40;
    outputStage.dispatch = DAT_143035a68;
    IPipelineStageInterface_dtor(&outputStage);
    IPipelineStageInterface_dtor(&updateStage);
    MovementAgent_dtor(this);
}
}   // namespace f4m_142551370

// @f4 0x1425513c0
// MovementHandlerAgentStandard::GetPipelineStageInterface   movementhandleragentstandard.cpp:88
namespace f4m_1425513d0 {
class MovementHandlerAgentStandard;

extern void* IMovementHandlerAgent_StageString;  // an interface id
extern void* IMovementTweenerAgent_StageString;  // an interface id

// src: RTTI (slot 3 of MovementHandlerAgentStandard's vtable); the function's name is not known. Returns the object's interface for the id
// it is asked for: +0x18 for IMovementHandlerAgent_StageString, +0x20 for IMovementTweenerAgent_StageString, otherwise null.
void* MovementHandlerAgentStandard_GetPipelineStageInterface(MovementHandlerAgentStandard* object, void* const* id)
{
    void* key = *id;
    if (key == IMovementHandlerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x18 : 0;
    }
    if (key == IMovementTweenerAgent_StageString) {
        return object ? reinterpret_cast<char*>(object) + 0x20 : 0;
    }
    return 0;
}
}   // namespace f4m_1425513d0

// @f4 0x142551400
// MovementHandlerAgentStandard::GetAgentType   movementhandleragentstandard.cpp:100
namespace f4m_142551410 {
extern int DAT_146594fa0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentStandard_GetAgentType()
{
    if ((DAT_146594fa0 & 1) == 0)
    {
        DAT_146594fa0 = DAT_146594fa0 | 1;
        BSFixedString_ctor(typeString_f, "Standard Handler Agent");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142551410

// @f4 0x142551460
// MovementHandlerAgentStandard::QClassAgentType   movementhandleragentstandard.cpp:108
namespace f4m_142551470 {
extern int DAT_146594fa0;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString();

void* MovementHandlerAgentStandard_QClassAgentType()
{
    if ((DAT_146594fa0 & 1) == 0)
    {
        DAT_146594fa0 = DAT_146594fa0 | 1;
        BSFixedString_ctor(typeString_f, "Standard Handler Agent");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return typeString_f;
}
}   // namespace f4m_142551470

// @f4 0x1425514c0
// MovementHandlerAgentStandard::GetAgentSaveType   movementhandleragentstandard.cpp:117
namespace f4m_1425514d0 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStandard_GetAgentSaveType() { return 22; }
}   // namespace f4m_1425514d0

// @f4 0x1425514d0
// MovementHandlerAgentStandard::QClassAgentSaveType   movementhandleragentstandard.cpp:125
namespace f4m_1425514e0 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStandard_QClassAgentSaveType() { return 22; }
}   // namespace f4m_1425514e0

// @f4 0x1425514e0
// MovementHandlerAgentStandard::GetHandlerAgentType   movementhandleragentstandard.cpp:134
namespace f4m_1425514f0 {
// The primary base: the first 0x18 bytes.
struct Primary_1425514f0
{
    virtual void unk00();
    virtual void Run(); // slot 1

    uint8_t unk08[0x10];
};

// The secondary base whose interface forwards to the primary.
struct Interface_1425514f0
{
    virtual void Forward();
};

struct Owner_1425514f0 : Primary_1425514f0, Interface_1425514f0
{
    virtual void Forward();
};

// Forwards the call to the primary base's Run.
void Owner_1425514f0::Forward()
{
    Run();
}
}   // namespace f4m_1425514f0

// @f4 0x142551500
// MovementHandlerAgentStandard::GetTweenerAgentType   movementhandleragentstandard.cpp:143
namespace f4m_142551510 {
struct BSTArray_142551510
{
    void* vftable; 
    uint64_t unk08; 
    uint64_t unk10; 
    uint64_t unk18; 
    uint64_t unk20; 
};

void MovementHandlerAgentStandard_GetTweenerAgentType(BSTArray_142551510* self)
{
    BSTArray_142551510* other = (BSTArray_142551510*)((uint8_t*)self - 0x20);
    ((void (**)(BSTArray_142551510*))other->vftable)[1](other);
}
}   // namespace f4m_142551510

// @f4 0x142551520
// MovementHandlerAgentStandard::RegisterWithController   movementhandleragentstandard.cpp:152
namespace f4m_142551530 {
struct Obj {
    char m_pad_0x0[0x80];
    void* m_value;
};

void MovementHandlerAgentStandard_RegisterWithController(Obj* self, void* v) { self->m_value = v; }
}   // namespace f4m_142551530

// @f4 0x142551530
// MovementHandlerAgentStandard::UnregisterWithController   movementhandleragentstandard.cpp:159
namespace f4m_142551540 {
struct FUN_140c97d00_Target
{
    uint64_t unk_field_1;
    uint64_t unk_field_2;
    uint64_t unk_field_3;
    uint64_t unk_field_4;
    uint64_t unk_field_5;
    uint64_t unk_field_6;
    uint64_t unk_field_7;
    uint64_t unk_field_8;
    uint64_t unk_field_9;
    uint64_t unk_field_10;
    uint64_t unk_field_11;
    uint64_t unk_field_12;
    uint64_t unk_field_13;
    uint64_t unk_field_14;
    uint64_t unk_field_15;
    uint64_t unk_field_16;
    uint64_t unk80;
};

extern "C" void MovementHandlerAgentStandard_UnregisterWithController(FUN_140c97d00_Target* self)
{
    if (self->unk80 != 0)
    {
        self->unk80 = 0;
    }
}
}   // namespace f4m_142551540

// @f4 0x142551550
// MovementHandlerAgentStandard::Init   movementhandleragentstandard.cpp:266
namespace f4m_142551560 {
extern char IMovementSelectIdle_TypeString;

class MovementUpdateSource
{
public:
    virtual ~MovementUpdateSource();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void GetActive(bool* active);
};

class MovementGraphInterface
{
public:
    virtual ~MovementGraphInterface();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void Activate();
    virtual bool IsReady();
};

class MovementInterfaceProvider
{
public:
    virtual ~MovementInterfaceProvider();
    virtual void V01();
    virtual void V02();
    virtual MovementGraphInterface* QueryInterface(const void* id);
};

class MovementController
{
public:
    virtual ~MovementController();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual float GetSpeed();
    virtual void V06();
    virtual void V07();
    virtual void Apply(void* data);
};

class MovementHandlerAgentStandard
{
public:
    const void* const* vtable;
    void* unk08;
    MovementController* controller;
    void* unk18;
    void* unk20;
    void* unk28;
    void* unk30;
    void* unk38;
    void* unk40;
    void* unk48;
    void* unk50;
    void* unk58;
    void* unk60;
    void* unk68;
    int state;
    bool unk74;
    void* unk78;
    MovementInterfaceProvider* provider;

    void MovementHandlerAgentStandard_Init(MovementUpdateSource* source);
};

void MovementHandlerAgentStandard::MovementHandlerAgentStandard_Init(MovementUpdateSource* source)
{
    bool active = true;
    source->GetActive(&active);
    if (state == 2 || state == 3) {
        MovementGraphInterface* graph;
        if (provider && (graph = provider->QueryInterface(&IMovementSelectIdle_TypeString)) != 0) {
            if (state == 3 && !graph->IsReady())
                state = 2;
            if (state == 2 && active)
                graph->Activate();
        } else {
            state = 0;
        }
    } else if (state == 8 && active) {
        state = 0;
    } else if (state == 5) {
        state = 4;
    }
    unk74 = false;
    if (controller->GetSpeed() >= 5.0f)
        controller->Apply(&unk60);
}
}   // namespace f4m_142551560

// @f4 0x1425526a0
// MovementHandlerAgentStandard::UpdateLargeDelta   movementhandleragentstandard.cpp:597
namespace f4m_1425526b0 {
class MovementHandlerAgentStandard;

// src: RTTI (slot 3 of MovementHandlerAgentStandard's vtable); the function's name is not known. It does nothing (an empty virtual function).
void MovementHandlerAgentStandard_UpdateLargeDelta(MovementHandlerAgentStandard* object)
{
}
}   // namespace f4m_1425526b0

// @f4 0x1425526b0
// MovementHandlerAgentStandard::Update   movementhandleragentstandard.cpp:606
namespace f4m_1425526c0 {
class MovementHandlerAgentStandard;

extern const float NiPoint3_ZERO[3];  // the zero point

// src: RTTI (slot 2 of MovementHandlerAgentStandard's vtable); the function's name is not known. Writes the zero point
// and the handler's point at +0x20 into the output.
void MovementHandlerAgentStandard_Update(MovementHandlerAgentStandard* object, void* unused, float* out)
{
    const uint32_t* point = reinterpret_cast<const uint32_t*>(reinterpret_cast<const char*>(object) + 0x20);
    uint32_t* target = reinterpret_cast<uint32_t*>(out + 3);
    target[0] = point[0];
    target[1] = point[1];
    target[2] = point[2];
    out[0] = NiPoint3_ZERO[0];
    out[1] = NiPoint3_ZERO[1];
    out[2] = NiPoint3_ZERO[2];
}
}   // namespace f4m_1425526c0

// @f4 0x142552700
// MovementHandlerAgentStandard::SaveGame   movementhandleragentstandard.cpp:614
namespace f4m_142552710 {
// src: reasoned layout from this function: the save stream's virtual writers (slot 1 a float, 4 a 32-bit value, 10 a
// bool)
class HandlerAgentSaveStream {
public:
    virtual void v00();
    virtual void WriteFloat(float value);
    virtual void v02();
    virtual void v03();
    virtual void WriteUInt32(uint32_t value);
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void WriteBool(bool value);
};

// src: RTTI (.?AVMovementHandlerAgentStandard@@); fields from this function
struct MovementHandlerAgentStandardView {
    uint8_t unk00[0x30];
    uint8_t unk30[0x10];   // 30
    float unk40;           // 40
    float unk44;           // 44
    float unk48;           // 48
    uint8_t unk4C[4];
    float unk50;           // 50
    float unk54;           // 54
    float unk58;           // 58
    uint8_t unk5C[4];
    float unk60;           // 60
    float unk64;           // 64
    float unk68;           // 68
    uint8_t unk6C[4];
    uint32_t unk70;        // 70
    bool unk74;            // 74
};

void MovementLargeDelta_IdleSelectionData_SaveGame(void* value, HandlerAgentSaveStream* stream);   // saves the member at +0x30

// src: RTTI (slot 11 of MovementHandlerAgentStandard's vtable); the function's name is not known. Saves the member at
// +0x30, two points (+0x40 and +0x50), the value at +0x70, a third point (+0x60) and the flag at +0x74.
void MovementHandlerAgentStandard_SaveGame(MovementHandlerAgentStandardView* agent, HandlerAgentSaveStream* stream)
{
    MovementLargeDelta_IdleSelectionData_SaveGame(agent->unk30, stream);
    stream->WriteFloat(agent->unk40);
    stream->WriteFloat(agent->unk44);
    stream->WriteFloat(agent->unk48);
    stream->WriteFloat(agent->unk50);
    stream->WriteFloat(agent->unk54);
    stream->WriteFloat(agent->unk58);
    stream->WriteUInt32(agent->unk70);
    stream->WriteFloat(agent->unk60);
    stream->WriteFloat(agent->unk64);
    stream->WriteFloat(agent->unk68);
    stream->WriteBool(agent->unk74);
}
}   // namespace f4m_142552710

// @f4 0x1425527d0
// MovementHandlerAgentStandard::LoadGame   movementhandleragentstandard.cpp:626
namespace f4m_1425527e0 {
class BSPathingStreamRead {
public:
    virtual ~BSPathingStreamRead();
    virtual bool ReadFloat(float&);
    virtual bool ReadDouble(double&);
    virtual bool ReadInt(int&);
    virtual bool ReadUInt(unsigned int&);
    virtual bool ReadShort(short&);
    virtual bool ReadUShort(unsigned short&);
    virtual bool ReadChar(char&);
    virtual bool ReadByte(unsigned char&);
    virtual bool ReadString(char*&);
    virtual bool ReadBool(bool&);
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual unsigned int GetVersion() const;
};

class __declspec(align(16)) NiPoint3A : public NiPoint3 {};

namespace MovementLargeDelta {
struct IdleSelectionData {
    void LoadGame(BSPathingStreamRead& stream);
    unsigned int selection[4];
};
}

static inline bool ReadPoint(BSPathingStreamRead& stream, NiPoint3& point)
{
    bool read = stream.ReadFloat(point.x);
    read &= stream.ReadFloat(point.y);
    read &= stream.ReadFloat(point.z);
    return read;
}

class MovementHandlerAgentStandard {
public:
    virtual void LoadGame(BSPathingStreamRead& stream);

private:
    enum State {
        kIdle = 0,
        kEnteringIdle = 1,
        kMoving = 6,
        kEnteringMovement = 7
    };

    unsigned char agentData[0x28];
    MovementLargeDelta::IdleSelectionData idleSelection;
    NiPoint3A lastPositionDelta;
    NiPoint3A lastRotationDelta;
    NiPoint3A lastRequestedVelocity;
    State currentState;
    bool useRequestedMovement;
};

// src: PC_PDB_2019 0x1425527e0
void MovementHandlerAgentStandard::LoadGame(BSPathingStreamRead& stream)
{
    idleSelection.LoadGame(stream);
    ReadPoint(stream, lastPositionDelta);
    ReadPoint(stream, lastRotationDelta);

    unsigned int state;
    stream.ReadUInt(state);
    currentState = static_cast<State>(state);

    ReadPoint(stream, lastRequestedVelocity);
    if (stream.GetVersion() >= 9)
        stream.ReadBool(useRequestedMovement);
    else
        useRequestedMovement = false;

    if (currentState == kEnteringIdle)
        currentState = kIdle;
    else if (currentState == kEnteringMovement)
        currentState = kMoving;
}
}   // namespace f4m_1425527e0

// @f4 0x142552ed0
// MovementHandlerAgentStandard::UpdateLastFrameMovementDataBasedOnRequestedAnimation   movementhandleragentstandard.cpp:789
namespace f4m_142552ee0 {
extern const NiPoint3 NiPoint3_ZERO; // NiPoint3::ZERO

class NiPoint3A : public NiPoint3
{
public:
    float w;
    NiPoint3A& operator=(const NiPoint3& p) { x = p.x; y = p.y; z = p.z; return *this; }
};

class IMovementState
{
public:
    float DenormalizeSpeed(float afSpeed) const;
};

class MovementHandlerAgentStandard
{
public:
    char pad00[0x10];
    IMovementState* pMovementState; // +0x10
    char pad18[0x20];
    int iSpeedType;                 // +0x38
    unsigned int uiRotationType;    // +0x3c
private:
    void UpdateLastFrameMovementDataBasedOnRequestedAnimation(float& arLastFrameMovementSpeed, NiPoint3A& arLastFrameMovementAngle, NiPoint3A& arLastFrameAngularVelocity) const;
};

void MovementHandlerAgentStandard::UpdateLastFrameMovementDataBasedOnRequestedAnimation(float& arLastFrameMovementSpeed, NiPoint3A& arLastFrameMovementAngle, NiPoint3A& arLastFrameAngularVelocity) const
{
    int iType = iSpeedType;
    if (iType == 0)
    {
        arLastFrameMovementSpeed = 0.0f;
    }
    else if (5.0f > arLastFrameMovementSpeed)
    {
        arLastFrameMovementSpeed = pMovementState->DenormalizeSpeed(iType == 2 ? 2.0f : 1.0f);
    }
    unsigned int uiRot = uiRotationType;
    if ((uiRot & ~5u) == 0 && uiRot != 1)
        arLastFrameMovementAngle = NiPoint3_ZERO;
    arLastFrameAngularVelocity = NiPoint3_ZERO;
}
}   // namespace f4m_142552ee0

// @f4 0x142553ab0
// BSPathingStreamRead::ReadEnum<enum MovementHandlerAgentStandard::STATE>   bspathingstream.h:142
namespace f4m_142553ac0 {
// An object; slot 4 writes a 32-bit value and returns a status.
struct Source142553ac0 {
    virtual void Slot0();
    virtual void Slot1();
    virtual void Slot2();
    virtual void Slot3();
    virtual void* GetValue(uint32_t* value);
};

// Read the source's value into `*value` (through a local) and pass its status back.
void* BSPathingStreamRead_ReadEnum(Source142553ac0* source, uint32_t* value)
{
    uint32_t result;
    void* status = source->GetValue(&result);
    *value = result;
    return status;
}
}   // namespace f4m_142553ac0

// @f4 0x142553ae0
// AutoRegisterCreator<MovementHandlerAgentStandard,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentStandard,BSTCreateFactoryManager<BSFixedString,Movem   bstcreatefactory.h:124
namespace f4m_142553af0 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStandard;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142553af0

// @f4 0x142553b30
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentS   bstfactory.h:205
namespace f4m_142553b40 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStandard;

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
AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterFactory(BSFixedString& key)
{
    IBSTCreator<MovementAgent>* creator = this;
    BSTSingletonImplicit_QInstance()->creators.BSTScatterTableBase_SetAtImpl(key, creator);
}
}   // namespace f4m_142553b40

// @f4 0x142553b80
// AutoRegisterMovementAgentCreator<MovementHandlerAgentStandard>::AutoRegisterMovementAgentCreator<MovementHandlerAgentStandard>   movementagent.h:166
namespace f4m_142553b90 {
// Vtables stored into the object during construction.
extern void* DAT_143035aa8;
extern void* DAT_143035ae8;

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
    object->vtable = &DAT_143035aa8;
    CreatorObject* self = object;
    FactoryBase* base = BSTSingletonImplicit_QInstance(object);
    BSTScatterTableBase_SetAtImpl(&base->field_08, manager, &self);
    object->vtable = &DAT_143035ae8;
    MovementAgent_RegisterSaveType(flag, manager);
    return object;
}
}   // namespace f4m_142553b90

// @f4 0x142553d20
// AutoRegisterCreator<MovementHandlerAgentStandard,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142553d30 {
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
//   AutoRegisterCreator<MovementHandlerAgentStandard, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentStandard_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142553d30

// @f4 0x142553d70
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStandard,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142553d80 {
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
}   // namespace f4m_142553d80

// @f4 0x142553dc0
// AutoRegisterMovementAgentCreator<MovementHandlerAgentStandard>::`scalar deleting destructor'
namespace f4m_142553dd0 {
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
}   // namespace f4m_142553dd0

// @f4 0x142553e10
// BSTDerivedCreator<MovementHandlerAgentStandard,MovementAgent>::`scalar deleting destructor'
namespace f4m_142553e20 {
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
//   BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentStandard_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142553e20

// @f4 0x142553e60
// MovementHandlerAgentStandard::`scalar deleting destructor'
namespace f4m_142553e70 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    void* m0; // +0x0
};

extern int DAT_1438cce00;
extern unsigned char DAT_1430359c8[];
extern unsigned char DAT_143035a40[];
extern unsigned char DAT_143035a68[];
extern unsigned char DAT_1438cc980[];
void* MemoryManager_Deallocate(void*, void*, int);
void* MemoryManager_UpdateInitState(void*, void*);
void* MovementAgent_dtor(void*);
void* IPipelineStageInterface_dtor(void*);

void* MovementHandlerAgentStandard_scalar_deleting_destructor(Object* apArg1, int apArg2)
{
    apArg1->m0 = DAT_1430359c8;
    apArg1->m18 = DAT_143035a40;
    Object2* sub = (Object2*)&apArg1->m20;
    sub->m0 = DAT_143035a68;
    IPipelineStageInterface_dtor(sub);
    IPipelineStageInterface_dtor(&apArg1->m18);
    MovementAgent_dtor(apArg1);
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
}   // namespace f4m_142553e70

// @f4 0x142553f00
// BSTDerivedCreator<MovementHandlerAgentStandard,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142553f10 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentStandard;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementHandlerAgentStandard_ctor(void* memory);  // MovementHandlerAgentStandard's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementHandlerAgentStandard on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementHandlerAgentStandard, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x90, 0, false);
    if (memory) {
        return MovementHandlerAgentStandard_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_142553f10

// @f4 0x142554050
// BSTDerivedCreator<MovementHandlerAgentStandard,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142554060 {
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
}   // namespace f4m_142554060
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142554070
// MovementHandlerUpdateDataSmallDelta::GetDataForActionOrGoal   movementhandlerupdatedata.h:160
namespace f4m_142554080 {
struct Object
{
    uint8_t unknown000[0xac];
    uint8_t flag0ac;
    uint8_t unknown0ad[3];
    uint32_t value0b0;
    uint32_t value0b4;
    uint8_t unknown0b8;
    uint8_t flag0b9;
    uint8_t unknown0ba[2];
    uint32_t value0bc;
    uint32_t value0c0;
};

bool MovementHandlerUpdateDataSmallDelta_GetDataForActionOrGoal(Object* object, uint32_t* first, uint32_t* second)
{
    bool result;
    if (object->flag0b9)
    {
        uint32_t value = object->value0c0;
        result = true;
        *first = value;
        *second = object->value0bc;
    }
    else if (object->flag0ac)
    {
        *first = object->value0b4;
        *second = object->value0b0;
        result = true;
    }
    else
        result = false;
    return result;
}
}   // namespace f4m_142554080

// @f4 0x142b3f630
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3f640 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3f640

// @f4 0x142b3f650
// `dynamic initializer for 'DEG_180''   bscoremath.h:56
namespace f4m_142b3f660 {
extern float DEG_1_f;
extern float DAT_142c54434;
extern float DEG_180_f;

void init_DEG_180()
{
	DEG_180_f = DAT_142c54434 * DEG_1_f;
}
}   // namespace f4m_142b3f660

// @f4 0x142b3f670
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3f680 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3f680

// @f4 0x142b3f690
// `dynamic initializer for 'DEG_90''   bscoremath.h:52
namespace f4m_142b3f6a0 {
extern float DEG_1_f;
extern float DAT_142c4cd98;
extern float DEG_90_f;

void init_DEG_90()
{
	DEG_90_f = DAT_142c4cd98 * DEG_1_f;
}
}   // namespace f4m_142b3f6a0

// @f4 0x142b3f7d0
// `anonymous namespace'::`dynamic initializer for 'bAttemptMovementTransitionAnimationsS''   movementhandleragentstandard.cpp:65
namespace f4m_142b3f7e0 {
extern __declspec(thread) int32_t etMemContextS;
struct RegistryEntry;
extern RegistryEntry DAT_1438ac658;

struct Registry
{
    virtual void Clear() = 0;
    virtual void Register(RegistryEntry* entry) = 0;
};
extern Registry* SettingT_pCollection;

void SettingT_InitCollection();
void destroy_bAttemptMovementTransitionAnimationsS();
int atexit_f(void (*cleanup)());

struct AllocationContextScope
{
    int32_t previous;

    void Enter(int32_t context)
    {
        previous = etMemContextS;
        etMemContextS = context;
    }
    void Leave() { etMemContextS = previous; }
};

int init_bAttemptMovementTransitionAnimationsS()
{
    AllocationContextScope context;
    context.Enter(0x63);
    SettingT_InitCollection();
    SettingT_pCollection->Register(&DAT_1438ac658);
    context.Leave();
    return atexit_f(destroy_bAttemptMovementTransitionAnimationsS);
}
}   // namespace f4m_142b3f7e0

// @f4 0x142b3f830
// `anonymous namespace'::`dynamic initializer for 'bAttemptTurnToRunAnimationsS''   movementhandleragentstandard.cpp:64
namespace f4m_142b3f840 {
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
extern Setting DAT_1438ac640;   // INISetting "bAttemptTurnToRunAnimations:Pathfinding"
void SettingT_InitCollection();   // creates the INISettingCollection singleton on first use
void destroy_bAttemptTurnToRunAnimationsS();   // the setting's atexit destructor
int atexit_f(void (*apFunc)());   // atexit

// Dynamic initializer of the INISetting "bAttemptTurnToRunAnimations:Pathfinding": registers it with the INISettingCollection.
// src: STRING "bAttemptTurnToRunAnimations:Pathfinding" (the key of the setting at DAT_1438ac640)
void InitINISetting_bAttemptTurnToRunAnimations_Pathfinding()
{
    unsigned int uiSaved = etMemContextS;
    etMemContextS = 0x63;
    SettingT_InitCollection();
    SettingT_pCollection->Add(&DAT_1438ac640);
    etMemContextS = uiSaved;
    atexit_f(destroy_bAttemptTurnToRunAnimationsS);
}
}   // namespace f4m_142b3f840

// @f4 0x142b3f890
// `anonymous namespace'::`dynamic initializer for 'bTweenToFullRotationSpeedS''   movementhandleragentstandard.cpp:63
namespace f4m_142b3f8a0 {
// dynamic initializer for 'bTweenToFullRotationSpeedS'  // src: PDB 1.10.155

extern unsigned tls_index;                        // _tls_index
extern unsigned __int64 SettingT_pCollection;                // INISettingCollection instance
extern unsigned char DAT_1438ac628[];                 // bTweenToFullRotationSpeedS setting
extern "C" __declspec(thread) int etMemContextS;      // dynamic-initialization guard

void SettingT_InitCollection();                    // initialize the INI settings collection
__int64 atexit_f(__int64);          // register an atexit callback
void destroy_bTweenToFullRotationSpeedS();                    // atexit destructor for the setting

typedef void (*AddSettingFn)(void* collection, void* setting);

__int64 init_bTweenToFullRotationSpeedS()
{
    int savedGuard = etMemContextS;
    etMemContextS = 99;

    SettingT_InitCollection();

    void* collection = (void*)SettingT_pCollection;
    AddSettingFn* vtable = *(AddSettingFn**)collection;
    vtable[1](collection, DAT_1438ac628);

    etMemContextS = savedGuard;

    return atexit_f((__int64)destroy_bTweenToFullRotationSpeedS);
}
}   // namespace f4m_142b3f8a0

// @f4 0x142b3f9d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3f9e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3f9e0

// @f4 0x142b3fa60
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3fa70 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3fa70

// @f4 0x142b3fa80
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3fa90 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3fa90

// @f4 0x142c03cd0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentStandard''
namespace f4m_142c03ce0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594f88;

void destroy_autoRegisterMovementHandlerAgentStandard()
{
    DAT_146594f88 = &DAT_142c69048;
}
}   // namespace f4m_142c03ce0

// @f4 0x142c03ce0
// `anonymous namespace'::`dynamic atexit destructor for 'bAttemptMovementTransitionAnimationsS''
namespace f4m_142c03cf0 {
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
extern void* DAT_1438ac658;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAttemptMovementTransitionAnimations:Pathfinding" (the key of the setting at DAT_1438ac658)
void DestroyINISetting_bAttemptMovementTransitionAnimations_Pathfinding()
{
	DAT_1438ac658 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ac658));
	Setting_dtor(&DAT_1438ac658);
}
}   // namespace f4m_142c03cf0

// @f4 0x142c03d20
// `anonymous namespace'::`dynamic atexit destructor for 'bAttemptTurnToRunAnimationsS''
namespace f4m_142c03d30 {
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
extern void* DAT_1438ac640;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bAttemptTurnToRunAnimations:Pathfinding" (the key of the setting at DAT_1438ac640)
void DestroyINISetting_bAttemptTurnToRunAnimations_Pathfinding()
{
	DAT_1438ac640 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ac640));
	Setting_dtor(&DAT_1438ac640);
}
}   // namespace f4m_142c03d30

// @f4 0x142c03d60
// `anonymous namespace'::`dynamic atexit destructor for 'bTweenToFullRotationSpeedS''
namespace f4m_142c03d70 {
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
extern void* DAT_1438ac628;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "bTweenToFullRotationSpeed:Pathfinding" (the key of the setting at DAT_1438ac628)
void DestroyINISetting_bTweenToFullRotationSpeed_Pathfinding()
{
	DAT_1438ac628 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ac628));
	Setting_dtor(&DAT_1438ac628);
}
}   // namespace f4m_142c03d70

// @f4 0x142c03da0
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxAngleDeltaToTurnInPlaceS''
namespace f4m_142c03db0 {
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
extern void* DAT_1438ac5e0;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAngleDeltaToTurnInPlace:Pathfinding" (the key of the setting at DAT_1438ac5e0)
void DestroyINISetting_fMaxAngleDeltaToTurnInPlace_Pathfinding()
{
	DAT_1438ac5e0 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ac5e0));
	Setting_dtor(&DAT_1438ac5e0);
}
}   // namespace f4m_142c03db0

// @f4 0x142c03de0
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxAngleToConsiderFacingAndDirectionAlignedS''
namespace f4m_142c03df0 {
// Dynamic atexit destructor for the INISettingCollection setting
// fMaxAngleToConsiderFacingAndDirectionAlignedS. // src: PDB 1.10.155
extern const unsigned char DAT_142c4a930[]; // SettingT vftable
extern unsigned __int64 DAT_1438ac5f8;      // setting object (vftable slot)
extern unsigned __int64 SettingT_pCollection;      // pointer to the settings collection

extern void SettingT_InitCollection();                       // InitCollection
extern void Setting_dtor(unsigned __int64* setting); // Setting::~Setting

struct SettingsCollectionVtable {
    void* reserved0;
    void* reserved8;
    void (*Remove)(void* collection, unsigned __int64* setting);
};

struct SettingsCollection {
    SettingsCollectionVtable* vftable;
};

void destroy_fMaxAngleToConsiderFacingAndDirectionAlignedS()
{
    DAT_1438ac5f8 = reinterpret_cast<unsigned __int64>(&DAT_142c4a930);
    SettingT_InitCollection();
    SettingsCollection* collection = reinterpret_cast<SettingsCollection*>(SettingT_pCollection);
    collection->vftable->Remove(collection, &DAT_1438ac5f8);
    Setting_dtor(&DAT_1438ac5f8);
}
}   // namespace f4m_142c03df0

// @f4 0x142c03e20
// `anonymous namespace'::`dynamic atexit destructor for 'fMaxAngleToCrossBlendS''
namespace f4m_142c03e30 {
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
extern void* DAT_1438ac610;
extern unsigned char DAT_142c4a930[];
void SettingT_InitCollection();
void Setting_dtor(void* apSetting);

// src: STRING "fMaxAngleToCrossBlend:Pathfinding" (the key of the setting at DAT_1438ac610)
void DestroyINISetting_fMaxAngleToCrossBlend_Pathfinding()
{
	DAT_1438ac610 = DAT_142c4a930;
	SettingT_InitCollection();
	SettingT_pCollection->Remove(reinterpret_cast<Setting*>(&DAT_1438ac610));
	Setting_dtor(&DAT_1438ac610);
}
}   // namespace f4m_142c03e30

// @f4 0x142c03e60
// `MovementHandlerAgentStandard::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03e70 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03e70
