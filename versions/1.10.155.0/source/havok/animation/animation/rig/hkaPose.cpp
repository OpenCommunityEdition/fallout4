#include "f4_common.h"
#include <xmmintrin.h>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include <emmintrin.h>

// @f4 0x1418bc800
// hkaPose::hkaPose   hkapose.cpp:23
namespace f4m_1418bc810 {
class hkaSkeleton
{
public:
    unsigned char m_pad_0000[136];
};

class hkQsTransformf
{
public:
    float m_translation[4];                                 // +0x00
    float m_rotation[4];                                    // +0x10
    float m_scale[4];                                       // +0x20
};

template <class T>
class hkArrayBase
{
public:
    T* m_data;                                              // +0x00
    int m_size;                                             // +0x08
    int m_capacityAndFlags;                                 // +0x0C
};

template <class T>
class hkArray : public hkArrayBase<T>
{
public:
    hkArray()
    {
        m_data = 0;
        m_size = 0;
        m_capacityAndFlags = static_cast<int>(0x80000000u);
    }
};

class hkaPose
{
public:
    enum PoseSpace
    {
        POSE_SPACE_LOCAL = 0,
        POSE_SPACE_MODEL = 1
    };

    hkaPose(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose);

private:
    void init(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose);

public:
    hkaSkeleton const* m_skeleton;                          // +0x00
    hkArray<hkQsTransformf> m_localPose;                    // +0x08
    hkArray<hkQsTransformf> m_modelPose;                    // +0x18
    hkArray<unsigned int> m_boneFlags;                      // +0x28
    bool m_modelInSync;                                     // +0x38
    bool m_localInSync;                                     // +0x39
    hkArray<float> m_floatSlotValues;                       // +0x40
};

// src: PC_PDB_2019 0x1418bc810
hkaPose::hkaPose(PoseSpace space, hkaSkeleton const* skeleton, hkArrayBase<hkQsTransformf> const& pose)
    : m_skeleton(skeleton)
    , m_localPose()
    , m_modelPose()
    , m_boneFlags()
    , m_floatSlotValues()
{
    init(space, skeleton, pose);
}
}   // namespace f4m_1418bc810

// @f4 0x1418bc860
// hkaPose::hkaPose   hkapose.cpp:30
namespace f4m_1418bc870 {
template <typename T>
class hkArrayBase {
public:
    enum { DONT_DEALLOCATE_FLAG = 0x80000000 };
    hkArrayBase() : m_data(0), m_size(0), m_capacityAndFlags(DONT_DEALLOCATE_FLAG) {}
    hkArrayBase(T* buffer, int size, int capacity) : m_data(buffer), m_size(size), m_capacityAndFlags(capacity | DONT_DEALLOCATE_FLAG) {}
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T> class hkArray : public hkArrayBase<T> {};
class hkQsTransformf { public: __m128 m_translation, m_rotation, m_scale; };
class hkaSkeleton;
class hkaPose {
public:
    enum PoseSpace { MODEL_SPACE, LOCAL_SPACE };
    hkaPose(PoseSpace space, const hkaSkeleton* skeleton, const hkQsTransformf* pose, int numBones);
private:
    void init(PoseSpace space, const hkaSkeleton* skeleton, const hkArrayBase<hkQsTransformf>& pose);
public:
    const hkaSkeleton* m_skeleton;          // 00
    hkArray<hkQsTransformf> m_localPose;    // 08
    hkArray<hkQsTransformf> m_modelPose;    // 18
    hkArray<unsigned> m_boneFlags;          // 28
    bool m_modelInSync;                     // 38
    bool m_localInSync;                     // 39
    hkArray<float> m_floatSlotValues;       // 40
};

// src: PC_PDB_2019 0x1418bc870
hkaPose::hkaPose(PoseSpace space, const hkaSkeleton* skeleton, const hkQsTransformf* pose, int numBones) : m_skeleton(skeleton) {
    hkArrayBase<hkQsTransformf> poseArray(const_cast<hkQsTransformf*>(pose), numBones, numBones);
    init(space, skeleton, poseArray);
}
}   // namespace f4m_1418bc870

// @f4 0x1418bc8e0
// hkaPose::getSyncedPoseLocalSpace   hkapose.cpp:147
namespace f4m_1418bc8f0 {
struct Object;

struct Object
{
    uint8_t pad0[0x8];
    unsigned char m8; // +0x8
};

void hkaPose_syncLocalSpace(void*);

void* hkaPose_getSyncedPoseLocalSpace(Object* apArg1)
{
    hkaPose_syncLocalSpace(apArg1);
    return &apArg1->m8;
}
}   // namespace f4m_1418bc8f0

// @f4 0x1418bc900
// hkaPose::getSyncedPoseModelSpace   hkapose.cpp:193
namespace f4m_1418bc910 {
struct Object;

struct Object
{
    uint8_t pad0[0x18];
    unsigned char m18; // +0x18
};

void hkaPose_syncModelSpace(void*);

void* hkaPose_getSyncedPoseModelSpace(Object* apArg1)
{
    hkaPose_syncModelSpace(apArg1);
    return &apArg1->m18;
}
}   // namespace f4m_1418bc910

// @f4 0x1418bc920
// hkaPose::setPoseLocalSpace   hkapose.cpp:242
namespace f4m_1418bc930 {
class hkaBone
{
public:
    const char* m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject
{
public:
    const char* m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    enum
    {
        BONE_LOCAL = 2
    };

    void setPoseLocalSpace(hkArrayBase<hkQsTransformf> const& poseLocal);

private:
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<unsigned int> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

// src: PC_PDB_2019 0x1418bc930
void hkaPose::setPoseLocalSpace(hkArrayBase<hkQsTransformf> const& poseLocal)
{
    const int numBones = m_skeleton->m_bones.getSize();
    hkString::memCpy16(m_localPose.begin(), poseLocal.begin(), numBones * (sizeof(hkQsTransformf) / 16));

    for (int i = 0; i < numBones; ++i)
    {
        m_boneFlags[i] = BONE_LOCAL;
    }

    m_modelInSync = false;
    m_localInSync = true;
}
}   // namespace f4m_1418bc930

// @f4 0x1418bc990
// hkaPose::setPoseModelSpace   hkapose.cpp:262
namespace f4m_1418bc9a0 {
class hkaBone;

class hkaSkeleton : public hkReferencedObject
{
public:
    hkStringPtr m_name;
    hkArray<short> m_parentIndices;
    hkArray<hkaBone> m_bones;
};

class hkaPose
{
public:
    void setPoseModelSpace(const hkArrayBase<hkQsTransformf>& poseModel);

private:
    enum BoneFlag { LOCAL_DIRTY = 1 };

    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf> m_localPose;
    hkArray<hkQsTransformf> m_modelPose;
    hkArray<unsigned int> m_boneFlags;
    hkBool m_modelInSync;
    hkBool m_localInSync;
    hkArray<float> m_floatSlotValues;
};

// src: PC_PDB_2019 0x1418bc9a0
void hkaPose::setPoseModelSpace(const hkArrayBase<hkQsTransformf>& poseModel)
{
    const hkLong numBones = m_skeleton->m_bones.getSize();
    hkString::memCpy16(m_modelPose.begin(), poseModel.begin(),
                      static_cast<int>(numBones) * (sizeof(hkQsTransformf) / 16));
    for (hkLong bone = 0; bone < numBones; ++bone) {
        m_boneFlags.begin()[bone] = LOCAL_DIRTY;
    }
    m_modelInSync = true;
    m_localInSync = false;
}
}   // namespace f4m_1418bc9a0

// @f4 0x1418bd740
// hkaPose::accessSyncedPoseLocalSpace   hkapose.cpp:326
namespace f4m_1418bd750 {
void hkaPose_syncLocalSpace(void*);
void hkaPose_accessUnsyncedPoseLocalSpace(void*);

void hkaPose_accessSyncedPoseLocalSpace(void* apArg1)
{
    hkaPose_syncLocalSpace(apArg1);
    hkaPose_accessUnsyncedPoseLocalSpace(apArg1);
}
}   // namespace f4m_1418bd750

// @f4 0x1418bd770
// hkaPose::accessSyncedPoseModelSpace   hkapose.cpp:334
namespace f4m_1418bd780 {
void hkaPose_syncModelSpace(void*);
void hkaPose_accessUnsyncedPoseModelSpace(void*);

void hkaPose_accessSyncedPoseModelSpace(void* apArg1)
{
    hkaPose_syncModelSpace(apArg1);
    hkaPose_accessUnsyncedPoseModelSpace(apArg1);
}
}   // namespace f4m_1418bd780

// @f4 0x1418bd7a0
// hkaPose::accessUnsyncedPoseLocalSpace   hkapose.cpp:342
namespace f4m_1418bd7b0 {
struct Inner_1418bd7b0
{
    char unk00[0x30];
    int count;           
};

struct Owner_1418bd7b0
{
    Inner_1418bd7b0* inner;   
    char unk08[0x20];
    int* items;               
    char unk30[0x08];
    uint8_t flag38;           
    uint8_t flag39;           
};

Owner_1418bd7b0* hkaPose_accessUnsyncedPoseLocalSpace(Owner_1418bd7b0* owner)
{
    int count = owner->inner->count;
    for (int i = 0; i < count; ++i)
        owner->items[i] = 2;
    owner->flag38 = 0;
    owner->flag39 = 1;
    return (Owner_1418bd7b0*)((char*)owner + 8);
}
}   // namespace f4m_1418bd7b0

// @f4 0x1418bd7e0
// hkaPose::accessUnsyncedPoseModelSpace   hkapose.cpp:358
namespace f4m_1418bd7f0 {
class hkQsTransformf;
struct hkContainerHeapAllocator;

template <typename T, typename Allocator = hkContainerHeapAllocator>
class hkArray {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

class hkaSkeleton {
public:
    uint8_t pad00[0x30];
    int m_numBones;
};

class hkaPose {
public:
    const hkaSkeleton* m_skeleton;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_localPose;
    hkArray<hkQsTransformf, hkContainerHeapAllocator> m_modelPose;
    hkArray<unsigned int, hkContainerHeapAllocator> m_boneFlags;
    bool m_modelInSync;
    bool m_localInSync;

    hkArray<hkQsTransformf, hkContainerHeapAllocator>& accessUnsyncedPoseModelSpace();
};

// src: PC_PDB_2019 0x1418bd7f0
hkArray<hkQsTransformf, hkContainerHeapAllocator>& hkaPose::accessUnsyncedPoseModelSpace() {
    int numBones = m_skeleton->m_numBones;
    for (int i = 0; i < numBones; ++i) {
        m_boneFlags.m_data[i] = 1;
    }
    m_modelInSync = true;
    m_localInSync = false;
    return m_modelPose;
}
}   // namespace f4m_1418bd7f0

// @f4 0x1418bd820
// hkaPose::setToReferencePose   hkapose.cpp:452
namespace f4m_1418bd830 {
class hkaBone;

// Havok 2014.1 hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
	public:
		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
};

// Havok 2014.1 hkaPose.h
class hkaPose
{
	public:
		void setToReferencePose();

		typedef hkUint32 hkaPoseFlag;

		const hkaSkeleton* m_skeleton;
		mutable hkArray<hkQsTransform> m_localPose;
		mutable hkArray<hkQsTransform> m_modelPose;
		mutable hkArray<hkaPoseFlag> m_boneFlags;
		mutable hkBool m_modelInSync;
		mutable hkBool m_localInSync;
		hkArray<hkReal> m_floatSlotValues;

		enum
		{
			F_BONE_LOCAL_DIRTY = 0x1,
			F_BONE_MODEL_DIRTY = 0x2,
		};
};

// src: PC_PDB_2019 0x1418bd830
void hkaPose::setToReferencePose()
{
	hkString::memCpy16(m_localPose.begin(), m_skeleton->m_referencePose.begin(), m_skeleton->m_bones.getSize() * (sizeof(hkQsTransform) / 16));

	for (int i = 0; i < m_skeleton->m_bones.getSize(); i++)
	{
		m_boneFlags[i] = F_BONE_MODEL_DIRTY;
	}

	m_modelInSync = false;
	m_localInSync = true;

	for (int f = 0; f < m_skeleton->m_floatSlots.getSize(); f++)
	{
		m_floatSlotValues[f] = 0.0f;
	}
}
}   // namespace f4m_1418bd830

// @f4 0x1418bd8c0
// hkaPose::enforceSkeletonConstraintsLocalSpace   hkapose.cpp:474
namespace f4m_1418bd8d0 {
// Havok 2014.1 hkaBone.h
class hkaBone
{
	public:
		hkStringPtr m_name;
		hkBool m_lockTranslation;
};

// Havok 2014.1 hkaSkeleton.h
class hkaSkeleton : public hkReferencedObject
{
	public:
		hkStringPtr m_name;
		hkArray<hkInt16> m_parentIndices;
		hkArray<hkaBone> m_bones;
		hkArray<hkQsTransform> m_referencePose;
		hkArray<hkReal> m_referenceFloats;
		hkArray<hkStringPtr> m_floatSlots;
};

// Havok 2014.1 hkaPose.h
class hkaPose
{
	public:
		void syncLocalSpace() const;
		void enforceSkeletonConstraintsLocalSpace();

	private:
		typedef hkUint32 hkaPoseFlag;

		const hkaSkeleton* m_skeleton;
		mutable hkArray<hkQsTransform> m_localPose;
		mutable hkArray<hkQsTransform> m_modelPose;
		mutable hkArray<hkaPoseFlag> m_boneFlags;
		mutable hkBool m_modelInSync;
		mutable hkBool m_localInSync;
		hkArray<hkReal> m_floatSlotValues;

		enum
		{
			F_BONE_LOCAL_DIRTY = 0x1,
			F_BONE_MODEL_DIRTY = 0x2,
			F_BONE_INTERNAL_FLAG1 = 0x4,
			F_BONE_INTERNAL_FLAG2 = 0x8,
			F_BONE_INTERNAL_FLAG3 = 0x10,
			M_BONE_INTERNAL_FLAGS = F_BONE_INTERNAL_FLAG1 | F_BONE_INTERNAL_FLAG2 | F_BONE_INTERNAL_FLAG3
		};

		// Havok 2014.1 hkaPose.inl
		__forceinline int isFlagOn(int boneIdx, hkaPoseFlag enumToCheck) const
		{
			return m_boneFlags[boneIdx] & enumToCheck;
		}

		__forceinline void setFlag(int boneIdx, hkaPoseFlag enumToCheck) const
		{
			m_boneFlags[boneIdx] |= enumToCheck;
		}

		__forceinline void clearInternalFlags() const
		{
			const int numBones = m_boneFlags.getSize();
			for (int i = 0; i < numBones; ++i)
			{
				m_boneFlags[i] &= (~M_BONE_INTERNAL_FLAGS);
			}
		}
};

// src: PC_PDB_2019 0x1418bd8d0
void hkaPose::enforceSkeletonConstraintsLocalSpace()
{
	const int numBones = m_skeleton->m_bones.getSize();

	syncLocalSpace();

	for (int boneIdx = 0; boneIdx < numBones; boneIdx++)
	{
		const hkaBone& bone = m_skeleton->m_bones[boneIdx];
		if (bone.m_lockTranslation)
		{
			m_localPose[boneIdx].m_translation = m_skeleton->m_referencePose[boneIdx].m_translation;
			setFlag(boneIdx, F_BONE_MODEL_DIRTY);
			setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
		}
		else
		{
			const hkInt16 parentIdx = m_skeleton->m_parentIndices[boneIdx];
			if ((parentIdx != -1) && isFlagOn(parentIdx, F_BONE_INTERNAL_FLAG1))
			{
				setFlag(boneIdx, F_BONE_MODEL_DIRTY);
				setFlag(boneIdx, F_BONE_INTERNAL_FLAG1);
			}
		}
	}

	clearInternalFlags();
}
}   // namespace f4m_1418bd8d0

// @f4 0x1418bd990
// hkaPose::enforceSkeletonConstraintsModelSpace   hkapose.cpp:511
namespace f4m_1418bd9a0 {
struct hkaBone {
    hkStringPtr m_name;
    hkBool m_lockTranslation;
};

class hkaSkeleton : public hkReferencedObject {
public:
    hkStringPtr m_name;
    hkArray<hkInt16> m_parentIndices;
    hkArray<hkaBone> m_bones;
    hkArray<hkQsTransformf> m_referencePose;
};

class hkaPose {
public:
    void syncModelSpace() const;
    void enforceSkeletonConstraintsModelSpace();

private:
    enum BoneFlags {
        F_BONE_LOCAL_DIRTY = 1,
        F_BONE_TRANSLATION_CHANGED = 4,
        F_BONE_TEMPORARY_MASK = 0x1c
    };

    const hkaSkeleton* m_skeleton;
    mutable hkArray<hkQsTransformf> m_localPose;
    mutable hkArray<hkQsTransformf> m_modelPose;
    mutable hkArray<hkUint32> m_boneFlags;
};

extern const hkQuadFloat32 DAT_143828570; // Broadcast 0.5 in the Havok SIMD constant table.

static inline void rotateDirection(hkVector4f& result, hkQuaternionfParameter rotation, hkVector4fParameter direction)
{
    const hkSimdFloat32 real = rotation.m_vec.getComponent<3>();
    hkSimdFloat32 half;
    half.m_real = DAT_143828570;
    const hkSimdFloat32 realScale = real * real - half;
    hkVector4f halfResult;
    halfResult.setMul(direction, realScale);
    halfResult.addMul(rotation.getImag(), rotation.getImag().dot<3>(direction));
    hkVector4f cross;
    cross.setCross(rotation.getImag(), direction);
    halfResult.addMul(cross, real);
    result.setAdd(halfResult, halfResult);
}

// src: PC_PDB_2019 0x1418bd9a0
void hkaPose::enforceSkeletonConstraintsModelSpace()
{
    const int numBones = m_skeleton->m_bones.getSize();
    syncModelSpace();

    for (int bone = 0; bone < numBones; ++bone) {
        const hkInt16 parent = m_skeleton->m_parentIndices[bone];
        if (m_skeleton->m_bones[bone].m_lockTranslation) {
            const hkVector4f& referenceTranslation = m_skeleton->m_referencePose[bone].m_translation;
            if (parent != -1) {
                const hkQsTransformf& parentTransform = m_modelPose[parent];
                hkVector4f& translation = m_modelPose[bone].m_translation;
                rotateDirection(translation, parentTransform.m_rotation, referenceTranslation);
                hkVector4f modelTranslation = parentTransform.m_translation;
                modelTranslation.add(m_modelPose[bone].m_translation);
                m_modelPose[bone].m_translation = modelTranslation;
            } else {
                m_modelPose[bone].m_translation = referenceTranslation;
            }
            m_boneFlags[bone] |= F_BONE_LOCAL_DIRTY;
            m_boneFlags[bone] |= F_BONE_TRANSLATION_CHANGED;
        } else if (parent != -1 && (m_boneFlags[parent] & F_BONE_TRANSLATION_CHANGED)) {
            m_boneFlags[bone] |= F_BONE_LOCAL_DIRTY;
        }
    }

    const int numFlags = m_boneFlags.getSize();
    for (int bone = 0; bone < numFlags; ++bone) {
        m_boneFlags[bone] &= ~F_BONE_TEMPORARY_MASK;
    }
}
}   // namespace f4m_1418bd9a0

// @f4 0x1418bdb10
// hkaPose::getModelSpaceAabb   hkapose.cpp:564
namespace f4m_1418bdb20 {
// src: PC_PDB_2019 0x1418bdb20
// The bounding box of a pose in the skeleton's model space: starts empty, makes sure the model pose is
// up to date, then grows over the translation of every bone's model-space transform.

extern __m128 DAT_143828660;    // FLT_MAX in every lane

class hkVector4f
{
public:
    __m128 m_quad;
};

class hkAabb
{
public:
    hkVector4f m_min;   // 0x00
    hkVector4f m_max;   // 0x10

    void setEmpty()
    {
        // All corners at the largest finite value; the maximum corner is the minimum with every sign bit flipped.
        m_min.m_quad = DAT_143828660;

        __m128i signBits = _mm_setzero_si128();
        signBits = _mm_insert_epi16(signBits, 0x8000, 1);
        m_max.m_quad = _mm_xor_ps(m_min.m_quad, _mm_castsi128_ps(_mm_shuffle_epi32(signBits, 0)));
    }
};

class hkQsTransformf
{
public:
    hkVector4f m_translation;    // 0x00
    hkVector4f m_rotation;       // 0x10
    hkVector4f m_scale;          // 0x20
};

template <typename T>
class hkArray
{
public:
    T& operator[](int i) { return m_data[i]; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;                 // 0x00
    int m_size;                // 0x08
    int m_capacityAndFlags;    // 0x0c
};

struct hkBone;

class hkBool
{
public:
    char m_bool;
};

class hkaSkeleton
{
public:
    void* m_vtable;                             // 0x00
    int m_referenceCount;                       // 0x08
    int m_pad0c;                                // 0x0c
    const char* m_name;                         // 0x10
    hkArray<short> m_parentIndices;             // 0x18
    hkArray<hkBone> m_bones;                    // 0x28
    hkArray<hkQsTransformf> m_referencePose;    // 0x38
};

class hkaPose
{
public:
    void getModelSpaceAabb(hkAabb& aabbOut) const;
    void syncModelSpace() const;

    const hkaSkeleton* m_skeleton;              // 0x00
    hkArray<hkQsTransformf> m_localPose;        // 0x08
    hkArray<hkQsTransformf> m_modelPose;        // 0x18
    hkArray<unsigned int> m_boneFlags;          // 0x28
    hkBool m_modelInSync;                       // 0x38
    hkBool m_localInSync;                       // 0x39
    hkArray<float> m_floatSlotValues;           // 0x40
};

void hkaPose::getModelSpaceAabb(hkAabb& aabbOut) const
{
    aabbOut.setEmpty();

    const int numBones = m_skeleton->m_bones.m_size;

    syncModelSpace();

    for (int i = 0; i < numBones; ++i)
    {
        const hkVector4f& translation = m_modelPose[i].m_translation;
        aabbOut.m_min.m_quad = _mm_min_ps(aabbOut.m_min.m_quad, translation.m_quad);
        aabbOut.m_max.m_quad = _mm_max_ps(aabbOut.m_max.m_quad, translation.m_quad);
    }
}
}   // namespace f4m_1418bdb20

// @f4 0x1418bdbb0
// hkaPose::init   hkapose.cpp:41
namespace f4m_1418bdbc0 {
// 0x1418bdbc0

extern char hkContainerHeapAllocator_s_alloc[];

struct hkaSkeleton {
    char pad00[0x30];
    int32_t numBones;
    char pad34[0x2c];
    int32_t numFloats;
};

class hkaPose {
public:
    const hkaSkeleton* skeleton;
    hkArrayBase<hkQsTransformf> modelPose;
    hkArrayBase<hkQsTransformf> localPose;
    hkArrayBase<uint32_t> boneFlags;
    char pad38[0x08];
    hkArrayBase<float> floatSlotValues;

    void setPoseLocalSpace(const hkArrayBase<hkQsTransformf>& pose);
    void setPoseModelSpace(const hkArrayBase<hkQsTransformf>& pose);
};

extern "C" void hkaPose_init(hkaPose* self, int32_t space, void*, const hkArrayBase<hkQsTransformf>& pose) {
    hkMemoryAllocator& alloc = *reinterpret_cast<hkMemoryAllocator*>(hkContainerHeapAllocator_s_alloc);
    int32_t numBones = self->skeleton->numBones;
    self->localPose._setSize(alloc, numBones);
    self->modelPose._setSize(alloc, numBones);
    self->boneFlags._setSize(alloc, numBones);

    if (space == 1) {
        self->setPoseLocalSpace(pose);
    } else {
        self->setPoseModelSpace(pose);
    }

    int32_t numFloats = self->skeleton->numFloats;
    int32_t rounded = (numFloats + 3) & ~3;
    self->floatSlotValues._reserveExactly(alloc, rounded);
    self->floatSlotValues._setSize(alloc, self->skeleton->numFloats, 0.0f);
}
}   // namespace f4m_1418bdbc0

// @f4 0x1418bdf90
// hkaPose::checkPoseValidity   hkapose.cpp:376
namespace f4m_1418bdfa0 {
struct Flags_1418bdfa0 {
    uint32_t unk00;
    uint32_t unk04;
    uint32_t unk08;
    uint32_t unk0c;
    uint32_t unk10;
    uint32_t unk14;
    uint32_t unk18;
    uint32_t unk1c;
    uint32_t unk20;
    uint32_t unk24;
    uint32_t* flags;
    uint8_t unk30;
    uint8_t unk31;
    uint8_t unk32;
    uint8_t unk33;
    uint8_t unk34;
    uint8_t unk35;
    uint8_t unk36;
    uint8_t unk37;
    uint8_t flag38;
    uint8_t flag39;
};

struct Header_1418bdfa0 {
    uint64_t unk00;
    uint64_t unk08;
    uint64_t unk10;
    uint64_t unk18;
    uint64_t unk20;
    uint64_t unk28;
    int32_t count30;
};

struct Result_1418bdfa0 {
    uint8_t value;
};

Result_1418bdfa0* hkaPose_checkPoseValidity(Flags_1418bdfa0* obj, Result_1418bdfa0* result)
{
    Header_1418bdfa0* header = *(Header_1418bdfa0**)obj;
    int32_t count = header->count30;

    for (int32_t i = 0; i < count; ++i) {
        uint32_t f = obj->flags[i];
        if ((f & 1) && (f & 2)) {
            result->value = 0;
            return result;
        }
    }

    if (obj->flag39) {
        for (int32_t i = 0; i < count; ++i) {
            if (obj->flags[i] & 1) {
                result->value = 0;
                return result;
            }
        }
    }

    if (obj->flag38) {
        for (int32_t i = 0; i < count; ++i) {
            if (obj->flags[i] & 2) {
                result->value = 0;
                return result;
            }
        }
    }

    result->value = 1;
    return result;
}
}   // namespace f4m_1418bdfa0

// @f4 0x1418be040
// hkaPose::checkPoseTransformsValidity   hkapose.cpp:422
namespace f4m_1418be050 {
// src: PC_PDB_2019 0x1418be050
// Havok/Animation/Animation/Rig/hkaPose.cpp: a pose is valid when no bone is dirty in both spaces and
// every clean transform (model or local) is finite and normalized.

// src: PC_PDB_2019 (hkBool)
class hkBool
{
public:
    hkBool(bool b) : m_bool(static_cast<char>(b)) {}

    char m_bool;
};

// src: Havok (hkArray, reduced)
template <typename T>
class hkArray
{
public:
    int getSize() const { return m_size; }
    const T& operator[](int i) const { return m_data[i]; }

    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};

// src: PC_PDB_2019 (hkQsTransformf, 48 bytes)
class hkQsTransformf
{
public:
    bool isOk(const float epsilon = 1e-3f) const;

    float m_translation[4];
    float m_rotation[4];
    float m_scale[4];
};

// src: PC_PDB_2019 (hkaBone)
struct hkaBone;

// src: PC_PDB_2019 (hkaSkeleton, reduced)
class hkaSkeleton
{
public:
    char m_pad[0x28];
    hkArray<hkaBone> m_bones;       // 0x28
};

// src: PC_PDB_2019 (hkaPose, reduced)
class hkaPose
{
public:
    enum PoseFlags
    {
        F_BONE_LOCAL_DIRTY = 0x1,
        F_BONE_MODEL_DIRTY = 0x2
    };

    hkBool checkPoseTransformsValidity() const;

    const hkaSkeleton* m_skeleton;          // 0x00
    hkArray<hkQsTransformf> m_localPose;    // 0x08
    hkArray<hkQsTransformf> m_modelPose;    // 0x18
    hkArray<unsigned int> m_boneFlags;      // 0x28
    bool m_modelInSync;                     // 0x38
    bool m_localInSync;                     // 0x39
    hkArray<float> m_floatSlotValues;       // 0x40
};

hkBool hkaPose::checkPoseTransformsValidity() const
{
    const int numBones = m_skeleton->m_bones.getSize();
    for (int i = 0; i < numBones; i++)
    {
        const unsigned int flags = m_boneFlags[i];
        if ((flags & F_BONE_MODEL_DIRTY) && (flags & F_BONE_LOCAL_DIRTY))
        {
            return false;
        }
        if (!(flags & F_BONE_MODEL_DIRTY))
        {
            if (!m_modelPose[i].isOk())
            {
                return false;
            }
        }
        if (!(m_boneFlags[i] & F_BONE_LOCAL_DIRTY))
        {
            if (!m_localPose[i].isOk())
            {
                return false;
            }
        }
    }
    return true;
}
}   // namespace f4m_1418be050

// @f4 0x1418be110
// hkArrayBase<float>::_reserveExactly   hkarray.inl:65
namespace f4m_1418be120 {
// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h
// src: PC_PDB_2019 0x1418be120 (struct hkResult hkArrayBase<float>::_reserveExactly(class hkMemoryAllocator &,int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

template hkResult hkArrayBase<float>::_reserveExactly(hkMemoryAllocator& alloc, int n);
}   // namespace f4m_1418be120

// @f4 0x1418be1b0
// hkaPose::makeFirstChildrenModelSpace   hkapose.inl:173
namespace f4m_1418be1c0 {
extern void hkaPose_calculateBoneModelSpace(uint64_t, uint32_t);

void hkaPose_makeFirstChildrenModelSpace(int64_t *argument1,int argument2)
{
  int value1;
  int64_t value2;
  int value3;

  value3 = argument2 + 1;
  value1 = *(int *)(*argument1 + 0x30);
  for (value2 = (int64_t)value3; value2 < value1; value2 = value2 + 1) {
    if (*(short *)(*(int64_t *)(*argument1 + 0x18) + value2 * 2) == argument2) {
      if ((*(uint8_t *)(argument1[5] + value2 * 4) & 2) != 0) {
        hkaPose_calculateBoneModelSpace((uint64_t)(argument1), (uint32_t)(value3));
      }
      *(uint32_t *)(argument1[5] + value2 * 4) = 1;
      *(uint8_t *)((int64_t)argument1 + 0x39) = 0;
    }
    value3 = value3 + 1;
  }
  return;
}
}   // namespace f4m_1418be1c0

// @f4 0x1418be250
// hkArray<float,hkContainerHeapAllocator>::reserveExactly   hkarray.h:347
namespace f4m_1418be260 {
// The static member hkContainerHeapAllocator::s_alloc, declared as a placeholder global because the checker binds only placeholders.

// src: Havok 2014.1.0 SDK, Common/Base/Container/Array/hkArray.h and hkArray.inl,
// Common/Base/Container/Array/hkArrayUtil.h,
// Common/Base/Types/hkBaseTypes.h,
// Common/Base/Container/hkContainerAllocators.h
// src: PC_PDB_2019 0x1418be260 (struct hkResult hkArray<float,struct hkContainerHeapAllocator>::reserveExactly(int)); 0x1414d7140 (hkArrayUtil::_reserve)

class hkMemoryAllocator;

enum hkResultEnum
{
    HK_SUCCESS = 0,
};

struct hkResult
{
    hkResult() {}
    hkResult(hkResultEnum b) { m_enum = b; }

    hkResultEnum m_enum;
};

struct hkArrayUtil
{
    static hkResult _reserve(hkMemoryAllocator& a, void* array, int reqElem, int sizeElem);
};

template <typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = int(0x3FFFFFFF) };

    int getCapacity() const { return (m_capacityAndFlags & static_cast<int>(CAPACITY_MASK)); }
    hkResult _reserveExactly(hkMemoryAllocator& alloc, int n);

    uint8_t unknown000[0xc];
    int m_capacityAndFlags;
};

template <typename T>
hkResult hkArrayBase<T>::_reserveExactly(hkMemoryAllocator& alloc, int n)
{
    if (getCapacity() < n)
    {
        return hkArrayUtil::_reserve(alloc, this, n, sizeof(T));
    }

    return HK_SUCCESS;
}

extern hkMemoryAllocator hkContainerHeapAllocator_s_alloc;

struct hkContainerHeapAllocator
{
    hkMemoryAllocator& get(const void*) { return hkContainerHeapAllocator_s_alloc; }
};

template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T>
{
public:
    typedef Allocator AllocatorType;

    hkResult reserveExactly(int size);
};

template <typename T, typename Allocator>
hkResult hkArray<T, Allocator>::reserveExactly(int size)
{
    return hkArrayBase<T>::_reserveExactly(AllocatorType().get(this), size);
}

template hkResult hkArray<float, hkContainerHeapAllocator>::reserveExactly(int size);
}   // namespace f4m_1418be260
