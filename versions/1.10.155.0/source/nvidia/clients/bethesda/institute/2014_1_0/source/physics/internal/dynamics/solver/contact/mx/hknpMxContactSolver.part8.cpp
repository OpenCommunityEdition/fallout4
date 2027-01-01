#include "f4_common.h"
#include <intrin.h>
#include <xmmintrin.h>
#include <emmintrin.h>
#include "hkPlanarPrelude.h"
#include "hknpSolverInfo.h"

// @f4 0x1417a9190
// hkHalf8Util::unpackSecond   hkssehalf8futil.inl:65
namespace f4m_1417a91a0 {
// src: Havok (a 16-bit float)
class hkHalf16 {
public:
    uint16_t m_value;
};

// src: Havok (four floats in one SSE register)
class hkVector4f {
public:
    __m128 m_quad;
};

// src: PC_PDB_2019 (hkHalf8Util: packs eight halves into 16 bytes and back)
class hkHalf8Util {
public:
    static void unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1);
};

// The upper four halves as floats: each half moved into the top 16 bits of a float.
// src: PC_PDB_2019 0x1417a91a0
void hkHalf8Util::unpackSecond(const hkHalf16* packedHalf8, hkVector4f& v1) {
    __m128i r = _mm_unpackhi_epi16(_mm_setzero_si128(), *(const __m128i*)packedHalf8);
    v1.m_quad = _mm_castsi128_ps(r);
}
}   // namespace f4m_1417a91a0

// @f4 0x1417a91b0
// hkHalf8Util::unpackInterleaved   hkssehalf8futil.inl:139
namespace f4m_1417a91c0 {
class hkVector4f_141997c40 { public: __m128 m_quad; };
class hkIntVector_141997c40 { public: __m128i m_quad; };

// addr: 0x141997c40
// src: reasoned from instruction sequence matching
void hkHalf8Util_unpackInterleaved(const hkIntVector_141997c40& v, hkVector4f_141997c40& hi, hkVector4f_141997c40& lo) {
    __m128i t1 = _mm_srli_epi32(v.m_quad, 16);
    __m128i t0 = _mm_slli_epi32(v.m_quad, 16);
    t1 = _mm_slli_epi32(t1, 16);
    lo.m_quad = _mm_castsi128_ps(t0);
    hi.m_quad = _mm_castsi128_ps(t1);
}
}   // namespace f4m_1417a91c0

// @f4 0x1417a9220
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateInverseDirectionH   hkmxvectorfutil.inl:1390
namespace f4m_1417a9230 {
// hkMxVectorUtil::hkMxVectorfUtil_Implementation::rotateInverseDirectionH
// Rotates the three directions of vIn by the inverse of the rotation part
// of the 4x3 matrix, storing the three results in vOut.
// src: PC_PDB_2019 0x1417a9230
void hkMxVectorUtil_hkMxVectorfUtil_Implementation_rotateInverseDirectionH(const hkMxVectorf<4>& mat, const hkMxVectorf<3>& vIn, hkMxVectorf<3>& vOut)
{
    hkVector4f m0, m1, m2;

    mat.getVector<0>(m0);
    mat.getVector<1>(m1);
    mat.getVector<2>(m2);
    {
        const hkQuadFloat32 tempLow = _mm_unpacklo_ps(m0.m_quad, m1.m_quad);
        const hkQuadFloat32 tempHigh = _mm_shuffle_ps(_mm_unpackhi_ps(m0.m_quad, m1.m_quad), m2.m_quad, 0xE4);
        m0.m_quad = _mm_movelh_ps(tempLow, m2.m_quad);
        m1.m_quad = _mm_shuffle_ps(_mm_movehl_ps(m0.m_quad, tempLow), m2.m_quad, 0xD4);
        m2.m_quad = tempHigh;
    }

    hkVector4f in0, in1, in2;
    {
        vIn.getVector<0>(in0);
        vIn.getVector<1>(in1);
        vIn.getVector<2>(in2);
    }

    hkVector4f xb, yb, zb;
    hkVector4f out;
    {
        xb.setBroadcast<0>(in0);
        yb.setBroadcast<1>(in0);
        zb.setBroadcast<2>(in0);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<0>(out);
    }
    {
        xb.setBroadcast<0>(in1);
        yb.setBroadcast<1>(in1);
        zb.setBroadcast<2>(in1);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<1>(out);
    }
    {
        xb.setBroadcast<0>(in2);
        yb.setBroadcast<1>(in2);
        zb.setBroadcast<2>(in2);

        out.setMul(xb, m0);
        out.addMul(yb, m1);
        out.addMul(zb, m2);
        vOut.setVector<2>(out);
    }
}
}   // namespace f4m_1417a9230

// @f4 0x1417aad10
// hknpMxContactSolver::createInjectors   hknpmxcontactsolver.cpp:130
namespace f4m_1417aad20 {
struct AllocatorVtable_1417aad20 {
    void* slot0;
    void* slot1;
    void* slot2;
    void* (*unk18)(void* self, uint32_t* size);
};

struct Object_1417aad20 {
    AllocatorVtable_1417aad20* vtable;
};

extern Object_1417aad20 hkContainerHeapAllocator_s_alloc;

void hknpMxContactSolver_createInjectors(void* unused, int count, void** out)
{
    uint32_t size = (uint32_t)count * 0x8e0;
    void* block = hkContainerHeapAllocator_s_alloc.vtable->unk18(&hkContainerHeapAllocator_s_alloc, &size);

    for (int i = 0; i < count; ++i) {
        out[i] = block;
        block = (uint8_t*)block + 0x8e0;
    }
}
}   // namespace f4m_1417aad20

// @f4 0x1417aad80
// hknpMxContactSolver::destroyInjectors   hknpmxcontactsolver.cpp:147
namespace f4m_1417aad90 {
struct Object_1417aad20;

struct AllocatorVtable_1417aad90 {
    void* unk00;                                               
    void* unk08;                                               
    void* unk10;                                               
    void* unk18;                                               
    void (*unk20)(void* self, void* context, uint32_t size);    
};

struct Allocator_1417aad90 {
    AllocatorVtable_1417aad90* vtable;                         
};

extern Object_1417aad20 hkContainerHeapAllocator_s_alloc;

struct Object_1417aad90 {
    void* data;                                                
    uint64_t unk08;                                            
    uint64_t unk10;                                            
    uint64_t unk18;                                            
};

void hknpMxContactSolver_destroyInjectors(void* context, Object_1417aad90* buffer, int count)
{
    (*reinterpret_cast<Allocator_1417aad90*>(&hkContainerHeapAllocator_s_alloc)).vtable->unk20(reinterpret_cast<Allocator_1417aad90*>(&hkContainerHeapAllocator_s_alloc), buffer->data, (uint32_t)(count * 0x8e0));

    uint64_t* words = (uint64_t*)buffer;
    for (int i = 0; i < count; ++i)
        words[i] = 0;
}
}   // namespace f4m_1417aad90

// @f4 0x1417aadd0
// hknpMxContactSolver::bindInjectors   hknpmxcontactsolver.cpp:162
namespace f4m_1417aade0 {
void hknpMxContactSolver_bindInjectors(uint64_t argument1,int64_t argument2,uint64_t *argument3,int argument4)
{
  int64_t value1;
  uint64_t value2;
  int64_t value3;

  value3 = (int64_t)argument4;
  if (0 < argument4) {
    argument2 = argument2 - (int64_t)argument3;
    do {
      value1 = *(int64_t *)(argument2 + (int64_t)argument3);
      value2 = *argument3;
      argument3 = argument3 + 1;
      *(uint64_t *)(value1 + 0x810) = value2;
      *(uint64_t *)(value1 + 0x800) = 0;
      value3 = value3 + -1;
    } while (value3 != 0);
  }
  return;
}
}   // namespace f4m_1417aade0

// @f4 0x1417aae10
// hknpMxContactSolver::flushInjectors   hknpmxcontactsolver.cpp:171
namespace f4m_1417aae20 {
struct hknpCsContactJacInjector
{
    struct __declspec(align(16)) Entry
    {
        hkUint32 m_key;
        hkUint32 m_jacobianState[3];
    };

    void removeFrontEntries(int count)
    {
        const int size = m_numEntries;
        Entry* source = m_entries;
        int i = 0;
        for (; i < count; ++i, ++source)
            source->m_key = 0;

        Entry* destination = m_entries;
        for (; i < size; ++i, ++destination, ++source)
            *destination = *source;
        m_numEntries = size - count;
    }

    Entry m_entries[128];
    int m_jacobianWriteIndex;
    int m_numEntries;
};

class hknpMxContactSolver
{
public:
    virtual void flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors);
};

// src: PC_PDB_2019 0x1417aae20
void hknpMxContactSolver::flushInjectors(hknpCsContactJacInjector** injectors, int numInjectors)
{
    for (hkLong i = 0; i < numInjectors; ++i) {
        hknpCsContactJacInjector& injector = *injectors[i];
        if (injector.m_numEntries != 0)
            injector.removeFrontEntries(injector.m_numEntries);
    }
}
}   // namespace f4m_1417aae20

// @f4 0x1417aaec0
// hknpMxContactSolver::initInjector   hknpmxcontactsolver.cpp:180
namespace f4m_1417aaed0 {
class hknpBody;

class hknpMotion
{
public:
    hkVector4f m_centerOfMassAndMassFactor;
    hkQuaternionf m_orientation;
};

struct hknpMxContactSolverSetup
{
    // Field names below are guesses; offsets come from the out-of-line copy of _init.
    struct BuildConfig
    {
        hkRotationf rotationA;
        hkRotationf rotationB;
        hkUint32 uiUnknown60;   // meaning unknown
        hkUint32 uiUnknown64;   // meaning unknown
        hkUint32 uiUnknown68;   // meaning unknown
        hkVector4f vectorUnknown70;   // meaning unknown
        hkVector4f vectorUnknown80;   // meaning unknown
        hkVector4f vectorUnknown90;   // meaning unknown

        __forceinline void _init(const hknpMotion* motionA, const hknpMotion* motionB)
        {
            uiUnknown60 = 0;
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionA->m_orientation, rotationA);
            hkVector4UtilImpl<hkFloat32>::convertQuaternionToRotation(motionB->m_orientation, rotationB);
            uiUnknown64 = 1;
            uiUnknown68 = 0;
            vectorUnknown70.setZero();
            vectorUnknown90.setZero();
            vectorUnknown80.setZero();
        }
    };
};

struct hknpCsContactJacInjector
{
};

// Injector used by the Mx solver (name guessed; 0x8e0 bytes per createInjectors).
struct hknpMxContactJacInjector : public hknpCsContactJacInjector
{
    // A real buffer: flushInjectors walks these 16-byte entries up to the count at 0x804.
    hkVector4f entries[128];
    hkUint32 uiUnknown800;   // meaning unknown
    hkInt32 iEntryCount;     // name guessed
    hkUint64 uiUnknown808;   // meaning unknown
    hkUint64 uiUnknown810;   // meaning unknown
    hkUint64 uiUnknown818;   // meaning unknown
    hkUint32 uiUnknown820;   // meaning unknown
    hkUint32 uiUnknown824;   // meaning unknown
    hkUint32 uiUnknown828;   // meaning unknown
    hkUint32 uiUnknown82C;   // meaning unknown
    hkUint64 uiUnknown830;   // meaning unknown
    hkUint64 uiUnknown838;   // meaning unknown
    hknpMxContactSolverSetup::BuildConfig config;
};

class hknpContactConstraintSolver
{
};

class hknpMxContactSolver : public hknpContactConstraintSolver
{
public:
    virtual void initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA, const hknpBody* bodyA,
                              const hknpMotion* motionB, const hknpBody* bodyB);
};

// src: PC_PDB_2019 0x1417aaed0
void hknpMxContactSolver::initInjector(hknpCsContactJacInjector* injector, const hknpMotion* motionA,
                                       const hknpBody* bodyA, const hknpMotion* motionB, const hknpBody* bodyB)
{
    hknpMxContactJacInjector* mxInjector = static_cast<hknpMxContactJacInjector*>(injector);
    mxInjector->config._init(motionA, motionB);
    mxInjector->uiUnknown820 = 0;
}
}   // namespace f4m_1417aaed0

// @f4 0x1417ab020
// hknpMxContactSolver::setMergeFriction   hknpmxcontactsolver.cpp:187
namespace f4m_1417ab030 {
struct Object;

struct Object
{
    uint8_t pad0[0x8a0];
    int m8a0; // +0x8a0
};


void hknpMxContactSolver_setMergeFriction(void* apArg1, Object* apArg2, int apArg3)
{
    apArg2->m8a0 = apArg3;
}
}   // namespace f4m_1417ab030

// @f4 0x1417ac6e0
// hknpMxContactSolver::hintUsingSameBodies   hknpmxcontactsolver.cpp:232
namespace f4m_1417ac6f0 {
// src: PDB 1.10.155 (names and layouts of this function and its classes)

struct hknpCsContactJacInjector
{
    uint8_t unknown000[0x800];
    uint32_t unknown800;
    uint8_t unknown804[0x4];
    uint32_t unknown808;
};

struct hknpMxContactSolver;

void hknpMxContactSolver_hintUsingSameBodies(hknpMxContactSolver* object, hknpCsContactJacInjector* injector)
{
    injector->unknown800 = injector->unknown808 + 1;
}
}   // namespace f4m_1417ac6f0

// @f4 0x1417ac700
// hknpMxContactSolver::resetHintUsingSameBodies   hknpmxcontactsolver.cpp:238
namespace f4m_1417ac710 {
struct Object;

struct Object
{
    uint8_t pad0[0x800];
    int m800; // +0x800
};


void hknpMxContactSolver_resetHintUsingSameBodies(void* apArg1, Object* apArg2)
{
    apArg2->m800 = 0;
}
}   // namespace f4m_1417ac710

// @f4 0x1417ac720
// hknpMxContactSolver::moveCrossGridRanges   hknpmxcontactsolver.cpp:279
namespace f4m_1417ac730 {
extern const uint8_t hknpSpaceSplitter_s_cellPairToLinkIdlookup[];

class hknpSimulationThreadContext;

class hkBlockStreamBase {
public:
    class Range {
    public:
        __declspec(align(16)) uint8_t m_header[0x0c];
        int m_numElements;
        Range* m_next;
        uint8_t m_rest[0x38];

        bool isEmpty() const { return m_numElements == 0; }
    };

    class Reader {
    public:
        void setToRange(const Range* range);

        uint8_t m_state[0x08];
        const uint8_t* m_current;
        uint8_t m_rest[0x10];
    };

    class Writer {
    public:
        __forceinline void* reserve(int numBytes)
        {
            if (m_currentByteLocation + numBytes <= 0xfe0) {
                return m_currentBlock + 0x20 + m_currentByteLocation;
            }
            return allocateAndAccessNewBlock();
        }

    protected:
        void* allocateAndAccessNewBlock();

    public:

        uint8_t m_block[0x08];
        uint8_t* m_currentBlock;
        int m_currentByteLocation;
        int m_numElements;
    };
};

class hknpCsContactJacRange : public hkBlockStreamBase::Range {
};

class hknpCsContactJacWriter : public hkBlockStreamBase::Writer {
public:
    uint8_t m_solveStateInfo[8];
};

class hknpCsContactJacGrid {
public:
    hknpCsContactJacRange* m_entries;
};

class hknpContactConstraintSolver {
public:
    virtual ~hknpContactConstraintSolver() {}
};

class hknpMxContactSolver : public hknpContactConstraintSolver {
public:
    virtual void moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                     const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                     hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                     hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid);
};

// src: PC_PDB_2019 0x1417ac730
void hknpMxContactSolver::moveCrossGridRanges(hknpSimulationThreadContext* tc,
                                              const hkArrayBase<const hknpCsContactJacRange*>& crossGridJacobianRanges,
                                              hknpCsContactJacWriter* fixedWriter, hknpCsContactJacGrid* fixedGrid,
                                              hknpCsContactJacWriter* movingWriter, hknpCsContactJacGrid* movingGrid)
{
    for (int i = 0; i < crossGridJacobianRanges.getSize(); i++) {
        const hknpCsContactJacRange* range = crossGridJacobianRanges[i];
        if (range->isEmpty()) {
            continue;
        }

        hkBlockStreamBase::Reader jacReader;
        jacReader.setToRange(range);

        const uint8_t* jac = jacReader.m_current;
        int linkA = jac[0x18];
        int linkB = jac[0x19];

        hknpCsContactJacWriter* jacWriter = fixedWriter;
        hknpCsContactJacGrid* jacGrid = fixedGrid;
        int linkIdx;
        if (linkA == 0xff) {
            linkIdx = linkB;
        } else if (linkB == 0xff) {
            linkIdx = linkA;
        } else {
            jacWriter = movingWriter;
            jacGrid = movingGrid;
            linkIdx = hknpSpaceSplitter_s_cellPairToLinkIdlookup[((linkB + 1) & 0xff) * 17 + ((linkA + 1) & 0xff)];
        }

        if (range->isEmpty()) {
            continue;
        }

        hknpCsContactJacRange& entry = jacGrid->m_entries[linkIdx];
        if (entry.isEmpty()) {
            entry = *range;
        } else {
            hknpCsContactJacRange* dst = static_cast<hknpCsContactJacRange*>(jacWriter->reserve(0x50));
            *dst = *range;
            if (entry.isEmpty()) {
                entry = *dst;
            } else {
                dst->m_next = entry.m_next;
                entry.m_next = dst;
            }
            jacWriter->m_currentByteLocation += 0x50;
            jacWriter->m_numElements++;
        }
    }
}
}   // namespace f4m_1417ac730

// @f4 0x1417acc10
// hknpMxContactSolver::allocateTemps   hknpmxcontactsolver.cpp:88
namespace f4m_1417acc20 {
class hkBlockStreamAllocator;

// src: Havok 2014.1.0 SDK
namespace hkBlockStreamBase
{
    class Block;
    struct Stream
    {
        hkBlockStreamAllocator* m_allocator;
        int m_numTotalElements;
    };

    class Writer
    {
    public:
        Stream* m_blockStream;
        Block* m_currentBlock;
        int m_currentByteLocation;
        int m_currentBlockNumElems;

        void batchReserveAndAdvance(int numReservations, int numBytesPerReservation);
    };

    class Range
    {
    public:
        __declspec(align(16)) Block* m_startBlock;
        unsigned short m_startByteLocation;
        unsigned short m_startBlockNumElements;
        int m_numElements;

        void setStartPoint(const Writer* __restrict writer)
        {
            Block* currentBlock = writer->m_currentBlock;
            unsigned short startByteLocation = static_cast<unsigned short>(writer->m_currentByteLocation);
            unsigned short startBlockNumElements = static_cast<unsigned short>(writer->m_currentBlockNumElems);
            int numElements = -(writer->m_blockStream->m_numTotalElements + writer->m_currentBlockNumElems);
            m_startBlock = currentBlock;
            m_startByteLocation = startByteLocation;
            m_startBlockNumElements = startBlockNumElements;
            m_numElements = numElements;
        }

        void setEndPoint(const Writer* __restrict writer);
    };

    struct LinkedRange : Range
    {
        LinkedRange* m_next;
    };
}

// src: PC_PDB_2019 0x1417acc20
class hknpCsJacRange : public hkBlockStreamBase::LinkedRange
{
public:
    unsigned char m_solverId;
};

class hknpCsContactJacRange : public hknpCsJacRange
{
public:
    hkBlockStreamBase::Range m_tempRange;
};

class hknpCsUint8Writer : public hkBlockStreamBase::Writer {};

class hknpMxContactSolver
{
public:
    virtual hknpCsJacRange* allocateTemps(hknpCsJacRange* jacRange,
                                          hknpCsUint8Writer** writers);
};

void f_2_Impl_allocateTemps(hknpCsContactJacRange*, hknpCsUint8Writer*);

// src: PC_PDB_2019 0x1417acc20
hknpCsJacRange* hknpMxContactSolver::allocateTemps(
    hknpCsJacRange* jacRange, hknpCsUint8Writer** writers)
{
    hknpCsUint8Writer* writer = writers[0];
    const unsigned char solverId = jacRange->m_solverId;
    hknpCsContactJacRange* range = static_cast<hknpCsContactJacRange*>(jacRange);
    auto allocator = &f_2_Impl_allocateTemps;
    do
    {
        if (allocator)
        {
            range->m_tempRange.setStartPoint(writer);

            writer->batchReserveAndAdvance(range->m_numElements, 16);
            range->m_tempRange.setEndPoint(writer);
        }
        range = static_cast<hknpCsContactJacRange*>(range->m_next);
    } while (range && range->m_solverId == solverId);
    return range;
}

}   // namespace f4m_1417acc20

// @f4 0x1417b00f0
// `hknpMxContactSolver::allocateTemps'::`2'::Impl::allocateTemps   hknpmxcontactsolver.cpp:92
namespace f4m_1417b0100 {
// src: PC_PDB_2019 0x1417b0100
// hknpMxContactSolver::allocateTemps'::`2'::Impl::allocateTemps(jacobianRange, writer)


struct Base_1417b0100
{
	unsigned char m_auPad00[0x08];
	int           m_i8;           // +0x08
};

struct Writer_1417b0100
{
	Base_1417b0100* m_pBase0;     // +0x00
	void*           m_pData8;     // +0x08
	int             m_i10;        // +0x10
	int             m_i14;        // +0x14
};

struct Range_1417b0100
{
	void*          m_pData0;      // +0x00
	unsigned short m_u8;          // +0x08
	unsigned short m_uA;          // +0x0a
	int            m_iC;          // +0x0c
};

struct C_1417b0100
{
	unsigned char   m_auPad000[0x0c];
	int             m_iC;         // +0x0c
	unsigned char   m_auPad010[0x20];
	Range_1417b0100 m_range30;    // +0x30
};

extern "C" void hkBlockStreamBase_Writer_batchReserveAndAdvance(Writer_1417b0100* apWriter, int aiValue, int aiCount);
extern "C" void hkBlockStreamBase_Range_setEndPoint(Range_1417b0100* apRange, const Writer_1417b0100* apWriter);

// The range head keeps only the low words of the writer's two 32-bit counters.
void f_2_Impl_allocateTemps(C_1417b0100* apThis, Writer_1417b0100* apWriter)
{
	void* pData = apWriter->m_pData8;
	unsigned short uWord10 = (unsigned short)apWriter->m_i10;
	unsigned short uWord14 = (unsigned short)apWriter->m_i14;
	int iCount = -(apWriter->m_pBase0->m_i8 + apWriter->m_i14);

	Range_1417b0100& kRange = apThis->m_range30;
	kRange.m_pData0 = pData;
	kRange.m_u8 = uWord10;
	kRange.m_uA = uWord14;
	kRange.m_iC = iCount;

	hkBlockStreamBase_Writer_batchReserveAndAdvance(apWriter, apThis->m_iC, 16);

	hkBlockStreamBase_Range_setEndPoint(&apThis->m_range30, apWriter);
}
}   // namespace f4m_1417b0100

// @f4 0x1417b02e0
// hknpContactSolverSetup_setRhsSubLastVelocity<4,1>   hknpmxcontactsolversetup.inl:370
namespace f4m_1417b02f0 {
// src: PC_PDB_2019 0x1417b02f0

// Q14: hknpContactSolverSetup_setRhsSubLastVelocity<4,1>; that name belongs to its twin 0x14191f8f0 (one name, one address).
void hknpContactSolverSetup_setRhsSubLastVelocity_f(
    const hkVector4f& linear0,
    const hkMxVectorf<4>& angular0,
    const hkMxVectorf<4>& angular1,
    const hkVector4f& mALastLinearVelocity,
    const hkVector4f& mBLastLinearVelocity,
    const hkVector4f& mALastAngularVelocity,
    const hkVector4f& mBLastAngularVelocity,
    const hkVector4f& rhs,
    hkVector4f& updatedRhs)
{
    hkMxSinglef<4> aLast;
    aLast.setVector(mALastAngularVelocity);

    hkMxSinglef<4> bLast;
    bLast.setVector(mBLastAngularVelocity);

    hkMxVectorf<4> b;
    b.setMul(angular1, bLast);

    hkMxVectorf<4> c;
    c.setAddMul(b, angular0, aLast);

    hkVector4f vel;
    vel.setSub(mALastLinearVelocity, mBLastLinearVelocity);

    hkMxSinglef<4> v;
    v.setVector(vel);

    hkMxSinglef<4> l0;
    l0.setVector(linear0);

    c.addMul(v, l0);

    hkVector4f sc;
    c.horizontalAdd<3>(sc);
    updatedRhs.setAdd(sc, rhs);
}
}   // namespace f4m_1417b02f0

// @f4 0x1417b0d90
// hknpContactSolverFunctions::calcFrictionImpulse3<0,VelocitiesForContactPoints<1,1> >   hknpmxcontactsolver.inl:508
namespace f4m_1417b0da0 {
struct hknpSolverStep
{
    hkSimdFloat32 m_rhsFactor;          // 0x00
    hkSimdFloat32 m_frictionRhsFactor;  // 0x10
    uint32_t m_flags;                   // 0x20
};

struct hknpContactSolverTemp;
template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void calcFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const Velocities& cp,
        hkVector4f& dvOut);

    // src: PC_PDB_2019 0x1417b0da0
    template <>
    void calcFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const VelocitiesForContactPoints<1, 1>& cp,
        hkVector4f& dvOut)
    {
        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

        hkVector4f vel2v, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &vel2v, &friction2Ang1);

        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();

        hkVector4f vel0v;
        vel0v.setMul(angularVelocityA, friction0Ang0);

        hkVector4f vel1v;
        vel1v.setMul(angularVelocityA, friction1Ang0);

        vel2v.setMul(vel2v, angularVelocityA);

        // Q14: unpack linear friction rows before body-B multiplies so MSVC keeps the 5-XMM frame and prologue schedule
        hkVector4f friction0Lin, friction1Lin;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &friction0Lin, &friction1Lin);

        // Q14: explicit setMul + add temporaries prevent MSVC from hoisting lin0 ahead of body-B friction0 and swapping vel1v's final addps
        hkVector4f angularVelocityB = cp.m_angularVelocityB.getVector<0>();
        hkVector4f b0;
        b0.setMul(angularVelocityB, friction0Ang1);
        vel0v.add(b0);

        hkVector4f b1;
        b1.setMul(angularVelocityB, friction1Ang1);
        vel1v.add(b1);

        hkVector4f b2;
        b2.setMul(angularVelocityB, friction2Ang1);
        vel2v.add(b2);

        hkVector4f c;
        c.setSub(cp.m_linearVelocityA.getVector<0>(), cp.m_linearVelocityB.getVector<0>());

        hkVector4f l0;
        l0.setMul(friction0Lin, c);
        vel0v.add(l0);

        hkVector4f l1;
        l1.setMul(friction1Lin, c);
        vel1v.add(l1);

        // HK_TRANSPOSE3f(vel0v, vel1v, vel2v)
        {
            const hkQuadFloat32 _tmp = _mm_unpacklo_ps(vel0v.m_quad, vel1v.m_quad);
            const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(vel0v.m_quad, vel1v.m_quad), vel2v.m_quad, 0xe4);
            vel0v.m_quad = _mm_movelh_ps(_tmp, vel2v.m_quad);
            vel1v.m_quad = _mm_shuffle_ps(_mm_movehl_ps(vel0v.m_quad, _tmp), vel2v.m_quad, 0xd4);
            vel2v.m_quad = _ctmp;
        }

        vel0v.add(vel1v);
        hkVector4f vel;
        vel.setAdd(vel2v, vel0v);

        hkVector4f frictionRhs;
        frictionRhs.load<4>(jac->m_frictionRhs);

        hkVector4f deltaFrictionRhs;
        deltaFrictionRhs.load<4>(jac->m_deltaFrictionRhs);

        frictionRhs.addMul(deltaFrictionRhs, solverStep.m_frictionRhsFactor);
        dvOut.setSub(frictionRhs, vel);
    }
}
}   // namespace f4m_1417b0da0

// @f4 0x1417b0ec0
// hknpContactSolverFunctions::applyFrictionImpulse3<0,VelocitiesForContactPoints<1,1> >   hknpmxcontactsolver.inl:566
namespace f4m_1417b0ed0 {
// src: PDB 1.10.155 (member, the size, 0x10)
struct hknpContactSolverTemp
{
	float m_impulseApplied[4][1];
};

// src: PDB 1.10.155 (members, the size, 0x30)
struct hknpSolverStep
{
	hkPadSpu<int> m_currentStep;
	hkSimdFloat32 m_intregratePositionFactor;
	hkPadSpu<int> m_flags;
};

// src: PDB 1.10.155 (members, the size, 0x70)
struct hknpContactFrictionJacobian
{
	float m_frictionEffMass[3];
	float m_frictionRadius[1];
	float m_frictionRhs[3];
	float m_maxFrictionImpulse[1];
	hkHalf m_deltaFictionRhs[3];
	hkHalf m_padding;
	__declspec(align(16)) hkHalf m_friction01Lin0[8];
	hkHalf m_friction0Ang01[8];
	hkHalf m_friction1Ang01[8];
	hkHalf m_frictionAngularAng01[8];
};

template <int PointCount>
struct hknpMxContactJacobianBase;

// src: PDB 1.10.155 (members, the size of the 1, 1 instance, 0xb0)
template <int FirstPointCount, int SecondPointCount>
struct VelocitiesForContactPoints
{
	const hknpMxContactJacobianBase<1>* m_jac;
	int m_jacobianId;
	hknpContactSolverTemp* m_temps;
	hkMxVectorf<1> m_linear0;
	hkMxVectorf<1> m_linearVelocityA;
	hkMxVectorf<1> m_angularVelocityA;
	hkMxVectorf<1> m_invInertiaA;
	hkMxVectorf<1> m_linearVelocityB;
	hkMxVectorf<1> m_angularVelocityB;
	hkMxVectorf<1> m_invInertiaB;
	hkSimdFloat32 m_sumImpulses;
	hkSimdFloat32 m_sumImpulsesUnclipped;
};

// src: PDB 1.10.155 (the friction-impulse function template)
struct hknpContactSolverFunctions
{
	template <int FrictionIndex, class Velocities>
	static void applyFrictionImpulse3(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, Velocities& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps);
};

// src: PDB 1.10.155 0x1417b0ed0
template <>
void hknpContactSolverFunctions::applyFrictionImpulse3<0, VelocitiesForContactPoints<1, 1> >(const hknpContactFrictionJacobian* jac, const hknpSolverStep& solverStep, VelocitiesForContactPoints<1, 1>& cp, const hkVector4f& impulse, hknpContactSolverTemp* temps)
{
	hkVector4f lin0Lin0;
	hkVector4f lin1Lin0;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0Lin0, &lin1Lin0);

	hkVector4f friction0Ang0;
	hkVector4f friction0Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

	hkVector4f invInertiaA;
	invInertiaA = cp.m_invInertiaA.getVector<0>();
	hkVector4f invInertiaB;
	invInertiaB = cp.m_invInertiaB.getVector<0>();
	hkVector4f linearVelocityB;
	linearVelocityB = cp.m_linearVelocityB.getVector<0>();
	hkVector4f angularVelocityA;
	angularVelocityA = cp.m_angularVelocityA.getVector<0>();
	hkVector4f linearVelocityA;
	linearVelocityA = cp.m_linearVelocityA.getVector<0>();
	hkVector4f angularVelocityB;
	angularVelocityB = cp.m_angularVelocityB.getVector<0>();

	hkSimdFloat32 imp0;
	imp0 = impulse.getComponent<0>();

	friction0Ang0.mul(invInertiaA);

	hkVector4f lin0;
	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin0Lin0);
	lin0.mul(imp0);
	linearVelocityA.add(lin0);

	friction0Ang0.mul(imp0);
	angularVelocityA.add(friction0Ang0);

	friction0Ang1.mul(invInertiaB);

	hkVector4f lin1;
	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin0Lin0);
	lin1.mul(imp0);
	linearVelocityB.sub(lin1);

	friction0Ang1.mul(imp0);
	angularVelocityB.add(friction0Ang1);

	hkVector4f friction1Ang0;
	hkVector4f friction1Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

	hkSimdFloat32 imp1;
	imp1 = impulse.getComponent<1>();

	friction1Ang0.mul(invInertiaA);

	lin0.setBroadcast<3>(invInertiaA);
	lin0.mul(lin1Lin0);
	lin0.mul(imp1);
	linearVelocityA.add(lin0);

	friction1Ang0.mul(imp1);
	angularVelocityA.add(friction1Ang0);

	friction1Ang1.mul(invInertiaB);

	lin1.setBroadcast<3>(invInertiaB);
	lin1.mul(lin1Lin0);
	lin1.mul(imp1);
	linearVelocityB.sub(lin1);

	friction1Ang1.mul(imp1);
	angularVelocityB.add(friction1Ang1);

	hkVector4f friction2Ang0;
	hkVector4f friction2Ang1;
	hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);

	hkSimdFloat32 frictionRadius;
	frictionRadius.load<1>(jac->m_frictionRadius);

	hkSimdFloat32 imp2;
	imp2 = impulse.getComponent<2>();
	imp2.mul(frictionRadius);

	friction2Ang0.mul(invInertiaA);
	friction2Ang0.mul(imp2);
	angularVelocityA.add(friction2Ang0);

	friction2Ang1.mul(invInertiaB);
	friction2Ang1.mul(imp2);
	angularVelocityB.add(friction2Ang1);

	cp.m_linearVelocityA.setVector<0>(linearVelocityA);
	cp.m_angularVelocityA.setVector<0>(angularVelocityA);
	cp.m_linearVelocityB.setVector<0>(linearVelocityB);
	cp.m_angularVelocityB.setVector<0>(angularVelocityB);
}
}   // namespace f4m_1417b0ed0

// @f4 0x1417b10b0
// hknpContactSolverFunctions::calcFrictionImpulse3<0,VelocitiesForContactPoints<1,0> >   hknpmxcontactsolver.inl:508
namespace f4m_1417b10c0 {
struct hknpSolverStep
{
    hkSimdFloat32 m_rhsFactor;          // 0x00
    hkSimdFloat32 m_frictionRhsFactor;  // 0x10
    uint32_t m_flags;                   // 0x20
};

struct hknpContactSolverTemp;
template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void calcFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const Velocities& cp,
        hkVector4f& dvOut);

    // src: PC_PDB_2019 0x1417b10c0
    template <>
    void calcFrictionImpulse3<0, VelocitiesForContactPoints<1, 0> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        const VelocitiesForContactPoints<1, 0>& cp,
        hkVector4f& dvOut)
    {
        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);

        hkVector4f friction2Ang0, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);

        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();

        hkVector4f vel0v;
        vel0v.setMul(angularVelocityA, friction0Ang0);

        hkVector4f vel1v;
        vel1v.setMul(angularVelocityA, friction1Ang0);

        hkVector4f vel2v;
        vel2v.setMul(friction2Ang0, angularVelocityA);

        hkVector4f friction0Lin, friction1Lin;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &friction0Lin, &friction1Lin);

        vel0v.addMul(friction0Lin, cp.m_linearVelocityA.getVector<0>());
        vel1v.addMul(friction1Lin, cp.m_linearVelocityA.getVector<0>());

        // HK_TRANSPOSE3f(vel0v, vel1v, vel2v)
        {
            const hkQuadFloat32 _tmp = _mm_unpacklo_ps(vel0v.m_quad, vel1v.m_quad);
            const hkQuadFloat32 _ctmp = _mm_shuffle_ps(_mm_unpackhi_ps(vel0v.m_quad, vel1v.m_quad), vel2v.m_quad, 0xe4);
            vel0v.m_quad = _mm_movelh_ps(_tmp, vel2v.m_quad);
            vel1v.m_quad = _mm_shuffle_ps(_mm_movehl_ps(vel0v.m_quad, _tmp), vel2v.m_quad, 0xd4);
            vel2v.m_quad = _ctmp;
        }

        vel0v.add(vel1v);
        hkVector4f vel;
        vel.setAdd(vel2v, vel0v);

        hkVector4f frictionRhs;
        frictionRhs.load<4>(jac->m_frictionRhs);

        hkVector4f deltaFrictionRhs;
        deltaFrictionRhs.load<4>(jac->m_deltaFrictionRhs);

        frictionRhs.addMul(deltaFrictionRhs, solverStep.m_frictionRhsFactor);
        dvOut.setSub(frictionRhs, vel);
    }
}
}   // namespace f4m_1417b10c0

// @f4 0x1417b1160
// hknpContactSolverFunctions::applyFrictionImpulse3<0,VelocitiesForContactPoints<1,0> >   hknpmxcontactsolver.inl:566
namespace f4m_1417b1170 {
struct hknpSolverStep;
struct hknpContactSolverTemp;
template <int NumContactPoints> struct hknpMxContactJacobianBase;

struct hknpContactFrictionJacobian
{
    hkFloat32 m_frictionEffMass[3];                     // 0x00
    hkFloat32 m_frictionRadius[1];                      // 0x0c
    hkFloat32 m_frictionRhs[3];                         // 0x10
    hkFloat32 m_maxFrictionImpulse[1];                  // 0x1c
    hkHalf m_deltaFrictionRhs[3];                       // 0x20
    hkHalf m_padding;                                   // 0x26
    __declspec(align(16)) hkHalf m_friction01Lin0[8];   // 0x30
    hkHalf m_friction0Ang01[8];                         // 0x40
    hkHalf m_friction1Ang01[8];                         // 0x50
    hkHalf m_frictionAngularAng01[8];                   // 0x60
};

template <int NumBodiesA, int NumBodiesB>
struct VelocitiesForContactPoints
{
    const hknpMxContactJacobianBase<1>* m_jac;  // 0x00
    int m_jacobianId;                           // 0x08
    hknpContactSolverTemp* m_temps;             // 0x10
    hkMxVectorf<1> m_linear0;                   // 0x20
    hkMxVectorf<1> m_linearVelocityA;           // 0x30
    hkMxVectorf<1> m_angularVelocityA;          // 0x40
    hkMxVectorf<1> m_invInertiaA;               // 0x50
    hkMxVectorf<1> m_linearVelocityB;           // 0x60
    hkMxVectorf<1> m_angularVelocityB;          // 0x70
    hkMxVectorf<1> m_invInertiaB;               // 0x80
    hkSimdFloat32 m_sumImpulses;                // 0x90
    hkSimdFloat32 m_sumImpulsesUnclipped;       // 0xa0
};

namespace hknpContactSolverFunctions
{
    template <int Flags, typename Velocities>
    void applyFrictionImpulse3(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        Velocities& cp,
        const hkVector4f& impulse,
        hknpContactSolverTemp* temps);

    // src: PC_PDB_2019 0x1417b1170
    template <>
    void applyFrictionImpulse3<0, VelocitiesForContactPoints<1, 0> >(
        const hknpContactFrictionJacobian* __restrict jac,
        const hknpSolverStep& solverStep,
        VelocitiesForContactPoints<1, 0>& cp,
        const hkVector4f& impulse,
        hknpContactSolverTemp* temps)
    {
        hkVector4f lin0Lin0, lin1Lin0;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction01Lin0, &lin0Lin0, &lin1Lin0);

        hkVector4f friction0Ang0, friction0Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction0Ang01, &friction0Ang0, &friction0Ang1);

        const hkVector4f invInertiaA = cp.m_invInertiaA.getVector<0>();
        const hkSimdFloat32 imp0 = impulse.getComponent<0>();

        hkVector4f lin0;
        lin0.setMul(invInertiaA.getComponent<3>(), lin0Lin0);
        hkVector4f linearVelocityA = cp.m_linearVelocityA.getVector<0>();
        linearVelocityA.addMul(lin0, imp0);

        friction0Ang0.mul(invInertiaA);
        hkVector4f angularVelocityA = cp.m_angularVelocityA.getVector<0>();
        angularVelocityA.addMul(friction0Ang0, imp0);

        hkVector4f friction1Ang0, friction1Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_friction1Ang01, &friction1Ang0, &friction1Ang1);
        friction1Ang0.mul(invInertiaA);

        const hkSimdFloat32 imp1 = impulse.getComponent<1>();
        lin0.setMul(invInertiaA.getComponent<3>(), lin1Lin0);
        linearVelocityA.addMul(lin0, imp1);
        angularVelocityA.addMul(friction1Ang0, imp1);

        hkVector4f friction2Ang0, friction2Ang1;
        hkHalf8Util::unpack<HK_IO_SIMD_ALIGNED>(jac->m_frictionAngularAng01, &friction2Ang0, &friction2Ang1);
        friction2Ang0.mul(invInertiaA);

        const hkSimdFloat32 imp2 = impulse.getComponent<2>();
        hkSimdFloat32 frictionRadius;
        frictionRadius.load<1>(jac->m_frictionRadius);
        angularVelocityA.addMul(imp2 * frictionRadius, friction2Ang0);

        cp.m_linearVelocityA.setVector<0>(linearVelocityA);
        cp.m_angularVelocityA.setVector<0>(angularVelocityA);
    }
}
}   // namespace f4m_1417b1170

// @f4 0x1417b5310
// hknpConstraintSolver::iterateSolveJacobians<hknpCsContactJacRange,void (__cdecl*)(hknpSimulationThreadContext const &,hknpSolverStepInfo const &,hknpSolverStep const &,hknpCsContactJacRange const *,hk   hknpconstraintsolver.inl:65
namespace f4m_1417b5320 {
class hknpSimulationThreadContext;
class hknpSolverStepInfo;
struct hknpSolverStep;
class hknpSolverVelocity;
struct hknpIdxRange;

class hknpCsJacRange
{
public:
    char pad00[0x10];
    hknpCsJacRange* m_next;         // 0x10
    char pad18[8];
    unsigned char m_solverId;       // 0x20
    char pad21[0x0f];
};

class hknpCsContactJacRange : public hknpCsJacRange {};

class hknpConstraintSolver
{
public:
    template <typename JacRange, typename Impl>
    static const hknpCsJacRange* iterateSolveJacobians(
        Impl impl,
        const hknpSimulationThreadContext& tl,
        const hknpSolverStepInfo& stepInfo,
        const hknpSolverStep& solverStep,
        const hknpCsJacRange* jacRange_,
        hknpSolverVelocity* solverVelA,
        hknpSolverVelocity* solverVelB,
        const hknpIdxRange& motionEntryA,
        const hknpIdxRange& motionEntryB);
};

// src: PC_PDB_2019 0x1417b5320
template <typename JacRange, typename Impl>
const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians(
    Impl impl,
    const hknpSimulationThreadContext& tl,
    const hknpSolverStepInfo& stepInfo,
    const hknpSolverStep& solverStep,
    const hknpCsJacRange* jacRange_,
    hknpSolverVelocity* solverVelA,
    hknpSolverVelocity* solverVelB,
    const hknpIdxRange& motionEntryA,
    const hknpIdxRange& motionEntryB)
{
    const JacRange* jacRange = static_cast<const JacRange*>(jacRange_);
    unsigned char solverId = jacRange->m_solverId;
    do
    {
        if (impl)
            impl(tl, stepInfo, solverStep, jacRange, solverVelA, solverVelB, motionEntryA, motionEntryB);
        jacRange = static_cast<const JacRange*>(jacRange->m_next);
    } while (jacRange && jacRange->m_solverId == solverId);
    return jacRange;
}

typedef void (*SolveFn_1417b5320)(const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsContactJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);

template const hknpCsJacRange* hknpConstraintSolver::iterateSolveJacobians<hknpCsContactJacRange, SolveFn_1417b5320>(
    SolveFn_1417b5320, const hknpSimulationThreadContext&, const hknpSolverStepInfo&, const hknpSolverStep&,
    const hknpCsJacRange*, hknpSolverVelocity*, hknpSolverVelocity*, const hknpIdxRange&, const hknpIdxRange&);
}   // namespace f4m_1417b5320

// @f4 0x1417b5740
// hkMxVectorUtil::rotateInverseDirection<3>   hkmxvectorfutil.inl:1497
namespace f4m_1417b5750 {
namespace hkMxVectorUtil
{
template <int M>
void rotateInverseDirection(const hkMxVectorf<4>& rotation, const hkMxVectorf<M>& direction, hkMxVectorf<M>& result);

// src: PC_PDB_2019 0x1417b5750
template <>
void rotateInverseDirection<3>(const hkMxVectorf<4>& rotation, const hkMxVectorf<3>& direction, hkMxVectorf<3>& result)
{
    hkMatrix3f matrix;
    matrix.setCols(rotation.m_vec.v[0], rotation.m_vec.v[1], rotation.m_vec.v[2]);
    hkMatrix3f inverse;
    inverse._setTranspose(matrix);
    hkVector4f in0, in1, in2;
    direction.getVector<0>(in0);
    direction.getVector<1>(in1);
    direction.getVector<2>(in2);
    result.m_vec.v[0]._setRotatedDir(inverse, in0);
    result.m_vec.v[1]._setRotatedDir(inverse, in1);
    result.m_vec.v[2]._setRotatedDir(inverse, in2);
}
}
}   // namespace f4m_1417b5750

// @f4 0x1417b7780
// hknpMxJacobianSorter::_getJacobianLocation   hknpmxjacobiansorter.inl:184
namespace f4m_1417b7790 {
struct ArenaBlock_1417b7790 {
    uint64_t unk00;      
    char* data;          
    int32_t offset;      
    int32_t count;       
};

struct ArenaOwner_1417b7790 {
    uint8_t unk000[0x810];
    ArenaBlock_1417b7790* block;  
};

void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(ArenaBlock_1417b7790* block);

int hknpMxJacobianSorter_getJacobianLocation(ArenaOwner_1417b7790* owner, int unused, void** out1, void** out2)
{
    ArenaBlock_1417b7790* block = owner->block;
    int32_t offset = block->offset;
    void* result;
    if (offset + 0x150 <= 0xfe0)
        result = block->data + 0x20 + offset;
    else
        result = hkBlockStreamBase_Writer_allocateAndAccessNewBlock(block);

    *out1 = result;
    *out2 = result;

    ArenaBlock_1417b7790* block2 = owner->block;
    block2->offset += 0x150;
    ++block2->count;
    return 0;
}
}   // namespace f4m_1417b7790

// @f4 0x1417b7db0
// hknpMxJacobianSorter::flushElementRange   hknpmxjacobiansorter.inl:157
namespace f4m_1417b7dc0 {
__declspec(align(16)) struct MxJacobianElement_1417b7dc0
{
    int unk00;                                  
    int unk04;                                  
    int unk08;                                  
    int unk0c;                                  
};

struct JacobianSorter_1417b7dc0
{
    MxJacobianElement_1417b7dc0 elements[128];  
    int searchOffset;                           
    int numOpenElements;                        
};

// src: PC_PDB_2019 0x1417b7dc0
void hknpMxJacobianSorter_flushElementRange(JacobianSorter_1417b7dc0* sorter, int startIndex, int numElementsToFlush)
{
    int numElems = sorter->numOpenElements;
    if (numElementsToFlush == 0)
        return;

    int end = startIndex + numElementsToFlush;
    MxJacobianElement_1417b7dc0* first = &sorter->elements[startIndex];
    MxJacobianElement_1417b7dc0* cursor = first;
    int k = startIndex;
    for (; k < end; k++)
    {
        cursor->unk00 = 0;
        cursor++;
    }

    MxJacobianElement_1417b7dc0* dst = first;
    for (; k < numElems; k++)
    {
        *dst++ = *cursor++;
    }

    sorter->numOpenElements = numElems - numElementsToFlush;
}
}   // namespace f4m_1417b7dc0

// @f4 0x1417b7e40
// hknpModifierManager::getCombinedBodyFlagsSafe   hknpmodifiermanager.inl:50
namespace f4m_1417b7e50 {
// src: PC_PDB_2019 0x1417b7e50

typedef struct { int m_value; } hknpCollisionFlags;

typedef struct { char pad[0x40]; int m_collisionFlags; } hknpBody;
typedef struct { char pad[0xc]; int m_flags; } hknpMaterial;

typedef struct {
    hknpBody const* m_body;
    void const* m_quality;
    void const* m_motion;
    void const* m_rootShape;
    hknpMaterial const* m_material;
    unsigned int m_shapeKey;
} hknpCdBodyBase;

class hknpModifierManager {
    char m_pad[0x5f0];
public:
    int m_globalBodyFlags;
    hknpCollisionFlags getCombinedBodyFlagsSafe(hknpCdBodyBase const& a, hknpCdBodyBase const& b) const;
};

static inline hknpCollisionFlags _getCombinedBodyFlags(hknpCdBodyBase const& a, hknpCdBodyBase const& b) {
    unsigned int f = (a.m_body ? a.m_body->m_collisionFlags : 0u)
                   | (b.m_body ? b.m_body->m_collisionFlags : 0u);
    hknpCollisionFlags r; r.m_value = (int)f; return r;
}
hknpCollisionFlags hknpModifierManager::getCombinedBodyFlagsSafe(hknpCdBodyBase const& a, hknpCdBodyBase const& b) const
{
    hknpCollisionFlags bf = _getCombinedBodyFlags(a, b);
    unsigned int matA = a.m_material ? a.m_material->m_flags : 0u;
    unsigned int matB = b.m_material ? b.m_material->m_flags : 0u;
    unsigned int combined = (unsigned int)m_globalBodyFlags | matA | matB | (unsigned int)bf.m_value;
    hknpCollisionFlags r; r.m_value = (int)combined; return r;
}
}   // namespace f4m_1417b7e50

// @f4 0x1417b7f10
// hknpMxJacobianSorter::MxJacobianElement::initAndReserveEntry   hknpmxjacobiansorter.inl:27
namespace f4m_1417b7f20 {
template <int N>
struct hknpMxContactJacobianBase;

struct hknpCsContactJacWriter
{
    uintptr_t m_stream;
    uint8_t* m_currentBlock;
    int32_t m_blockOffset;
    int32_t m_blockCount;
};

extern "C" void* hkBlockStreamBase_Writer_allocateAndAccessNewBlock(hknpCsContactJacWriter* writer);

struct hknpMxJacobianSorter
{
    struct MxJacobianElement
    {
        int32_t m_numJacUsed;
        uint32_t m_usedBodiesHashCode;
        hknpMxContactJacobianBase<1>* m_jacs;

        int hknpMxJacobianSorter_MxJacobianElement_initAndReserveEntry(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut);
    };
};

int hknpMxJacobianSorter::MxJacobianElement::hknpMxJacobianSorter_MxJacobianElement_initAndReserveEntry(uint32_t bodyIdsHashCode, int time, hknpCsContactJacWriter* __restrict jacWriter, hknpMxContactJacobianBase<1>** jacOut, hknpMxContactJacobianBase<1>** __restrict jacOnPpuOut)
{
    m_usedBodiesHashCode = bodyIdsHashCode;
    m_numJacUsed = 1;

    int32_t offset = jacWriter->m_blockOffset;
    hknpMxContactJacobianBase<1>* jacobians;

    if (offset + 0x150 <= 0xfe0)
    {
        jacobians = (hknpMxContactJacobianBase<1>*)((uint8_t*)jacWriter->m_currentBlock + 0x20 + offset);
    }
    else
    {
        jacobians = (hknpMxContactJacobianBase<1>*)hkBlockStreamBase_Writer_allocateAndAccessNewBlock(jacWriter);
    }

    jacWriter->m_blockOffset += 0x150;
    jacWriter->m_blockCount++;

    *jacOut = jacobians;
    *jacOnPpuOut = jacobians;
    m_jacs = jacobians;

    return 0;
}
}   // namespace f4m_1417b7f20
