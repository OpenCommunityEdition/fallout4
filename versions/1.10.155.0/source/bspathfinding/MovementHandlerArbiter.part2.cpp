#include "f4_common.h"
#include <string.h>
#include <new>
#include <stdint.h>
#include "BSSpinLock.h"
#include <intrin.h>
#include "BSFixedString.h"
#include "BSTArray.h"
#include "NiPoint3.h"
#include <math.h>

// @f4 0x1424e7d90
// MovementHandlerArbiter::~MovementHandlerArbiter   movementhandlerarbiter.cpp:89
namespace f4m_1424e7da0 {
struct Object;
struct Object2;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x40];
    void* m48; // +0x48
    uint8_t pad50[0x8];
    int m58; // +0x58
    uint8_t pad5c[0x4];
    void* m60; // +0x60
    Object2* m68; // +0x68
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    int m8; // +0x8
};


extern unsigned char DAT_14302ec18[];
void BSTArrayBase_dtor(void*);
void BSTArrayHeapAllocator_Deallocate(void*);
void BSTArrayHeapAllocator_dtor(void*);
void MovementArbiter_dtor(Object*);

void MovementHandlerArbiter_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_14302ec18;
    if (apArg1->m60 != 0)
    {
        apArg1->m60 = 0;
    }
    if (apArg1->m68 != 0)
    {
        Object2* value = apArg1->m68;
        long count0 = _InterlockedDecrement((long*)&apArg1->m68->m8);
        if (count0 == 0)
        {
            value->vf1();
        }
    }
    if (apArg1->m48 != 0)
    {
        BSTArrayHeapAllocator_Deallocate(&apArg1->m48);
        apArg1->m58 = 0;
    }
    BSTArrayBase_dtor(&apArg1->m58);
    BSTArrayHeapAllocator_dtor(&apArg1->m48);
    MovementArbiter_dtor(apArg1);
}
}   // namespace f4m_1424e7da0

// @f4 0x1424e7f30
// MovementHandlerArbiter::Activate   movementhandlerarbiter.cpp:179
namespace f4m_1424e7f40 {
class MovementHandlerArbiter;

struct Source_1424e7f40 {
    virtual void Unused0();
    virtual uint32_t GetValue();
};

// src: RTTI (slot 6 of MovementHandlerArbiter's vtable); the function's name is not known. Caches the value the object at +0x10
// reports (its second virtual function) in the 32-bit member at +0x44.
void MovementHandlerArbiter_Activate(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    *reinterpret_cast<uint32_t*>(bytes + 0x44) = (*reinterpret_cast<Source_1424e7f40**>(bytes + 0x10))->GetValue();
}
}   // namespace f4m_1424e7f40

// @f4 0x1424e7f60
// MovementHandlerArbiter::Init   movementhandlerarbiter.cpp:200
namespace f4m_1424e7f70 {
class BSFixedString {
public:
    ~BSFixedString() throw();
    const char* text;
};

struct BSScrapArrayAllocator {
    void Deallocate() throw();
    void* heap;
    BSFixedString* data;
    uint32_t capacity;
};

struct NameArray_1424e7f70 : BSScrapArrayAllocator {
    BSTArrayBase base;
};

void BSTArrayBase_ctor(BSTArrayBase*) throw();
void BSTArrayBase_dtor(BSTArrayBase*) throw();
void BSTArray_SetSize(NameArray_1424e7f70* array, uint32_t count) throw();

struct MovementHandler_1424e7f70;
bool FindAgentByType_f(MovementHandler_1424e7f70* handler, const BSFixedString* name) throw();

class NameSource_1424e7f70 {
public:
    virtual void Read(BSFixedString* name) = 0;
    virtual void Unk1() = 0;
    virtual void Unk2() = 0;
    virtual void Unk3() = 0;
    virtual void GetCount(uint32_t* count) = 0;
};

template <class T>
inline void Swap_1424e7f70(T& a, T& b)
{
    T tmp = a;
    a = b;
    b = tmp;
}

template <class T>
struct PtrArray_1424e7f70 : BSTArrayHeapAllocator, BSTArrayBase {
    T& operator[](uint32_t i) { T* d = (T*)data; return d[i]; }
};

class MovementHandlerArbiter {
public:
    void MovementHandlerArbiter_Init(NameSource_1424e7f70* source);

    unsigned char pad00[0x48];
    PtrArray_1424e7f70<MovementHandler_1424e7f70*> handlers;   // 0x48
};


void MovementHandlerArbiter::MovementHandlerArbiter_Init(NameSource_1424e7f70* source)
{
    NameArray_1424e7f70 names;
    names.heap = 0;
    names.data = 0;
    names.capacity = 0;
    BSTArrayBase_ctor(&names.base);

    uint32_t count;
    source->GetCount(&count);
    BSTArray_SetSize(&names, count);
    for (uint32_t i = 0; i < count; ++i)
        source->Read(&names.data[i]);

    for (uint32_t i = 0; i < names.base.size; ++i) {
        uint32_t found = 0xffffffff;
        uint32_t n = handlers.size;
        BSFixedString* data = names.data;
        for (uint32_t j = i; j < n && found == 0xffffffff; ++j) {
            if (FindAgentByType_f(handlers[j], &data[i]))
                found = j;
        }
        if (found != 0xffffffff)
            Swap_1424e7f70(handlers[found], handlers[i]);
    }

    if (names.data) {
        uint32_t size = names.base.size;
        if (size) {
            BSFixedString* e = names.data;
            uint64_t n = size;
            do {
                e->~BSFixedString();
                ++e;
            } while (--n);
        }
        names.Deallocate();
        names.base.size = 0;
    }
    BSTArrayBase_dtor(&names.base);
}
}   // namespace f4m_1424e7f70

// @f4 0x1424e80d0
// MovementHandlerArbiter::UpdateSmallDelta   movementhandlerarbiter.cpp:222
namespace f4m_1424e80e0 {
class MovementHandlerArbiter;

void MovementHandlerArbiter_UpdateSmallDelta(MovementHandlerArbiter* object, void* first, void* second);

// src: RTTI (slot 8 of MovementHandlerArbiter's vtable); the function's name is not known. Hands the two parts of the
// record it is given (at +0x10 and +0xF0) on to MovementHandlerArbiter_UpdateSmallDelta.
void MovementHandlerArbiter_UpdateSmallDelta_2(MovementHandlerArbiter* object, char* record)
{
    MovementHandlerArbiter_UpdateSmallDelta(object, record + 0x10, record + 0xF0);
}
}   // namespace f4m_1424e80e0

// @f4 0x1424e8110
// MovementHandlerArbiter::AddAgent   movementhandlerarbiter.cpp:307
namespace f4m_1424e8120 {
class IMovementHandlerAgent;
class MovementInterfaceType;

class MovementAgent {
public:
    virtual ~MovementAgent();
    virtual void* UnknownVirtual08();
    virtual void* UnknownVirtual10();
    virtual IMovementHandlerAgent* QueryInterface(const MovementInterfaceType& arType);   // slot 3 (name is a guess)
};

template <class T, class Policy>
class BSTSmartPointer {
public:
    T* operator->() const { return pPtr; }
    operator T*() const { return pPtr; }
    T* pPtr;
};
struct BSTSmartPointerIntrusiveRefCount {};

class MovementArbiter {
public:
    virtual ~MovementArbiter();
    virtual const MovementInterfaceType& GetAgentInterfaceType() const;   // slot 1 (name is a guess)

    uint64_t uiUnknown08;   // meaning unknown
    uint64_t uiUnknown10;   // meaning unknown
};

template <class T, class Allocator>
class BSTArray : public Allocator, public BSTArrayBase {
public:
    uint32_t Push(const T& aItem)
    {
        BSTArrayAllocatorFunctor<Allocator> functor(this);
        uint32_t uiIndex = AddUninitialized(functor, this->capacity, sizeof(T));
        if (uiIndex != 0xFFFFFFFF)
            new (static_cast<T*>(this->data) + uiIndex) T(aItem);
        return uiIndex;
    }
};

class MovementHandlerArbiter : public MovementArbiter {
public:
    virtual bool AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent);

    uint64_t uiUnknown18;   // 0x18, start of State (meaning unknown)
    uint64_t uiUnknown20;
    uint64_t uiUnknown28;
    uint64_t uiUnknown30;
    uint64_t uiUnknown38;
    uint32_t uiUnknown40;
    uint32_t MyID;          // 0x44
    BSTArray<IMovementHandlerAgent*, BSTArrayHeapAllocator> pAgentsA;   // 0x48
};

// src: PC_PDB_2019 0x1424e8120
bool MovementHandlerArbiter::AddAgent(const BSTSmartPointer<MovementAgent, BSTSmartPointerIntrusiveRefCount>& aspAgent)
{
    bool bAdded = false;
    if (aspAgent) {
        IMovementHandlerAgent* pHandler = aspAgent->QueryInterface(GetAgentInterfaceType());
        bAdded = pHandler != 0;
        if (bAdded)
            pAgentsA.Push(pHandler);
    }
    return bAdded;
}
}   // namespace f4m_1424e8120

// @f4 0x1424e81d0
// MovementHandlerArbiter::RemoveAgent   movementhandlerarbiter.cpp:333
namespace f4m_1424e81e0 {
struct Holder_1424e81e0 {
    virtual void V0();
    virtual void V1();
    virtual void V2();
    virtual void* GetKey(void* id);
};

struct Obj_1424e81e0 {
    virtual void V0();
    virtual void* GetId();
    uint8_t unk08[0x40];
    void** data;
    uint32_t capacity;
    uint32_t unk54;
    BSTArrayBase base;
};

bool MovementHandlerArbiter_RemoveAgent(Obj_1424e81e0* obj, Holder_1424e81e0** h) {
    bool ok = false;
    Holder_1424e81e0* p = *h;
    if (p) {
        void* key = p->GetKey(obj->GetId());
        ok = (key != 0);
        if (ok) {
            uint32_t size = obj->base.size;
            int32_t idx = -1;
            for (uint32_t i = 0; i < size && idx == -1; ++i) {
                if (obj->data[i] == key) {
                    idx = (int32_t)i;
                }
            }
            if (size == 1) {
                if (obj->data) {
                    obj->base.size = 0;
                }
            } else {
                obj->base.MoveItems(obj->data, (uint32_t)idx, (uint32_t)(idx + 1), size - (uint32_t)idx - 1, sizeof(void*));
                obj->base.size--;
            }
        }
    }
    return ok;
}
}   // namespace f4m_1424e81e0

// @f4 0x1424e82b0
// MovementHandlerArbiter::RemoveAllAgents   movementhandlerarbiter.cpp:358
namespace f4m_1424e82c0 {
class MovementHandlerArbiter;

// src: RTTI (slot 17 of MovementHandlerArbiter's vtable); the function's name is not known. Resets the 32-bit value at
// +0x58 when the pointer at +0x48 is set.
void MovementHandlerArbiter_RemoveAllAgents(MovementHandlerArbiter* object)
{
    char* bytes = reinterpret_cast<char*>(object);
    if (*reinterpret_cast<void**>(bytes + 0x48)) {
        *reinterpret_cast<unsigned int*>(bytes + 0x58) = 0;
    }
}
}   // namespace f4m_1424e82c0

// @f4 0x1424e8310
// MovementHandlerArbiter::UpdateSmallDelta   movementhandlerarbiter.cpp:242
namespace f4m_1424e8320 {
struct MovementVector
{
	float data[8];
};

struct MovementHandlerUpdateDataSmallDelta
{
	char MovingSphereObstacles[0x40];
	char PolygonObstacles[0x40];
	MovementVector Translation;
	NiPoint3 Angle;
	bool bValidGoalData;
	float fPredictedGoalPathingDistance;
	float fPredictedGoalSpeedAtGoal;
	bool bPredictedGoalSoftGoalRadius;
	bool bValidActionData;
	float fDistanceUntilAction;
	float fRequestedSpeedAtAction;
	float fTimeDelta;
	float fMaxAcceleration;
	float fMaxDeceleration;
	NiPoint3 MaxRotationSpeed;
	float fAngleAcceleration;
};

struct MovementData
{
	NiPoint3 Rotation;
	float pad0c;
	NiPoint3 Translation;
	float pad1c;
	float fSpeed;
	float pad[3];
};

struct MovementHandlerOutputDataSmallDelta : MovementData
{
	float fTimeDelta;
	float pad34[3];
};

struct MovementHandlerAgentUpdateData
{
	MovementHandlerUpdateDataSmallDelta* pUpdateData;
	MovementHandlerOutputDataSmallDelta* pRetData;
};

class IMovementHandlerAgent
{
public:
	virtual ~IMovementHandlerAgent();
	virtual void Unk08();
	virtual void UpdateSmallDelta(MovementHandlerAgentUpdateData& arData) = 0;
};

template <class Agent, class Data>
class IMovementAgentDataTracker
{
public:
	virtual ~IMovementAgentDataTracker();
	virtual void TrackData(Agent* apAgent, Data* apData) = 0;
};

class MovementArbiter
{
public:
	virtual ~MovementArbiter();
	char pad08[0x10];
};

class MovementHandlerArbiter : public MovementArbiter
{
public:
	struct StateData
	{
		float fSpeed;
		float fTranslationY;
		float fAngleZ;
		float fTimeDelta;
		float fOutSpeed;
		NiPoint3 OutTranslation;
		NiPoint3 OutRotation;
	};

	void UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta& arUpdateData, MovementHandlerOutputDataSmallDelta& arRetData);

	StateData State;
	unsigned int MyID;
	struct
	{
		IMovementHandlerAgent** data;
		uint32_t capacity;
		uint32_t pad;
		uint32_t size;
	} pAgentsA;
	void* pRegisterInterface;
	void* spDebugGeometry;
	IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerUpdateDataSmallDelta>* pInDataTracker;
	IMovementAgentDataTracker<IMovementHandlerAgent, MovementHandlerOutputDataSmallDelta>* pOutDataTracker;
};

// src: PC_PDB_2019 0x1424e8320
void MovementHandlerArbiter::UpdateSmallDelta(MovementHandlerUpdateDataSmallDelta& arUpdateData, MovementHandlerOutputDataSmallDelta& arRetData)
{
	State.fSpeed = arUpdateData.Translation.data[4];
	State.fTranslationY = arUpdateData.Translation.data[2];
	State.fAngleZ = arUpdateData.Angle.z;
	State.fTimeDelta = arUpdateData.fTimeDelta;

	MovementHandlerAgentUpdateData agentUpdateData;
	agentUpdateData.pUpdateData = &arUpdateData;
	agentUpdateData.pRetData = &arRetData;

	for (uint32_t i = 0; i < pAgentsA.size; ++i)
	{
		pAgentsA.data[i]->UpdateSmallDelta(agentUpdateData);
		pInDataTracker->TrackData(pAgentsA.data[i], agentUpdateData.pUpdateData);
		pOutDataTracker->TrackData(pAgentsA.data[i], agentUpdateData.pRetData);
	}

	State.fOutSpeed = arRetData.fSpeed;
	State.OutTranslation.x = arRetData.Translation.x;
	State.OutTranslation.y = arRetData.Translation.y;
	State.OutTranslation.z = arRetData.Translation.z;
	State.OutRotation.x = arRetData.Rotation.x;
	State.OutRotation.y = arRetData.Rotation.y;
	State.OutRotation.z = arRetData.Rotation.z;
}
}   // namespace f4m_1424e8320

// @f4 0x1424e83f0
// MovementHandlerArbiter::UpdateLargeDelta   movementhandlerarbiter.cpp:285
namespace f4m_1424e8400 {
// Four floats copied one by one (a user copy constructor).
struct MovementVector4
{
    MovementVector4(const MovementVector4& other) : x(other.x), y(other.y), z(other.z), w(other.w) {}

    float x;
    float y;
    float z;
    float w;
};

// Hands the arbiter's movement value to each handler.
struct MovementHandlerVisitor
{
    const MovementVector4* value;
};

class MovementHandlerAgent
{
public:
    virtual ~MovementHandlerAgent();
    virtual void Unk_01();
    virtual void Unk_02();
    virtual void Visit(MovementHandlerVisitor& visitor);
};

// src: RTTI (MovementHandlerArbiter vtable; this helper is the target of one of its slots)
class MovementHandlerArbiter
{
public:
    void SendToHandlers(const MovementVector4& value);

    void* vtable;                     // +0x00
    char m_pad[0x40];
    BSTArrayHeapAllocator handlers;   // +0x48 (MovementHandlerAgent* items)
    BSTArrayBase handlerCount;        // +0x58
};

// src: reasoned name. Copies the value, then passes it to every movement handler of the arbiter.
void MovementHandlerArbiter::SendToHandlers(const MovementVector4& value)
{
    MovementVector4 copy(value);
    MovementHandlerVisitor visitor;
    visitor.value = &copy;
    for (uint32_t i = 0; i < handlerCount.size; ++i)
    {
        static_cast<MovementHandlerAgent**>(handlers.data)[i]->Visit(visitor);
    }
}
}   // namespace f4m_1424e8400

// @f4 0x1424e8530
// `anonymous namespace'::FindAgentByType   movementhandlerarbiter.cpp:192
namespace f4m_1424e8540 {
// Interned engine string (BSFixedString: one pointer into the string pool); equal strings share the pointer.
struct FixedString
{
    const char* data;

    bool operator==(const FixedString& other) const { return data == other.data; }
};

// Object that reports its name through slot 1.
class NamedObject
{
public:
    virtual ~NamedObject();
    virtual const FixedString* GetName();
};

// True when the object exists and carries the given name.
bool FindAgentByType_f(NamedObject* object, const FixedString* name)
{
    if (object)
        return *object->GetName() == *name;
    return false;
}
}   // namespace f4m_1424e8540

// @f4 0x1424e8980
// AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>::AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>   movementarbiter.h:157
namespace f4m_1424e8990 {
class MovementArbiter
{
};

class MovementHandlerArbiter
{
};

template <class Derived, class Base>
struct BSTDerivedCreator
{
};

template <class Key, class Base, int Size>
class BSTCreateFactoryManager
{
public:
    void* unknown00;
    char factories[0x8];   // 0x08
};

typedef BSTCreateFactoryManager<BSFixedString, MovementArbiter, 32> ArbiterFactories_1424e8990;

ArbiterFactories_1424e8990* BSTSingletonImplicit_QInstance_3() throw();
void BSTScatterTableBase_SetAtImpl(void* factories, const BSFixedString& key, void* const& factory) throw();
void MovementArbiter_RegisterSaveType(bool flag, const BSFixedString& key) throw();

template <class Creator, class Manager>
class AutoRegisterFactory
{
public:
    AutoRegisterFactory(const BSFixedString& key)
    {
        BSTScatterTableBase_SetAtImpl(BSTSingletonImplicit_QInstance_3()->factories, key, this);
    }
    virtual ~AutoRegisterFactory();
};

template <class T>
class AutoRegisterMovementArbiterCreator : public AutoRegisterFactory<BSTDerivedCreator<T, MovementArbiter>, ArbiterFactories_1424e8990>
{
public:
    AutoRegisterMovementArbiterCreator(const BSFixedString& key, bool flag);
    virtual ~AutoRegisterMovementArbiterCreator();
};

template <>
AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>::AutoRegisterMovementArbiterCreator(const BSFixedString& key, bool flag)
    : AutoRegisterFactory<BSTDerivedCreator<MovementHandlerArbiter, MovementArbiter>, ArbiterFactories_1424e8990>(key)
{
    MovementArbiter_RegisterSaveType(flag, key);
}
}   // namespace f4m_1424e8990

// @f4 0x1424e8d60
// AutoRegisterMovementArbiterCreator<MovementHandlerArbiter>::`scalar deleting destructor'
namespace f4m_1424e8d70 {
// The game's heap: a lazily initialised singleton (state 2 = ready).
struct MemoryManager;
extern MemoryManager DAT_1438cc980;
extern int DAT_1438cce00;
void MemoryManager_UpdateInitState(MemoryManager* manager, int* state);
void MemoryManager_Deallocate(MemoryManager* manager, void* block, bool aligned);

class MovementArbiter;

// src: RTTI (IBSTCreator<MovementArbiter>, vtable slot 0 is its scalar deleting destructor)
template <class T>
class IBSTCreator
{
public:
	virtual ~IBSTCreator() {}

	void* AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags);
};

template <>
void* IBSTCreator<MovementArbiter>::AutoRegisterMovementArbiterCreator_scalar_deleting_destructor(unsigned int flags)
{
	this->IBSTCreator::~IBSTCreator();
	if (flags & 1) {
		if (DAT_1438cce00 != 2)
			MemoryManager_UpdateInitState(&DAT_1438cc980, &DAT_1438cce00);
		MemoryManager_Deallocate(&DAT_1438cc980, this, false);
	}
	return this;
}
}   // namespace f4m_1424e8d70

// @f4 0x142b39580
// `dynamic initializer for 'IMovementHandlerAgent::StageString''   movementhandlerarbiter.cpp:67
namespace f4m_142b39590 {
class BSFixedString;

extern BSFixedString IMovementHandlerAgent_StageString;
extern void BSFixedString_ctor(BSFixedString* value, const char* text);
extern void destroy_StageString();
extern int atexit_f(void (*cleanup)());

void init_StageString()
{
    BSFixedString_ctor(&IMovementHandlerAgent_StageString, "Handler Stage");
    atexit_f(destroy_StageString);
}
}   // namespace f4m_142b39590

// @f4 0x142b39610
// `anonymous namespace'::`dynamic initializer for 'autoRegisterMovementHandlerArbiter''   movementhandlerarbiter.cpp:73
namespace f4m_142b39620 {
struct InternedName
{
    const char* text;
};

struct MovementArbiterCreator
{
    const void* const* dispatch;
};

struct MovementFactoryEntry
{
    InternedName name;
    MovementArbiterCreator* creator;
    MovementFactoryEntry* next;
};

struct MovementFactoryTable
{
    uint32_t allocationFlags;
    uint32_t capacity;
    uint32_t freeEntries;
    uint32_t nextFree;
    MovementFactoryEntry* chainEnd;
    MovementFactoryEntry inlineEntries[32];
    MovementFactoryEntry* buckets;
};

struct MovementFactoryManager
{
    void* dispatch;
    MovementFactoryTable table;
};

extern uint32_t DAT_146594640;
extern InternedName typeString_f;
extern MovementArbiterCreator DAT_146594630;
extern const void* DAT_14302edc8[];
extern const void* DAT_14302ee08[];

void BSFixedString_ctor(InternedName* name, const char* text);
void QClassArbiterType_2_destroy_typeString();
void destroy_autoRegisterMovementHandlerArbiter();
void atexit_f(void (*cleanup)());
MovementFactoryManager* BSTSingletonImplicit_QInstance_3();
void BSCRC32_GenerateCRC(uint32_t* hash, const char* key, uint32_t seed);
bool BSTScatterTableKernel_SetAt(MovementFactoryTable* table, MovementFactoryEntry* buckets, uint32_t hash,
                   const InternedName* name, MovementArbiterCreator* const* creator, bool* inserted);
void BSTScatterTableBase_Rehash(MovementFactoryTable* table);
void MovementArbiter_RegisterSaveType(bool clear, const InternedName* name);

inline bool InsertCreator(MovementFactoryTable* table, uint32_t hash, MovementArbiterCreator* const* creator,
                          bool* inserted)
{
    return BSTScatterTableKernel_SetAt(table, table->buckets, hash, &typeString_f, creator, inserted);
}

__forceinline void RegisterCreator(MovementArbiterCreator* creator)
{
    MovementFactoryTable* table = &BSTSingletonImplicit_QInstance_3()->table;
    uint32_t hash;
    BSCRC32_GenerateCRC(&hash, typeString_f.text, 0);
    const uint32_t nameHash = hash;
    bool inserted;
    if (!InsertCreator(table, nameHash, &creator, &inserted))
    {
        do
        {
            BSTScatterTableBase_Rehash(table);
        } while (!InsertCreator(table, nameHash, &creator, &inserted));
    }
}

void init_autoRegisterMovementHandlerArbiter()
{
    if (!(DAT_146594640 & 1))
    {
        DAT_146594640 |= 1;
        BSFixedString_ctor(&typeString_f, "Handler Arbiter");
        atexit_f(QClassArbiterType_2_destroy_typeString);
    }

    DAT_146594630.dispatch = DAT_14302edc8;
    RegisterCreator(&DAT_146594630);

    DAT_146594630.dispatch = DAT_14302ee08;
    MovementArbiter_RegisterSaveType(false, &typeString_f);
    return atexit_f(destroy_autoRegisterMovementHandlerArbiter);
}
}   // namespace f4m_142b39620

// @f4 0x142c02290
// `dynamic atexit destructor for 'IMovementHandlerAgent::StageString''
namespace f4m_142c022a0 {
// Same code as 0x142a62da0 (matched). Original name unknown.

extern char IMovementHandlerAgent_StageString;
void BSFixedString_dtor(void *object);

void destroy_StageString() { BSFixedString_dtor(&IMovementHandlerAgent_StageString); }
}   // namespace f4m_142c022a0

// @f4 0x142c022a0
// `anonymous namespace'::`dynamic atexit destructor for 'autoRegisterMovementHandlerArbiter''
namespace f4m_142c022b0 {
// Same code as 0x141b0f540 (matched). Original name unknown.

extern char DAT_14302ed88;
extern void* DAT_146594630;

void destroy_autoRegisterMovementHandlerArbiter()
{
    DAT_146594630 = &DAT_14302ed88;
}
}   // namespace f4m_142c022b0
