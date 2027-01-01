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
