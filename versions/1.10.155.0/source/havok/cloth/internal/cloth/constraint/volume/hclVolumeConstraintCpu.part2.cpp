#include "f4_common.h"
#include <intrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <xmmintrin.h>
#include <emmintrin.h>

// @f4 0x141f90cf0
// hclVolumeConstraint::hclVolumeConstraint   hclvolumeconstraintcpu.cpp:25
namespace f4m_141f90d00 {
class hclConstraintSet;
void hclConstraintSet_ctor(hclConstraintSet* constraint, uint32_t type);

class __declspec(novtable) hclConstraintSet
{
public:
    explicit hclConstraintSet(uint32_t type) { hclConstraintSet_ctor(this, type); }
    virtual ~hclConstraintSet() {}

private:
    uint32_t referenceCountAndFlags;
    const char* name;
    uint32_t constraintType;
};

template <class T>
struct ConstraintArray
{
    T* data;
    int32_t size;
    uint32_t capacityAndFlags;

    ConstraintArray() : data(0), size(0), capacityAndFlags(0x80000000u) {}
};

struct VolumeParticle;
struct VolumeTriangle;

class hclVolumeConstraint : public hclConstraintSet
{
public:
    hclVolumeConstraint() : hclConstraintSet(6) {}
    virtual ~hclVolumeConstraint() {}

    hclVolumeConstraint* hclVolumeConstraint_ctor();

private:
    ConstraintArray<VolumeParticle> particles;
    ConstraintArray<VolumeTriangle> triangles;
};

hclVolumeConstraint* hclVolumeConstraint::hclVolumeConstraint_ctor()
{
    this->hclVolumeConstraint::hclVolumeConstraint();
    return this;
}
}   // namespace f4m_141f90d00

// @f4 0x141f90d40
// hclVolumeConstraint::createInstanceData   hclvolumeconstraintcpu.cpp:29
namespace f4m_141f90d50 {
struct Object;
struct Object2;
struct Object3;

struct Object
{
    uint8_t pad0[0x58];
    Object2* m58; // +0x58
};

struct Object2
{
    virtual void vf0();
    virtual Object3* vf1(int);
};

struct Object3
{
    void* m0; // +0x0
    unsigned int m8; // +0x8
    uint8_t padc[0x4];
    __m128 m10; // +0x10
    __m128 m20; // +0x20
    __m128 m30; // +0x30
    __m128 m40; // +0x40
    __m128 m50; // +0x50
    __m128 m60; // +0x60
    __m128 m70; // +0x70
};


extern __m128 DAT_143828620;
extern __m128 DAT_143828630;
extern __m128 DAT_143828640;
extern int hkMemoryRouter_s_memoryRouter;
extern unsigned char DAT_142ea94f8[];
extern "C" __declspec(dllimport) Object* __stdcall TlsGetValue(int);

Object3* hclVolumeConstraint_createInstanceData()
{
    Object* result = (Object*)TlsGetValue(hkMemoryRouter_s_memoryRouter);
    Object3* result2 = (Object3*)result->m58->vf1(0x80);
    if (result2 != 0)
    {
        result2->m8 = 0xffff0001;
        result2->m0 = DAT_142ea94f8;
    }
    result2->m10 = DAT_143828620;
    result2->m20 = DAT_143828630;
    result2->m30 = DAT_143828640;
    result2->m40 = _mm_setzero_ps();
    result2->m50 = DAT_143828620;
    result2->m60 = DAT_143828630;
    result2->m70 = DAT_143828640;
    return result2;
}
}   // namespace f4m_141f90d50

// @f4 0x141f90dd0
// hclVolumeConstraint::spuSupported   hclvolumeconstraintcpu.cpp:39
namespace f4m_141f90de0 {
struct Bool_141f90de0 {
    char value;
    Bool_141f90de0(bool b) : value(b) {}
};

struct hclVolumeConstraint_141f90de0 {
    char unused0[0x28];
    int count;
    Bool_141f90de0 hclVolumeConstraint_spuSupported() const;
};

// src: RTTI (slot 5 of hclVolumeConstraint's vtable); the function's name is not known. Answers (as a one-byte boolean
// returned by value) whether the constraint's 32-byte entries fit in 0x4000 bytes.
Bool_141f90de0 hclVolumeConstraint_141f90de0::hclVolumeConstraint_spuSupported() const
{
    return Bool_141f90de0(static_cast<uint64_t>(count) * 32 <= 0x4000);
}
}   // namespace f4m_141f90de0

// @f4 0x141f90df0
// hclVolumeConstraint::spuElfsSupported   hclvolumeconstraintcpu.cpp:50
namespace f4m_141f90e00 {
class hclVolumeConstraint;

unsigned int hclVolumeConstraint_spuElfsSupported(const hclVolumeConstraint*)
{
    return 1u;
}
}   // namespace f4m_141f90e00

// @f4 0x141f90e00
// hclVolumeConstraint::apply   hclvolumeconstraintcpu.cpp:57
namespace f4m_141f90e10 {
extern unsigned long hkMonitorStream_m_instance; // Monitor stream TLS slot.
extern const char DAT_142c630d0[]; // Monitor stream timer-end command.

class hkMonitorStream
{
public:
    static hkMonitorStream* getInstancePtr()
    {
        return static_cast<hkMonitorStream*>(TlsGetValue(hkMonitorStream_m_instance));
    }

    void addTimer(const char* command)
    {
        if (m_end < m_capacity) {
            TimerCommand* timer = reinterpret_cast<TimerCommand*>(m_end);
            timer->m_command = command;
            timer->m_time = static_cast<unsigned int>(__rdtsc());
            m_end = reinterpret_cast<char*>(timer + 1);
        }
    }

private:
    struct TimerCommand
    {
        const char* m_command;
        unsigned int m_time;
        unsigned int m_time1;
    };

    char* m_start;
    char* m_end;
    char* m_capacityEnd;
    char* m_capacity;
};

class hclClothInstance;

class hclSimClothInstance : public hkReferencedObject
{
public:
    hkReferencedObject* getConstraintInstanceData(int constraintIndex) const
    {
        for (int index = 0; index < m_constraintInstanceDatas.getSize(); ++index) {
            if (m_constraintInstanceDatas[index].m_constraintIndex == constraintIndex) {
                return m_constraintInstanceDatas[index].m_data.val();
            }
        }
        return 0;
    }

    hkVector4f* getParticlePositions()
    {
        return m_particlePositions;
    }

private:
    struct ConstraintInstanceData
    {
        int m_constraintIndex;
        hkRefPtr<hkReferencedObject> m_data;
    };

    unsigned char unknownSimClothData[8];
    hkVector4f* m_particlePositions;
    unsigned char unknownParticleData[0x90];
    hkArray<ConstraintInstanceData, hkContainerHeapAllocator> m_constraintInstanceDatas;
};

class hclVolumeConstraintInstanceData : public hkReferencedObject
{
public:
    hkTransformf m_frame;
    hkMatrix3f m_previousRotation;
};

class hclVolumeConstraint : public hkReferencedObject
{
public:
    virtual void apply(hclSimClothInstance* simCloth, const hclClothInstance* cloth, int constraintIndex,
        float timestep, bool preserveVelocity) const;

protected:
    void _calculateFramePosition(hkTransformf& frame, const hkVector4f* positions) const;
    void _calculateFrameRotation(hkTransformf& frame, hkMatrix3f& previousRotation, const hkVector4f* positions) const;
    void _applyForcesCpu(const hkTransformf& frame, hkVector4f* positions, const hkSimdFloat32& timestep) const;
};

// src: PC_PDB_2019 0x141f90e10
void hclVolumeConstraint::apply(hclSimClothInstance* simCloth, const hclClothInstance*, int constraintIndex,
    float timestep, bool) const
{
    if (timestep > 0.0f) {
        hclVolumeConstraintInstanceData* data = static_cast<hclVolumeConstraintInstanceData*>(
            simCloth->getConstraintInstanceData(constraintIndex));
        hkMonitorStream* monitor = hkMonitorStream::getInstancePtr();
        monitor->addTimer("TtVolume Constraints");

        _calculateFramePosition(data->m_frame, simCloth->getParticlePositions());
        _calculateFrameRotation(data->m_frame, data->m_previousRotation, simCloth->getParticlePositions());
        _applyForcesCpu(data->m_frame, simCloth->getParticlePositions(), hkSimdFloat32::convert(_mm_set1_ps(timestep)));

        monitor->addTimer(DAT_142c630d0);
    }
}
}   // namespace f4m_141f90e10

// @f4 0x141f90f50
// hclVolumeConstraint::_applyForcesCpu   hclvolumeconstraintcpu.cpp:73
namespace f4m_141f90f60 {
// Havok Cloth: pulls particles towards their transformed volume-frame targets.
// Original source file: Havok/Cloth/Internal/Cloth/Constraint/Volume/hclVolumeConstraintCpu.cpp

class hclConstraintSet
{
public:
	void* m_vtable;
	hkUint8 m_base[0x18];
};

// src: PC_PDB_2019
class hclVolumeConstraint : public hclConstraintSet
{
public:
	struct FrameData
	{
		hkVector4f m_frameVector;
		hkUint16 m_particleIndex;
		hkReal m_weight;
	};

	struct ApplyData
	{
		hkVector4f m_frameVector;
		hkUint16 m_particleIndex;
		hkReal m_stiffness;
	};

	hkArray<FrameData, hkContainerHeapAllocator> m_frameDatas;
	hkArray<ApplyData, hkContainerHeapAllocator> m_applyDatas;

	void _applyForcesCpu(const hkTransformf& instanceTransform, hkVector4f* positionsInOut, const hkSimdFloat32& constraintStiffness) const;
};

// src: PC_PDB_2019 0x141f90f60
void hclVolumeConstraint::_applyForcesCpu(const hkTransformf& instanceTransform, hkVector4f* positionsInOut, const hkSimdFloat32& constraintStiffness) const
{
	const int numApplyDatas = m_applyDatas.getSize();
	const ApplyData* applyData = m_applyDatas.begin();
	for (int i = 0; i < numApplyDatas; i++, applyData++)
	{
		hkVector4f targetPos;
		targetPos.setTransformedPos(instanceTransform, applyData->m_frameVector);

		const hkSimdFloat32 stiffness(constraintStiffness.getReal() * applyData->m_stiffness);

		hkVector4f delta;
		delta.setSub(targetPos, positionsInOut[applyData->m_particleIndex]);
		positionsInOut[applyData->m_particleIndex].addMul(stiffness, delta);
	}
}
}   // namespace f4m_141f90f60
