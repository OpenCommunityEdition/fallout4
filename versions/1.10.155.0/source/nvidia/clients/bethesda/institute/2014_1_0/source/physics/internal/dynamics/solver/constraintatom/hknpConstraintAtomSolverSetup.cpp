#include "f4_common.h"
#include <cstdint>
#include <stdint.h>
#include <new>
#include "hkPlanarPrelude.h"
#include "havok_base.h"
#include "hknpSolverInfo.h"
#include <intrin.h>
#include <type_traits>

// @f4 0x1418f6ea0
// hknpConstraintAtomSolverSetup::ConstraintStates::ConstraintStates   hknpconstraintatomsolversetup.cpp:520
namespace f4m_1418f6eb0 {
struct Object;

struct Object
{
    void* m0; // +0x0
    int m8; // +0x8
    unsigned int mc; // +0xc
    void* m10; // +0x10
};


Object* hknpConstraintAtomSolverSetup_ConstraintStates_ctor(Object* apArg1)
{
    apArg1->mc = 0x80000000;
    apArg1->m0 = 0;
    apArg1->m8 = 0;
    apArg1->m10 = 0;
    return apArg1;
}
}   // namespace f4m_1418f6eb0

// @f4 0x1418f6ec0
// hknpConstraintAtomSolverSetup::ConstraintStates::clearAndDeallocate   hknpconstraintatomsolversetup.cpp:523
namespace f4m_1418f6ed0 {
extern hkContainerHeapAllocator::Allocator hkContainerHeapAllocator_s_alloc;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintState
    {
        hkUint16 m_islandId;
        hkUint16 m_sortKey;
        hkUint32 m_constraintIndex;
    };

    struct ConstraintStates
    {
    public:
        void clearAndDeallocate();

    private:
        hkArray<ConstraintState, hkContainerHeapAllocator> m_states;
        int m_numActiveConstraints;
        int m_numInactiveConstraints;
    };
};

// src: PC_PDB_2019 0x1418f6ed0
void hknpConstraintAtomSolverSetup::ConstraintStates::clearAndDeallocate()
{
    m_states._clearAndDeallocate(hkContainerHeapAllocator_s_alloc);
    m_numActiveConstraints = 0;
    m_numInactiveConstraints = 0;
}
}   // namespace f4m_1418f6ed0

// @f4 0x1418f72b0
// hknpConstraintAtomSolverSetup::ConstraintStates::sortReactivated   hknpconstraintatomsolversetup.cpp:632
namespace f4m_1418f72c0 {
// Timer stream (Havok hkMonitorStream), per-thread slot hkMonitorStream_m_instance.
struct hkMonitorStreamCommand
{
    const char* m_commandAndMonitor;
    unsigned int m_time0;
    unsigned int m_time1;
};

struct hkMonitorStream
{
    char* m_start;
    hkMonitorStreamCommand* m_end;
    char* m_capacityMarker;
    char* m_capacity;
};

extern unsigned long hkMonitorStream_m_instance;
extern const char DAT_142c630d0[];
extern const unsigned char hknpSpaceSplitter_s_cellPairToLinkIdlookup[];
extern "C" unsigned __int64 __rdtsc(void);

struct hknpIslandIdDiscriminant {};
typedef hkHandle<unsigned short, 65535, hknpIslandIdDiscriminant> hknpIslandId;

struct hknpBodyManager
{
    char pad[0x78];
    unsigned char* m_bodyFlags;   // per-body class byte, indexed by body id
};

class hknpWorld
{
public:
    char pad[16];
    hknpBodyManager m_bodyManager;
};

struct hknpConstraint
{
    int m_bodyIdA;
    int m_bodyIdB;
    char rest[48];
};

struct hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_islandId;
        unsigned short m_sortKey;
        unsigned int m_constraintIndex;
    };
    struct SortReactivatedConstraintState {};
    struct ConstraintStates : public hkArray<ConstraintState, hkContainerHeapAllocator>
    {
        int m_numActive;
        int m_numReactivated;
        void sortReactivated(hknpWorld* world, const hknpConstraint* constraints,
                             const hkArray<hknpIslandId, hkContainerHeapAllocator>& activatedIslandIds);
    };
};

void hkAlgorithm_explicitStackQuickSort(hknpConstraintAtomSolverSetup::ConstraintState* data, int count, int cmp);

static inline void beginTimer(const char* name)
{
    hkMonitorStream* stream = (hkMonitorStream*)TlsGetValue(hkMonitorStream_m_instance);
    hkMonitorStreamCommand* cmd = stream->m_end;
    if (cmd < (hkMonitorStreamCommand*)stream->m_capacity)
    {
        cmd->m_commandAndMonitor = name;
        cmd->m_time0 = (unsigned int)__rdtsc();
        stream->m_end = cmd + 1;
    }
}

static inline unsigned char sortKeyFor(size_t classB, size_t classA)
{
    return hknpSpaceSplitter_s_cellPairToLinkIdlookup[classB * 0x11 + classA];
}

// src: PC_PDB_2019 0x1418f72c0
void hknpConstraintAtomSolverSetup::ConstraintStates::sortReactivated(
    hknpWorld* world, const hknpConstraint* constraints,
    const hkArray<hknpIslandId, hkContainerHeapAllocator>& activatedIslandIds)
{
    int i = m_numActive;
    int end = m_size;
    int numIds = activatedIslandIds.getSize();
    int j = 0;
    while (i < end && j < numIds)
    {
        unsigned short h = activatedIslandIds[j].m_value;
        while (i < end && (*this)[i].m_islandId < h)
        {
            i++;
        }
        while (i < end && (*this)[i].m_islandId == activatedIslandIds[j].m_value)
        {
            ConstraintState& s = (*this)[i];
            const hknpConstraint& c = constraints[s.m_constraintIndex];
            unsigned char* flags = world->m_bodyManager.m_bodyFlags;
                                    i++;
            s.m_sortKey = sortKeyFor((flags[c.m_bodyIdB] + 1) & 0xff, (flags[c.m_bodyIdA] + 1) & 0xff);
            s.m_islandId = 0xffff;
            m_numReactivated++;
        }
        if (i < end)
        {
            unsigned short cur = (*this)[i].m_islandId;
            while (j < numIds && cur > activatedIslandIds[j].m_value)
            {
                j++;
            }
        }
    }

    beginTimer("TtSort");
    hkAlgorithm_explicitStackQuickSort(&(*this)[m_numActive], m_size - m_numActive, 0);
    beginTimer(DAT_142c630d0);
}
}   // namespace f4m_1418f72c0

// @f4 0x1418f74a0
// hknpConstraintAtomSolverSetup::ConstraintGroups::init   hknpconstraintatomsolversetup.cpp:672
namespace f4m_1418f74b0 {
extern "C" __declspec(dllimport) void* TlsGetValue(unsigned long tlsIndex);

extern const char DAT_142c630d0[];  // "Et"
extern const char DAT_142dd4610[];  // "TtSort"
extern unsigned hkMonitorStream_m_instance;

class hkBlockStreamAllocator;
class hknpModifierManager;
class hknpSimulation;

// The space splitter's link array holds the number of links at offset 0x20.
class hknpSpaceSplitter : public hkReferencedObject
{
public:
    int getNumLinks() const { return m_links.getSize(); }

private:
    enum SpaceSplitterType : int;
    struct Link;
    SpaceSplitterType m_type;
    int m_numCells;
    hkArray<Link> m_links;
};

// Only the world fields through m_spaceSplitter are needed here.
class hknpWorld : public hkReferencedObject
{
public:
    std::aligned_storage<200, 8>::type m_bodyManager;
    std::aligned_storage<72, 8>::type m_motionManager;
    std::aligned_storage<48, 8>::type m_constraintManager;
    hknpModifierManager* m_modifierManager;
    hkRefPtr<hkBlockStreamAllocator> m_persistentStreamAllocator;
    hkBlockStreamAllocator* m_stepLocalStreamAllocator;
    hknpSimulation* m_simulation;
    hknpSpaceSplitter* m_spaceSplitter;
};

class hkpConstraintData;
struct hkpConstraintAtom;
struct hkpConstraintRuntime;

// The solver cost reads the atom and result counts near the end of a constraint.
struct hknpConstraint
{
    char pad0[0x22];
    unsigned short m_sizeOfSchemas;
    unsigned char m_numSolverResults;
    unsigned char m_numSolverElemTemps;
    unsigned short m_runtimeSize;
    hkpConstraintRuntime* m_runtime;
    unsigned __int64 m_userData;
};
static_assert(sizeof(hknpConstraint) == 56, "constraint size");

namespace hknpConstraintAtomSolverSetup
{
    struct ConstraintState
    {
        unsigned short m_flags;
        unsigned short m_linkIndex;
        unsigned int m_constraintId;
    };

    struct ConstraintStates : hkArray<ConstraintState>
    {
        int m_numActive;
        int m_numReactivated;
    };

    struct ConstraintGroup
    {
        int m_firstStateIndex;
        int m_lastStateIndex;
        int m_cost;
    };

    struct SortConstraintGroup
    {
        bool operator()(const ConstraintGroup& lhs, const ConstraintGroup& rhs) const;
    };

    struct ConstraintGroups : hkArray<ConstraintGroup, hkContainerHeapAllocator>
    {
        void init(hknpWorld* world, const ConstraintStates& states, int firstIndex, int lastIndex,
                  const hknpConstraint* constraints);  // src: PC_PDB_2019 0x1418f74b0
    };
}

namespace hkAlgorithm
{
    template <typename T, typename COMPARE>
    void explicitStackQuickSort(T* elems, int numElems, COMPARE compare);
}

using namespace hknpConstraintAtomSolverSetup;

void ConstraintGroups::init(hknpWorld* world, const ConstraintStates& states, int firstIndex, int lastIndex,
                            const hknpConstraint* constraints)
{
    clear();
    reserve(world->m_spaceSplitter->getNumLinks());

    int currLinkIdx = -1;
    int currLinkCost = 0;
    int currLinkFirstIndex = firstIndex;

    for (int i = firstIndex; i <= lastIndex; ++i)
    {
        if (states[i].m_linkIndex != currLinkIdx && currLinkIdx != -1)
        {
            int oldSize = m_size;
            m_size = oldSize + 1;
            ConstraintGroup* __restrict group = m_data + oldSize;
            group->m_firstStateIndex = currLinkFirstIndex;
            group->m_cost = currLinkCost;
            currLinkCost = 0;
            currLinkFirstIndex = i;
            group->m_lastStateIndex = i - 1;
        }
        currLinkIdx = states[i].m_linkIndex;
        const hknpConstraint& constraint = constraints[states[i].m_constraintId];
        int cost = (constraint.m_sizeOfSchemas + constraint.m_numSolverResults + constraint.m_numSolverElemTemps) / 16;
        currLinkCost += hkMath::max2(1, cost);
    }

    if (currLinkCost != 0)
    {
        ConstraintGroup& group = expandByUnchecked(1)[0];
        group.m_firstStateIndex = currLinkFirstIndex;
        group.m_lastStateIndex = lastIndex;
        group.m_cost = currLinkCost;
    }

    unsigned long slotID = hkMonitorStream_m_instance;
    unsigned __int64* pValue = (unsigned __int64*)TlsGetValue(slotID);
    unsigned __int64 cursor = pValue[1];
    if (cursor < pValue[3])
    {
        *(unsigned __int64*)cursor = (unsigned __int64)DAT_142dd4610;
        *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
        pValue[1] = cursor + 16;
    }

    hkAlgorithm::explicitStackQuickSort<ConstraintGroup, SortConstraintGroup>(m_data, m_size, SortConstraintGroup());

    slotID = hkMonitorStream_m_instance;
    pValue = (unsigned __int64*)TlsGetValue(slotID);
    cursor = pValue[1];
    if (cursor < pValue[3])
    {
        *(unsigned __int64*)cursor = (unsigned __int64)DAT_142c630d0;
        *(unsigned int*)(cursor + 8) = (unsigned int)__rdtsc();
        pValue[1] = cursor + 16;
    }
}
}   // namespace f4m_1418f74b0

// @f4 0x1418f76a0
// hknpConstraintAtomSolverSetup::setupConstraintStepInfo   hknpconstraintatomsolversetup.cpp:128
#pragma push_macro("HK_DISABLE_MATH_CONSTRUCTORS")
namespace f4m_1418f76b0 {
// src: PDB facts (Mathisto, PC_PDB_2019 dev build) via Geiger-1 hklayout
// target: ?setupConstraintStepInfo@hknpConstraintAtomSolverSetup@@YAXAEBUhknpSolverInfo@@PEIAVhkpConstraintQueryStepInfo@@@Z
// unit:   -Zi -W4 -WX -Ox -Ob1 -Oi -Ot -GF -Gm- -MD -GS- -fp:fast -Zc:wchar_t -Zc:forScope -GR -YuPhysics/Internal/hknpInternal.h -Gd -TP
// source: Havok/Physics/Internal/Dynamics/Solver/ConstraintAtom/hknpConstraintAtomSolverSetup.cpp (submit form: comments, line map and layout checks left out; full header: hklayout.h)
#ifndef HK_DISABLE_MATH_CONSTRUCTORS
#define HK_DISABLE_MATH_CONSTRUCTORS   // as the unit was built
#endif
class hkpConstraintQueryStepInfo;
class hkpConstraintQueryStepInfo
{
public:
	hkPadSpu<float> m_subStepDeltaTime;
	hkPadSpu<float> m_microStepDeltaTime;
	hkPadSpu<float> m_subStepInvDeltaTime;
	hkPadSpu<float> m_frameDeltaTime;
	hkPadSpu<float> m_frameInvDeltaTime;
	hkPadSpu<float> m_invNumSteps;
	hkPadSpu<float> m_invNumStepsTimesMicroSteps;
	hkPadSpu<float> m_maxConstraintViolationSqrd;
	hkPadSpu<float> m_rhsFactor;
	hkPadSpu<float> m_virtMassFactor;
	hkPadSpu<float> m_frictionRhsFactor;
	unsigned char pad_002c[0x4];
};
namespace hknpConstraintAtomSolverSetup {
	void setupConstraintStepInfo(hknpSolverInfo const & solverInfo, hkpConstraintQueryStepInfo * __restrict inOut);
}
namespace hknpConstraintAtomSolverSetup {
void setupConstraintStepInfo(hknpSolverInfo const & solverInfo, hkpConstraintQueryStepInfo * __restrict inOut)
{
	inOut->m_subStepDeltaTime = solverInfo.m_subStepDeltaTime.getReal();
	inOut->m_microStepDeltaTime = solverInfo.m_subStepDeltaTime.getReal() * solverInfo.m_invNumMicroSteps;
	inOut->m_subStepInvDeltaTime = solverInfo.m_subStepInvDeltaTime.getReal();
	inOut->m_frameDeltaTime = solverInfo.m_deltaTime.getReal();
	inOut->m_frameInvDeltaTime = solverInfo.m_invDeltaTime.getReal();
	inOut->m_invNumSteps = solverInfo.m_invNumSteps;
	inOut->m_invNumStepsTimesMicroSteps = solverInfo.m_invNumSteps * (float)solverInfo.m_numMicroSteps;
	inOut->m_maxConstraintViolationSqrd = 3.40282e+38f;
	inOut->m_rhsFactor = solverInfo.m_rhsFactor.getReal();
	inOut->m_virtMassFactor = solverInfo.m_damping.getReal();
	inOut->m_frictionRhsFactor = solverInfo.m_frictionRhsFactor.getReal();
}
}
}   // namespace f4m_1418f76b0
#pragma pop_macro("HK_DISABLE_MATH_CONSTRUCTORS")

// @f4 0x1418f8520
// `anonymous namespace'::_initVelocityAccumulator   hknpconstraintatomsolversetup.cpp:166
namespace f4m_1418f8530 {
// src: PDB 1.10.155
struct hknpMotion
{
    hkVector4f m_centerOfMassAndMassFactor;     // 0x00
    hkQuaternionf m_orientation;                // 0x10
    unsigned __int64 m_inverseInertia[4];       // 0x20
    hkVector4f m_linearVelocity;                // 0x40
    hkVector4f m_angularVelocity;               // 0x50
    hkVector4f m_previousStepLinearVelocity;    // 0x60
    hkVector4f m_previousStepAngularVelocity;   // 0x70
};

// src: PDB 1.10.155
struct hkpVelocityAccumulator2
{
    unsigned char m_type;                       // 0x00
    unsigned char m_context;                    // 0x01
    unsigned int m_deactivationClass;           // 0x04
    float m_gravityFactor;                      // 0x08
    char m_padding[4];                          // 0x0c
    hkVector4f m_linearVel;                     // 0x10
    hkVector4f m_angularVel;                    // 0x20
    hkVector4f m_invMasses;                     // 0x30
    hkVector4f m_scratch0;                      // 0x40
    hkVector4f m_scratch1;                      // 0x50
    hkVector4f m_scratch2;                      // 0x60
    hkVector4f m_scratch3;                      // 0x70
    hkQuaternionf m_coreQworld;                 // 0x80
    hkVector4f m_prevIntegrationLinearVelocity; // 0x90
    hkVector4f m_prevIntegrationAngularVelocity;// 0xa0
};

// hkRotationf::set
extern void hkRotationf_set(hkRotationf* rotationOut, const hkQuaternionf& quaternionIn);

namespace
{

// src: PC_PDB_2019 0x1418f8530
void _initVelocityAccumulator(const hknpMotion* __restrict motion, hkpVelocityAccumulator2* velAccum)
{
    hkVector4f linVel = motion->m_linearVelocity;
    hkVector4f angVel = motion->m_angularVelocity;
    velAccum->m_linearVel = linVel;
    velAccum->m_angularVel = angVel;

    __m128 packedInertia = _mm_castpd_ps(_mm_load_sd((const double*)&motion->m_inverseInertia[0]));
    velAccum->m_invMasses.m_quad = _mm_castsi128_ps(_mm_unpacklo_epi16(_mm_setzero_si128(), _mm_castps_si128(packedInertia)));

    __m128i signBit = _mm_insert_epi16(_mm_setzero_si128(), 0x8000, 1);
    __m128 conjugate = _mm_castsi128_ps(_mm_shuffle_epi32(signBit, 0x40));

    hkQuaternionf motionQworld;
    motionQworld.m_vec.m_quad = _mm_xor_ps(conjugate, motion->m_orientation.m_vec.m_quad);

    hkRotationf motionRworld;
    hkRotationf_set(&motionRworld, motionQworld);

    velAccum->m_scratch0 = motionRworld.getColumn<0>();
    velAccum->m_scratch1 = motionRworld.getColumn<1>();
    velAccum->m_scratch2 = motionRworld.getColumn<2>();
    velAccum->m_scratch3 = motion->m_centerOfMassAndMassFactor;
    velAccum->m_coreQworld = motionQworld;
    velAccum->m_prevIntegrationLinearVelocity = motion->m_previousStepLinearVelocity;
    velAccum->m_prevIntegrationAngularVelocity = motion->m_previousStepAngularVelocity;
}

} // namespace
}   // namespace f4m_1418f8530

// @f4 0x1418f85e0
// hkAlgorithm::_explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintGroup,hknpConstraintAtomSolverSetup::SortConstraintGroup>   hksort.inl:155
namespace f4m_1418f85f0 {
// src: PC_PDB_2019 0x1418f85f0

struct Elem_1418f85f0 {
    unsigned int a;
    unsigned int b;
    unsigned int key;
};

void fn_1418f85f0(Elem_1418f85f0* arr, int count) {
    if (count <= 1) {
        return;
    }
    Elem_1418f85f0* loStack[64];
    Elem_1418f85f0* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = &arr[count - 1];
    do {
        Elem_1418f85f0* lo = loStack[sp];
        Elem_1418f85f0* hi = hiStack[sp];
        while (true) {
            Elem_1418f85f0* l = lo;
            Elem_1418f85f0* r = hi;
            Elem_1418f85f0 pivot = lo[(hi - lo) >> 1];
            do {
                while (l->key > pivot.key) {
                    l++;
                }
                while (pivot.key > r->key) {
                    r--;
                }
                if (r < l) {
                    break;
                }
                if (r != l) {
                    Elem_1418f85f0 tmp = *r;
                    *r = *l;
                    *l = tmp;
                }
                r--;
                l++;
            } while (l <= r);
            if (lo < r) {
                if (l < hi) {
                    if ((hi - l) > (r - lo)) {
                        loStack[sp] = l;
                        hiStack[sp] = hi;
                        sp++;
                        hi = r;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = r;
                        sp++;
                        lo = l;
                    }
                    continue;
                }
                hi = r;
                continue;
            }
            if (l < hi) {
                lo = l;
                continue;
            }
            break;
        }
        sp--;
    } while (sp >= 0);
}
}   // namespace f4m_1418f85f0

// @f4 0x1418f87a0
// hkAlgorithm::_explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintState,hknpConstraintAtomSolverSetup::SortReactivatedConstraintState>   hksort.inl:155
namespace f4m_1418f87b0 {
namespace hknpConstraintAtomSolverSetup
{
	// src: PC_PDB_2019 0x1418f87b0
	struct hknpConstraintIdDiscriminant {};

	// src: PC_PDB_2019 0x1418f87b0
	typedef hkHandle<hkUint32, 2147483647, hknpConstraintIdDiscriminant> ConstraintId;

	// src: PC_PDB_2019 0x1418f87b0
	struct ConstraintState
	{
		unsigned short m_islandIndex;
		unsigned short m_linkIndex;
		ConstraintId m_constraintId;

		ConstraintState& operator=( const ConstraintState& other )
		{
			m_islandIndex = other.m_islandIndex;
			m_linkIndex = other.m_linkIndex;
			m_constraintId = other.m_constraintId;
			return *this;
		}
	};

	// src: PC_PDB_2019 0x1418f87b0
	struct SortReactivatedConstraintState
	{
		hkBool operator()( const ConstraintState& a, const ConstraintState& b ) const
		{
			return a.m_linkIndex == b.m_linkIndex ? a.m_constraintId < b.m_constraintId : a.m_linkIndex < b.m_linkIndex;
		}
	};
}

namespace hkAlgorithm
{
	template<typename T, typename L>
	void _explicitStackQuickSort( T* base, int numMem, L cmpLess );
}

// src: PC_PDB_2019 0x1418f87b0
template<>
void hkAlgorithm::_explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintState, hknpConstraintAtomSolverSetup::SortReactivatedConstraintState>(
	hknpConstraintAtomSolverSetup::ConstraintState* base,
	int numMem,
	hknpConstraintAtomSolverSetup::SortReactivatedConstraintState cmpLess )
{
	typedef hknpConstraintAtomSolverSetup::ConstraintState State;

	State swap;
	State pivot;
	const int maxDepth = sizeof( base ) * 8;

	if( numMem <= 1 )
		return;

	State* lbStack[maxDepth];
	State* ubStack[maxDepth];

	lbStack[0] = base;
	ubStack[0] = base + ( numMem - 1 );

	for( int stackPos = 0; stackPos >= 0; stackPos-- )
	{
		State* lb = lbStack[stackPos];
		State* ub = ubStack[stackPos];
		while( true )
		{
			State* j = lb;
			State* i = ub;

			pivot = lb[( ub - lb ) >> 1];
			do
			{
				while( cmpLess( *j, pivot ) ) { j++; }
				while( cmpLess( pivot, *i ) ) { i--; }

				if( i >= j )
				{
					if( i != j )
					{
						swap = *i;
						*i = *j;
						*j = swap;
					}
					i--;
					j++;
				}
			} while( j <= i );

			if( lb < i )
			{
				if( j < ub )
				{
					// Stack the smaller of the two sub-parts
					if( ub - j > i - lb )
					{
						lbStack[stackPos] = j;
						ubStack[stackPos++] = ub;
						ub = i;
					}
					else
					{
						lbStack[stackPos] = lb;
						ubStack[stackPos++] = i;
						lb = j;
					}
					continue;
				}
				else
				{
					ub = i;
					continue;
				}
			}
			else
			{
				if( j < ub )
				{
					lb = j;
					continue;
				}
			}
			break;
		}
	}
}
}   // namespace f4m_1418f87b0

// @f4 0x1418f8990
// hkAlgorithm::explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintGroup,hknpConstraintAtomSolverSetup::SortConstraintGroup>   hksort.inl:244
namespace f4m_1418f89a0 {
// src: PC_PDB_2019 0x1418f89a0

struct Elem_1418f89a0 {
    unsigned int a;
    unsigned int b;
    unsigned int key;
};

void fn_1418f89a0(Elem_1418f89a0* arr, int count) {
    if (count <= 1) {
        return;
    }
    Elem_1418f89a0* loStack[64];
    Elem_1418f89a0* hiStack[64];
    int sp = 0;
    loStack[0] = arr;
    hiStack[0] = &arr[count - 1];
    do {
        Elem_1418f89a0* lo = loStack[sp];
        Elem_1418f89a0* hi = hiStack[sp];
        while (true) {
            Elem_1418f89a0* l = lo;
            Elem_1418f89a0* r = hi;
            Elem_1418f89a0 pivot = lo[(hi - lo) >> 1];
            do {
                while (l->key > pivot.key) {
                    l++;
                }
                while (pivot.key > r->key) {
                    r--;
                }
                if (r < l) {
                    break;
                }
                if (r != l) {
                    Elem_1418f89a0 tmp = *r;
                    *r = *l;
                    *l = tmp;
                }
                r--;
                l++;
            } while (l <= r);
            if (lo < r) {
                if (l < hi) {
                    if ((hi - l) > (r - lo)) {
                        loStack[sp] = l;
                        hiStack[sp] = hi;
                        sp++;
                        hi = r;
                    } else {
                        loStack[sp] = lo;
                        hiStack[sp] = r;
                        sp++;
                        lo = l;
                    }
                    continue;
                }
                hi = r;
                continue;
            }
            if (l < hi) {
                lo = l;
                continue;
            }
            break;
        }
        sp--;
    } while (sp >= 0);
}
}   // namespace f4m_1418f89a0

// @f4 0x1418f8b50
// hkAlgorithm::explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintState,hknpConstraintAtomSolverSetup::SortReactivatedConstraintState>   hksort.inl:244
namespace f4m_1418f8b60 {
namespace hknpConstraintAtomSolverSetup
{
	// src: PC_PDB_2019 0x1418f8b60
	struct hknpConstraintIdDiscriminant {};

	// src: PC_PDB_2019 0x1418f8b60
	typedef hkHandle<hkUint32, 2147483647, hknpConstraintIdDiscriminant> ConstraintId;

	// src: PC_PDB_2019 0x1418f8b60
	struct ConstraintState
	{
		unsigned short m_islandIndex;
		unsigned short m_linkIndex;
		ConstraintId m_constraintId;

		ConstraintState& operator=( const ConstraintState& other )
		{
			m_islandIndex = other.m_islandIndex;
			m_linkIndex = other.m_linkIndex;
			m_constraintId = other.m_constraintId;
			return *this;
		}
	};

	// src: PC_PDB_2019 0x1418f8b60
	struct SortReactivatedConstraintState
	{
		hkBool operator()( const ConstraintState& a, const ConstraintState& b ) const
		{
			return a.m_linkIndex == b.m_linkIndex ? a.m_constraintId < b.m_constraintId : a.m_linkIndex < b.m_linkIndex;
		}
	};
}

namespace hkAlgorithm
{
	template<typename T, typename L>
	void explicitStackQuickSort( T* base, int numMem, L cmpLess );
}

// src: PC_PDB_2019 0x1418f8b60
template<>
void hkAlgorithm::explicitStackQuickSort<hknpConstraintAtomSolverSetup::ConstraintState, hknpConstraintAtomSolverSetup::SortReactivatedConstraintState>(
	hknpConstraintAtomSolverSetup::ConstraintState* base,
	int numMem,
	hknpConstraintAtomSolverSetup::SortReactivatedConstraintState cmpLess )
{
	typedef hknpConstraintAtomSolverSetup::ConstraintState State;

	State swap;
	State pivot;
	const int maxDepth = sizeof( base ) * 8;

	if( numMem <= 1 )
		return;

	State* lbStack[maxDepth];
	State* ubStack[maxDepth];

	lbStack[0] = base;
	ubStack[0] = base + ( numMem - 1 );

	for( int stackPos = 0; stackPos >= 0; stackPos-- )
	{
		State* lb = lbStack[stackPos];
		State* ub = ubStack[stackPos];
		while( true )
		{
			State* j = lb;
			State* i = ub;

			pivot = lb[( ub - lb ) >> 1];
			do
			{
				while( cmpLess( *j, pivot ) ) { j++; }
				while( cmpLess( pivot, *i ) ) { i--; }

				if( i >= j )
				{
					if( i != j )
					{
						swap = *i;
						*i = *j;
						*j = swap;
					}
					i--;
					j++;
				}
			} while( j <= i );

			if( lb < i )
			{
				if( j < ub )
				{
					// Stack the smaller of the two sub-parts
					if( ub - j > i - lb )
					{
						lbStack[stackPos] = j;
						ubStack[stackPos++] = ub;
						ub = i;
					}
					else
					{
						lbStack[stackPos] = lb;
						ubStack[stackPos++] = i;
						lb = j;
					}
					continue;
				}
				else
				{
					ub = i;
					continue;
				}
			}
			else
			{
				if( j < ub )
				{
					lb = j;
					continue;
				}
			}
			break;
		}
	}
}
}   // namespace f4m_1418f8b60

// @f4 0x1418f8e80
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>::~hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>   hkarray.inl:533
namespace f4m_1418f8e90 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f8e90)

struct hkMemoryAllocator_1418f8e90 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1418f8e90 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418f8e90 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f8e90*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f8e90<Elem_1418f8e90>;
}   // namespace f4m_1418f8e90

// @f4 0x1418f8fe0
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintGroup>::_reserve   hkarray.inl:76
namespace f4m_1418f8ff0 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;
struct HashSlot_1418f6430;
struct HashTable_1418f6430;

struct HashSlot_1418f8ff0
{
    uint32_t value;
};

struct HashTable_1418f8ff0
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f8ff0* hkArrayBase_reserve(HashTable_1418f8ff0* table, HashSlot_1418f8ff0* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)((HashSlot_1418f6430*)slot), key, (HashTable_1418f6390*)((HashTable_1418f6430*)table), capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f8ff0

// @f4 0x1418f9030
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_reserve   hkarray.inl:76
namespace f4m_1418f9040 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418f9040
{
    uint32_t value;
};

struct HashTable_1418f9040
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f9040* hkArrayBase_reserve_2(HashTable_1418f9040* table, HashSlot_1418f9040* slot, void* key, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, key, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f9040

// @f4 0x1418f9080
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize   hkarray.inl:310
namespace f4m_1418f9090 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
struct Elem_1418f9090 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
    void _setSize(hkMemoryAllocator& alloc, int n);
};

// src: PC_PDB_2019 0x1418f9090
template <>
void hkArrayBase<Elem_1418f9090>::_setSize(hkMemoryAllocator& alloc, int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(alloc, this, newCap, static_cast<int>(sizeof(Elem_1418f9090)));
    }
    m_size = n;
}
}   // namespace f4m_1418f9090

// @f4 0x1418f90e0
// hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize   hkarray.inl:319
namespace f4m_1418f90f0 {
enum hkResultEnum
{
    HK_SUCCESS = 0,
    HK_FAILURE = 1
};

struct hkResult
{
    hkResult(hkResultEnum b) : m_enum(b) {}

    hkResultEnum m_enum;
};

class hkMemoryAllocator
{
public:
    virtual ~hkMemoryAllocator();
};

class hkArrayUtil
{
public:
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqElem, int sizeElem);

    // Copies tcopy into n elements (the POD path assigns).
    template<typename T>
    static void constructWithCopy(T* t, int n, const T& tcopy)
    {
        for (int i = 0; i < n; ++i)
        {
            t[i] = tcopy;
        }
    }
};

template<typename T>
class hkArrayBase
{
public:
    enum { CAPACITY_MASK = 0x3FFFFFFF };

    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }

    void _reserve(hkMemoryAllocator& alloc, int n)
    {
        const int capacity = getCapacity();
        if (capacity < n)
        {
            int cap2 = 2 * capacity;
            int newSize = (n < cap2) ? cap2 : n;
            hkArrayUtil::_reserve(alloc, this, newSize, sizeof(T));
        }
    }

    // Resizes to n elements, filling new ones with a copy of fill.
    // src: PC_PDB_2019 0x1418f90f0
    void _setSize(hkMemoryAllocator& alloc, int n, const T& fill)
    {
        _reserve(alloc, n);
        const int numToAdd = n - m_size;
        hkArrayUtil::constructWithCopy<T>(m_data + m_size, numToAdd, fill);
        m_size = n;
    }

    T*  m_data;
    int m_size;
    int m_capacityAndFlags;
};

template<typename TYPE, TYPE INVALID_VALUE, typename DISCRIMINANT>
struct hkHandle
{
    void operator=(const hkHandle& other) { m_value = other.m_value; }

    TYPE m_value;
};

struct hknpConstraintIdDiscriminant;

typedef hkHandle<unsigned int, 0x7fffffff, hknpConstraintIdDiscriminant> hknpConstraintId;

class hknpConstraintAtomSolverSetup
{
public:
    struct ConstraintState
    {
        unsigned short   m_islandIndex;
        unsigned short   m_linkIndex;
        hknpConstraintId m_constraintId;
    };
};

template void hkArrayBase<hknpConstraintAtomSolverSetup::ConstraintState>::_setSize(hkMemoryAllocator& alloc, int n, hknpConstraintAtomSolverSetup::ConstraintState const& fill);
}   // namespace f4m_1418f90f0

// @f4 0x1418f91c0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>::clearAndDeallocate   hkarray.h:343
namespace f4m_1418f91d0 {
// src: PC_PDB_2019 0x140060630 (twin 0x1418f91d0)

struct hkMemoryAllocator_1418f91d0 {
    virtual void V0() = 0;
    virtual void* bufAlloc(int numBytes) = 0;
    virtual void V2() = 0;
    virtual void V3() = 0;
    virtual void bufFree(void* p, int numBytes) = 0;
};

extern "C" void* hkContainerTempAllocator_s_alloc;

struct Elem_1418f91d0 {
    uint64_t f;
};

template <typename T>
struct hkArray_1418f91d0 {
    T* m_data;
    int m_size;
    int m_capacityAndFlags;

    void clearAndDeallocate() {
        m_size = 0;
        if ((m_capacityAndFlags & 0x80000000) == 0) {
            reinterpret_cast<hkMemoryAllocator_1418f91d0*>(&hkContainerTempAllocator_s_alloc)->bufFree(
                m_data, (m_capacityAndFlags & 0x3FFFFFFF) * static_cast<int>(sizeof(T)));
        }
        m_data = nullptr;
        m_capacityAndFlags = 0x80000000;
    }
};

template struct hkArray_1418f91d0<Elem_1418f91d0>;
}   // namespace f4m_1418f91d0

// @f4 0x1418f9370
// hkArray<hknpConstraintAtomSolverSetup::ConstraintGroup,hkContainerHeapAllocator>::reserve   hkarray.h:346
namespace f4m_1418f9380 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot_1418f9380
{
    uint32_t value;
};

struct HashTable_1418f9380
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern uint64_t hkContainerHeapAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot_1418f9380* hkArray_reserve(HashTable_1418f9380* table, HashSlot_1418f9380* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, (void*)&hkContainerHeapAllocator_s_alloc, (HashTable_1418f6390*)table, capacity, 0xc);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f9380

// @f4 0x1418f93d0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>::reserve   hkarray.h:346
namespace f4m_1418f93e0 {
struct HashSlot_1418f6390;
struct HashTable_1418f6390;

struct HashSlot
{
    uint32_t value;
};

struct HashTable
{
    int unk00;
    int unk04;
    int unk08;
    uint32_t count;
};

extern void* hkContainerTempAllocator_s_alloc;
void hkArrayUtil_reserve(HashSlot_1418f6390*,void*,HashTable_1418f6390*,int,int);

HashSlot* hkArray_reserve_2(HashTable* table, HashSlot* slot, int capacity)
{
    const int count = table->count & 0x3FFFFFFF;
    if (count < capacity)
    {
        const int doubled = count * 2;
        if (capacity < doubled)
            capacity = doubled;
        hkArrayUtil_reserve((HashSlot_1418f6390*)slot, &hkContainerTempAllocator_s_alloc, (HashTable_1418f6390*)table, capacity, 8);
    }
    else
    {
        slot->value = 0;
    }
    return slot;
}
}   // namespace f4m_1418f93e0

// @f4 0x1418f9480
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerHeapAllocator>::setSize   hkarray.h:348
namespace f4m_1418f9490 {
class hkMemoryAllocator {};
struct hkResult {
    int m_enum;
    hkResult(int e = 0) : m_enum(e) {}
};
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int numElem, int sizeElem);
};
extern "C" hkMemoryAllocator hkContainerHeapAllocator_s_alloc;
struct Alloc_1418f9490 {
    static hkMemoryAllocator& get() { return hkContainerHeapAllocator_s_alloc; }
};
struct Elem_1418f9490 {
    uint8_t unk00[8];
};
template <typename T>
class hkArrayBase {
public:
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Alloc>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int n);
};

// src: PC_PDB_2019 0x1418f9490
template <>
void hkArray<Elem_1418f9490, Alloc_1418f9490>::setSize(int n) {
    int cap = m_capacityAndFlags & 0x3fffffff;
    if (cap < n) {
        int cap2 = 2 * cap;
        int newCap = (n < cap2) ? cap2 : n;
        hkArrayUtil::_reserve(Alloc_1418f9490::get(), this, newCap, static_cast<int>(sizeof(Elem_1418f9490)));
    }
    m_size = n;
}
}   // namespace f4m_1418f9490

// @f4 0x1418f94e0
// hkArray<hknpConstraintAtomSolverSetup::ConstraintState,hkContainerTempAllocator>::setSize   hkarray.h:349
namespace f4m_1418f94f0 {
class hkMemoryAllocator {
public:
    virtual ~hkMemoryAllocator();
    virtual void* blockAlloc(int numBytes);
    virtual void blockFree(void* p, int numBytes);
    virtual void* bufAlloc(int& reqNumBytes);
    virtual void bufFree(void* p, int numBytes);
};
extern hkMemoryAllocator hkContainerTempAllocator_s_alloc;
struct hkResult { hkResult() {} hkResult(int e) : m_enum(e) {} int m_enum; };
struct hkArrayUtil {
    static hkResult _reserve(hkMemoryAllocator& alloc, void* array, int reqCapacity, int sizeElem);
};
struct hkContainerTempAllocator { hkMemoryAllocator& get(const void*) { return hkContainerTempAllocator_s_alloc; } };
template <typename T>
class hkArrayBase {
public:
    enum { CAPACITY_MASK = 0x3fffffff, DONT_DEALLOCATE_FLAG = 0x80000000 };
    int getCapacity() const { return m_capacityAndFlags & CAPACITY_MASK; }
    static void constructWithCopy(T* t, int n, const T& tcopy) { for (int i = 0; i < n; ++i) { t[i] = tcopy; } }
    __forceinline hkResult _reserve(hkMemoryAllocator& a, int n) {
        const int cap = getCapacity();
        if (cap < n) {
            int cap2 = 2 * cap;
            int newSize = (n < cap2) ? cap2 : n;
            return hkArrayUtil::_reserve(a, this, newSize, sizeof(T));
        }
        return hkResult(0);
    }
    __forceinline void _setSize(hkMemoryAllocator& a, int n, const T& fill) {
        _reserve(a, n);
        const int numToAdd = n - m_size;
        constructWithCopy(m_data + m_size, numToAdd, fill);
        m_size = n;
    }
    T* m_data;
    int m_size;
    int m_capacityAndFlags;
};
template <typename T, typename Allocator>
class hkArray : public hkArrayBase<T> {
public:
    void setSize(int size, const T& fill);
};
template <typename T, T INVALID, typename D>
struct hkHandle { hkHandle& operator=(const hkHandle& o) { m_value = o.m_value; return *this; } T m_value; };
struct hknpConstraintIdDiscriminant;
class hknpConstraintAtomSolverSetup { public: struct ConstraintState { unsigned short m_islandIndex; unsigned short m_linkIndex; hkHandle<unsigned int, 2147483647, hknpConstraintIdDiscriminant> m_constraintId; }; };
typedef hknpConstraintAtomSolverSetup::ConstraintState CState;

// src: PC_PDB_2019 0x1418f94f0
template <>
void hkArray<CState, hkContainerTempAllocator>::setSize(int size, const CState& fill)
{
    hkArrayBase<CState>::_setSize(hkContainerTempAllocator().get(this), size, fill);
}
}   // namespace f4m_1418f94f0
