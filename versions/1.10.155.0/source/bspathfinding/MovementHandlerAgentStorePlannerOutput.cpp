#include "f4_common.h"
#include "NiPoint3.h"
#include <xmmintrin.h>
#include "MemoryManager.h"
#include <locale>
#include <new>
#include <intrin.h>

// @f4 0x1425509a0
// MovementHandlerAgentStorePlannerOutput::MovementHandlerAgentStorePlannerOutput   movementhandleragentstoreplanneroutput.cpp:26
namespace f4m_1425509b0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
    void* m20; // +0x20
    uint8_t pad28[0x8];
    float m30; // +0x30
    float m34; // +0x34
    float m38; // +0x38
    uint8_t pad3c[0x4];
    int m40; // +0x40
    uint8_t pad44[0xc];
    float m50; // +0x50
    float m54; // +0x54
    float m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
};

extern float NiPoint3_ZERO;
extern float DAT_145c08da4;
extern float DAT_145c08da8;
extern unsigned char DAT_143035838[];
extern unsigned char DAT_1430358b0[];
extern unsigned char DAT_1430358d8[];
void MovementHandlerAgent_ctor(void*);

void* MovementHandlerAgentStorePlannerOutput_ctor(Object* apArg1)
{
    MovementHandlerAgent_ctor(apArg1);
    apArg1->m0 = DAT_143035838;
    apArg1->m18 = DAT_1430358b0;
    apArg1->m20 = DAT_1430358d8;
    apArg1->m30 = NiPoint3_ZERO;
    apArg1->m34 = DAT_145c08da4;
    apArg1->m38 = DAT_145c08da8;
    (&apArg1->m40)[0] = 0;
    apArg1->m50 = NiPoint3_ZERO;
    apArg1->m54 = DAT_145c08da4;
    (&apArg1->m58)[0] = DAT_145c08da8;
    apArg1->m60 = 0;
    return apArg1;
}
}   // namespace f4m_1425509b0

// @f4 0x142550a40
// MovementHandlerAgentStorePlannerOutput::QClassAgentType   movementhandleragentstoreplanneroutput.cpp:41
namespace f4m_142550a50 {
// Interned engine string (BSFixedString: one pointer into the string pool).
struct FixedString
{
    const char* data;
};

extern uint32_t DAT_146594f68;
extern FixedString typeString_f;

void BSFixedString_ctor(FixedString* string, const char* text);
int atexit_f(void (*function)());
void QClassAgentType_2_destroy_typeString();

// The "Store Planner Output" name, built on first use and released at exit.
const FixedString* MovementHandlerAgentStorePlannerOutput_QClassAgentType()
{
    if (!(DAT_146594f68 & 1))
    {
        DAT_146594f68 |= 1;
        BSFixedString_ctor(&typeString_f, "Store Planner Output");
        atexit_f(QClassAgentType_2_destroy_typeString);
    }
    return &typeString_f;
}
}   // namespace f4m_142550a50

// @f4 0x142550ab0
// MovementHandlerAgentStorePlannerOutput::GetAgentType   movementhandleragentstoreplanneroutput.cpp:33
namespace f4m_142550ac0 {
extern int DAT_146594f68;
extern unsigned char typeString_f[];
void BSFixedString_ctor(void*, const char*);
void atexit_f(void (*)());
void QClassAgentType_2_destroy_typeString_2();

void* MovementHandlerAgentStorePlannerOutput_GetAgentType()
{
    if ((DAT_146594f68 & 1) == 0)
    {
        DAT_146594f68 = DAT_146594f68 | 1;
        BSFixedString_ctor(typeString_f, "Store Planner Output");
        atexit_f(QClassAgentType_2_destroy_typeString_2);
    }
    return typeString_f;
}
}   // namespace f4m_142550ac0

// @f4 0x142550b10
// MovementHandlerAgentStorePlannerOutput::GetAgentSaveType   movementhandleragentstoreplanneroutput.cpp:50
namespace f4m_142550b20 {
// Returns a fixed byte-sized constant.
unsigned char MovementHandlerAgentStorePlannerOutput_GetAgentSaveType() { return 21; }
}   // namespace f4m_142550b20

// @f4 0x142550b20
// MovementHandlerAgentStorePlannerOutput::RegisterWithController   movementhandleragentstoreplanneroutput.cpp:66
namespace f4m_142550b30 {
class MovementHandlerAgentStorePlannerOutput;

extern const void* IMovementQueryDesiredDeltas_TypeString;  // an interface id

struct Registry_142550b30 {
    virtual void Unused0();
    virtual void Find(const void* const* id, void* result);
};

// src: RTTI (slot 4 of MovementHandlerAgentStorePlannerOutput's vtable); the function's name is not known. Keeps the registry it is given at +0x60 and
// asks it (its second virtual function) for the interface IMovementQueryDesiredDeltas_TypeString, stored at +0x20.
void MovementHandlerAgentStorePlannerOutput_RegisterWithController(MovementHandlerAgentStorePlannerOutput* object, Registry_142550b30* registry)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<Registry_142550b30**>(bytes + 0x60) = registry;
    registry->Find(&IMovementQueryDesiredDeltas_TypeString, bytes + 0x20);
}
}   // namespace f4m_142550b30

// @f4 0x142550b50
// MovementHandlerAgentStorePlannerOutput::UnregisterWithController   movementhandleragentstoreplanneroutput.cpp:79
namespace f4m_142550b60 {
class MovementHandlerAgentStorePlannerOutput;

extern const void* IMovementQueryDesiredDeltas_TypeString;

struct Registry_142550b60 {
    virtual void Unused0();
    virtual void Unused1();
    virtual void Unused2();
    virtual void Unused3();
    virtual void Remove(const void* const* id);
};

// src: RTTI (slot 10 of MovementHandlerAgentStorePlannerOutput's vtable); the function's name is not known. Withdraws the interface IMovementQueryDesiredDeltas_TypeString from the
// registry kept at +0x60 (its fifth virtual function) and forgets the registry.
void MovementHandlerAgentStorePlannerOutput_UnregisterWithController(MovementHandlerAgentStorePlannerOutput* object)
{
    Registry_142550b60*& registry = *reinterpret_cast<Registry_142550b60**>(reinterpret_cast<char*>(object) + 0x60);
    if (registry) {
        registry->Remove(&IMovementQueryDesiredDeltas_TypeString);
        registry = 0;
    }
}
}   // namespace f4m_142550b60

// @f4 0x142550b90
// MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta   movementhandleragentstoreplanneroutput.cpp:94
namespace f4m_142550ba0 {
// MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta  // src: PC_PDB_2019 0x142550ba0


// Private stand-ins until include/ has these types: names and layouts from the PDB (src: PDB 1.10.155).
// src: PDB 1.10.155 (members, the copy constructor and assignment it declares, operator-)
class NiPoint3
{
public:
    NiPoint3() {}
    NiPoint3(float fX, float fY, float fZ) : x(fX), y(fY), z(fZ) {}
    NiPoint3(const NiPoint3& arOther) : x(arOther.x), y(arOther.y), z(arOther.z) {}

    NiPoint3& operator=(const NiPoint3& arOther)
    {
        x = arOther.x;
        y = arOther.y;
        z = arOther.z;
        return *this;
    }

    NiPoint3 operator-(const NiPoint3& pt) const { return NiPoint3(x - pt.x, y - pt.y, z - pt.z); }

    float x;
    float y;
    float z;
};

// src: PDB 1.10.155 (constructors, the conversion to __m128, operator-, operator=)
class __declspec(align(16)) NiPoint3A : public NiPoint3
{
public:
    NiPoint3A(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
    }
    NiPoint3A(const __m128& aRhs) { _mm_store_ps(&x, aRhs); }

    operator __m128() const { return _mm_load_ps(&x); }
    NiPoint3A operator-(const NiPoint3A& pt) const { return NiPoint3A(_mm_sub_ps(*this, pt)); }

    const NiPoint3A& operator=(const NiPoint3& arRhs)
    {
        x = arRhs.x;
        y = arRhs.y;
        z = arRhs.z;
        return *this;
    }
};

// src: PDB 1.10.155 (members, QEulerAngles, QSpeed, SetEulerAnglesAndSpeed and its parameters)
class MovementVector
{
public:
    const NiPoint3A& QEulerAngles() const { return EulerAngles; }
    float QSpeed() const { return fSpeed; }
    void SetEulerAnglesAndSpeed(const NiPoint3& arEulerAngles, float afSpeed)
    {
        EulerAngles = arEulerAngles;
        fSpeed = afSpeed;
    }

    NiPoint3A EulerAngles;
    float fSpeed;
};

class BSPathingLocation;

// src: PDB 1.10.155 (virtual slots 0-4, GetEulerAngles and its parameter)
struct IMovementState
{
    void GetEulerAngles(NiPoint3& arRetEulerAngles) const { DoGetEulerAngles(arRetEulerAngles); }

    virtual ~IMovementState();
    virtual unsigned int DoGetNumericID() const = 0;
    virtual void DoGetPathingLocation(BSPathingLocation&) const = 0;
    virtual void DoGetLocation(NiPoint3&) const = 0;
    virtual void DoGetEulerAngles(NiPoint3&) const = 0;
};

// src: PDB 1.10.155 (member)
struct BSIntrusiveRefCounted
{
    unsigned int uiRefCount;
};

// src: PDB 1.10.155 (base, member, destructor)
class MovementAgent : public BSIntrusiveRefCounted
{
public:
    virtual ~MovementAgent();

    const IMovementState* pMovementState;
};

// src: PDB 1.10.155 (destructor)
struct IPipelineStageInterface
{
    virtual ~IPipelineStageInterface();
};

class BSFixedString;
struct MovementHandlerUpdateDataSmallDelta;
struct MovementHandlerOutputDataSmallDelta;

// src: PDB 1.10.155 (members)
struct MovementHandlerAgentUpdateDataSmallDelta
{
    MovementHandlerUpdateDataSmallDelta& rUpdateData;
    MovementHandlerOutputDataSmallDelta& rOutputDataSoFar;
};

struct MovementHandlerAgentUpdateDataLargeDelta;

// src: PDB 1.10.155 (base, virtual slots 1-3)
struct IMovementHandlerAgent : public IPipelineStageInterface
{
    virtual const BSFixedString& GetHandlerAgentType() const = 0;
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta&) = 0;
    virtual void UpdateLargeDelta(MovementHandlerAgentUpdateDataLargeDelta&) = 0;
};

// src: PDB 1.10.155 (bases)
class MovementHandlerAgent : public MovementAgent, public IMovementHandlerAgent
{
};

// src: PDB 1.10.155 (destructor)
struct IMovementInterface
{
    virtual ~IMovementInterface();
};

// src: PDB 1.10.155 (base)
class IMovementQueryDesiredDeltas : public IMovementInterface
{
};

// src: PDB 1.10.155 (members; the two arenas before Translation are one gap)
struct MovementHandlerUpdateDataSmallDelta
{
    uint8_t unknown000[0x80];
    MovementVector Translation;
    NiPoint3 Angle;
};

class IMovementControllerRegisterInterface;

// src: PDB 1.10.155 (bases, members, UpdateSmallDelta's access)
class MovementHandlerAgentStorePlannerOutput : public MovementHandlerAgent, public IMovementQueryDesiredDeltas
{
public:
    struct StateData
    {
        MovementVector Translation;
        NiPoint3 Angle;
    };

private:
    virtual void UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData);

public:
    StateData State;
    IMovementControllerRegisterInterface* pRegisterInterface;
};

void MovementHandlerAgentStorePlannerOutput::UpdateSmallDelta(MovementHandlerAgentUpdateDataSmallDelta& arUpdateData)
{
    NiPoint3 eulerAngles;
    pMovementState->GetEulerAngles(eulerAngles);
    State.Angle = arUpdateData.rUpdateData.Angle - eulerAngles;
    State.Translation.SetEulerAnglesAndSpeed(arUpdateData.rUpdateData.Translation.QEulerAngles() - eulerAngles,
                                             arUpdateData.rUpdateData.Translation.QSpeed());
}
}   // namespace f4m_142550ba0

// @f4 0x142550c50
// MovementHandlerAgentStorePlannerOutput::UpdateLargeDelta   movementhandleragentstoreplanneroutput.cpp:106
namespace f4m_142550c60 {
class MovementHandlerAgentStorePlannerOutput;

void MovementHandlerAgentStorePlannerOutput_UpdateLargeDelta(MovementHandlerAgentStorePlannerOutput*)
{
}
}   // namespace f4m_142550c60

// @f4 0x142550c60
// MovementHandlerAgentStorePlannerOutput::GetDesiredMovementSpeed   movementhandleragentstoreplanneroutput.cpp:112
namespace f4m_142550c70 {
struct Obj {
    char m_pad[0x20];
    float m_value;
};

float MovementHandlerAgentStorePlannerOutput_GetDesiredMovementSpeed(Obj* self) { return self->m_value; }
}   // namespace f4m_142550c70

// @f4 0x142550c70
// MovementHandlerAgentStorePlannerOutput::GetDesiredMovementAngle   movementhandleragentstoreplanneroutput.cpp:118
namespace f4m_142550c80 {
struct FUN_142550c80_Sub {
    void* vtable;
};

struct FUN_142550c80_Out {
    uint32_t unk00;
    uint32_t unk04;
    float unk08;
};

extern "C" void MovementHandlerAgentStorePlannerOutput_GetDesiredMovementAngle(void* self, FUN_142550c80_Out* out)
{
    uint8_t* base = reinterpret_cast<uint8_t*>(self);
    FUN_142550c80_Sub* sub = *reinterpret_cast<FUN_142550c80_Sub**>(base - 0x10);
    void** vtable = *reinterpret_cast<void***>(sub);
    typedef void (*VFunc)(FUN_142550c80_Sub*, void*);
    VFunc func = reinterpret_cast<VFunc>(vtable[4]);
    uint8_t local[8];
    func(sub, local);
    out->unk00 = *reinterpret_cast<uint32_t*>(base + 0x10);
    out->unk04 = *reinterpret_cast<uint32_t*>(base + 0x14);
    out->unk08 = *reinterpret_cast<float*>(base + 0x18) - *reinterpret_cast<float*>(local + 8);
}
}   // namespace f4m_142550c80

// @f4 0x142550cc0
// MovementHandlerAgentStorePlannerOutput::GetDesiredAngle   movementhandleragentstoreplanneroutput.cpp:127
namespace f4m_142550cd0 {
struct Vec3_142550cd0 {
    float x;
    float y;
    float z;
};

struct Cls_142550cd0 {
    uint8_t unk00[0x30];
    float f30;
    float f34;
    float f38;
};

extern "C" void MovementHandlerAgentStorePlannerOutput_GetDesiredAngle(Cls_142550cd0* self, Vec3_142550cd0* out)
{
    void* obj = *reinterpret_cast<void**>(reinterpret_cast<uint8_t*>(self) - 0x10);
    void** vtable = *reinterpret_cast<void***>(obj);
    Vec3_142550cd0 tmp;
    reinterpret_cast<void(__fastcall*)(void*, Vec3_142550cd0*)>(vtable[4])(obj, &tmp);
    out->x = self->f30;
    out->y = self->f34;
    out->z = self->f38;
    out->x -= tmp.x;
    out->y -= tmp.y;
    out->z -= tmp.z;
}
}   // namespace f4m_142550cd0

// @f4 0x142550d30
// MovementHandlerAgentStorePlannerOutput::SaveGame   movementhandleragentstoreplanneroutput.cpp:136
namespace f4m_142550d40 {
class Writer_142550d40 {
public:
    virtual void Entry00();
    virtual void WriteFloat(float value);
};

struct Settings_142550d40 {
    uint8_t unk00[0x30];
    float value30;
    float value34;
    float value38;
    uint32_t unk3c;
    float value40;
    uint8_t unk44[0xc];
    float value50;
    float value54;
    float value58;
};

void MovementHandlerAgentStorePlannerOutput_SaveGame(Settings_142550d40* self, Writer_142550d40* writer)
{
    writer->WriteFloat(self->value30);
    writer->WriteFloat(self->value34);
    writer->WriteFloat(self->value38);
    writer->WriteFloat(self->value40);
    writer->WriteFloat(self->value50);
    writer->WriteFloat(self->value54);
    writer->WriteFloat(self->value58);
}
}   // namespace f4m_142550d40

// @f4 0x142550dc0
// MovementHandlerAgentStorePlannerOutput::LoadGame   movementhandleragentstoreplanneroutput.cpp:144
namespace f4m_142550dd0 {
class Stream_142550dd0
{
public:
    virtual void v00();
    virtual void Value(void* value);
};

struct Output_142550dd0
{
    char pad00[0x30];
    float a;            // 0x30
    float b;            // 0x34
    float c;            // 0x38
    char pad3c[4];
    float d;            // 0x40
    char pad44[0x50 - 0x44];
    uint32_t e;         // 0x50
    uint32_t f;         // 0x54
    uint32_t g;         // 0x58

    void MovementHandlerAgentStorePlannerOutput_LoadGame(Stream_142550dd0* stream);
};

void Output_142550dd0::MovementHandlerAgentStorePlannerOutput_LoadGame(Stream_142550dd0* stream)
{
    struct V3 { float x, y, z; } v; float w;
    stream->Value(&v.x);
    stream->Value(&v.y);
    stream->Value(&v.z);
    stream->Value(&w);
    a = v.x; b = v.y; c = v.z; d = w;
    stream->Value(&e);
    stream->Value(&f);
    stream->Value(&g);
}
}   // namespace f4m_142550dd0

// @f4 0x142550e70
// AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput,BSTCreateFactoryManager   bstcreatefactory.h:124
namespace f4m_142550e80 {
class BSFixedString;
template <class T0, class T1, uint32_t N2>
class BSTCreateFactoryManager;
class MovementAgent;
class MovementHandlerAgentStorePlannerOutput;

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
class AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent > {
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
class AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > : public AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > > {
public:
    AutoRegisterCreator(BSFixedString& key);
};

// src: modding community (Buffout 4 PDB)
AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >::AutoRegisterCreator(BSFixedString& key)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent >, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64 > >(key)
{
}
}   // namespace f4m_142550e80

// @f4 0x142550ec0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::AutoRegisterFactory<BSTDerivedCreator<MovementHan   bstfactory.h:205
namespace f4m_142550ed0 {
class BSFixedString;
class MovementAgent;
class MovementHandlerAgentStorePlannerOutput;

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

    AutoRegisterFactory* AutoRegisterFactory_ctor(const BSFixedString& key);
};

typedef AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>,
    BSTCreateFactoryManager<BSFixedString, MovementAgent, 64> > StorePlannerOutputFactory;

template <>
StorePlannerOutputFactory* StorePlannerOutputFactory::AutoRegisterFactory_ctor(const BSFixedString& key)
{
    this->AutoRegisterFactory::AutoRegisterFactory(key);
    return this;
}
}   // namespace f4m_142550ed0

// @f4 0x142550f10
// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>::AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>   movementagent.h:166
namespace f4m_142550f20 {
struct BSFixedString;   // src: PDB 1.10.155

// BSTFactoryManager<BSFixedString,IBSTCreator<MovementAgent>,64,BSTSingletonImplicit> // src: PDB 1.10.155
struct FactoryManager
{
    void* singletonData;     // +0
    char factories[1];       // +8 scatter table
};

// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput> // src: PDB 1.10.155
struct AutoRegisterMovementAgentCreator
{
    AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator_ctor(const BSFixedString* arIdentifier, unsigned char aucSaveType);

    void* vftable;           // +0
};

// vftables of the base and derived AutoRegisterFactory/AutoRegisterMovementAgentCreator specializations.
extern char DAT_143035920[];    // src: PDB 1.10.155 — AutoRegisterFactory vftable
extern char DAT_143035960[];    // src: PDB 1.10.155 — AutoRegisterMovementAgentCreator vftable

extern "C" FactoryManager* BSTSingletonImplicit_QInstance();                                   // src: PDB 1.10.155 — QInstance
extern "C" void BSTScatterTableBase_SetAtImpl(void* table, const BSFixedString* id, AutoRegisterMovementAgentCreator** outCreator); // src: PDB 1.10.155 — SetAtImpl
extern "C" void MovementAgent_RegisterSaveType(unsigned char saveType, const BSFixedString* id); // src: PDB 1.10.155 — RegisterSaveType

// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>::AutoRegisterMovementAgentCreator // src: PDB 1.10.155
AutoRegisterMovementAgentCreator* AutoRegisterMovementAgentCreator::AutoRegisterMovementAgentCreator_ctor(const BSFixedString* arIdentifier, unsigned char aucSaveType)
{
    AutoRegisterMovementAgentCreator* registeredCreator = this;
    this->vftable = &DAT_143035920;

    FactoryManager* instance = BSTSingletonImplicit_QInstance();
    BSTScatterTableBase_SetAtImpl(&instance->factories, arIdentifier, &registeredCreator);

    this->vftable = &DAT_143035960;
    MovementAgent_RegisterSaveType(aucSaveType, arIdentifier);
    return this;
}
}   // namespace f4m_142550f20

// @f4 0x142551030
// MovementHandlerAgentStorePlannerOutput::~MovementHandlerAgentStorePlannerOutput
namespace f4m_142551040 {
// MovementHandlerAgentStorePlannerOutput_dtor: runs IMovementQueryDesiredDeltas_dtor on its part at +0x20, then MovementHandlerAgent_dtor on itself.
// src: reasoned (name unknown)
struct Inner_142551040 {
    uint64_t unk00;  // 00

    void IMovementQueryDesiredDeltas_dtor();
};

struct Object_142551040 {
    uint64_t unk00;  // 00
    uint64_t unk08;  // 08
    uint64_t unk10;  // 10
    uint64_t unk18;  // 18
    Inner_142551040 part;  // 20

    void MovementHandlerAgent_dtor();
    void MovementHandlerAgentStorePlannerOutput_dtor();
};

void Object_142551040::MovementHandlerAgentStorePlannerOutput_dtor()
{
    part.IMovementQueryDesiredDeltas_dtor();
    MovementHandlerAgent_dtor();
}
}   // namespace f4m_142551040

// @f4 0x142551070
// AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_142551080 {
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
//   AutoRegisterCreator<MovementHandlerAgentStorePlannerOutput, BSTCreateFactoryManager<BSFixedString, MovementAgent, 64>>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* AutoRegisterCreator_MovementHandlerAgentStorePlannerOutput_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142551080

// @f4 0x1425510c0
// AutoRegisterFactory<BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput,MovementAgent>,BSTCreateFactoryManager<BSFixedString,MovementAgent,64> >::`scalar deleting destructor'
namespace f4m_1425510d0 {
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
}   // namespace f4m_1425510d0

// @f4 0x142551110
// AutoRegisterMovementAgentCreator<MovementHandlerAgentStorePlannerOutput>::`scalar deleting destructor'
namespace f4m_142551120 {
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
}   // namespace f4m_142551120

// @f4 0x142551160
// BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput,MovementAgent>::`scalar deleting destructor'
namespace f4m_142551170 {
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
//   BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>
// The derived destructor is empty, so only the IBSTCreator vtable store remains.
IBSTCreator<MovementAgent>* BSTDerivedCreator_MovementHandlerAgentStorePlannerOutput_ScalarDeletingDestructor(IBSTCreator<MovementAgent>* creator, uint32_t flags)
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
}   // namespace f4m_142551170

// @f4 0x1425511b0
// MovementHandlerAgentStorePlannerOutput::`scalar deleting destructor'
namespace f4m_1425511c0 {
extern "C" {
extern uint32_t DAT_1438cce00;
extern uint8_t DAT_1438cc980[];
void IMovementQueryDesiredDeltas_dtor(void* ptr);
void MovementHandlerAgent_dtor(void* ptr);
void MemoryManager_UpdateInitState(void* heap, uint32_t* initState);
void MemoryManager_Deallocate(void* heap, void* ptr, uint32_t flags);
}

static inline void HeapFree(void* ptr) {
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(DAT_1438cc980, &DAT_1438cce00);
    }
    MemoryManager_Deallocate(DAT_1438cc980, ptr, 0);
}

void* MovementHandlerAgentStorePlannerOutput_scalar_deleting_destructor(uint8_t* self, uint32_t flags) {
    IMovementQueryDesiredDeltas_dtor(self + 32);
    MovementHandlerAgent_dtor(self);
    if (flags & 1) {
        HeapFree(self);
    }
    return self;
}
}   // namespace f4m_1425511c0

// @f4 0x142551220
// BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput,MovementAgent>::Create   bstcreatefactory.h:110
namespace f4m_142551230 {
void MemoryManager_UpdateInitState(MemoryManager* manager, int* initState);  // constructs the singleton once

extern MemoryManager DAT_1438cc980;  // the heap manager singleton
extern int DAT_1438cce00;            // its construction state, 2 once constructed

class MovementAgent;

class MovementHandlerAgentStorePlannerOutput;

template <class TDerived, class TBase> struct BSTDerivedCreator;

void* MemoryManager_Allocate(MemoryManager* manager, size_t size, uint32_t alignment, bool aligned);  // MemoryManager::Allocate (public modding-community name)
MovementAgent* MovementHandlerAgentStorePlannerOutput_ctor(void* memory);  // MovementHandlerAgentStorePlannerOutput's constructor; returns the new object

// src: RTTI (slot 1 of BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>'s vtable, shared by the factory classes built on it). Makes a new MovementHandlerAgentStorePlannerOutput on the
// engine heap for this creator.
MovementAgent* Create(BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput, MovementAgent>* creator)
{
    if (DAT_1438cce00 != 2) {
        MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
    }
    void* memory = MemoryManager_Allocate(&DAT_1438cc980, 0x70, 0, false);
    if (memory) {
        return MovementHandlerAgentStorePlannerOutput_ctor(memory);
    }
    return 0;
}
}   // namespace f4m_142551230

// @f4 0x142551270
// BSTDerivedCreator<MovementHandlerAgentStorePlannerOutput,MovementAgent>::Destroy   bstcreatefactory.h:111
#pragma push_macro("MovementAgent_DESTRUCTOR_DECLARED")
namespace f4m_142551280 {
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
}   // namespace f4m_142551280
#pragma pop_macro("MovementAgent_DESTRUCTOR_DECLARED")

// @f4 0x142b3f470
// `dynamic initializer for 'DEG_15''   bscoremath.h:47
namespace f4m_142b3f480 {
extern float DEG_1_f;
extern float DAT_142c494e8;
extern float DEG_15_f;

void init_DEG_15()
{
	DEG_15_f = DAT_142c494e8 * DEG_1_f;
}
}   // namespace f4m_142b3f480

// @f4 0x142b3f490
// `dynamic initializer for 'DEG_1''   bscoremath.h:44
namespace f4m_142b3f4a0 {
extern float DEG_TO_RAD;
extern float DEG_1_f;

void init_DEG_1()
{
    DEG_1_f = DEG_TO_RAD;
}
}   // namespace f4m_142b3f4a0

// @f4 0x142b3f5d0
// Movement::Constants::`dynamic initializer for 'fMaxAngleToConsiderForwardC''   movementdefines.h:247
namespace f4m_142b3f5e0 {
extern float DEG_15_f;
extern float fMaxAngleToConsiderForwardC_f;

void Movement_Constants_init_fMaxAngleToConsiderForwardC()
{
    fMaxAngleToConsiderForwardC_f = DEG_15_f;
}
}   // namespace f4m_142b3f5e0

// @f4 0x142b3f5f0
// Movement::Constants::`dynamic initializer for 'fSmallAngleS''   movementdefines.h:205
namespace f4m_142b3f600 {
extern float DEG_1_f;
extern float fSmallAngleS_f;

void Movement_Constants_init_fSmallAngleS()
{
    fSmallAngleS_f = DEG_1_f;
}
}   // namespace f4m_142b3f600

// @f4 0x142b3f610
// Movement::Constants::`dynamic initializer for 'fSmallAngleSpeedS''   movementdefines.h:208
namespace f4m_142b3f620 {
extern float DEG_1_f;
extern float fSmallAngleSpeedS_f;

void Movement_Constants_init_fSmallAngleSpeedS()
{
    fSmallAngleSpeedS_f = DEG_1_f;
}
}   // namespace f4m_142b3f620

// @f4 0x142c03cb0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerAgentStorePlannerOutput''
namespace f4m_142c03cc0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_142c69048;
extern void* DAT_146594f58;

void destroy_autoRegisterMovementHandlerAgentStorePlannerOutput()
{
    DAT_146594f58 = &DAT_142c69048;
}
}   // namespace f4m_142c03cc0

// @f4 0x142c03cc0
// `MovementHandlerAgentStorePlannerOutput::QClassAgentType'::`2'::`dynamic atexit destructor for 'typeString''
namespace f4m_142c03cd0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char typeString_f;
void BSFixedString_dtor(void *object);

void QClassAgentType_2_destroy_typeString_2() { BSFixedString_dtor(&typeString_f); }
}   // namespace f4m_142c03cd0
