#include "f4_common.h"
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <intrin.h>
#include <stdint.h>

// @f4 0x141f93360
// hknpBridgeConstraintAtom::hknpBridgeConstraintAtom   hknpbridgeconstraintatom.cpp:17
namespace f4m_141f93370 {
struct Object;

struct Object
{
    unsigned short m0;
    uint8_t pad2[0x6];
    unsigned char m8[8];
};

Object* hknpBridgeConstraintAtom_ctor(Object* apArg1)
{
    apArg1->m0 = 1;
    apArg1->m8[0] = 0;
    apArg1->m8[1] = 0;
    apArg1->m8[2] = 0;
    apArg1->m8[3] = 0;
    apArg1->m8[4] = 0;
    apArg1->m8[5] = 0;
    apArg1->m8[6] = 0;
    apArg1->m8[7] = 0;
    return apArg1;
}
}   // namespace f4m_141f93370

// @f4 0x141f93380
// hknpBridgeConstraintAtom::init   hknpbridgeconstraintatom.cpp:21
namespace f4m_141f93390 {
struct Target_141f93390 {
    virtual void unk00();
    virtual void unk08();
    virtual void unk10();
    virtual void unk18();
    virtual void unk20();
    virtual void unk28();
    virtual void unk30();
    virtual void unk38();
    virtual void unk40();
    virtual void unk48();
    virtual void unk50();
    virtual void unk58();
    virtual void unk60();
    virtual void unk68();
    virtual void unk70();
    virtual void unk78();
    virtual void unk80();
    virtual void unk88();
    virtual void unk90(uint8_t flag, void* out);
};

struct Holder_141f93390 {
    uint32_t unk00;
    uint32_t unk04;
    Target_141f93390* target;
};

void hknpBridgeConstraintAtom_init(Holder_141f93390* holder, Target_141f93390* target, uint8_t flag)
{
    holder->target = target;
    uint32_t out[2];
    target->unk90(flag, out);
    holder->unk04 = out[1];
}
}   // namespace f4m_141f93390

// @f4 0x141f933c0
// hknpMalleableConstraintData::hknpMalleableConstraintData   hknpbridgeconstraintatom.cpp:33
namespace f4m_141f933d0 {
struct Holder_141f93390;
struct Target_141f93390;

extern uint64_t DAT_142ea98e8[];

struct ConstraintSub141f933d0_141f933d0
{
    uint64_t unk00;                  
    uint64_t unk08;                  
    uint64_t unk10;                  
};

struct MalleableConstraint141f933d0_141f933d0
{
    uint64_t* vtable;                
    uint64_t unk08;                  
    uint64_t unk10;                  
    uint64_t unk18;                  
    ConstraintSub141f933d0_141f933d0 sub;      
    uint8_t flag;                    
    float value;                     
};

void hkpWrappedConstraintData_ctor(void* self, void* arg2);
void hknpBridgeConstraintAtom_ctor(ConstraintSub141f933d0_141f933d0* sub);
void hknpBridgeConstraintAtom_init(Holder_141f93390*, Target_141f93390*, uint8_t);

MalleableConstraint141f933d0_141f933d0* hknpMalleableConstraintData_ctor(MalleableConstraint141f933d0_141f933d0* self, void* arg2, bool flag)
{
    bool savedFlag = flag;
    hkpWrappedConstraintData_ctor(self, arg2);
    self->vtable = DAT_142ea98e8;
    hknpBridgeConstraintAtom_ctor(&self->sub);
    (&self->flag)[0] = savedFlag;
    self->value = 0.01f;
    hknpBridgeConstraintAtom_init(reinterpret_cast<Holder_141f93390*>(&self->sub), reinterpret_cast<Target_141f93390*>(self), savedFlag);
    return self;
}
}   // namespace f4m_141f933d0

// @f4 0x141f93480
// hknpMalleableConstraintData::~hknpMalleableConstraintData   hknpbridgeconstraintatom.cpp:46
namespace f4m_141f93490 {
struct Object;

struct Object
{
    void* m0; // +0x0
    uint8_t pad8[0x10];
    void* m18; // +0x18
};


extern unsigned char DAT_142c4a7c0[];
extern unsigned char DAT_142ea98e8[];

struct HkReferencedObject
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    unsigned int m8; // +0x8
};

static inline void HkRemoveReference(void* p)
{
    HkReferencedObject* o = (HkReferencedObject*)p;
    if (((o->m8 >> 16) & 0xffff) != 0)
    {
        long* word = (long*)&o->m8;
        long oldVal, newVal;
        do
        {
            oldVal = *word;
            newVal = (oldVal & 0xffff0000) | ((oldVal - 1) & 0xffff);
        } while (_InterlockedCompareExchange(word, newVal, oldVal) != oldVal);
        if ((newVal & 0xffff) == 0)
        {
            o->vf3();
        }
    }
}

void* hknpMalleableConstraintData_dtor(Object* apArg1)
{
    apArg1->m0 = DAT_142ea98e8;
    if (apArg1->m18 != 0)
    {
        HkRemoveReference(apArg1->m18);
    }
    apArg1->m18 = 0;
    apArg1->m0 = DAT_142c4a7c0;
    return DAT_142c4a7c0;
}
}   // namespace f4m_141f93490

// @f4 0x141f93500
// hknpMalleableConstraintData::setStrength   hknpbridgeconstraintatom.cpp:73
namespace f4m_141f93510 {
struct Record_141f93510 { unsigned int prefix[15]; float value; };
void hknpMalleableConstraintData_setStrength(Record_141f93510* record, float value) { record->value = value; }
}   // namespace f4m_141f93510

// @f4 0x141f93510
// hknpMalleableConstraintData::getStrength   hknpbridgeconstraintatom.cpp:78
namespace f4m_141f93520 {
class hkpWrappedConstraintData {
    int unk00[8];
};

class hknpBridgeConstraintAtom {
    int unk00[6];
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData {
public:
    float getStrength() const;

private:
    hknpBridgeConstraintAtom m_atom;
    int m_wantsRuntime;
    float m_strength;
};

// src: PC_PDB_2019 0x141f93520
float hknpMalleableConstraintData::getStrength() const {
    return m_strength;
}
}   // namespace f4m_141f93520

// @f4 0x141f93520
// hknpMalleableConstraintData::getType   hknpbridgeconstraintatom.cpp:88
namespace f4m_141f93530 {
// hknpMalleableConstraintData::getType - virtual function slot 4.
// Returns the constraint data type identifier (hknpConstraintDataTypes enum value).
// src: PC_PDB_2019 0x141f93530
int hknpMalleableConstraintData_getType()
{
    return 13;
}
}   // namespace f4m_141f93530

// @f4 0x141f93530
// hknpMalleableConstraintData::getConstraintInfo   hknpbridgeconstraintatom.cpp:50
namespace f4m_141f93540 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
    unsigned char m20; // +0x20
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5(void*);
};

struct Object3
{
    uint8_t pad0[0x10];
    void* m10; // +0x10
    int m18; // +0x18
};


void* hknpMalleableConstraintData_getConstraintInfo(Object* apArg1, Object3* apArg2)
{
    apArg1->m18->vf5(apArg2);
    apArg2->m10 = &apArg1->m20;
    apArg2->m18 = 0x18;
    return &apArg1->m20;
}
}   // namespace f4m_141f93540

// @f4 0x141f93570
// hknpMalleableConstraintData::isValid   hknpbridgeconstraintatom.cpp:83
namespace f4m_141f93580 {
struct Object;
struct Object2;

struct Object
{
    uint8_t pad0[0x18];
    Object2* m18; // +0x18
};

struct Object2
{
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void vf6(void*);
};


void* hknpMalleableConstraintData_isValid(Object* apArg1, void* apArg2)
{
    apArg1->m18->vf6(apArg2);
    return apArg2;
}
}   // namespace f4m_141f93580

// @f4 0x141f935a0
// hknpMalleableConstraintData::getRuntimeInfo   hknpbridgeconstraintatom.cpp:58
namespace f4m_141f935b0 {
// src: PC_PDB_2019 0x141f935b0

// A one-byte boolean the engine passes by value.
class hkBool
{
public:
    char m_bool;  // 0x00
};

// The constraint data interface; only the runtime-info slot this forwarder reaches is described.
class hkpConstraintData
{
public:
    struct RuntimeInfo
    {
        int m_sizeOfExternalRuntime;  // 0x00
        int m_numSolverResults;       // 0x04
    };

    virtual void V00();
    virtual void V01();
    virtual void V02();
    virtual void V03();
    virtual void V04();
    virtual void V05();
    virtual void V06();
    virtual void V07();
    virtual void V08();
    virtual void V09();
    virtual void V10();
    virtual void V11();
    virtual void V12();
    virtual void V13();
    virtual void V14();
    virtual void V15();
    virtual void V16();
    virtual void V17();
    virtual void getRuntimeInfo(hkBool wantRuntime, RuntimeInfo& infoOut) const;  // 0x90
};

// The wrapper keeps the constraint data it stands for.
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    unsigned char m_unk010[0x10];        // 0x08
    hkpConstraintData* m_constraintData;  // 0x18
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    virtual void getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const;
};

void hknpMalleableConstraintData::getRuntimeInfo(hkBool wantRuntime, hkpConstraintData::RuntimeInfo& infoOut) const
{
    m_constraintData->getRuntimeInfo(wantRuntime, infoOut);
}
}   // namespace f4m_141f935b0

// @f4 0x141f935c0
// hknpMalleableConstraintData::buildJacobian   hknpbridgeconstraintatom.cpp:63
namespace f4m_141f935d0 {
struct hkpConstraintAtom;
struct hkpVelocityAccumulator;
struct hkTransformf;
class hkpConstraintInstance;
struct hkpViolatedConstraintArray;
class hkpConstraintRuntime;
class hkpJacobianSchema;

// src: Havok (hkSimdFloat32)
struct __declspec(align(16)) hkSimdFloat32
{
    float m_real[4];
};

// src: PC_PDB_2019 (hkpConstraintQueryStepInfo)
class hkpConstraintQueryStepInfo
{
public:
    float m_substepDeltaTime;               // 00
    float m_microStepDeltaTime;             // 04
    float m_substepInvDeltaTime;            // 08
    float m_frameDeltaTime;                 // 0c
    float m_frameInvDeltaTime;              // 10
    float m_invNumSteps;                    // 14
    float m_invNumStepsTimesMicroSteps;     // 18
    float m_maxConstraintViolationSqrd;     // 1c
    float m_rhsFactor;                      // 20
    float m_virtMassFactor;                 // 24
    float m_frictionRhsFactor;              // 28
};

// src: PC_PDB_2019 (hkpConstraintQueryIn)
class hkpConstraintQueryIn : public hkpConstraintQueryStepInfo
{
public:
    const hkpVelocityAccumulator* m_bodyA;              // 30
    const hkpVelocityAccumulator* m_bodyB;              // 38
    const hkTransformf* m_transformA;                   // 40
    const hkTransformf* m_transformB;                   // 48
    float m_tau;                                        // 50
    float m_damping;                                    // 54
    hkSimdFloat32 m_maxConstraintViolationSqrdSimd;     // 60
    hkpConstraintInstance* m_constraintInstance;        // 70
    hkpViolatedConstraintArray* m_violatedConstraints;  // 78
    unsigned int m_accumulatorAIndex;                   // 80
    unsigned int m_accumulatorBIndex;                   // 84
    void* m_beginConstraints;                           // 88
};

// src: PC_PDB_2019 (hkpConstraintQueryOut)
class hkpConstraintQueryOut
{
public:
    hkpJacobianSchema* m_jacobianSchemas;           // 00
    hkpConstraintRuntime* m_constraintRuntime;      // 08
    void* m_constraintRuntimeInMainMemory;          // 10
};

// src: Havok (hkpConstraintInfo)
struct hkpConstraintInfo
{
    int m_maxSizeOfSchema;      // 00
    int m_sizeOfSchemas;        // 04
    int m_numSolverResults;     // 08
    int m_numSolverElemTemps;   // 0c
};

// src: Havok (hkpConstraintData)
class hkpConstraintData
{
public:
    // src: Havok (hkpConstraintData::ConstraintInfo)
    struct ConstraintInfo : public hkpConstraintInfo
    {
        ConstraintInfo() : m_extraSchemaInfo(0) {}

        hkpConstraintAtom* m_atoms;     // 10
        int m_sizeOfAllAtoms;           // 18
        int m_extraSchemaInfo;          // 1c
    };

    virtual ~hkpConstraintData();
    virtual void __first_virtual_table_function__();
    virtual const void* getClassType() const;
    virtual void calcContentStatistics(void* collector, const void* cls) const;
    virtual int getType() const;
    virtual void getConstraintInfo(ConstraintInfo& infoOut) const;

    unsigned int m_memSizeAndRefCount;  // 08
    unsigned __int64 m_userData;        // 10
};

// src: Havok (hkpWrappedConstraintData)
class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    hkpConstraintData* m_constraintData;    // 18
};

// src: Havok (hknpBridgeConstraintAtom)
struct hknpBridgeConstraintAtom
{
    unsigned short m_type;                  // 00
    void* m_buildJacobianFunc;              // 08
    hkpConstraintData* m_constraintData;    // 10
};

// src: PC_PDB_2019 (hknpMalleableConstraintData)
class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    virtual void buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

    hknpBridgeConstraintAtom m_atom;    // 20
    bool m_wantsRuntime;                // 38
    float m_strength;                   // 3c
};

// src: Havok
void hknpSolverBuildJacobianFromAtomsNotContact(const hkpConstraintAtom* atoms, int sizeOfAllAtoms, const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out);

// src: PC_PDB_2019 0x141f935d0
void hknpMalleableConstraintData::buildJacobian(const hkpConstraintQueryIn& in, hkpConstraintQueryOut& out)
{
    hkpConstraintQueryIn min = in;
    min.m_virtMassFactor = min.m_virtMassFactor * m_strength;

    ConstraintInfo info;
    m_constraintData->getConstraintInfo(info);
    hknpSolverBuildJacobianFromAtomsNotContact(info.m_atoms, info.m_sizeOfAllAtoms, min, out);
}
}   // namespace f4m_141f935d0

// @f4 0x141f93670
// hknpMalleableConstraintData::deepClone   hknpbridgeconstraintatom.cpp:95
namespace f4m_141f93680 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern unsigned long hkMemoryRouter_s_memoryRouter;     // hkMemoryRouter TLS index

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
};

class hkMemoryRouter
{
public:
    static hkMemoryRouter& getInstance() { return *(hkMemoryRouter*)TlsGetValue(hkMemoryRouter_s_memoryRouter); }
    hkMemoryAllocator& heap() { return *m_heap; }

    char pad00[0x58];
    hkMemoryAllocator* m_heap;          // 0x58
};

struct hkBool
{
    operator bool() const { return m_bool != 0; }
    char m_bool;
};

class hkBaseObject
{
public:
    virtual ~hkBaseObject() throw() {}
};

class __declspec(novtable) hkReferencedObject : public hkBaseObject
{
public:
    virtual void Slot1();
    virtual void Slot2();
    virtual void deleteThisReferencedObject();   // 0x18

    void removeReference()
    {
        if (m_memSizeAndFlags)
        {
            long expected;
            long updated;
            do
            {
                expected = m_refAndSize;
                updated = (((expected - 1) ^ expected) & 0xffff) ^ expected;
            } while (_InterlockedCompareExchange(&m_refAndSize, updated, expected) != expected);
            if ((updated & 0xffff) == 0)
                deleteThisReferencedObject();
        }
    }

    union
    {
        long m_refAndSize;
        struct
        {
            uint16_t m_referenceCount;
            uint16_t m_memSizeAndFlags;
        };
    };
};

class __declspec(novtable) hkpConstraintData : public hkReferencedObject
{
public:
    virtual void Slot4();
    virtual void Slot5();
    virtual void Slot6();
    virtual void Slot7();
    virtual void Slot8();
    virtual void Slot9();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void Slot17();
    virtual void Slot18();
    virtual void Slot19();
    virtual void Slot20();
    virtual void Slot21();
    virtual void Slot22();
    virtual void Slot23();
    char pad10[8];                      // 0x10
};

template <class T>
struct hkRefPtr
{
    T* m_pntr;
};

namespace hkpConstraintDataUtils
{
hkpConstraintData* deepClone(const hkpConstraintData* data);
}

class hkpWrappedConstraintData : public hkpConstraintData
{
public:
    virtual hkpConstraintData* getWrappedConstraintData() const;    // 0xc0
    virtual void Slot25();
    virtual hkpWrappedConstraintData* deepClone() const;            // 0xd0

    hkRefPtr<hkpConstraintData> m_constraintData;   // 0x18
};

class hknpMalleableConstraintData : public hkpWrappedConstraintData
{
public:
    hknpMalleableConstraintData(hkpConstraintData* constraintData, bool wantsRuntime) throw();
    virtual hkpWrappedConstraintData* deepClone() const;
    float getStrength() const throw();

    static void* operator new(size_t nbytes) throw()
    {
        return hkMemoryRouter::getInstance().heap().blockAlloc((int)nbytes);
    }
    static void operator delete(void*, size_t) {}

    char m_atom[0x18];                  // 0x20
    hkBool m_wantsRuntime;              // 0x38
    float m_strength;                   // 0x3c
};

void hknpMalleableConstraintData_setStrength(hknpMalleableConstraintData* data, float strength) throw();   // setStrength

// src: PC_PDB_2019 0x141f93680
hkpWrappedConstraintData* hknpMalleableConstraintData::deepClone() const
{
    hkpConstraintData* clonedData = hkpConstraintDataUtils::deepClone(getWrappedConstraintData());
    hknpMalleableConstraintData* clone = new hknpMalleableConstraintData(clonedData, m_wantsRuntime);
    clonedData->removeReference();
    hknpMalleableConstraintData_setStrength(clone, getStrength());
    return clone;
}
}   // namespace f4m_141f93680

// @f4 0x141f93730
// hknpMalleableConstraintData::operator new   hknpbridgeconstraintatom.h:56
namespace f4m_141f93740 {
// Passes a value to the current thread's handler (vtable slot 1); the thread's data comes from a TLS slot.

typedef unsigned int uint32_t;

extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long index);

extern uint32_t hkMemoryRouter_s_memoryRouter;  // the TLS slot of the thread data

class Handler
{
public:
    virtual void FirstFunction();  // slot 0, not used here
    virtual void Handle(uint32_t value);
};

struct ThreadData
{
    unsigned char unknown000[0x58];
    Handler* handler;
};

void hknpMalleableConstraintData_op_new(unsigned long long value)
{
    ThreadData* data = static_cast<ThreadData*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
    data->handler->Handle(static_cast<uint32_t>(value));
}
}   // namespace f4m_141f93740

// @f4 0x141f93760
// hknpMalleableConstraintData::operator delete   hknpbridgeconstraintatom.h:56
namespace f4m_141f93770 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(unsigned long dwTlsIndex);

extern unsigned long hkMemoryRouter_s_memoryRouter;

struct GameObject
{
    uint8_t unknown000[0xa];
    uint16_t storedIndex;
};

struct Handler;

struct ThreadData
{
    uint8_t unknown000[0x58];
    Handler* handler;
};

struct Handler
{
    virtual void unknown000();
    virtual void unknown008();
    virtual void unknown010(GameObject* object, unsigned int index);
};

void hknpMalleableConstraintData_op_delete(GameObject* object, uint64_t index)
{
    uint16_t stored = object->storedIndex;
    if (stored != 0xffff)
        index = stored;
    ThreadData* data = (ThreadData*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Handler* handler = data->handler;
    handler->unknown010(object, (unsigned int)index);
}
}   // namespace f4m_141f93770

// @f4 0x141f937b0
// hknpMalleableConstraintData::`scalar deleting destructor'
namespace f4m_141f937c0 {
extern "C" __declspec(dllimport) void* __stdcall TlsGetValue(uint32_t dwTlsIndex);
extern "C" uint32_t hkMemoryRouter_s_memoryRouter;
extern "C" void hknpMalleableConstraintData_dtor(void* self);

struct Allocator {
    virtual void v0();
    virtual void v1();
    virtual void Free(void* p, uint32_t size);
};

struct TlsBlock {
    uint8_t unk00[0x58];
    Allocator* alloc58;
};

struct hkObj {
    void* vtbl;
    uint16_t unk08;
    uint16_t memSizeAndFlags;
};

hkObj* target_141f937c0(hkObj* self, uint32_t flags) {
    hknpMalleableConstraintData_dtor(self);
    if (flags & 1) {
        uint16_t sz = self->memSizeAndFlags;
        uint32_t allocSize = (sz == 0xffff) ? 0x40 : sz;
        TlsBlock* tls = reinterpret_cast<TlsBlock*>(TlsGetValue(hkMemoryRouter_s_memoryRouter));
        tls->alloc58->Free(self, allocSize);
    }
    return self;
}
}   // namespace f4m_141f937c0
