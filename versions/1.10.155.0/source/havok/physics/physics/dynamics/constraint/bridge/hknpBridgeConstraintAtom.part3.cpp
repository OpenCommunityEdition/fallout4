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
